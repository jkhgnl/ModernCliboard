#pragma once

#include "historyentry.h"

#include <QDir>
#include <QImage>
#include <QObject>
#include <QVector>

class HistoryStore : public QObject
{
    Q_OBJECT

public:
    explicit HistoryStore(QObject *parent = nullptr);

    QVector<HistoryEntry> loadEntries() const;
    bool saveEntries(const QVector<HistoryEntry> &entries) const;

    QString baseDir() const { return m_baseDir; }
    QString imagesDir() const { return m_imagesDir; }
    QString thumbsDir() const { return m_thumbsDir; }
    QString historyFilePath() const { return m_historyFilePath; }

    bool saveImage(const QImage &image, const QString &id, QString *outImagePath, QString *outThumbPath) const;

private:
    void ensureDirectories() const;
    QString ensureDir(const QString &path) const;

    QString m_baseDir;
    QString m_imagesDir;
    QString m_thumbsDir;
    QString m_historyFilePath;
};
