#pragma once

#include <QAbstractNativeEventFilter>
#include <QObject>

class HotkeyManager : public QObject, public QAbstractNativeEventFilter
{
    Q_OBJECT

public:
    explicit HotkeyManager(QObject *parent = nullptr);
    ~HotkeyManager() override;

    void setEnabled(bool enabled);
    void setSequence(const QString &sequence);

    bool nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result) override;

signals:
    void activated();

private:
    void unregisterHotkey();
    bool registerHotkey();
    bool parseSequence(const QString &sequence, quint32 *modifiers, quint32 *vk) const;

    bool m_enabled = false;
    QString m_sequence;
    int m_hotkeyId = 1;
};
