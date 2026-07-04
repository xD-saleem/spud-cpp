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
    QString displayLabel; // The string seen in QML (e.g., "metadata : {...}"
                          // or "id : Z8515")
    int rootIndex; // The index if it's a top-level object (0, 1, 2...), or -1
                   // if nested
    QString rawSliceText; // The raw string segment block extracted from the
                          // file for this item
    bool hasChildren; // True if it's an Object/Array, false if it's a raw value
    int depth;
  };

  enum Roles { NameRole = Qt::UserRole + 1 };
  std::vector<ModelRow> m_rows;

  enum JsonRoles {
    DisplayLabelRole =
        Qt::UserRole + 1, // For the text string, e.g., "metadata : {...}"
    RootIndexRole,        // Holds the raw index integer (0, 1, 2...)
    RawSliceTextRole,     // Holds sub-slice text chunks
    HasChildrenRole       // Boolean: does this item show an expansion arrow?
  };

  int rowCount(const QModelIndex &parent = QModelIndex()) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;
  void setData(const std::vector<uint64_t> &data);
  void clear();

public slots:
  void onFileIndexed(const std::vector<JsonNode> &children);

  void onAddRow(int targetVisualRow, const QString &label,
                const QString &rawSliceText, bool hasChildren, int depth);

  void onCollapseRow(int visualRowIndex, int rootIndex,
                     const QString &cachedSubSlice, int currentDepth);

private:
  std::vector<uint64_t> m_fullData;
  int m_offset = 0;

  std::shared_ptr<JsonParserEngine> m_engine;
  static constexpr int WINDOW_SIZE = 1000;
};
