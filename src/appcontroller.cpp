#include "appcontroller.h"

#include <QCoreApplication>
#include <QWindow>
#include <QMetaObject>

AppController::AppController(QObject *parent)
    : QObject(parent)
{
}

void AppController::setMainWindow(QObject *window)
{
    m_window = window;
}

void AppController::showWindow()
{
    if (!m_window) {
        return;
    }
    QWindow *win = qobject_cast<QWindow *>(m_window);
    if (win) {
        win->show();
        win->raise();
        win->requestActivate();
    }
}

void AppController::hideWindow()
{
    if (!m_window) {
        return;
    }
    QWindow *win = qobject_cast<QWindow *>(m_window);
    if (win) {
        win->hide();
    }
}

void AppController::toggleWindow()
{
    if (!m_window) {
        return;
    }
    QWindow *win = qobject_cast<QWindow *>(m_window);
    if (!win) {
        return;
    }
    if (win->isVisible()) {
        win->hide();
    } else {
        win->show();
        win->raise();
        win->requestActivate();
    }
}

void AppController::handleClose()
{
    hideWindow();
}

void AppController::quit()
{
    QCoreApplication::quit();
}

void AppController::openSettings()
{
    showWindow();
    if (!m_window) {
        return;
    }
    QObject *settingsWindow = m_window->findChild<QObject *>("settingsWindow");
    if (settingsWindow) {
        QMetaObject::invokeMethod(settingsWindow, "openWindow");
    }
}
