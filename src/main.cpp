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

#include <string_view>
#include <vector>
int main() {
  auto fileName = "test.json";

  auto m_jsonService = std::make_unique<JsonService>(fileName);

  m_jsonService->create_index_and_parse();

  JsonHandler jsonHandler = JsonHandler();

  auto m = m_jsonService->m_index;

  std::cout << m.size() << "\n";

  std::string keyword = "DQ625";

  std::vector<uint64_t> vec;

  size_t count = 0;

  for (auto i = 0; i < m.size(); ++i) {
    uint64_t offset = m[i];
    std::string_view json_view = m_jsonService->get_json_at(offset);

    if (json_view.contains(keyword)) {
      count++;
      vec.push_back(offset);
    }
  }

  std::cout << count << "\n";

  for (const auto &offset : vec) {
    std::cout << offset << "\n";
    auto json_view = m_jsonService->get_json_at(offset);
    std::cout << json_view << "\n";
  }

  // std::string result = R"([)";
  //
  // for (size_t i = 0; i < m.size(); i++) {
  //   uint64_t offset = m[i];
  //
  //   auto json_view = m_jsonService->get_json_at(offset);
  //
  //   result += json_view;
  //
  //   if (i != m.size() - 1) {
  //     result += ",";
  //   }
  // }
  //
  // result += "]";

  // // Save to file
  // std::ofstream out("test2.json");
  // if (!out) {
  //   throw std::runtime_error("Failed to open output file");
  // }
  //
  // out << result;
  // out.close();
  //
  // std::cout << "Saved to test2.json\n";
}
