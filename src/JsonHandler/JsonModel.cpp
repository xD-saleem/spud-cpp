#include "JsonModel.hpp"

#include <QAbstractListModel>
#include <QDebug>
#include <QStringList>
#include <iostream>
#include <limits>
#include <vector>

#include "Parser/JsonParserEngine.hpp"

JsonModel::JsonModel(std::shared_ptr<JsonParserEngine> engine, QObject *parent)
    : QAbstractListModel(parent), m_engine(std::move(engine)) {}

int JsonModel::rowCount(const QModelIndex &parent) const {
  if (parent.isValid())
    return 0;

  return static_cast<int>(m_rows.size());
}

QVariant JsonModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid())
    return {};

  const auto &row = m_rows[index.row()];

  switch (role) {
  case DisplayLabelRole:
    return row.displayLabel;

  case HasChildrenRole:
    return row.hasChildren;

  case DepthRole:
    return row.depth;

  case ExpandedRole:
    return row.expanded;

  case SearchHitRole:
    return row.searchHit;

  default:
    return {};
  }
}

QHash<int, QByteArray> JsonModel::roleNames() const {
  return {{DisplayLabelRole, "displayLabel"},
          {HasChildrenRole, "hasChildren"},
          {DepthRole, "depth"},
          {ExpandedRole, "expanded"},
          {SearchHitRole, "searchHit"}};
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

    row.node = node;
    row.displayLabel = buildLabel(node);
    row.rawSliceText = "";
    row.depth = node.depth;
    row.hasChildren = node.type != JsonNode::Type::Value;
    row.expanded = false;

    m_rows.push_back(std::move(row));
  }

  endResetModel();
}

void JsonModel::expandRow(int visualRow) {
  if (visualRow < 0 || visualRow >= static_cast<int>(m_rows.size()))
    return;

  if (m_rows[visualRow].expanded)
    return;

  const JsonNode node = m_rows[visualRow].node;
  auto children = m_engine->expandNode(node);

  if (children.empty())
    return;

  m_rows[visualRow].expanded = true;
  emit dataChanged(index(visualRow), index(visualRow), {ExpandedRole});

  int insertRow = visualRow;

  for (const auto &child : children) {
    onAddRow(insertRow, buildLabel(child), child);
    ++insertRow;
  }
}

QString JsonModel::buildLabel(const JsonNode &node) const {
  QString label;

  if (node.arrayIndex >= 0) {
    label = QString("[%1]").arg(node.arrayIndex);
  } else {
    auto keyView = m_engine->key(node);
    label = QString::fromUtf8(keyView.data(), static_cast<int>(keyView.size()));
  }

  switch (node.type) {
  case JsonNode::Type::Object:
    label += " : {...}";
    break;

  case JsonNode::Type::Array:
    label += " : [...]";
    break;

  case JsonNode::Type::Value: {
    auto valueView = m_engine->value(node);
    label += " : " + QString::fromUtf8(valueView.data(),
                                       static_cast<int>(valueView.size()));
    break;
  }
  }

  return label;
}

void JsonModel::onAddRow(int targetVisualRow, const QString &label,
                         const JsonNode &node) {
  if (targetVisualRow < 0 || targetVisualRow >= static_cast<int>(m_rows.size()))
    return;

  int insertionIndex = targetVisualRow + 1;

  beginInsertRows(QModelIndex(), insertionIndex, insertionIndex);

  ModelRow row;
  row.displayLabel = label;
  row.node = node;
  row.depth = node.depth;
  row.hasChildren = node.type != JsonNode::Type::Value;

  m_rows.insert(m_rows.begin() + insertionIndex, std::move(row));

  endInsertRows();
}

void JsonModel::onCollapseRow(int visualRowIndex) {
  const int parentDepth = m_rows[visualRowIndex].depth;

  int first = visualRowIndex + 1;
  int last = first;

  while (last < static_cast<int>(m_rows.size()) &&
         m_rows[last].depth > parentDepth) {
    ++last;
  }

  if (last == first)
    return;

  m_rows[visualRowIndex].expanded = false;

  emit dataChanged(index(visualRowIndex), index(visualRowIndex),
                   {ExpandedRole});

  beginRemoveRows(QModelIndex(), first, last - 1);

  m_rows.erase(m_rows.begin() + first, m_rows.begin() + last);

  endRemoveRows();
}

void JsonModel::highlightRow(int row) {
  if (row < 0 || row >= static_cast<int>(m_rows.size()))
    return;

  if (m_rows.empty())
    return;

  for (auto &item : m_rows)
    item.searchHit = false;

  m_rows[row].searchHit = true;

  emit dataChanged(index(0, 0), index(static_cast<int>(m_rows.size()) - 1, 0),
                   {SearchHitRole});
}

void JsonModel::onSearchResults(const std::vector<JsonNode> &results) {
  qDebug() << "Search results:" << results.size();
  qDebug() << "Visible rows:" << m_rows.size();

  if (results.empty() || m_rows.empty())
    return;

  const JsonNode &result = results.front();

  int bestRow = -1;
  uint64_t smallestRange = std::numeric_limits<uint64_t>::max();

  for (int row = 0; row < static_cast<int>(m_rows.size()); ++row) {
    const JsonNode &visible = m_rows[row].node;

    // The search result lies inside this visible node.
    if (result.start >= visible.start && result.end <= visible.end) {
      const uint64_t range = static_cast<uint64_t>(visible.end) - visible.start;

      // Prefer the deepest/smallest matching visible node.
      if (range < smallestRange) {
        smallestRange = range;
        bestRow = row;
      }
    }
  }

  qDebug() << "Best matching visible row:" << bestRow;

  if (bestRow >= 0)
    highlightRow(bestRow);
}
