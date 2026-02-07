#include "clipboardmanager.h"

#include <QBuffer>
#include <QCryptographicHash>
#include <QDateTime>
#include <QGuiApplication>
#include <QImage>
#include <QMimeData>
#include <QUuid>

ClipboardManager::ClipboardManager(HistoryStore *store, HistoryModel *model, QObject *parent)
    : QObject(parent)
    , m_store(store)
    , m_model(model)
{
    m_clipboard = QGuiApplication::clipboard();
    if (m_clipboard) {
        connect(m_clipboard, &QClipboard::dataChanged, this, &ClipboardManager::handleClipboardChange);
    }
}

void ClipboardManager::copyEntry(const QString &id)
{
    if (!m_model || !m_clipboard) {
        return;
    }

    HistoryEntry entry;
    if (!m_model->getEntryById(id, &entry)) {
        return;
    }

    if (entry.type == HistoryEntry::Type::Text) {
        m_clipboard->setText(entry.text);
        m_lastHash = hashText(entry.text);
    } else if (entry.type == HistoryEntry::Type::Image) {
        QImage image(entry.imagePath);
        if (!image.isNull()) {
            m_clipboard->setImage(image);
            m_lastHash = hashImage(image);
        }
    }
}

void ClipboardManager::handleClipboardChange()
{
    if (m_paused || !m_clipboard || !m_model || !m_store) {
        return;
    }

    const QMimeData *mime = m_clipboard->mimeData();
    if (!mime) {
        return;
    }

    HistoryEntry entry;
    entry.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    entry.timestamp = QDateTime::currentDateTime();

    if (mime->hasImage()) {
        const QImage image = qvariant_cast<QImage>(mime->imageData());
        if (image.isNull()) {
            return;
        }
        entry.type = HistoryEntry::Type::Image;
        entry.contentHash = hashImage(image);
        if (entry.contentHash == m_lastHash) {
            return;
        }

        QString imagePath;
        QString thumbPath;
        if (!m_store->saveImage(image, entry.id, &imagePath, &thumbPath)) {
            return;
        }
        entry.imagePath = imagePath;
        entry.thumbPath = thumbPath;
    } else if (mime->hasText()) {
        const QString text = mime->text().trimmed();
        if (text.isEmpty()) {
            return;
        }
        entry.type = HistoryEntry::Type::Text;
        entry.text = text;
        entry.contentHash = hashText(text);
        if (entry.contentHash == m_lastHash) {
            return;
        }
    } else {
        return;
    }

    m_lastHash = entry.contentHash;
    m_model->addEntry(entry, m_historyLimit);
}

QString ClipboardManager::hashText(const QString &text) const
{
    return QString::fromUtf8(QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Sha1).toHex());
}

QString ClipboardManager::hashImage(const QImage &image) const
{
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");
    return QString::fromUtf8(QCryptographicHash::hash(bytes, QCryptographicHash::Sha1).toHex());
}
