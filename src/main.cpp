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
#include <iostream>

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
//
//
int main() {
  auto fileName = "test.json";

  auto m_jsonService = std::make_unique<JsonService>(fileName);

  m_jsonService->create_index_and_parse();

  JsonHandler jsonHandler = JsonHandler();

  auto m = m_jsonService->m_index;

  while (true) {
    uint64_t offset;
    size_t value;

    // Check input success
    if (!(std::cin >> offset >> value)) {
      std::cout << "Invalid input or EOF. Exiting.\n";
      break;
    }

    if (!m_jsonService->get_offset(value, offset)) {
      std::cout << "Index out of range\n";
      continue; // skip printing json
    }

    auto json_view = m_jsonService->get_json_at(offset);
    // auto cheese = m_jsonService->get_uuid_at(offset);
    std::cout << json_view << "\n";
  }
}
