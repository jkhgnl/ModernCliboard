#pragma once

#include <QObject>

class AutoStartService : public QObject
{
    Q_OBJECT

public:
    explicit AutoStartService(QObject *parent = nullptr);

    bool setEnabled(bool enabled);
    bool isEnabled() const;

private:
    QString m_appName;
};
