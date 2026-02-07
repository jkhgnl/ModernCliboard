#pragma once

#include <QObject>
#include <QSystemTrayIcon>

class QAction;

class TrayController : public QObject
{
    Q_OBJECT

public:
    explicit TrayController(QObject *parent = nullptr);

    void setTrayIcon(const QIcon &icon);
    void setPaused(bool paused);
    void setLanguage(const QString &language);
    void show();

signals:
    void requestShow();
    void requestQuit();
    void requestTogglePause();
    void requestSettings();

private:
    QSystemTrayIcon *m_tray = nullptr;
    QAction *m_pauseAction = nullptr;
    QAction *m_showAction = nullptr;
    QAction *m_settingsAction = nullptr;
    QAction *m_quitAction = nullptr;
    QMenu *m_menu = nullptr;
    QString m_language = "zh-CN";
};
