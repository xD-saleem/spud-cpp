#include "JsonHandler.hpp"

#include <QDebug>
#include <QtConcurrent>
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

  // for (const auto &node : rootNodes) {
  //   std::cout << "start=" << node.start << " end=" << node.end
  //             << " depth=" << node.depth
  //             << " type=" << static_cast<int>(node.type) << '\n';
  // }

  emit fileIndexed(rootNodes);
}

void JsonHandler::loadJson(const QUrl &fileUrl) {
  QString localPath = fileUrl.toLocalFile();
  const std::string filename = localPath.toStdString();

  qDebug() << "Launching async indexer thread for file:" << fileUrl;

  // Run the indexer task inside the global thread pool
  QtConcurrent::run([this, filename]() { this->init(filename); }).then([]() {});
}

void JsonHandler::find(const QString &key) {
  const std::string stdKey = key.toStdString();

  qDebug() << "Received keyword:" << key;

  auto future = QtConcurrent::run(
      [this, stdKey]() { return m_jsonService->findKeywords(stdKey); });

  future.then(this, [this, key](std::vector<SearchHit> results) {
    qDebug() << "Finished searching";
    qDebug() << "Results:" << results.size();

    emit searchFound(std::move(results), key);
  });
}

void JsonHandler::expandJsonNode(int visualRowIndex) {
  emit expandRequested(visualRowIndex);
}

void JsonHandler::collapseJsonNode(int visualRowIndex) {
  emit collapseRow(visualRowIndex);
}

void JsonHandler::nextSearchResult() { emit nextSearchRequested(); }

void JsonHandler::previousSearchResult() { emit previousSearchRequested(); }
