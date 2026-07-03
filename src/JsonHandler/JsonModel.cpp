#include "JsonModel.hpp"

#include <QAbstractListModel>
#include <QDebug>
#include <QStringList>
#include <vector>

JsonModel::JsonModel(QObject *parent)
    : QAbstractListModel(parent), m_offset(0) {}

// ---------------- DATA ----------------
int JsonModel::rowCount(const QModelIndex &parent) const {
  // For flat list or dynamic table representations inside TreeView structures
  if (parent.isValid())
    return 0;
  qDebug() << "rowCount =" << m_rows.size();

  return static_cast<int>(m_rows.size());
}

QVariant JsonModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid())
    return {};

  int row = index.row();
  if (row < 0 || row >= static_cast<int>(m_rows.size()))
    return {};

  const auto &item = m_rows[row];

  if (role == DisplayLabelRole)
    return item.displayLabel;
  if (role == RootIndexRole)
    return item.rootIndex;
  if (role == RawSliceTextRole)
    return item.rawSliceText;
  if (role == HasChildrenRole)
    return item.hasChildren;

  return {};
}

QHash<int, QByteArray> JsonModel::roleNames() const {
  QHash<int, QByteArray> roles;
  roles[JsonModel::DisplayLabelRole] = "displayLabel";
  roles[JsonModel::RootIndexRole] = "rootIndex";
  roles[JsonModel::RawSliceTextRole] = "rawSliceText";
  roles[JsonModel::HasChildrenRole] = "hasChildren";
  return roles;
}

void JsonModel::clear() {
  beginResetModel();
  m_rows.clear();
  endResetModel();
}

// ---------------- EVENT SLOT HANDLERS ----------------

// Called when the file background indexing completes
// void JsonModel::onFileIndexed(int totalItems) {
//   beginResetModel();
//
//   m_rows.clear(); // Clear old data
//
//   // Initialize only the root level rows [0], [1], [2]...
//   m_rows.reserve(totalItems);
//   for (int i = 0; i < totalItems; ++i) {
//     ModelRow rootRow;
//     rootRow.displayLabel = QString("[%1] {...}").arg(i);
//     rootRow.rootIndex = i;
//     rootRow.rawSliceText = "";  // Top level, fetches directly via index
//     rootRow.hasChildren = true; // Can be expanded on the fly
//
//     m_rows.push_back(rootRow);
//   }
//
//   endResetModel();
// }

void JsonModel::onAddRow(int targetVisualRow, const QString &label,
                         const QString &rawSliceText, bool hasChildren,
                         int depth) {
  if (targetVisualRow < 0 || targetVisualRow >= m_rows.size())
    return;

  int insertionIndex = targetVisualRow + 1;

  beginInsertRows(QModelIndex(), insertionIndex, insertionIndex);

  ModelRow childRow;

  if (!label.isEmpty()) {
    childRow.displayLabel = label;
  } else if (!rawSliceText.isEmpty()) {
    childRow.displayLabel = rawSliceText.left(40); // safe preview
  } else {
    childRow.displayLabel = "<value>";
  }

  childRow.rootIndex = -1;
  childRow.rawSliceText = rawSliceText;
  childRow.hasChildren = hasChildren;
  childRow.depth = depth;

  m_rows.insert(m_rows.begin() + insertionIndex, childRow);

  endInsertRows();
}

void JsonModel::onCollapseRow(int visualRowIndex, int rootIndex,
                              const QString &cachedSubSlice, int currentDepth) {
  if (visualRowIndex < 0 || visualRowIndex >= m_rows.size())
    return;

  int firstRemove = visualRowIndex + 1;
  if (firstRemove >= m_rows.size())
    return;

  // Find the last descendant safely
  int lastRemove = firstRemove;
  while (lastRemove < m_rows.size() &&
         m_rows[lastRemove].depth > currentDepth) {
    ++lastRemove;
  }

  // If no elements had a higher depth, there's nothing to collapse
  if (lastRemove == firstRemove)
    return;

  --lastRemove;

  beginRemoveRows(QModelIndex(), firstRemove, lastRemove);

  m_rows.erase(m_rows.begin() + firstRemove, m_rows.begin() + lastRemove + 1);

  endRemoveRows();
}

void JsonModel::onFileIndexed(const std::vector<DiscoveredChild> &children) {
  qDebug() << "🔥 onFileIndexed CALLED. children =" << children.size();
  beginResetModel();

  m_rows.clear();
  m_rows.reserve(children.size());

  for (const auto &child : children) {
    ModelRow row;

    if (!child.key.empty())
      row.displayLabel = QString::fromUtf8(child.key.data(), child.key.size());
    else
      row.displayLabel = QString("[%1]").arg(child.arrayIndex);

    row.rawSliceText =
        QString::fromUtf8(child.value.data(), child.value.size());

    row.hasChildren = child.type != OnTheFlyType::Value;
    row.depth = 0;
    row.rootIndex = child.arrayIndex;

    m_rows.push_back(std::move(row));
  }

  endResetModel();
}
