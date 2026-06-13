#include "JsonHandler.hpp"

#include <simdjson.h>

#include <QDebug>
#include <QtConcurrent>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

#include "JsonService/JsonService.hpp"
using namespace simdjson;

JsonHandler::JsonHandler(QObject *parent) : QObject(parent) {}

void JsonHandler::init(const std::string &filename) {
  m_jsonService = std::make_unique<JsonService>(filename);
  m_jsonService->create_index_and_parse();
}

void JsonHandler::loadJson(const QUrl &fileUrl) {
  QString localPath = fileUrl.toLocalFile();
  const std::string filename = localPath.toStdString();

  QtConcurrent::run(&JsonHandler::init, this, filename)
      .then([this](auto result) {
        std::cout << "will emit results into qt" << "\n";
        this->emitResult();
      });
}

void JsonHandler::emitResult() { emit addRow(m_jsonService->m_index); }

void JsonHandler::validateJson(const QString &numberStr) {
  qDebug() << "Received offset from QML to validate:" << numberStr;

  bool ok = false;
  uint64_t start = numberStr.toULongLong(&ok);

  if (!ok) {
    std::cout << "something went wrong whilst loading json";
  }

  std::string_view json = m_jsonService->get_json_at(start);
  validate_json_string(json);
}

bool JsonHandler::validate_json_string(const std::string_view &input) {
  simdjson::ondemand::parser parser;

  try {
    simdjson::padded_string json(input);

    auto doc = parser.iterate(json);

    for (auto value : doc) {
      (void)value;
    }

    return true;
  } catch (const simdjson::simdjson_error &) {
    return false;
  }
}

void JsonHandler::loadSelectedJson(const QString &numberStr) {
  qDebug() << "Received offset from QML:" << numberStr;

  bool ok = false;
  uint64_t start = numberStr.toULongLong(&ok);

  if (!ok) {
    std::cout << "something went wrong whilst loading json";
    return;
  }

  auto json = m_jsonService->get_json_at(start);
  // std::cout << json << "\n";

  QString result =
      QString::fromUtf8(json.data(), static_cast<qsizetype>(json.size()));
  emit jsonLoaded(result);
}

// void JsonHandler::jsonLoaded(QString json) {
//   // std::cout << json.toStdString() << "\n";
//   std::cout << "hello world" << "\n";
// }

void JsonHandler::find(const QString &key) {
  std::string stdKey = key.toStdString();

  std::cout << stdKey << "\n";

  QtConcurrent::run([this, stdKey]() {
    auto vec = m_jsonService->find_keyword_offsets(stdKey);
    for (size_t i; i < vec.size(); ++i) {
      std::cout << "found " << vec[i] << "\n";
    }
  }).then(this, [this]() { std::cout << "i am finished " << "\n"; });
}
