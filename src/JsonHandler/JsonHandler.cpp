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

    auto d = m[0];
    std::cout << d << "\n";
    // QVariantList list;
    // list.reserve(m.size());
    //
    // for (uint64_t v : m) {
    //   list.append(QVariant::fromValue(v));
    // }
    // emit addRow(list)
  });
}

void JsonHandler::loadSelectedJson(const QString &numberStr) {
  qDebug() << "Received from QML:" << numberStr;

  // bool ok = false;
  // size_t value = numberStr.toULongLong(&ok);

  // std::cout << value << "\n";

  // if (!ok || value == 0) {
  // if (value == 0) {
  //   qWarning() << "Invalid index:" << numberStr;
  //   return;
  // }

  uint64_t offset = 0;

  auto value = 1004;

  if (!m_jsonService->get_offset(value - 1, offset)) {
    qWarning() << "Index out of range";
    return;
  }

  auto json_view = m_jsonService->get_json_at(offset);
  std::cout << json_view << "\n";

  // emit jsonLoaded(QString::fromUtf8(json_view.data(), json_view.size()));
}
