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

class JsonHandler : public QObject {
  Q_OBJECT

public:
  explicit JsonHandler(std::shared_ptr<JsonParserEngine> service,
                       QObject *parent = nullptr);

  // Callable from QML
  Q_INVOKABLE void loadJson(const QUrl &fileUrl);
  Q_INVOKABLE void find(const QString &name);
  Q_INVOKABLE void expandJsonNode(int visualRowIndex);
  Q_INVOKABLE void collapseJsonNode(int visualRowIndex);
  Q_INVOKABLE void nextSearchResult();
  Q_INVOKABLE void previousSearchResult();
  Q_INVOKABLE void toggleCaseInsensitive(bool isToggled);
  Q_INVOKABLE void copyTextToClipboard(bool isValueCopy, int visualRowIndex);
  Q_INVOKABLE void copyJsonPath(int visualRowIndex);

private:
  std::shared_ptr<JsonParserEngine> m_jsonService;
  void init(const std::string &filename);
  void emitResult();

signals:
  void fileIndexed(const std::vector<JsonNode> &children);
  void expandRequested(int visualRowIndex);
  void collapseRow(int visualRowIndex);
  void searchFound(std::vector<SearchHit> results, const QString &keyword);
  void nextSearchRequested();
  void previousSearchRequested();
  void copyJsonValueIntoClipboard(bool isValueCopy, int visualRowIndex);
  void copyTextIntoClipboard(int visualRowIndex);
};

#endif // JSON_HANDLER_HPP
