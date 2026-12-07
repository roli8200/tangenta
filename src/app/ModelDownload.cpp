#include "ModelDownload.h"
#include "Matting.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>

#include <memory>

namespace vek {

ModelDownload::ModelDownload(QObject* parent) : QObject(parent) {}

void ModelDownload::start(const QList<const matting::Model*>& models)
{
    if (running())
        return;
    m_queue = models;
    m_total = 0;
    m_before = 0;
    for (const matting::Model* m : models)
        m_total += m->bytes;
    next();
}

void ModelDownload::cancel()
{
    m_queue.clear();
    if (m_reply)
        m_reply->abort();
}

void ModelDownload::next()
{
    if (m_queue.isEmpty()) {
        emit finished();
        return;
    }
    const matting::Model& model = *m_queue.takeFirst();
    QDir().mkpath(matting::modelDirectory());
    const QString target = matting::modelDirectory() + QLatin1Char('/') + model.file;
    m_file = new QFile(target + QStringLiteral(".part"), this);
    if (!m_file->open(QIODevice::WriteOnly)) {
        const QString name = QDir::toNativeSeparators(m_file->fileName());
        delete m_file;
        m_file = nullptr;
        emit failed(tr("Kann %1 nicht schreiben.").arg(name));
        return;
    }
    if (!m_net)
        m_net = new QNetworkAccessManager(this);
    QNetworkRequest request{QUrl(model.url)};
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    QNetworkReply* reply = m_net->get(request);
    m_reply = reply;
    auto hash = std::make_shared<QCryptographicHash>(QCryptographicHash::Sha256);
    QFile* file = m_file;
    connect(reply, &QNetworkReply::readyRead, this, [reply, file, hash] {
        const QByteArray chunk = reply->readAll();
        hash->addData(chunk);
        file->write(chunk);
    });
    connect(reply, &QNetworkReply::downloadProgress, this, [this](qint64 got, qint64) { emit progress(m_before + got, m_total); });
    const QByteArray expected = model.sha256;
    const qint64 bytes = model.bytes;
    connect(reply, &QNetworkReply::finished, this, [this, reply, file, hash, target, expected, bytes] {
        const QByteArray rest = reply->readAll();
        hash->addData(rest);
        file->write(rest);
        file->close();
        const bool ok = reply->error() == QNetworkReply::NoError && hash->result().toHex() == expected;
        const QString error = reply->error() == QNetworkReply::OperationCanceledError ? tr("Abgebrochen.")
                              : reply->error() != QNetworkReply::NoError             ? reply->errorString()
                                                                                     : tr("Prüfsumme stimmt nicht");
        reply->deleteLater();
        m_reply = nullptr;
        m_file = nullptr;
        if (!ok) {
            file->remove();
            file->deleteLater();
            m_queue.clear();
            emit failed(tr("Download fehlgeschlagen: %1").arg(error));
            return;
        }
        QFile::remove(target);
        file->rename(target);
        file->deleteLater();
        m_before += bytes;
        next();
    });
}

} // namespace vek
