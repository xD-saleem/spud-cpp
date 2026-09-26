#include "JsonModel.hpp"

#include <qlogging.h>

#include <QAbstractListModel>
#include <QClipboard>
#include <QDebug>
#include <QGuiApplication>
#include <QStringList>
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
  if (!index.isValid() || index.row() < 0 ||
      index.row() >= static_cast<int>(m_rows.size())) {
    return {};
  }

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

  case HighlightedLabelRole:
    return buildHighlightedLabel(row);

  case CopyValueRole:
    return row.rawSliceText;

  case CopyableRole:
    return row.node.type == JsonNode::Type::Value;
  default:
    return {};
  }
}

QHash<int, QByteArray> JsonModel::roleNames() const {
  return {{DisplayLabelRole, "displayLabel"},
          {HasChildrenRole, "hasChildren"},
          {DepthRole, "depth"},
          {ExpandedRole, "expanded"},
          {SearchHitRole, "searchHit"},
          {HighlightedLabelRole, "highlightedLabel"},
          {CopyValueRole, "copyValue"},
          {CopyableRole, "copyable"}};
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

  m_rows[row].searchHit = true;
  m_highlightedRow = row;

  qDebug() << "Highlight row:" << row;
  qDebug() << "Label:" << m_rows[row].displayLabel;
  qDebug() << "Keyword:" << m_searchKeyword;
  qDebug() << "HTML:" << buildHighlightedLabel(m_rows[row]);

  emit dataChanged(index(row, 0), index(row, 0),
                   QList<int>{SearchHitRole, HighlightedLabelRole});
}

struct SearchResult {
  JsonNode node;
  int visibleRow = -1;
};

void JsonModel::onSearchResults(std::vector<SearchHit> results,
                                const QString &keyword) {
  clearHighlightedRow();

  m_searchResults = std::move(results);
  m_searchKeyword = keyword;
  m_currentSearchIndex = -1;

  qDebug() << "Model keyword:" << m_searchKeyword;
  qDebug() << "Search results:" << m_searchResults.size();

  if (m_searchResults.empty()) {
    emit searchPositionChanged(0, 0);
    emit scrollToRow(0);
    return;
  }

  m_currentSearchIndex = 0;
  showCurrentSearchResult();
}

void JsonModel::nextSearchResult() {
  if (m_searchResults.empty())
    return;

  m_currentSearchIndex =
      (m_currentSearchIndex + 1) % static_cast<int>(m_searchResults.size());

  showCurrentSearchResult();
}
void JsonModel::previousSearchResult() {
  if (m_searchResults.empty())
    return;

  --m_currentSearchIndex;

  if (m_currentSearchIndex < 0) {
    m_currentSearchIndex = static_cast<int>(m_searchResults.size()) - 1;
  }

  showCurrentSearchResult();
}

QString JsonModel::buildHighlightedLabel(const ModelRow &row) const {
  const QString plain = row.displayLabel;

  if (!row.searchHit || m_searchKeyword.isEmpty())
    return plain.toHtmlEscaped();

  const int matchIndex = plain.indexOf(m_searchKeyword, 0, Qt::CaseInsensitive);

  if (matchIndex < 0) {
    qDebug() << "Keyword not present in label:" << m_searchKeyword << plain;

    return plain.toHtmlEscaped();
  }

  const QString before = plain.left(matchIndex).toHtmlEscaped();

  const QString matched =
      plain.mid(matchIndex, m_searchKeyword.size()).toHtmlEscaped();

  const QString after =
      plain.mid(matchIndex + m_searchKeyword.size()).toHtmlEscaped();

  return before + "<span style=\"background-color:#ffd740;color:#000000;\">" +
         matched + "</span>" + after;
}

void JsonModel::showCurrentSearchResult() {
  if (m_currentSearchIndex < 0 ||
      m_currentSearchIndex >= static_cast<int>(m_searchResults.size())) {
    return;
  }

  clearHighlightedRow();

  const SearchHit &hit = m_searchResults[m_currentSearchIndex];

  qDebug() << "Hit:" << hit.matchStart << hit.matchEnd
           << "node:" << hit.node.start << hit.node.end;

  revealAndHighlightResult(hit);

  emit searchPositionChanged(m_currentSearchIndex + 1,
                             static_cast<int>(m_searchResults.size()));
}

int JsonModel::findVisibleRowForResult(const JsonNode &result) const {
  if (m_rows.empty())
    return -1;

  int low = 0;
  int high = static_cast<int>(m_rows.size());

  // Find first row whose start is greater than result.start.
  while (low < high) {
    const int middle = low + (high - low) / 2;

    if (m_rows[middle].node.start <= result.start)
      low = middle + 1;
    else
      high = middle;
  }

  // Search backward for the smallest visible node containing the hit.
  int bestRow = -1;
  uint64_t bestSize = std::numeric_limits<uint64_t>::max();

  for (int row = low - 1; row >= 0; --row) {
    const JsonNode &visible = m_rows[row].node;

    if (visible.start > result.start)
      continue;

    if (result.start >= visible.start && result.end <= visible.end) {
      const uint64_t size = static_cast<uint64_t>(visible.end) - visible.start;

      if (size < bestSize) {
        bestSize = size;
        bestRow = row;
      }

      // Prefer a row whose visible label contains the keyword.
      if (m_rows[row].displayLabel.contains(m_searchKeyword,
                                            Qt::CaseInsensitive)) {
        return row;
      }
    }

    // Do not scan indefinitely through millions of rows.
    if (bestRow >= 0 && row < bestRow - 64)
      break;
  }

  return bestRow;
}

void JsonModel::clearHighlightedRow() {
  if (m_highlightedRow < 0 ||
      m_highlightedRow >= static_cast<int>(m_rows.size())) {
    m_highlightedRow = -1;
    return;
  }

  let roles =
      QVector::from([ types::SEARCH_HIT_ROLE, types::HIGHLIGHTED_LABEL_ROLE ]);

  let model_index = self.as_mut().index(row as i32, 0, &QModelIndex::default());

  self.as_mut().data_changed(&model_index, &model_index, &roles);

  m_rows[m_highlightedRow].searchHit = false;

  emit dataChanged(index(m_highlightedRow, 0), index(m_highlightedRow, 0),
                   QList<int>{SearchHitRole, HighlightedLabelRole});

  m_highlightedRow = -1;
}

int JsonModel::findVisibleMatchRow(const SearchHit &hit) const {
  int bestRow = -1;
  uint64_t bestRange = std::numeric_limits<uint64_t>::max();

  for (int row = 0; row < static_cast<int>(m_rows.size()); ++row) {
    const ModelRow &candidate = m_rows[row];
    const JsonNode &node = candidate.node;

    const bool containsMatch =
        hit.matchStart >= node.start && hit.matchEnd <= node.end;

    if (!containsMatch)
      continue;

    if (!candidate.displayLabel.contains(m_searchKeyword,
                                         Qt::CaseInsensitive)) {
      continue;
    }

    const uint64_t range = static_cast<uint64_t>(node.end) - node.start;

    if (range < bestRange) {
      bestRange = range;
      bestRow = row;
    }
  }

  return bestRow;
}

int JsonModel::findSmallestVisibleContainer(const SearchHit &hit) const {
  int bestRow = -1;
  uint64_t bestRange = std::numeric_limits<uint64_t>::max();

  for (int row = 0; row < static_cast<int>(m_rows.size()); ++row) {
    const ModelRow &candidate = m_rows[row];
    const JsonNode &node = candidate.node;

    if (!candidate.hasChildren)
      continue;

    const bool containsMatch =
        hit.matchStart >= node.start && hit.matchEnd <= node.end;

    if (!containsMatch)
      continue;

    const uint64_t range = static_cast<uint64_t>(node.end) - node.start;

    if (range < bestRange) {
      bestRange = range;
      bestRow = row;
    }
  }

  return bestRow;
}

void JsonModel::revealAndHighlightResult(const SearchHit &hit) {
  constexpr int maximumExpansionSteps = 256;

  for (int step = 0; step < maximumExpansionSteps; ++step) {
    const int matchRow = findVisibleMatchRow(hit);

    if (matchRow >= 0) {
      qDebug() << "Highlighting match row:" << matchRow
               << m_rows[matchRow].displayLabel;

      highlightRow(matchRow);
      emit scrollToRow(matchRow);
      return;
    }

    const int containerRow = findSmallestVisibleContainer(hit);

    if (containerRow < 0) {
      qDebug() << "No container found for exact match offset";
      return;
    }

    if (m_rows[containerRow].expanded) {
      qDebug() << "Container already expanded, but leaf not found:"
               << m_rows[containerRow].displayLabel;
      return;
    }

    expandRow(containerRow);
  }
}

constexpr std::size_t kMaxClipboardBytes = 5 * 1024 * 1024; // 5 MiB
                                                            //
void JsonModel::copyJsonPath(int row) const {
  if (row < 0 || row >= static_cast<int>(m_rows.size()))
    return;

  const auto &model = m_rows[row];
  const auto node = model.node;

  const auto path = node.path;

  if (path.size() > kMaxClipboardBytes) {
    qWarning() << "Clipboard copy rejected:" << path.size()
               << "bytes exceeds the limit";

    return;
  }
  // TODO open a prompt to the user
  //  if (text.size() > kMaxClipboardBytes) {
  //    emit clipboardCopyRejected(
  //        tr("The selected JSON is too large to copy (%1 MB).")
  //            .arg(text.size() / (1024.0 * 1024.0), 0, 'f', 1));
  //    return;
  //  }

  QGuiApplication::clipboard()->setText(QString::fromStdString(path));
}

//
void JsonModel::copyTextToClipboard(bool isValueCopy, int row) const {
  if (row < 0 || row >= static_cast<int>(m_rows.size()))
    return;

  const auto &model = m_rows[row];
  const auto node = model.node;

  const auto text = isValueCopy ? m_engine->value(node) : m_engine->key(node);

  if (text.size() > kMaxClipboardBytes) {
    qWarning() << "Clipboard copy rejected:" << text.size()
               << "bytes exceeds the limit";

    return;
  }
  // TODO open a prompt to the user
  //  if (text.size() > kMaxClipboardBytes) {
  //    emit clipboardCopyRejected(
  //        tr("The selected JSON is too large to copy (%1 MB).")
  //            .arg(text.size() / (1024.0 * 1024.0), 0, 'f', 1));
  //    return;
  //  }

  QGuiApplication::clipboard()->setText(
      QString::fromUtf8(text.data(), static_cast<qsizetype>(text.size())));
}
