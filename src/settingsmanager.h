#pragma once

#include <QObject>
#include <QString>

class SettingsManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int historyLimit READ historyLimit WRITE setHistoryLimit NOTIFY historyLimitChanged)
    Q_PROPERTY(bool autoStartEnabled READ autoStartEnabled WRITE setAutoStartEnabled NOTIFY autoStartEnabledChanged)
    Q_PROPERTY(bool hotkeyEnabled READ hotkeyEnabled WRITE setHotkeyEnabled NOTIFY hotkeyEnabledChanged)
    Q_PROPERTY(QString hotkeySequence READ hotkeySequence WRITE setHotkeySequence NOTIFY hotkeySequenceChanged)
    Q_PROPERTY(bool regexCaseInsensitive READ regexCaseInsensitive WRITE setRegexCaseInsensitive NOTIFY regexCaseInsensitiveChanged)
    Q_PROPERTY(bool pauseListening READ pauseListening WRITE setPauseListening NOTIFY pauseListeningChanged)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)

public:
    explicit SettingsManager(QObject *parent = nullptr);

    int historyLimit() const { return m_historyLimit; }
    bool autoStartEnabled() const { return m_autoStartEnabled; }
    bool hotkeyEnabled() const { return m_hotkeyEnabled; }
    QString hotkeySequence() const { return m_hotkeySequence; }
    bool regexCaseInsensitive() const { return m_regexCaseInsensitive; }
    bool pauseListening() const { return m_pauseListening; }
    QString language() const { return m_language; }

public slots:
    void setHistoryLimit(int limit);
    void setAutoStartEnabled(bool enabled);
    void setHotkeyEnabled(bool enabled);
    void setHotkeySequence(const QString &sequence);
    void setRegexCaseInsensitive(bool enabled);
    void setPauseListening(bool paused);
    void setLanguage(const QString &language);

signals:
    void historyLimitChanged();
    void autoStartEnabledChanged();
    void hotkeyEnabledChanged();
    void hotkeySequenceChanged();
    void regexCaseInsensitiveChanged();
    void pauseListeningChanged();
    void languageChanged();

private:
    void load();
    void save() const;

    QString m_settingsPath;
    int m_historyLimit = 200;
    bool m_autoStartEnabled = false;
    bool m_hotkeyEnabled = false;
    QString m_hotkeySequence;
    bool m_regexCaseInsensitive = true;
    bool m_pauseListening = false;
    QString m_language = "zh-CN";
};
