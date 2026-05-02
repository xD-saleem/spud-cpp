#include "JsonModel.hpp"

#include <QDebug>

const int MAX_VISIBLE = 300;

JsonModel::JsonModel(QObject *parent)
    : QAbstractListModel(parent), m_visibleCount(0) {}

// --- Core API ---
int JsonModel::rowCount(const QModelIndex &parent) const {
  if (parent.isValid())
    return 0;
  return m_visibleCount;
}

QVariant JsonModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid() || index.row() >= m_visibleCount)
    return {};

  if (role == NameRole)
    return m_data[index.row()];

  return {};
}

QHash<int, QByteArray> JsonModel::roleNames() const {
  return {{NameRole, "name"}};
}

// --- Lazy loading ---
bool JsonModel::canFetchMore(const QModelIndex &parent) const {
  if (parent.isValid())
    return false;

  return m_visibleCount < m_data.size();
}

void JsonModel::fetchMore(const QModelIndex &parent) {
  if (parent.isValid())
    return;

  const int batchSize = 100;

  int remaining = m_data.size() - m_visibleCount;
  int itemsToFetch = qMin(batchSize, remaining);

  if (itemsToFetch <= 0)
    return;

  int start = m_visibleCount;
  int end = start + itemsToFetch - 1;

  beginInsertRows(QModelIndex(), start, end);
  m_visibleCount += itemsToFetch;
  endInsertRows();

  if (m_visibleCount > MAX_VISIBLE) {
    int removeCount = m_visibleCount - MAX_VISIBLE;

    beginRemoveRows(QModelIndex(), 0, removeCount - 1);

    for (int i = 0; i < removeCount; ++i) {
      m_data.removeFirst();
    }

    m_visibleCount -= removeCount;

    endRemoveRows();
  }
}

// --- Data loading ---
void JsonModel::setData(const std::vector<uint64_t> &data) {
  beginResetModel();

  m_data.clear();
  m_data.reserve(data.size());

  for (auto v : data) {
    m_data.append(QString::number(v));
  }

  // preload first batch
  m_visibleCount = qMin(100, m_data.size());

  endResetModel();
}

void JsonModel::clear() {
  beginResetModel();
  m_data.clear();
  m_visibleCount = 0;
  endResetModel();
};

void JsonModel::onAddRow(const std::vector<uint64_t> &data) { setData(data); }
