#pragma once

#include <QAbstractListModel>
#include <vector>

class JsonModel : public QAbstractListModel {
  Q_OBJECT

public:
  explicit JsonModel(QObject *parent = nullptr);

  enum Roles { NameRole = Qt::UserRole + 1 };

  int rowCount(const QModelIndex &parent = QModelIndex()) const override;
  QVariant data(const QModelIndex &index, int role) const override;

  QHash<int, QByteArray> roleNames() const override;

  Q_INVOKABLE void scrollDown();
  Q_INVOKABLE void scrollUp();

  void setData(const std::vector<uint64_t> &data);
  void clear();

public slots:
  void onAddRow(const std::vector<uint64_t> &data);

private:
  std::vector<uint64_t> m_fullData;
  int m_offset = 0;

  static constexpr int WINDOW_SIZE = 1000;
};
