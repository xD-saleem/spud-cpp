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
#include <any>
#include <iostream>

#include "Channel/Channel.hpp"
#include "JsonHandler/JsonHandler.hpp"
#include "JsonHandler/JsonModel.hpp"
#include "Parser/JsonParserEngine.hpp"

// int main(int argc, char *argv[]) {
//   QGuiApplication app(argc, argv);
//   QQmlApplicationEngine engine;
//
//   auto jsonService = std::make_shared<JsonParserEngine>();
//   auto m = std::make_unique<JsonModel>(jsonService);
//
//   JsonHandler jsonHandler(jsonService);
//
//   qRegisterMetaType<std::vector<JsonNode>>("std::vector<JsonNode>");
//
//   QObject::connect(&jsonHandler, &JsonHandler::fileIndexed, m.get(),
//                    &JsonModel::onFileIndexed);
//
//   QObject::connect(&jsonHandler, &JsonHandler::expandRequested, m.get(),
//                    &JsonModel::expandRow);
//
//   QObject::connect(&jsonHandler, &JsonHandler::collapseRow, m.get(),
//                    &JsonModel::onCollapseRow);
//
//   QObject::connect(&jsonHandler, &JsonHandler::searchFound, m.get(),
//                    &JsonModel::onSearchResults);
//
//   QObject::connect(&jsonHandler, &JsonHandler::nextSearchRequested, m.get(),
//                    &JsonModel::nextSearchResult);
//
//   QObject::connect(&jsonHandler, &JsonHandler::previousSearchRequested,
//   m.get(),
//                    &JsonModel::previousSearchResult);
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
//

void process(const int &value) { std::cout << "processing: " << value << "\n"; }

int main() {
  Channel<int> c;
  std::vector<std::thread> workers;

  for (int i = 0; i < 4; ++i) {
    workers.emplace_back([&c]() {
      int value;
      while (c.pop(value)) {
        process(value);
      }
    });
  }
  for (auto i = 0; i < 1000000; ++i) {
    std::cout << "pushing : " << i << "\n";
    c.push(i);
  }

  c.close();

  for (auto &w : workers) {
    w.join();
  }
}
