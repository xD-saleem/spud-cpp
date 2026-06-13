#include "JsonHandler.hpp"

#include <simdjson.h>

#include <QDebug>
#include <QtConcurrent>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

// using namespace simdjson;
//
// JsonHandler::JsonHandler(QObject *parent) : QObject(parent) {}
//
// // Add a mutex to your class definition inside your header file (.h)
// // std::mutex m_engineMutex;
//
// void JsonHandler::init(const std::string &filename) {
//   // Lock the engine so the GUI cannot read junk data while we swap files
//
//   // 1. Corrected: Safely allocate your single master instance on the heap
//   m_jsonService = std::make_unique<DadroitParserEngine>();
//
//   // 2. Map file and run your high-speed 1-depth cursor index loop
//   if (!m_jsonService->loadFile(filename)) {
//     std::cerr << "Failed to map or parse the file asynchronously.\n";
//   }
// }
// void JsonHandler::loadJson(const QUrl &fileUrl) {
//   QString localPath = fileUrl.toLocalFile();
//   const std::string filename = localPath.toStdString();
//
//   qDebug() << "Launching async Dadroit indexer thread for file:" << fileUrl;
//
//   // Run the indexer task inside the global thread pool
//   QtConcurrent::run([this, filename]() {
//     this->init(filename);
//   }).then([this]() {
//     std::cout
//         << "Indexing pass complete! Pushing updates back to QML UI
//         context.\n";
//
//     int totalItems = 0;
//     if (m_jsonService) {
//       totalItems = static_cast<int>(m_jsonService->getObjectCount());
//     }
//
//     emit fileIndexed(totalItems);
//   });
// }
//
// // void JsonHandler::emitResult() { emit addRow(m_jsonService->m_index); }
//
// void JsonHandler::validateJson(const QString &numberStr) {
//   qDebug() << "Received offset from QML to validate:" << numberStr;
//
//   // bool ok = false;
//   // uint64_t start = numberStr.toULongLong(&ok);
//   //
//   // if (!ok) {
//   //   std::cout << "something went wrong whilst loading json";
//   // }
//   //
//   // std::string_view json = m_jsonService->get_json_at(start);
//   // validate_json_string(json);
// }
//
// bool JsonHandler::validate_json_string(const std::string_view &input) {
//   simdjson::ondemand::parser parser;
//
//   try {
//     simdjson::padded_string json(input);
//
//     auto doc = parser.iterate(json);
//
//     for (auto value : doc) {
//       (void)value;
//     }
//
//     return true;
//   } catch (const simdjson::simdjson_error &) {
//     return false;
//   }
// }
//
// void JsonHandler::loadSelectedJson(const QString &numberStr) {
//   qDebug() << "Received offset from QML:" << numberStr;
//
//   bool ok = false;
//   uint64_t start = numberStr.toULongLong(&ok);
//
//   if (!ok) {
//     std::cout << "something went wrong whilst loading json";
//     return;
//   }
//
//   // auto json = m_jsonService->get_json_at(start);
//   // std::cout << json << "\n";
//
//   // QString result =
//   // QString::fromUtf8(json.data(), static_cast<qsizetype>(json.size()));
//   // emit jsonLoaded(result);
// }
//
// // void JsonHandler::jsonLoaded(QString json) {
// //   // std::cout << json.toStdString() << "\n";
// //   std::cout << "hello world" << "\n";
// // }
//
// void JsonHandler::find(const QString &key) {
//   // std::string stdKey = key.toStdString();
//   //
//   // std::cout << stdKey << "\n";
//   //
//   // QtConcurrent::run([this, stdKey]() {
//   //   auto vec = m_jsonService->find_keyword_offsets(stdKey);
//   //   for (size_t i; i < vec.size(); ++i) {
//   //     std::cout << "found " << vec[i] << "\n";
//   //   }
//   // }).then(this, [this]() { std::cout << "i am finished " << "\n"; });
// }
