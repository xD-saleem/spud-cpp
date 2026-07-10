#include <qtableview.h>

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

#include "JsonHandler/JsonHandler.hpp"
#include "JsonHandler/JsonModel.hpp"
#include "Parser/JsonParserEngine.hpp"

int main(int argc, char *argv[]) {
  QGuiApplication app(argc, argv);
  QQmlApplicationEngine engine;

  auto jsonService = std::make_shared<JsonParserEngine>();
  auto m = std::make_unique<JsonModel>(jsonService);

  JsonHandler jsonHandler(jsonService);

  qRegisterMetaType<std::vector<JsonNode>>("std::vector<JsonNode>");

  QObject::connect(&jsonHandler, &JsonHandler::fileIndexed, m.get(),
                   &JsonModel::onFileIndexed);

  QObject::connect(&jsonHandler, &JsonHandler::expandRequested, m.get(),
                   &JsonModel::expandRow);

  QObject::connect(&jsonHandler, &JsonHandler::collapseRow, m.get(),
                   &JsonModel::onCollapseRow);

  QObject::connect(&jsonHandler, &JsonHandler::searchFound, m.get(),
                   &JsonModel::onSearchResults);

  QObject::connect(&jsonHandler, &JsonHandler::nextSearchRequested, m.get(),
                   &JsonModel::nextSearchResult);

  QObject::connect(&jsonHandler, &JsonHandler::previousSearchRequested, m.get(),
                   &JsonModel::previousSearchResult);

  engine.rootContext()->setContextProperty("jsonHandler", &jsonHandler);
  engine.rootContext()->setContextProperty("jsonModel", m.get());

  engine.loadFromModule("MainModule", "Main");

  if (engine.rootObjects().isEmpty())
    return -1;

  return app.exec();
}

// @@@@@@@ TESTING @@@@@@@@@@
// #include <iostream>
// #include <memory>
//
// #include "Parser/JsonParserEngine.hpp"
//
// int main() {
//   const std::string fileName = "test.json";
//
//   auto jsonService = std::make_unique<JsonParserEngine>();
//
//   // 1. Initial Load & Root-Level Indexing (Fast Pass)
//   if (!jsonService->loadFile(fileName)) {
//     std::cerr << "Failed to load file.\n";
//     return 1;
//   }
//
//   std::string_view root(jsonService->m_data, jsonService->m_fileSize);
//
//   auto children = jsonService->discoverChildren(root);
//   std::cout << "Discovered " << children.size() << " root-level items.\n\n";
//
//   return 0;
// }
