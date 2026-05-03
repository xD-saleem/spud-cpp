#include "JsonModel.hpp"

#include <QAbstractListModel>
#include <QDebug>
#include <QStringList>
#include <vector>

JsonModel::JsonModel(QObject *parent)
    : QAbstractListModel(parent), m_offset(0) {}

// ---------------- DATA ----------------
int JsonModel::rowCount(const QModelIndex &parent) const {
  if (parent.isValid())
    return 0;

  return std::min(WINDOW_SIZE, (int)m_fullData.size());
}

QVariant JsonModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid())
    return {};

  int actualIndex = m_offset + index.row();

  if (actualIndex < 0 || actualIndex >= (int)m_fullData.size())
    return {};

  if (role == NameRole)
    return QString::number(m_fullData[actualIndex]);

  return {};
}

QHash<int, QByteArray> JsonModel::roleNames() const {
  return {{JsonModel::NameRole, "name"}};
}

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
  qDebug() << " Scrolling down...";

  if (m_offset + WINDOW_SIZE >= (int)m_fullData.size())
    return;

  beginResetModel();
  m_offset++;
  endResetModel();
}

void JsonModel::scrollUp() {
  qDebug() << " Scrolling up...";
  if (m_offset <= 0)
    return;

  beginResetModel();
  m_offset--;
  endResetModel();
}

void JsonModel::onAddRow(const std::vector<uint64_t> &data) { setData(data); }
