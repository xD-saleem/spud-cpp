// #ifndef JSON_HANDLER_HPP
// #define JSON_HANDLER_HPP
//
// #include <qlist.h>
// #include <qsize.h>
// #include <simdjson.h>
//
// #include <QDebug>
// #include <QFutureWatcher>
// #include <QGuiApplication>
// #include <QObject>
// #include <QQmlApplicationEngine>
// #include <QQmlContext>
// #include <QUrl>
// #include <memory>
//
// #include "JsonService/JsonService.hpp"
//
// // Inside your class:
//
// #define JSON_HANDLER_HPP
//
// #include <QObject>
// #include <QString>
// #include <QUrl>
//
// class JsonHandler : public QObject {
//   Q_OBJECT
//
// public:
//   explicit JsonHandler(QObject *parent = nullptr);
//   // Callable from QML
//   Q_INVOKABLE void loadJson(const QUrl &fileUrl);
//   Q_INVOKABLE void loadSelectedJson(const QString &name);
//   Q_INVOKABLE void find(const QString &name);
//
// private:
//   std::unique_ptr<JsonService> m_jsonService;
//
//   QFutureWatcher<void> m_watcher;
//
//   void init(const std::string &filename);
//
//   std::string_view get_json_at(uint64_t start);
//
//   void task2();
// signals:
//   void addRow(QList<QString> list);
// };
//
// #endif // JSON_HANDLER_HPP
