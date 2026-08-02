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

  // TODO: Convert to a streaming model
  auto future = QtConcurrent::run([this, stdKey]() {
    auto start = std::chrono::steady_clock::now();

    auto results = m_jsonService->findKeywords(stdKey);

    auto end = std::chrono::steady_clock::now();

    qDebug() << "findKeywords took"
             << std::chrono::duration_cast<std::chrono::milliseconds>(end -
                                                                      start)
                    .count()
             << "ms";

    return results;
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
  qDebug() << "Received isEnabled: " << isEnabled;
  m_jsonService->setCaseInsensitive(isEnabled);
}

void JsonHandler::toggleRegex(bool isEnabled) {
  qDebug() << "Received regex isEnabled: " << isEnabled;
  m_jsonService->setRegex(isEnabled);
}

void JsonHandler::copyToClipboard(const QString &text) {
  qDebug() << "trying to copy into: " << text;
  emit copyIntoClipboard(text);
}
