#include "JsonModel.hpp"

#include <QAbstractListModel>
#include <QDebug>
#include <QStringList>
#include <vector>

#include "Parser/JsonParserEngine.hpp"

JsonModel::JsonModel(std::shared_ptr<JsonParserEngine> engine, QObject *parent)
    : QAbstractListModel(parent), m_engine(std::move(engine)) {
} // ---------------- DATA ----------------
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
void JsonModel::onFileIndexed(const std::vector<JsonNode> &nodes) {
  beginResetModel();

  m_rows.clear();
  m_rows.reserve(nodes.size());

  for (const auto &node : nodes) {
    ModelRow row;

    auto keyView = m_engine->key(node);
    QString key =
        QString::fromUtf8(keyView.data(), static_cast<int>(keyView.size()));

    row.displayLabel = key;

    switch (node.type) {
    case JsonNode::Type::Object:
      row.displayLabel += " : {...}";
      break;

    case JsonNode::Type::Array:
      row.displayLabel += " : [...]";
      break;

    case JsonNode::Type::Value: {
      auto valueView = m_engine->value(node);
      row.displayLabel +=
          " : " + QString::fromUtf8(valueView.data(),
                                    static_cast<int>(valueView.size()));
      break;
    }
    }

    row.rootIndex = -1;
    row.rawSliceText = "";
    row.depth = node.depth;
    row.hasChildren = node.type != JsonNode::Type::Value;

    m_rows.push_back(std::move(row));
  }

  endResetModel();
}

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
