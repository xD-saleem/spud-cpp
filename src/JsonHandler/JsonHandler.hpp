#ifndef JSON_HANDLER_HPP
#define JSON_HANDLER_HPP

#include <qabstractitemmodel.h>
#include <qlist.h>
#include <qsize.h>

#include <QDebug>
#include <QFutureWatcher>
#include <QGuiApplication>
#include <QMetaType>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QString>
#include <QUrl>
#include <memory>

#include "Parser/JsonParserEngine.hpp"

Q_DECLARE_METATYPE(std::vector<uint64_t>)

class JsonHandler : public QObject {
  Q_OBJECT

public:
  explicit JsonHandler(std::shared_ptr<JsonParserEngine> service,
                       QObject *parent = nullptr);

  // Callable from QML
  Q_INVOKABLE void loadJson(const QUrl &fileUrl);
  Q_INVOKABLE void loadSelectedJson(const QString &name);

  Q_INVOKABLE void find(const QString &name);
  Q_INVOKABLE void expandJsonNode(int visualRowIndex);
  // Q_INVOKABLE void collapseJsonNode(int visualRowIndex);

private:
  std::shared_ptr<JsonParserEngine> m_jsonService;
  std::string m_currentSliceHolder;

  void init(const std::string &filename);

  void emitResult();

signals:
  void fileIndexed(const std::vector<JsonNode> &children);
  void expandRequested(int visualRowIndex);
  void collapseRow(int visualRowIndex);
};

#endif // JSON_HANDLER_HPP
