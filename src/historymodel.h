#pragma once

#include "historyentry.h"
#include "historystore.h"

#include <QAbstractListModel>
#include <QRegularExpression>
#include <QVector>

class HistoryModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int totalCount READ totalCount NOTIFY totalCountChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TypeRole,
        TextRole,
        ImagePathRole,
        ThumbPathRole,
        TagsRole,
        TimestampRole,
        IsImageRole
    };

    explicit HistoryModel(HistoryStore *store, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int totalCount() const { return m_entries.size(); }

    Q_INVOKABLE void clearAll();
    Q_INVOKABLE void removeById(const QString &id);
    Q_INVOKABLE void setTagsForId(const QString &id, const QStringList &tags);
    Q_INVOKABLE QStringList tagsForId(const QString &id) const;
    Q_INVOKABLE void addTagToId(const QString &id, const QString &tag);
    Q_INVOKABLE void removeTagFromId(const QString &id, const QString &tag);
    Q_INVOKABLE void copyEntryToClipboard(const QString &id);
    Q_INVOKABLE void enforceLimit(int limit);

    bool getEntryById(const QString &id, HistoryEntry *outEntry) const;

    void addEntry(const HistoryEntry &entry, int limit);
    void setClipboardAccessor(QObject *clipboardManager);

signals:
    void filterTextChanged();
    void totalCountChanged();
    void caseInsensitiveChanged();

private:
    int indexOfId(const QString &id) const;
    void save();

    HistoryStore *m_store = nullptr;
    QVector<HistoryEntry> m_entries;
    QObject *m_clipboardManager = nullptr;
};
