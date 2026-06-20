#include "JsonModel.hpp"

#include <QAbstractListModel>
#include <QDebug>
#include <QStringList>
#include <vector>

JsonModel::JsonModel(QObject *parent)
    : QAbstractListModel(parent), m_offset(0) {}

// ---------------- STRUCT REFERENCE ----------------
// Ensure your header defines ModelRow like this:
// struct ModelRow {
//     QString displayLabel;
//     int rootIndex;
//     QString rawSliceText;
//     bool hasChildren;
// };

// ---------------- DATA ----------------
int JsonModel::rowCount(const QModelIndex &parent) const {
  // For flat list or dynamic table representations inside TreeView structures
  if (parent.isValid())
    return 0;

  return static_cast<int>(m_rows.size());
}

QVariant JsonModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid())
    return {};

  int row = index.row();
  if (row < 0 || row >= static_cast<int>(m_rows.size()))
    return {};

  const auto &item = m_rows[row];

  // Map your custom model roles directly to your ModelRow structural properties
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
void JsonModel::onFileIndexed(int totalItems) {
  beginResetModel();

  m_rows.clear(); // Clear old data

  // Initialize only the root level rows [0], [1], [2]...
  m_rows.reserve(totalItems);
  for (int i = 0; i < totalItems; ++i) {
    ModelRow rootRow;
    rootRow.displayLabel = QString("[%1] {...}").arg(i);
    rootRow.rootIndex = i;
    rootRow.rawSliceText = "";  // Top level, fetches directly via index
    rootRow.hasChildren = true; // Can be expanded on the fly

    m_rows.push_back(rootRow);
  }

  endResetModel();
}

// Called on-the-fly when a user clicks/expands a node!
void JsonModel::onAddRow(const QString &label, const QString &rawSliceText,
                         bool hasChildren) {
  // Insert rows seamlessly at the bottom of our current visible view listing
  beginInsertRows(QModelIndex(), m_rows.size(), m_rows.size());

  ModelRow childRow;
  childRow.displayLabel = label;
  childRow.rootIndex =
      -1; // Flag indicating it's a sub-attribute, not a root element
  childRow.rawSliceText = rawSliceText;
  childRow.hasChildren = hasChildren;

  m_rows.push_back(childRow);

  endInsertRows();
}
