#pragma once

#include <QObject>

class AppController : public QObject
{
    Q_OBJECT

public:
    explicit AppController(QObject *parent = nullptr);

    Q_INVOKABLE void setMainWindow(QObject *window);
    Q_INVOKABLE void showWindow();
    Q_INVOKABLE void hideWindow();
    Q_INVOKABLE void toggleWindow();
    Q_INVOKABLE void handleClose();
    Q_INVOKABLE void quit();
    Q_INVOKABLE void openSettings();

private:
    QObject *m_window = nullptr;
};
