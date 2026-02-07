#include "settingsmanager.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

SettingsManager::SettingsManager(QObject *parent)
    : QObject(parent)
{
    const QString baseDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir(baseDir).mkpath(".");
    m_settingsPath = QDir(baseDir).filePath("settings.json");
    load();
}

void SettingsManager::setHistoryLimit(int limit)
{
    if (limit <= 0 || m_historyLimit == limit) {
        return;
    }
    m_historyLimit = limit;
    save();
    emit historyLimitChanged();
}

void SettingsManager::setAutoStartEnabled(bool enabled)
{
    if (m_autoStartEnabled == enabled) {
        return;
    }
    m_autoStartEnabled = enabled;
    save();
    emit autoStartEnabledChanged();
}

void SettingsManager::setHotkeyEnabled(bool enabled)
{
    if (m_hotkeyEnabled == enabled) {
        return;
    }
    m_hotkeyEnabled = enabled;
    save();
    emit hotkeyEnabledChanged();
}

void SettingsManager::setHotkeySequence(const QString &sequence)
{
    if (m_hotkeySequence == sequence) {
        return;
    }
    m_hotkeySequence = sequence;
    save();
    emit hotkeySequenceChanged();
}

void SettingsManager::setRegexCaseInsensitive(bool enabled)
{
    if (m_regexCaseInsensitive == enabled) {
        return;
    }
    m_regexCaseInsensitive = enabled;
    save();
    emit regexCaseInsensitiveChanged();
}

void SettingsManager::setPauseListening(bool paused)
{
    if (m_pauseListening == paused) {
        return;
    }
    m_pauseListening = paused;
    save();
    emit pauseListeningChanged();
}

void SettingsManager::setLanguage(const QString &language)
{
    if (language.isEmpty() || m_language == language) {
        return;
    }
    m_language = language;
    save();
    emit languageChanged();
}

void SettingsManager::load()
{
    QFile file(m_settingsPath);
    if (!file.exists()) {
        return;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    const auto doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) {
        return;
    }

    const QJsonObject obj = doc.object();
    m_historyLimit = obj.value("historyLimit").toInt(m_historyLimit);
    m_autoStartEnabled = obj.value("autoStartEnabled").toBool(m_autoStartEnabled);
    m_hotkeyEnabled = obj.value("hotkeyEnabled").toBool(m_hotkeyEnabled);
    m_hotkeySequence = obj.value("hotkeySequence").toString(m_hotkeySequence);
    m_regexCaseInsensitive = obj.value("regexCaseInsensitive").toBool(m_regexCaseInsensitive);
    m_pauseListening = obj.value("pauseListening").toBool(m_pauseListening);
    m_language = obj.value("language").toString(m_language);
    if (m_language.isEmpty()) {
        m_language = "zh-CN";
        save();
    }
}

void SettingsManager::save() const
{
    QJsonObject obj;
    obj["historyLimit"] = m_historyLimit;
    obj["autoStartEnabled"] = m_autoStartEnabled;
    obj["hotkeyEnabled"] = m_hotkeyEnabled;
    obj["hotkeySequence"] = m_hotkeySequence;
    obj["regexCaseInsensitive"] = m_regexCaseInsensitive;
    obj["pauseListening"] = m_pauseListening;
    obj["language"] = m_language;

    QFile file(m_settingsPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return;
    }
    file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
}
