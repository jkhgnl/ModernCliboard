#include "historystore.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QStandardPaths>

namespace {
constexpr int kThumbSize = 256;
}

HistoryStore::HistoryStore(QObject *parent)
    : QObject(parent)
{
    m_baseDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    m_imagesDir = QDir(m_baseDir).filePath("images");
    m_thumbsDir = QDir(m_baseDir).filePath("thumbs");
    m_historyFilePath = QDir(m_baseDir).filePath("history.json");
    ensureDirectories();
}

QVector<HistoryEntry> HistoryStore::loadEntries() const
{
    QVector<HistoryEntry> entries;
    QFile file(m_historyFilePath);
    if (!file.exists()) {
        return entries;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        return entries;
    }

    const auto doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray()) {
        return entries;
    }

    const QJsonArray array = doc.array();
    entries.reserve(array.size());
    for (const auto &item : array) {
        if (!item.isObject()) {
            continue;
        }
        entries.append(HistoryEntry::fromJson(item.toObject()));
    }
    return entries;
}

bool HistoryStore::saveEntries(const QVector<HistoryEntry> &entries) const
{
    ensureDirectories();
    QJsonArray array;
    for (const auto &entry : entries) {
        array.append(HistoryEntry::toJson(entry));
    }

    QJsonDocument doc(array);
    QFile file(m_historyFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    file.write(doc.toJson(QJsonDocument::Indented));
    return true;
}

bool HistoryStore::saveImage(const QImage &image, const QString &id, QString *outImagePath, QString *outThumbPath) const
{
    ensureDirectories();
    const QString imagePath = QDir(m_imagesDir).filePath(id + ".png");
    const QString thumbPath = QDir(m_thumbsDir).filePath(id + ".png");

    QImage normalized = image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    if (!normalized.save(imagePath, "PNG")) {
        return false;
    }

    QImage thumb = normalized.scaled(kThumbSize, kThumbSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if (!thumb.save(thumbPath, "PNG")) {
        return false;
    }

    if (outImagePath) {
        *outImagePath = imagePath;
    }
    if (outThumbPath) {
        *outThumbPath = thumbPath;
    }
    return true;
}

void HistoryStore::ensureDirectories() const
{
    ensureDir(m_baseDir);
    ensureDir(m_imagesDir);
    ensureDir(m_thumbsDir);
}

QString HistoryStore::ensureDir(const QString &path) const
{
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return dir.absolutePath();
}
