#pragma once

#include <QSortFilterProxyModel>
#include <QRegularExpression>

class HistoryFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    Q_PROPERTY(QString filterText READ filterText WRITE setFilterText NOTIFY filterTextChanged)
    Q_PROPERTY(bool caseInsensitive READ caseInsensitive WRITE setCaseInsensitive NOTIFY caseInsensitiveChanged)

public:
    explicit HistoryFilterModel(QObject *parent = nullptr);
    void setSourceModel(QAbstractItemModel *sourceModel) override;

    QString filterText() const { return m_filterText; }
    void setFilterText(const QString &text);

    bool caseInsensitive() const { return m_caseInsensitive; }
    void setCaseInsensitive(bool enabled);

    QHash<int, QByteArray> roleNames() const override;

signals:
    void filterTextChanged();
    void caseInsensitiveChanged();

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    void rebuildRegex();
    void refreshFilter();

    QString m_filterText;
    bool m_caseInsensitive = true;
    QRegularExpression m_regex;
    QMetaObject::Connection m_dataChangedConn;
    QMetaObject::Connection m_rowsInsertedConn;
    QMetaObject::Connection m_rowsRemovedConn;
    QMetaObject::Connection m_modelResetConn;
};
