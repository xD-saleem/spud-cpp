#include "JsonHandler.hpp"

#include <QDebug>
#include <QtConcurrent>
#include <iostream>
#include <memory>
#include <string>

#include "Channel/Channel.hpp"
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

  auto channel = std::make_shared<Channel<SearchHit>>();

  // 2. Worker thread: Searches and streams hits into the channel
  QtConcurrent::run([this, stdKey, channel]() {
    auto start = std::chrono::steady_clock::now();

    // findKeywords pushes hits directly into channel as it finds them
    m_jsonService->findKeywords(stdKey, channel);

    // Close channel to signal no more items are coming
    channel->close();

    auto end = std::chrono::steady_clock::now();
    qDebug() << "findKeywords took"
             << std::chrono::duration_cast<std::chrono::milliseconds>(end -
                                                                      start)
                    .count()
             << "ms";
  });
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

void JsonHandler::toggleCaseInsensitive(bool isEnabled) {
  qDebug() << "[Search] Case insensitive:" << (isEnabled ? "ON" : "OFF");
  m_jsonService->setCaseInsensitive(isEnabled);
}

void JsonHandler::toggleRegex(bool isEnabled) {
  qDebug() << "[Search] Regex:" << (isEnabled ? "ON" : "OFF");
  m_jsonService->setRegex(isEnabled);
}
