#include "JsonHandler.hpp"

#include <QDebug>
#include <QtConcurrent>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>

#include "Parser/JsonParserEngine.hpp"

JsonHandler::JsonHandler(std::shared_ptr<JsonParserEngine> service,
                         QObject *parent)
    : QObject(parent), m_jsonService(service) {}

void JsonHandler::init(const std::string &filename) {
  if (!m_jsonService->loadFile(filename)) {
    std::cerr << "Failed to map file.\n";
    return;
  }

  auto rootNodes = m_jsonService->discoverRoots();

  std::cout << "Found " << rootNodes.size() << '\n';

  for (const auto &node : rootNodes) {
    std::cout << "start=" << node.start << " end=" << node.end
              << " depth=" << node.depth
              << " type=" << static_cast<int>(node.type) << '\n';
  }

  emit fileIndexed(rootNodes);
}

void JsonHandler::loadJson(const QUrl &fileUrl) {
  QString localPath = fileUrl.toLocalFile();
  const std::string filename = localPath.toStdString();

  qDebug() << "Launching async indexer thread for file:" << fileUrl;

  // Run the indexer task inside the global thread pool
  QtConcurrent::run([this, filename]() {
    this->init(filename);
  }).then([this]() {});
}

void JsonHandler::loadSelectedJson(const QString &numberStr) {
  qDebug() << "Received offset from QML:" << numberStr;

  bool ok = false;
  uint64_t start = numberStr.toULongLong(&ok);

  if (!ok) {
    std::cout << "something went wrong whilst loading json";
    return;
  }
}

void JsonHandler::find(const QString &key) {
  std::string stdKey = key.toStdString();
  std::cout << stdKey << "\n";
  // QtConcurrent::run([this, stdKey]() {
  //   auto index = m_jsonService->find_keyword_offsets(stdKey);
  //   std::cout << "found vec size of " << index.size() << "\n";
  // }).then(this, [this]() { std::cout << "i am finished " << "\n"; });
}

void JsonHandler::expandJsonNode(int visualRowIndex) {
  emit expandRequested(visualRowIndex);
}

void JsonHandler::collapseJsonNode(int visualRowIndex) {
  emit collapseRow(visualRowIndex);
}
