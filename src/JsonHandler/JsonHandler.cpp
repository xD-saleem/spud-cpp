#include "JsonHandler.hpp"

#include <QDebug>
#include <future>
#include <string>

#include "JsonService/JsonService.hpp"
using namespace simdjson;

JsonHandler::JsonHandler(QObject *parent) : QObject(parent) {}

void JsonHandler::init(const std::string &filename) {
  auto jsonService = JsonService(filename);
  auto index = jsonService.create_index_and_parse();

  std::cout << "\n" << "top level" << index.size() << "\n";

  m_index = std::move(index);
}

void JsonHandler::loadJson(const QUrl &fileUrl) {
  QString localPath = fileUrl.toLocalFile();
  qDebug() << "Processing file:" << localPath;
  const std::string filename = localPath.toStdString();

  std::async(std::launch::async, [this, filename]() {
    JsonHandler::init(filename);
  }).wait();

  emit addRow(m_index.size());
}

void JsonHandler::loadSelectedJson(const QString &numberStr) {
  qDebug() << "Received from QML:" << numberStr;
  bool ok;

  QString numberPart = numberStr.section(' ', -1);
  size_t value = numberPart.toULongLong(&ok);

  if (ok) {
    value = static_cast<size_t>(value);
    std::cout << "SIZE OF M " << m_index.size() << "\n";
    auto json = m_index.at(value - 1);
  } else {
    qWarning() << "Invalid number:" << numberStr;
  }
}
