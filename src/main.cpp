#include <qtableview.h>

#include <JsonService/JsonService.hpp>
#include <QApplication>
#include <QDebug>
#include <QDirIterator>
#include <QGuiApplication>
#include <QLabel>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTableView>
#include <QUrl>
#include <QtQml/QQmlEngine>
#include <iostream>

#include "JsonHandler/JsonHandler.hpp"
#include "Parser/DadroitParserEngine.hpp"

// int main(int argc, char *argv[]) {
//   QGuiApplication app(argc, argv);
//
//   QQmlApplicationEngine engine;
//
//   JsonHandler jsonHandler;
//
//   auto m = std::make_unique<JsonModel>();
//
//   qRegisterMetaType<std::vector<uint64_t>>("std::vector<uint64_t>");
//
//   QObject::connect(&jsonHandler, &JsonHandler::addRow, m.get(),
//                    &JsonModel::onAddRow);
//
//   engine.rootContext()->setContextProperty("jsonHandler", &jsonHandler);
//   engine.rootContext()->setContextProperty("jsonModel", m.get());
//
//   engine.loadFromModule("MainModule", "Main");
//
//   if (engine.rootObjects().isEmpty())
//     return -1;
//
//   return app.exec();
// }

// @@@@@@@ TESTING @@@@@@@@@@
#include <unistd.h>

int main() {
  const std::string fileName = "test.json";

  auto jsonService = std::make_unique<DadroitParserEngine>();

  if (!jsonService->loadFile(fileName)) {
    return 1;
  }

  const auto &index = jsonService->m_index;

  std::cout << "Index size: " << index.size() << "\n";
  // std::cout << m.size() << "\n";
  //
  // std::string keyword = "DQ625";
  auto json = jsonService->getJsonSlice(171432);
  std::cout << json << "\n";
}

// int main() {
//   auto fileName = "test.json";
//
//   auto m_jsonService = std::make_unique<JsonService>(fileName);
//
//   m_jsonService->create_index_and_parse();
//
//   JsonHandler jsonHandler = JsonHandler();
//
//   auto m = m_jsonService->m_index;
//
//   std::cout << m.size() << "\n";
//
//   // std::string keyword = "DQ625";
//   //
//   // auto offsets = m_jsonService->find_keyword_offsets(keyword);
//   //
//   // auto res = m_jsonService->get_json_at(offsets[0]);
//   //
//   // std::cout << res << "\n";
//
//   std::string result = R"({"cheese":[)";
//
//   for (size_t i = 0; i < m.size(); i++) {
//     uint64_t offset = m[i];
//
//     auto json_view = m_jsonService->get_json_at(offset);
//
//     result += json_view;
//
//     if (i != m.size() - 1) {
//       result += ",";
//     }
//   }
//
//   result += "]}";
//
//   // Save to file
//   std::ofstream out("test2.json");
//   if (!out) {
//     throw std::runtime_error("Failed to open output file");
//   }
//
//   out << result;
//   out.close();
// }
