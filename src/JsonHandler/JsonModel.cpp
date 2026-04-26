#include "JsonModel.hpp"

#include <QDebug>

JsonModel::JsonModel(QObject *parent) : QAbstractListModel(parent) {}

int JsonModel::rowCount(const QModelIndex &parent) const {
  Q_UNUSED(parent);
  return m_data.size();
}

QVariant JsonModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid() || index.row() >= m_data.size())
    return {};

  if (role == NameRole)
    return m_data[index.row()];

  return {};
}

QHash<int, QByteArray> JsonModel::roleNames() const {
  return {{NameRole, "name"}};
}

void JsonModel::append(const QString &value) {
  beginInsertRows(QModelIndex(), m_data.size(), m_data.size());
  m_data.append(value);
  endInsertRows();
}

void JsonModel::clear() {
  beginResetModel();
  m_data.clear();
  endResetModel();
}

void JsonModel::onAddRow(const std::vector<uint64_t> &data) {
  clear(); // optional

  qDebug() << "@@@@@@@@" << data.size();

  int count = std::min<size_t>(100, data.size());
  for (int i = 0; i < count; ++i) {
    append(QString::number(data[i]));
  }
}
