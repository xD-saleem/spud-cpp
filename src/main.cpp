#include <qtableview.h>

#include <JsonHandler/JsonHandler.hpp>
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

#include "JsonService/JsonService.hpp"

int main(int argc, char *argv[]) {
  // QGuiApplication app(argc, argv);
  //
  // QQmlApplicationEngine engine;
  //
  // JsonHandler jsonHandler;
  // engine.rootContext()->setContextProperty("jsonHandler", &jsonHandler);
  //
  // engine.loadFromModule("MainModule", "Main");
  //
  // if (engine.rootObjects().isEmpty())
  //   return -1;
  //
  // return app.exec();
  auto d = JsonService("../massive_data.json");
  auto k = d.count_total_size();
  std::cout << k << "\n";
}
