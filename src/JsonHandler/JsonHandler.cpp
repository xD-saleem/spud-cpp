#include "JsonHandler.hpp"

#include <QDebug>
#include <QtConcurrent>
#include <cstdint>
#include <memory>
#include <string>

// Step 1: loadFile("test.json")
//   │   └── Maps the file into virtual memory (m_data). No scanning yet.
//   ▼
// Step 2: createIndexAndParse() [Variant 1]
//   │   └── Scans m_data to find the boundaries of root items (m_index).
//   ▼
// Step 3: createIndexAndParse(jsonSlice) [Variant 2]
//       └── Triggered by the UI only when a user expands a row!
//
JsonHandler::JsonHandler(std::shared_ptr<DadroitParserEngine> service,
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

  qDebug() << "Launching async Dadroit indexer thread for file:" << fileUrl;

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

  // auto json = m_jsonService->get_json_at(start);
  // std::cout << json << "\n";

  // QString result =
  // QString::fromUtf8(json.data(), static_cast<qsizetype>(json.size()));
  // emit jsonLoaded(result);
}

// void JsonHandler::jsonLoaded(QString json) {
//   // std::cout << json.toStdString() << "\n";
//   std::cout << "hello world" << "\n";
// }

void JsonHandler::find(const QString &key) {
  std::string stdKey = key.toStdString();
  std::cout << stdKey << "\n";
  //
  // QtConcurrent::run([this, stdKey]() {
  //   auto vec = m_jsonService->find_keyword_offsets(stdKey);
  //   for (size_t i; i < vec.size(); ++i) {
  //     std::cout << "found " << vec[i] << "\n";
  //   }
  // }).then(this, [this]() { std::cout << "i am finished " << "\n"; });
}

// Correct implementation signature:
// SAFE CODE
void JsonHandler::expandJsonNode(int rootIndex, const QString &cachedSubSlice) {
  std::string_view targetSlice;

  if (cachedSubSlice.isEmpty()) {
    targetSlice = m_jsonService->getJsonSlice(rootIndex);
  } else {
    m_currentSliceHolder = cachedSubSlice.toStdString();
    targetSlice = m_currentSliceHolder;
  }

  auto elements = m_jsonService->createIndexAndParse(targetSlice);
  // mpv https://www.youtube.com/watch\?v\=IIeifh6U_9o --no-video

  std::cout << "element size " << elements.size() << "\n";
}
