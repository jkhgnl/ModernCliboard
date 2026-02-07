#include "autostartservice.h"

#include <QCoreApplication>
#include <QSettings>

AutoStartService::AutoStartService(QObject *parent)
    : QObject(parent)
{
    m_appName = QCoreApplication::applicationName();
    if (m_appName.isEmpty()) {
        m_appName = "ModernCliboard";
    }
}

bool AutoStartService::setEnabled(bool enabled)
{
#ifdef Q_OS_WIN
    QSettings settings("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run", QSettings::NativeFormat);
    if (enabled) {
        const QString appPath = QCoreApplication::applicationFilePath().replace("/", "\\");
        settings.setValue(m_appName, '"' + appPath + '"');
    } else {
        settings.remove(m_appName);
    }
    return true;
#else
    Q_UNUSED(enabled)
    return false;
#endif
}

bool AutoStartService::isEnabled() const
{
#ifdef Q_OS_WIN
    QSettings settings("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run", QSettings::NativeFormat);
    return settings.contains(m_appName);
#else
    return false;
#endif
}
