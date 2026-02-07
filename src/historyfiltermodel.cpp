#include "historyfiltermodel.h"
#include "historymodel.h"

#include <QVariant>

HistoryFilterModel::HistoryFilterModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
    setDynamicSortFilter(true);
}

void HistoryFilterModel::setSourceModel(QAbstractItemModel *sourceModel)
{
    if (this->sourceModel()) {
        QObject::disconnect(m_dataChangedConn);
        QObject::disconnect(m_rowsInsertedConn);
        QObject::disconnect(m_rowsRemovedConn);
        QObject::disconnect(m_modelResetConn);
    }

    QSortFilterProxyModel::setSourceModel(sourceModel);

    if (sourceModel) {
        m_dataChangedConn = QObject::connect(sourceModel, &QAbstractItemModel::dataChanged, this, [this]() {
            refreshFilter();
        });
        m_rowsInsertedConn = QObject::connect(sourceModel, &QAbstractItemModel::rowsInserted, this, [this]() {
            refreshFilter();
        });
        m_rowsRemovedConn = QObject::connect(sourceModel, &QAbstractItemModel::rowsRemoved, this, [this]() {
            refreshFilter();
        });
        m_modelResetConn = QObject::connect(sourceModel, &QAbstractItemModel::modelReset, this, [this]() {
            refreshFilter();
        });
    }
}

void HistoryFilterModel::setFilterText(const QString &text)
{
    if (m_filterText == text) {
        return;
    }
    m_filterText = text;
    rebuildRegex();
    refreshFilter();
    emit filterTextChanged();
}

void HistoryFilterModel::setCaseInsensitive(bool enabled)
{
    if (m_caseInsensitive == enabled) {
        return;
    }
    m_caseInsensitive = enabled;
    rebuildRegex();
    refreshFilter();
    emit caseInsensitiveChanged();
}

QHash<int, QByteArray> HistoryFilterModel::roleNames() const
{
    if (sourceModel()) {
        return sourceModel()->roleNames();
    }
    return {};
}

bool HistoryFilterModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (m_filterText.trimmed().isEmpty()) {
        return true;
    }

    QModelIndex index = sourceModel()->index(sourceRow, 0, sourceParent);
    const int type = sourceModel()->data(index, HistoryModel::TypeRole).toInt();

    const bool regexValid = m_regex.isValid() && !m_regex.pattern().isEmpty();
    if (type == static_cast<int>(HistoryEntry::Type::Text)) {
        const QString text = sourceModel()->data(index, HistoryModel::TextRole).toString();
        if (regexValid) {
            return m_regex.match(text).hasMatch();
        }
        return text.contains(m_filterText, m_caseInsensitive ? Qt::CaseInsensitive : Qt::CaseSensitive);
    }

    QVariant tagsVar = sourceModel()->data(index, HistoryModel::TagsRole);
    QStringList tags;
    if (tagsVar.typeId() == QMetaType::QStringList) {
        tags = tagsVar.toStringList();
    } else if (tagsVar.typeId() == QMetaType::QVariantList) {
        const QVariantList list = tagsVar.toList();
        for (const auto &item : list) {
            tags.append(item.toString());
        }
    }

    const QString joined = tags.join(" ");
    if (regexValid) {
        return m_regex.match(joined).hasMatch();
    }
    return joined.contains(m_filterText, m_caseInsensitive ? Qt::CaseInsensitive : Qt::CaseSensitive);
}

void HistoryFilterModel::rebuildRegex()
{
    QRegularExpression::PatternOptions options;
    if (m_caseInsensitive) {
        options |= QRegularExpression::CaseInsensitiveOption;
    }
    m_regex = QRegularExpression(m_filterText, options);
}

void HistoryFilterModel::refreshFilter()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 4, 0)
    invalidateRowsFilter();
    // Ensure previously filtered-out rows are reconsidered when the filter text is cleared.
    invalidate();
#else
    invalidateFilter();
#endif
}
