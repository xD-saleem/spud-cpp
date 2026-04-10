#include "JsonHandler.hpp"

#include <QDebug>
#include <QtConcurrent>
#include <future>
#include <memory>
#include <string>

#include "JsonService/JsonService.hpp"
using namespace simdjson;

JsonHandler::JsonHandler(QObject *parent) : QObject(parent) {}

void JsonHandler::find(const QString &key) {
  std::string stdKey = key.toStdString();

  QtConcurrent::run([this, stdKey]() {
    return m_jsonService->find(stdKey);
  }).then(this, [this]() { std::cout << "i am finished " << "\n"; });
}

void JsonHandler::init(const std::string &filename) {
  m_jsonService = std::make_unique<JsonService>(filename);
  m_jsonService->create_index_and_parse();
}

void JsonHandler::loadJson(const QUrl &fileUrl) {
  QString localPath = fileUrl.toLocalFile();
  qDebug() << "Processing file:" << localPath;
  const std::string filename = localPath.toStdString();

  QtConcurrent::run(&JsonHandler::init, this, filename).then(this, [this]() {
    auto m = m_jsonService->m_index;
    emit addRow(m.size());
  });
}

// void JsonHandler::loadSelectedJson(const QString &numberStr) {
//   qDebug() << "Received from QML:" << numberStr;
//
//   bool ok;
//   QString numberPart = numberStr.section(' ', -1);
//   size_t value = numberPart.toULongLong(&ok);
//
//   if (!ok || value == 0 || value > m_index.size()) {
//     qWarning() << "Invalid number:" << numberStr;
//     return;
//   }
//
//   uint64_t offset = m_index[value - 1];
//
//   auto json_view = get_json_at(offset);
//   std::cout << json_view << "\n";
//
//   // emit jsonLoaded(QString::fromUtf8(json_view.data(), json_view.size()));
// }
