#ifndef JSON_HANDLER_HPP
#define JSON_HANDLER_HPP

#include <qsize.h>
#include <simdjson.h>

#include <QDebug>
#include <QGuiApplication>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>

#define JSON_HANDLER_HPP

#include <QObject>
#include <QString>
#include <QUrl>

class JsonHandler : public QObject {
  Q_OBJECT

public:
  explicit JsonHandler(QObject *parent = nullptr);
  // Callable from QML
  Q_INVOKABLE void loadJson(const QUrl &fileUrl);
  Q_INVOKABLE void loadSelectedJson(const QString &name);

private:
  static void init(const std::string &filename);
  static inline std::vector<std::string_view> m_index;

signals:
  void addRow(int size);
};

#endif // JSON_HANDLER_HPP
