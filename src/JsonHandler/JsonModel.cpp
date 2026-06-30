#include "JsonModel.hpp"

#include <QAbstractListModel>
#include <QDebug>
#include <QStringList>
#include <iostream>
#include <vector>

JsonModel::JsonModel(QObject *parent)
    : QAbstractListModel(parent), m_offset(0) {}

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

void JsonModel::onAddRow(int targetVisualRow, const QString &label,
                         const QString &rawSliceText, bool hasChildren,
                         int depth) {
  // Insert directly below the clicked row (targetVisualRow + 1)

  int insertionIndex = targetVisualRow + 1;

  beginInsertRows(QModelIndex(), insertionIndex, insertionIndex);

  ModelRow childRow;
  childRow.displayLabel = label;
  childRow.rootIndex = -1; // -1 indicates an inner node, not a root element
  childRow.rawSliceText = rawSliceText;
  childRow.hasChildren = hasChildren;
  childRow.depth = depth; // Set the nesting depth level

  m_rows.insert(m_rows.begin() + insertionIndex, childRow);

  endInsertRows();
}

void JsonModel::onCollapseRow(int visualRowIndex, int rootIndex,
                              const QString &cachedSubSlice, int currentDepth) {
  std::cout << "visualRowIndex: " << visualRowIndex << "\n";
  std::cout << "rootIndex: " << rootIndex << "\n";

  std::cout << "currentDepth: " << currentDepth << "\n";

  int firstRemove = visualRowIndex + 1;

  if (firstRemove >= m_rows.size())
    return;

  // Find the last descendant.
  int lastRemove = firstRemove;

  while (lastRemove < m_rows.size() &&
         m_rows[lastRemove].depth > currentDepth) {
    ++lastRemove;
  }

  // No descendants.
  if (lastRemove == firstRemove)
    return;

  --lastRemove;

  beginRemoveRows(QModelIndex(), firstRemove, lastRemove);

  m_rows.erase(m_rows.begin() + firstRemove, m_rows.begin() + lastRemove + 1);

  endRemoveRows();
}
