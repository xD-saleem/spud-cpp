#ifndef ROWHANDLER_HPP
#define ROWHANDLER_HPP

#include <QDebug>
#include <QGuiApplication>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>

#define ROWHANDLER_HPP

#include <QObject>
#include <QString>
#include <QUrl>

class RowHandler : public QObject {
  Q_OBJECT

public:
  explicit RowHandler(QObject *parent = nullptr);

  // Callable from QML
  Q_INVOKABLE void loadRow(const QUrl &fileUrl);
};

#endif // ROWHANDLER_HPP
