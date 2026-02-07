#pragma once

#include <QDateTime>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>
#include <QStringList>

struct HistoryEntry
{
    enum class Type {
        Text = 0,
        Image = 1
    };

    QString id;
    Type type = Type::Text;
    QString text;
    QString imagePath;
    QString thumbPath;
    QStringList tags;
    QDateTime timestamp;
    QString contentHash;

    static QJsonObject toJson(const HistoryEntry &entry)
    {
        QJsonObject obj;
        obj["id"] = entry.id;
        obj["type"] = static_cast<int>(entry.type);
        obj["text"] = entry.text;
        obj["imagePath"] = entry.imagePath;
        obj["thumbPath"] = entry.thumbPath;
        obj["timestamp"] = entry.timestamp.toUTC().toString(Qt::ISODateWithMs);
        obj["contentHash"] = entry.contentHash;

        QJsonArray tagArray;
        for (const auto &tag : entry.tags) {
            tagArray.append(tag);
        }
        obj["tags"] = tagArray;
        return obj;
    }

    static HistoryEntry fromJson(const QJsonObject &obj)
    {
        HistoryEntry entry;
        entry.id = obj.value("id").toString();
        entry.type = static_cast<Type>(obj.value("type").toInt());
        entry.text = obj.value("text").toString();
        entry.imagePath = obj.value("imagePath").toString();
        entry.thumbPath = obj.value("thumbPath").toString();
        entry.contentHash = obj.value("contentHash").toString();
        entry.timestamp = QDateTime::fromString(obj.value("timestamp").toString(), Qt::ISODateWithMs).toLocalTime();

        QJsonArray tagArray = obj.value("tags").toArray();
        for (const auto &tag : tagArray) {
            entry.tags.append(tag.toString());
        }
        return entry;
    }
};
