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
  auto m = std::make_unique<JsonModel>();

  JsonHandler jsonHandler(jsonService);

  qRegisterMetaType<std::vector<uint64_t>>("std::vector<uint64_t>");

  QObject::connect(&jsonHandler, &JsonHandler::addRow, m.get(),
                   &JsonModel::onAddRow);

  QObject::connect(&jsonHandler, &JsonHandler::fileIndexed, m.get(),
                   &JsonModel::onFileIndexed);

  QObject::connect(&jsonHandler, &JsonHandler::collapseRow, m.get(),
                   &JsonModel::onCollapseRow);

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
//   // This populates the flat, root-level m_index
//   jsonService->createIndexAndParse();
//
//   size_t rootCount = jsonService->getObjectCount();
//   std::cout << "Discovered " << rootCount << " root-level items.\n\n";
//
//   if (rootCount == 0)
//     return 0;
//
//   // 2. Safely extract the zero-copy string slice of the first root object
//   // Instead of using raw index coordinates manually, use getJsonSlice()
//   std::string_view firstRootSlice = jsonService->getJsonSlice(0);
//
//   std::cout << "--- Root Object [0] Text Slice ---\n";
//   std::cout << firstRootSlice << "\n\n";
//
//   // 3. Trigger the overloaded "On-The-Fly" sub-indexer
//   // This breaks down attributes, options, or keys for JUST this slice
//   std::vector<DiscoveredChild> children =
//       jsonService->createIndexAndParse(firstRootSlice);
//
//   std::cout << "--- Discovered Properties inside Object [0] ---\n";
//   for (size_t i = 0; i < children.size(); ++i) {
//     const auto &child = children[i];
//
//     // Format the output exactly like layout: "key : value_preview"
//     std::cout << "  Property [" << i << "]: ";
//     if (!child.key.empty()) {
//       std::cout << child.key << " : ";
//     }
//
//     if (child.type == OnTheFlyType::Object) {
//       std::cout << "{...} [Object]";
//     } else if (child.type == OnTheFlyType::Array) {
//       std::cout << "[...] [Array]";
//     } else {
//       std::cout << child.value_slice << " [Primitive Value]";
//     }
//     std::cout << "\n";
//
//     if (child.key == "options" && child.type == OnTheFlyType::Array) {
//       std::cout << "\n    --> Expanding nested 'options' array
//       on-the-fly:\n"; auto nestedOptions =
//       jsonService->createIndexAndParse(child.value_slice); for (const auto
//       &opt : nestedOptions) {
//         std::cout << "        Item: " << opt.value_slice << "\n";
//       }
//       std::cout << "\n";
//     }
//   }
//
//   return 0;
// }
