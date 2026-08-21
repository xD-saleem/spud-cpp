#pragma once

#include <QAbstractListModel>
#include <vector>

#include "Parser/JsonParserEngine.hpp"

class JsonModel : public QAbstractListModel {
  Q_OBJECT

public:
  explicit JsonModel(std::shared_ptr<JsonParserEngine> engine,
                     QObject *parent = nullptr);
  struct ModelRow {
    QString displayLabel;
    QString rawSliceText;
    bool hasChildren = false;
    bool expanded = false;
    bool searchHit = false;
    int depth = 0;
    JsonNode node;
  };

  enum Roles { NameRole = Qt::UserRole + 1 };
  std::vector<ModelRow> m_rows;

  enum JsonRoles {
    DisplayLabelRole = Qt::UserRole + 1,
    HasChildrenRole,
    DepthRole,
    ExpandedRole,
    SearchHitRole,
    HighlightedLabelRole,
    CopyValueRole,
    CopyableRole
  };

  int rowCount(const QModelIndex &parent = QModelIndex()) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;
  void setData(const std::vector<uint64_t> &data);
  void clear();
  QString buildLabel(const JsonNode &node) const;

public slots:
  void onFileIndexed(const std::vector<JsonNode> &children);
  void expandRow(int visualRowIndex);
  void onAddRow(int targetVisualRow, const QString &label,
                const JsonNode &node);
  void onCollapseRow(int row);

  void onSearchResults(std::vector<SearchHit> results, const QString &keyword);

  void clearHighlightedRow();
  void nextSearchResult();
  void previousSearchResult();

  // TODO: maybe conduce into one function with enums?
  void copyTextToClipboard(bool isValueCopy, int row) const;
  void copyJsonPath(int row) const;

  void highlightRow(int row);

signals:
  void scrollToRow(int row);
  void searchPositionChanged(int current, int total);

private:
  std::shared_ptr<JsonParserEngine> m_engine;

  std::vector<SearchHit> m_searchResults;
  std::vector<int> m_searchRows;
  int m_currentSearchIndex = -1;
  int m_highlightedRow = -1;
  QString m_searchKeyword;

  void showCurrentSearchResult();

  int findVisibleRowForResult(const JsonNode &result) const;
  QString buildHighlightedLabel(const ModelRow &row) const;

  void revealAndHighlightResult(const SearchHit &hit);
  int findVisibleMatchRow(const SearchHit &hit) const;
  int findSmallestVisibleContainer(const SearchHit &hit) const;
};
