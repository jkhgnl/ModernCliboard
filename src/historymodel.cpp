#include "historymodel.h"

#include <QFile>
#include <QMetaObject>
#include <QUrl>

HistoryModel::HistoryModel(HistoryStore *store, QObject *parent)
    : QAbstractListModel(parent)
    , m_store(store)
{
    if (m_store) {
        m_entries = m_store->loadEntries();
    }
}

int HistoryModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_entries.size();
}

QVariant HistoryModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size()) {
        return {};
    }

    const HistoryEntry &entry = m_entries.at(index.row());
    switch (role) {
    case IdRole:
        return entry.id;
    case TypeRole:
        return static_cast<int>(entry.type);
    case TextRole:
        return entry.text;
    case ImagePathRole:
        return QUrl::fromLocalFile(entry.imagePath);
    case ThumbPathRole:
        return QUrl::fromLocalFile(entry.thumbPath);
    case TagsRole:
    {
        QVariantList list;
        list.reserve(entry.tags.size());
        for (const auto &tag : entry.tags) {
            list.append(tag);
        }
        return list;
    }
    case TimestampRole:
        return entry.timestamp;
    case IsImageRole:
        return entry.type == HistoryEntry::Type::Image;
    default:
        return {};
    }
}

QHash<int, QByteArray> HistoryModel::roleNames() const
{
    return {
        {IdRole, "entryId"},
        {TypeRole, "entryType"},
        {TextRole, "text"},
        {ImagePathRole, "imagePath"},
        {ThumbPathRole, "thumbPath"},
        {TagsRole, "tags"},
        {TimestampRole, "timestamp"},
        {IsImageRole, "isImage"}
    };
}

void HistoryModel::clearAll()
{
    beginResetModel();
    for (const auto &entry : m_entries) {
        if (!entry.imagePath.isEmpty()) {
            QFile::remove(entry.imagePath);
        }
        if (!entry.thumbPath.isEmpty()) {
            QFile::remove(entry.thumbPath);
        }
    }
    m_entries.clear();
    endResetModel();
    save();
    emit totalCountChanged();
}

void HistoryModel::removeById(const QString &id)
{
    const int idx = indexOfId(id);
    if (idx < 0) {
        return;
    }
    beginResetModel();
    const HistoryEntry entry = m_entries.takeAt(idx);
    if (!entry.imagePath.isEmpty()) {
        QFile::remove(entry.imagePath);
    }
    if (!entry.thumbPath.isEmpty()) {
        QFile::remove(entry.thumbPath);
    }
    endResetModel();
    save();
    emit totalCountChanged();
}

void HistoryModel::setTagsForId(const QString &id, const QStringList &tags)
{
    const int idx = indexOfId(id);
    if (idx < 0) {
        return;
    }
    m_entries[idx].tags = tags;
    QModelIndex modelIndex = index(idx, 0);
    if (modelIndex.isValid()) {
        emit dataChanged(modelIndex, modelIndex, {TagsRole});
    }
    save();
}

QStringList HistoryModel::tagsForId(const QString &id) const
{
    const int idx = indexOfId(id);
    if (idx < 0) {
        return {};
    }
    return m_entries.at(idx).tags;
}

void HistoryModel::addTagToId(const QString &id, const QString &tag)
{
    const int idx = indexOfId(id);
    if (idx < 0) {
        return;
    }
    QString trimmed = tag.trimmed();
    if (trimmed.isEmpty()) {
        return;
    }
    if (!m_entries[idx].tags.contains(trimmed)) {
        m_entries[idx].tags.append(trimmed);
        QModelIndex modelIndex = index(idx, 0);
        if (modelIndex.isValid()) {
            emit dataChanged(modelIndex, modelIndex, {TagsRole});
        }
        save();
    }
}

void HistoryModel::removeTagFromId(const QString &id, const QString &tag)
{
    const int idx = indexOfId(id);
    if (idx < 0) {
        return;
    }
    int tagIndex = m_entries[idx].tags.indexOf(tag);
    if (tagIndex >= 0) {
        m_entries[idx].tags.removeAt(tagIndex);
        QModelIndex modelIndex = index(idx, 0);
        if (modelIndex.isValid()) {
            emit dataChanged(modelIndex, modelIndex, {TagsRole});
        }
        save();
    }
}

void HistoryModel::copyEntryToClipboard(const QString &id)
{
    if (!m_clipboardManager) {
        return;
    }
    QMetaObject::invokeMethod(m_clipboardManager, "copyEntry", Q_ARG(QString, id));
}

void HistoryModel::enforceLimit(int limit)
{
    if (limit <= 0 || m_entries.size() <= limit) {
        return;
    }
    beginResetModel();
    while (m_entries.size() > limit) {
        const HistoryEntry removed = m_entries.takeLast();
        if (!removed.imagePath.isEmpty()) {
            QFile::remove(removed.imagePath);
        }
        if (!removed.thumbPath.isEmpty()) {
            QFile::remove(removed.thumbPath);
        }
    }
    endResetModel();
    save();
    emit totalCountChanged();
}

bool HistoryModel::getEntryById(const QString &id, HistoryEntry *outEntry) const
{
    const int idx = indexOfId(id);
    if (idx < 0 || !outEntry) {
        return false;
    }
    *outEntry = m_entries.at(idx);
    return true;
}

void HistoryModel::addEntry(const HistoryEntry &entry, int limit)
{
    beginResetModel();
    m_entries.prepend(entry);

    while (m_entries.size() > limit && limit > 0) {
        const HistoryEntry removed = m_entries.takeLast();
        if (!removed.imagePath.isEmpty()) {
            QFile::remove(removed.imagePath);
        }
        if (!removed.thumbPath.isEmpty()) {
            QFile::remove(removed.thumbPath);
        }
    }

    endResetModel();
    save();
    emit totalCountChanged();
}

void HistoryModel::setClipboardAccessor(QObject *clipboardManager)
{
    m_clipboardManager = clipboardManager;
}

int HistoryModel::indexOfId(const QString &id) const
{
    for (int i = 0; i < m_entries.size(); ++i) {
        if (m_entries.at(i).id == id) {
            return i;
        }
    }
    return -1;
}

void HistoryModel::save()
{
    if (m_store) {
        m_store->saveEntries(m_entries);
    }
}
