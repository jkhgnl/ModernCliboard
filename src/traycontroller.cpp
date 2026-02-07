#include "traycontroller.h"

#include <QAction>
#include <QMenu>
#include <QCoreApplication>

TrayController::TrayController(QObject *parent)
    : QObject(parent)
{
    m_tray = new QSystemTrayIcon(this);
    m_menu = new QMenu();

    m_showAction = m_menu->addAction("Show / Hide");
    connect(m_showAction, &QAction::triggered, this, &TrayController::requestShow);

    m_settingsAction = m_menu->addAction("Settings");
    connect(m_settingsAction, &QAction::triggered, this, &TrayController::requestSettings);

    m_pauseAction = m_menu->addAction("Pause Listening");
    m_pauseAction->setCheckable(true);
    connect(m_pauseAction, &QAction::triggered, this, &TrayController::requestTogglePause);

    m_menu->addSeparator();
    m_quitAction = m_menu->addAction("Quit");
    connect(m_quitAction, &QAction::triggered, this, &TrayController::requestQuit);

    m_tray->setContextMenu(m_menu);
    connect(m_tray, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger) {
            emit requestShow();
        }
    });

    setLanguage(m_language);
}

void TrayController::setTrayIcon(const QIcon &icon)
{
    if (m_tray) {
        m_tray->setIcon(icon);
    }
}

void TrayController::setPaused(bool paused)
{
    if (m_pauseAction) {
        m_pauseAction->setChecked(paused);
        m_pauseAction->setText(QCoreApplication::translate("Tray", paused ? "Resume Listening" : "Pause Listening"));
    }
}

void TrayController::setLanguage(const QString &language)
{
    m_language = language;
    if (m_showAction) {
        m_showAction->setText(QCoreApplication::translate("Tray", "Show / Hide"));
    }
    if (m_settingsAction) {
        m_settingsAction->setText(QCoreApplication::translate("Tray", "Settings"));
    }
    if (m_quitAction) {
        m_quitAction->setText(QCoreApplication::translate("Tray", "Quit"));
    }
    setPaused(m_pauseAction ? m_pauseAction->isChecked() : false);
}

void TrayController::show()
{
    if (m_tray) {
        m_tray->show();
    }
}
