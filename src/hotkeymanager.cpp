#include "hotkeymanager.h"

#include <QCoreApplication>

#ifdef Q_OS_WIN
#include <Windows.h>
#endif

HotkeyManager::HotkeyManager(QObject *parent)
    : QObject(parent)
{
}

HotkeyManager::~HotkeyManager()
{
    unregisterHotkey();
}

void HotkeyManager::setEnabled(bool enabled)
{
    if (m_enabled == enabled) {
        return;
    }
    m_enabled = enabled;
    if (m_enabled) {
        registerHotkey();
    } else {
        unregisterHotkey();
    }
}

void HotkeyManager::setSequence(const QString &sequence)
{
    if (m_sequence == sequence) {
        return;
    }
    m_sequence = sequence;
    if (m_enabled) {
        unregisterHotkey();
        registerHotkey();
    }
}

bool HotkeyManager::nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result)
{
#ifdef Q_OS_WIN
    if (eventType == "windows_generic_MSG" || eventType == "windows_dispatcher_MSG") {
        MSG *msg = static_cast<MSG *>(message);
        if (msg->message == WM_HOTKEY && static_cast<int>(msg->wParam) == m_hotkeyId) {
            emit activated();
            if (result) {
                *result = 0;
            }
            return true;
        }
    }
#else
    Q_UNUSED(eventType)
    Q_UNUSED(message)
    Q_UNUSED(result)
#endif
    return false;
}

void HotkeyManager::unregisterHotkey()
{
#ifdef Q_OS_WIN
    UnregisterHotKey(nullptr, m_hotkeyId);
#endif
}

bool HotkeyManager::registerHotkey()
{
#ifdef Q_OS_WIN
    if (!m_enabled || m_sequence.trimmed().isEmpty()) {
        return false;
    }
    quint32 modifiers = 0;
    quint32 vk = 0;
    if (!parseSequence(m_sequence, &modifiers, &vk)) {
        return false;
    }
    return RegisterHotKey(nullptr, m_hotkeyId, modifiers, vk);
#else
    return false;
#endif
}

bool HotkeyManager::parseSequence(const QString &sequence, quint32 *modifiers, quint32 *vk) const
{
#ifdef Q_OS_WIN
    if (!modifiers || !vk) {
        return false;
    }

    quint32 mods = 0;
    QString keyPart;
    const QStringList parts = sequence.split('+', Qt::SkipEmptyParts);
    for (const auto &part : parts) {
        const QString token = part.trimmed();
        const QString lower = token.toLower();
        if (lower == "ctrl" || lower == "control") {
            mods |= MOD_CONTROL;
        } else if (lower == "alt") {
            mods |= MOD_ALT;
        } else if (lower == "shift") {
            mods |= MOD_SHIFT;
        } else if (lower == "win" || lower == "meta" || lower == "super") {
            mods |= MOD_WIN;
        } else {
            keyPart = token;
        }
    }

    if (keyPart.isEmpty()) {
        return false;
    }

    quint32 keyCode = 0;
    const QString upper = keyPart.toUpper();
    if (upper.length() == 1) {
        const QChar ch = upper.at(0);
        if (ch.isLetterOrNumber()) {
            keyCode = static_cast<quint32>(ch.unicode());
        }
    } else if (upper.startsWith("F")) {
        bool ok = false;
        int fKey = upper.mid(1).toInt(&ok);
        if (ok && fKey >= 1 && fKey <= 24) {
            keyCode = VK_F1 + (fKey - 1);
        }
    }

    if (keyCode == 0) {
        return false;
    }

    *modifiers = mods;
    *vk = keyCode;
    return true;
#else
    Q_UNUSED(sequence)
    Q_UNUSED(modifiers)
    Q_UNUSED(vk)
    return false;
#endif
}
