#ifndef JSON_HANDLER_HPP
#define JSON_HANDLER_HPP

#include <qabstractitemmodel.h>
#include <qlist.h>
#include <qsize.h>
#include <simdjson.h>

#include <QDebug>
#include <QFutureWatcher>
#include <QGuiApplication>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>
#include <memory>

#include "Parser/DadroitParserEngine.hpp"

#define JSON_HANDLER_HPP

#include <QMetaType>
#include <QObject>
#include <QString>
#include <QUrl>

Q_DECLARE_METATYPE(std::vector<uint64_t>)

class JsonHandler : public QObject {
  Q_OBJECT

public:
  explicit JsonHandler(std::shared_ptr<DadroitParserEngine> service,
                       QObject *parent = nullptr);

  // Callable from QML
  Q_INVOKABLE void loadJson(const QUrl &fileUrl);
  Q_INVOKABLE void loadSelectedJson(const QString &name);
  Q_INVOKABLE void find(const QString &name);
  Q_INVOKABLE void expandJsonNode(int visualRowIndex, int rootIndex,
                                  const QString &cachedSubSlice = "",
                                  int currentDepth = 0);

private:
  std::shared_ptr<DadroitParserEngine> m_jsonService;
  std::string m_currentSliceHolder;
  QFutureWatcher<void> m_watcher;

  void init(const std::string &filename);
  std::string_view get_json_at(uint64_t start);
  bool validate_json_string(const std::string_view &input);
  void emitResult();
signals:
  void addRow(int targetVisualRow, const QString &label,
              const QString &rawSliceText, bool hasChildren, int depth);
  void fileIndexed(int totalObjects);
};

#endif // JSON_HANDLER_HPP
