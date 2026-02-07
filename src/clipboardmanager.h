#pragma once

#include "historymodel.h"
#include "historystore.h"

#include <QClipboard>
#include <QObject>

class ClipboardManager : public QObject
{
    Q_OBJECT

public:
    explicit ClipboardManager(HistoryStore *store, HistoryModel *model, QObject *parent = nullptr);

    void setHistoryLimit(int limit) { m_historyLimit = limit; }
    void setPaused(bool paused) { m_paused = paused; }

    Q_INVOKABLE void copyEntry(const QString &id);

private slots:
    void handleClipboardChange();

private:
    QString hashText(const QString &text) const;
    QString hashImage(const QImage &image) const;

    HistoryStore *m_store = nullptr;
    HistoryModel *m_model = nullptr;
    QClipboard *m_clipboard = nullptr;

    QString m_lastHash;
    int m_historyLimit = 200;
    bool m_paused = false;
};
