#include "JsonHandler.hpp"

#include <QDebug>
#include <QtConcurrent>
#include <cstdint>
#include <exception>
#include <iostream>
#include <memory>
#include <string>

#include "Parser/JsonParserEngine.hpp"

// notes:
//  mpv https://www.youtube.com/watch\?v\=IIeifh6U_9o --no-video
//  Step 1: loadFile("test.json") Maps the file into virtual memory (m_data)
//  Step 2: createIndexAndParse() Scans m_data to find the boundaries of root
//  items (m_index).
//  Step 3: createIndexAndParse(jsonSlice) Triggered by the UI
//  only when a user expands a row!

JsonHandler::JsonHandler(std::shared_ptr<JsonParserEngine> service,
                         QObject *parent)
    : QObject(parent), m_jsonService(service) {}

void JsonHandler::init(const std::string &filename) {
  if (!m_jsonService->loadFile(filename)) {
    std::cerr << "Failed to map or parse the file asynchronously.\n";
  }

  m_jsonService->createIndexAndParse();
}

void JsonHandler::loadJson(const QUrl &fileUrl) {
  QString localPath = fileUrl.toLocalFile();
  const std::string filename = localPath.toStdString();

  qDebug() << "Launching async indexer thread for file:" << fileUrl;

  // Run the indexer task inside the global thread pool
  QtConcurrent::run([this, filename]() {
    this->init(filename);
  }).then([this]() {
    int totalItems = 0;
    if (m_jsonService) {
      totalItems = static_cast<int>(m_jsonService->getObjectCount());
    }

    std::cout << totalItems << "\n";

    emit fileIndexed(totalItems);
  });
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
  QtConcurrent::run([this, stdKey]() {
    auto index = m_jsonService->find_keyword_offsets(stdKey);
    std::cout << "found vec size of " << index.size() << "\n";
  }).then(this, [this]() { std::cout << "i am finished " << "\n"; });
}

void JsonHandler::expandJsonNode(int visualRowIndex, int rootIndex,
                                 const QString &cachedSubSlice,
                                 int currentDepth) {
  std::string_view targetSlice;

  if (cachedSubSlice.isEmpty()) {
    targetSlice = m_jsonService->getJsonSlice(rootIndex);
  } else {
    m_currentSliceHolder = cachedSubSlice.toStdString();
    targetSlice = m_currentSliceHolder;
  }

  std::vector<DiscoveredChild> elements =
      m_jsonService->createIndexAndParse(targetSlice);

  // Track rows sequentially as we insert them dynamically
  int currentRowOffset = visualRowIndex;
  int nextDepth = currentDepth + 1;

  for (const auto &element : elements) {
    QString displayLabel = "";

    if (!element.key.empty()) {
      displayLabel += QString::fromStdString(std::string(element.key)) + " : ";
    }

    QString rawValueSlice =
        QString::fromStdString(std::string(element.value_slice));

    if (element.type == OnTheFlyType::Object) {
      displayLabel += "{...}";
    } else if (element.type == OnTheFlyType::Array) {
      displayLabel += "<...>";
    } else {
      displayLabel += rawValueSlice;
    }

    bool hasChildren = element.type != OnTheFlyType::Value;

    // Emit to add row under result
    emit addRow(currentRowOffset, displayLabel, rawValueSlice, hasChildren,
                nextDepth);

    // Advance the offset tracker so the next child lands cleanly below this
    // one
    currentRowOffset++;
  }
}

void JsonHandler::collapseJsonNode(int visualRowIndex, int rootIndex,
                                   const QString &cachedSubSlice,
                                   int currentDepth) {
  std::string_view targetSlice;
  std::cout << " visual row index " << visualRowIndex << "\n";

  std::cout << " root index " << rootIndex << "\n";

  std::cout << " currentDept " << currentDepth << "\n";

  emit collapseRow(visualRowIndex, rootIndex, cachedSubSlice, currentDepth);

  // if (cachedSubSlice.isEmpty()) {
  //   targetSlice = m_jsonService->getJsonSlice(rootIndex);
  // } else {
  //   m_currentSliceHolder = cachedSubSlice.toStdString();
  //   targetSlice = m_currentSliceHolder;
  // }
  //
  // std::vector<DiscoveredChild> elements =
  //     m_jsonService->createIndexAndParse(targetSlice);
  //
  // // Track rows sequentially as we insert them dynamically
  // int currentRowOffset = visualRowIndex;
  // int nextDepth = currentDepth + 1;
  //
  // for (const auto &element : elements) {
  //   QString displayLabel = "";
  //
  //   if (!element.key.empty()) {
  //     displayLabel += QString::fromStdString(std::string(element.key)) + "
  //     :
  //     ";
  //   }
  //
  //   QString rawValueSlice =
  //       QString::fromStdString(std::string(element.value_slice));
  //
  //   if (element.type == OnTheFlyType::Object) {
  //     displayLabel += "{...}";
  //   } else if (element.type == OnTheFlyType::Array) {
  //     displayLabel += "<...>";
  //   } else {
  //     displayLabel += rawValueSlice;
  //   }
  //
  //   bool hasChildren = element.type != OnTheFlyType::Value;
  //
  //   // Emit to add row under result
  //   emit addRow(currentRowOffset, displayLabel, rawValueSlice, hasChildren,
  //               nextDepth);
  //
  //   // Advance the offset tracker so the next child lands cleanly below
  //   this
  //   // one
  //   currentRowOffset++;
}
