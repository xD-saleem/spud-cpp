#include <QAbstractListModel>
#include <QStringList>
#include <vector>

class JsonModel : public QAbstractListModel {
  Q_OBJECT

public:
  explicit JsonModel(QObject *parent = nullptr);

  enum Roles { NameRole = Qt::UserRole + 1 };

  int rowCount(const QModelIndex &parent = QModelIndex()) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  bool canFetchMore(const QModelIndex &parent) const override;
  void fetchMore(const QModelIndex &parent) override;

  void append(const QString &value);
  void append2(const QString &value);

  void setData(const std::vector<uint64_t> &data);
  void clear();

public slots:
  void onAddRow(const std::vector<uint64_t> &data);

private:
  QStringList m_data;
  int m_visibleCount;
};
