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
#include <iostream>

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

  QObject::connect(&jsonHandler, &JsonHandler::previousSearchRequested, m.get(),
                   &JsonModel::previousSearchResult);

  QObject::connect(&jsonHandler, &JsonHandler::copyJsonValueIntoClipboard,
                   m.get(), &JsonModel::copyTextToClipboard);

  QObject::connect(&jsonHandler, &JsonHandler::copyTextIntoClipboard, m.get(),
                   &JsonModel::copyJsonPath);

  engine.rootContext()->setContextProperty("jsonHandler", &jsonHandler);
  engine.rootContext()->setContextProperty("jsonModel", m.get());

  engine.loadFromModule("MainModule", "Main");

  if (engine.rootObjects().isEmpty())
    return -1;

  return app.exec();
}

// int main(int argc, char *argv[]) {
//   auto jsonService = std::make_shared<JsonParserEngine>();
//   jsonService->loadFile("test.json");
//
//   auto items = jsonService->discoverRoots();
//
//   std::cout << items.size() << "\n";
//
//   jsonService->closeFile();
// }
