#include "JsonModel.hpp"

#include <QAbstractListModel>
#include <QDebug>
#include <QStringList>
#include <vector>

JsonModel::JsonModel(QObject *parent)
    : QAbstractListModel(parent), m_offset(0) {}

int JsonModel::rowCount(const QModelIndex &parent) const {
  if (parent.isValid())
    return 0;

  return std::min(WINDOW_SIZE, (int)m_fullData.size());
}

QVariant JsonModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid())
    return {};

  int actualIndex = m_offset + index.row();

  if (actualIndex >= m_fullData.size())
    return {};

  if (role == JsonModel::NameRole)
    return QString::number(m_fullData[actualIndex]);

  return {};
}

QHash<int, QByteArray> JsonModel::roleNames() const {
  return {{JsonModel::NameRole, "name"}};
}

// ---------------- DATA ----------------
void JsonModel::setData(const std::vector<uint64_t> &data) {
  beginResetModel();
  m_fullData = data;
  m_offset = 0;
  endResetModel();
}

void JsonModel::clear() {
  beginResetModel();
  m_fullData.clear();
  m_offset = 0;
  endResetModel();
}

// ---------------- SCROLL ----------------
void JsonModel::scrollDown() {
  if (m_offset + WINDOW_SIZE >= m_fullData.size())
    return;

  m_offset++;
  emit dataChanged(index(0), index(rowCount() - 1));
}

void JsonModel::scrollUp() {
  if (m_offset <= 0)
    return;

  m_offset--;
  emit dataChanged(index(0), index(rowCount() - 1));
}

void JsonModel::onAddRow(const std::vector<uint64_t> &data) { setData(data); }
