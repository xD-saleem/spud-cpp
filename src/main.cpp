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
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>

// int main(int argc, char *argv[]) {
//   QGuiApplication app(argc, argv);
//
//   QQmlApplicationEngine engine;
//
//   JsonHandler jsonHandler;
//   engine.rootContext()->setContextProperty("jsonHandler", &jsonHandler);
//
//   engine.loadFromModule("MainModule", "Main");
//
//   if (engine.rootObjects().isEmpty())
//     return -1;
//
//   return app.exec();
// }

#include <unistd.h>

#include <vector>
int main() {
  auto fileName = "massive_data.json";

  auto m_jsonService = std::make_unique<JsonService>(fileName);

  m_jsonService->create_index_and_parse();

  JsonHandler jsonHandler = JsonHandler();

  auto m = m_jsonService->m_index;

  std::cout << m.size() << "\n";

  // std::string keyword = "DQ625";
  //
  // auto offsets = m_jsonService->find_keyword_offsets(keyword);
  //
  // auto res = m_jsonService->get_json_at(offsets[0]);
  //
  // std::cout << res << "\n";
}
