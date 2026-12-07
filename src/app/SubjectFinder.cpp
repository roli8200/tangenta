#include "SubjectFinder.h"

#include "Ai.h"
#include "AiImageDialog.h"
#include "Matting.h"

#include <QBuffer>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QHttpMultiPart>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QSettings>
#include <QThread>
#include <QUrl>
#include <QWidget>

#include <memory>
#include <optional>

namespace vek {

SubjectFinder::SubjectFinder(QWidget* window) : QObject(window), m_window(window) {}

void SubjectFinder::fail(const QString& message)
{
    m_busy = false;
    emit failed(message);
}

void SubjectFinder::find(const QImage& image, Method method)
{
    if (m_busy || image.isNull())
        return;
    m_image = image;
    if (method == Method::Cloud) {
        runCloud();
        return;
    }
    QString error;
    if (!matting::runtimeAvailable(&error)) {
        emit failed(error);
        return;
    }
    if (!matting::modelPresent(matting::defaultModel())) {
        download();
        return;
    }
    runLocal();
}

bool SubjectFinder::prepare(Method method)
{
    if (method != Method::Local || !matting::runtimeAvailable(nullptr) || matting::modelPresent(matting::defaultModel()))
        return true;
    const matting::Model& wanted = matting::defaultModel();
    const auto reply = QMessageBox::question(
        m_window, tr("Freistellmodell herunterladen"),
        tr("Zum Freistellen braucht TANGENTA einmalig das Modell %1 (%2 MB, Lizenz %3). Es wird von\n%4\n"
           "heruntergeladen, geprüft und unter\n%5\ngespeichert. Jetzt herunterladen?")
            .arg(wanted.name)
            .arg(wanted.bytes / 1000000)
            .arg(wanted.license, QUrl(wanted.url).host(), QDir::toNativeSeparators(matting::modelDirectory())));
    m_downloadConfirmed = reply == QMessageBox::Yes;
    return m_downloadConfirmed;
}

void SubjectFinder::cancel()
{
    m_cancelled = true;
    if (m_reply)
        m_reply->abort();
}

void SubjectFinder::runLocal()
{
    m_busy = true;
    m_cancelled = false;
    // BiRefNet braucht je nach Rechner und Last einige Sekunden bis zwei Minuten (Video 55: 60-130 s)
    emit status(tr("Die KI sucht das Motiv … (je nach Rechner einige Sekunden bis zwei Minuten)"));
    auto mask = std::make_shared<QImage>();
    auto error = std::make_shared<QString>();
    const QImage source = m_image;
    QThread* thread = QThread::create([source, mask, error] { *mask = matting::subjectMask(source, matting::defaultModel(), error.get()); });
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
    connect(thread, &QThread::finished, this, [this, mask, error] {
        if (m_cancelled) {
            m_busy = false;
            emit failed(tr("Abgebrochen."));
            return;
        }
        if (mask->isNull()) {
            fail(tr("Freistellen ging nicht: %1").arg(*error));
            return;
        }
        m_busy = false;
        emit found(*mask);
    });
    thread->start();
}

void SubjectFinder::download()
{
    const matting::Model& model = matting::defaultModel();
    if (m_downloadConfirmed) {
        m_downloadConfirmed = false;
        emit status(tr("Freistellmodell wird heruntergeladen …"));
    } else if (QMessageBox::question(
        m_window, tr("Freistellmodell herunterladen"),
        tr("Zum Freistellen braucht TANGENTA einmalig das Modell %1 (%2 MB, Lizenz %3). Es wird von\n%4\n"
           "heruntergeladen, geprüft und unter\n%5\ngespeichert. Jetzt herunterladen?")
            .arg(model.name)
            .arg(model.bytes / 1000000)
            .arg(model.license, QUrl(model.url).host(), QDir::toNativeSeparators(matting::modelDirectory())))
               != QMessageBox::Yes) {
        emit failed(tr("Ohne Modell kein Freistellen mit KI; von Hand markieren geht weiterhin."));
        return;
    }
    QDir().mkpath(matting::modelDirectory());
    const QString target = matting::modelPath(model);
    auto* file = new QFile(target + QStringLiteral(".part"), this);
    if (!file->open(QIODevice::WriteOnly)) {
        emit failed(tr("Kann %1 nicht schreiben.").arg(QDir::toNativeSeparators(file->fileName())));
        delete file;
        return;
    }
    if (!m_net)
        m_net = new QNetworkAccessManager(this);
    QNetworkRequest request{QUrl(model.url)};
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    QNetworkReply* reply = m_net->get(request);
    auto hash = std::make_shared<QCryptographicHash>(QCryptographicHash::Sha256);
    m_busy = true;
    connect(reply, &QNetworkReply::readyRead, this, [reply, file, hash] {
        const QByteArray chunk = reply->readAll();
        hash->addData(chunk);
        file->write(chunk);
    });
    connect(reply, &QNetworkReply::downloadProgress, this, [this](qint64 got, qint64 total) {
        emit status(tr("Modell wird heruntergeladen: %1 von %2 MB").arg(got / 1000000).arg(std::max<qint64>(total, 0) / 1000000));
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, file, hash, target, model] {
        const QByteArray rest = reply->readAll();
        hash->addData(rest);
        file->write(rest);
        file->close();
        const bool ok = reply->error() == QNetworkReply::NoError && hash->result().toHex() == model.sha256;
        const QString error = reply->error() != QNetworkReply::NoError ? reply->errorString() : tr("Prüfsumme stimmt nicht");
        reply->deleteLater();
        if (!ok) {
            file->remove();
            file->deleteLater();
            fail(tr("Download fehlgeschlagen: %1").arg(error));
            return;
        }
        QFile::remove(target);
        file->rename(target);
        file->deleteLater();
        runLocal();
    });
}

void SubjectFinder::runCloud()
{
    // Zugang mit OpenAI-Schlüssel: der zuletzt im KI-Dialog gewählte, sonst der erste
    const QString chosen = QSettings().value(QStringLiteral("aiOptimize/account")).toString();
    std::optional<ai::Account> account;
    for (const ai::Account& a : ai::accounts())
        if (a.kind == QLatin1String("openai") && !a.key.isEmpty() && (!account || a.id == chosen))
            account = a;
    if (!account) {
        emit failed(tr("Dafür braucht es einen OpenAI-Zugang mit API-Schlüssel (Optionen > Global > KI)."));
        return;
    }
    QRect content;
    const QImage padded = aiopt::padForCloud(m_image, &content);
    QByteArray png;
    QBuffer buffer(&png);
    buffer.open(QIODevice::WriteOnly);
    padded.save(&buffer, "PNG");
    auto* multi = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    auto field = [multi](const QString& name, const QByteArray& value) {
        QHttpPart part;
        part.setHeader(QNetworkRequest::ContentDispositionHeader, QStringLiteral("form-data; name=\"%1\"").arg(name));
        part.setBody(value);
        multi->append(part);
    };
    const QSize size = aiopt::cloudSize(m_image.size());
    field(QStringLiteral("model"), "gpt-image-1.5");
    field(QStringLiteral("prompt"), "Remove the background completely. Keep the main subject exactly as it is: same position, size, "
                                    "shape, colours and details. Output only the subject on a transparent background.");
    field(QStringLiteral("background"), "transparent");
    field(QStringLiteral("output_format"), "png");
    field(QStringLiteral("input_fidelity"), "high");
    field(QStringLiteral("quality"), "high");
    field(QStringLiteral("size"), QStringLiteral("%1x%2").arg(size.width()).arg(size.height()).toLatin1());
    QHttpPart image;
    image.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("image/png"));
    image.setHeader(QNetworkRequest::ContentDispositionHeader, QStringLiteral("form-data; name=\"image[]\"; filename=\"bild.png\""));
    image.setBody(png);
    multi->append(image);
    QString base = account->baseUrl.isEmpty() ? QStringLiteral("https://api.openai.com/v1") : account->baseUrl;
    while (base.endsWith(QLatin1Char('/')))
        base.chop(1);
    QNetworkRequest request{QUrl(base + QStringLiteral("/images/edits"))};
    request.setRawHeader("Authorization", "Bearer " + account->key.toUtf8());
    request.setTransferTimeout(300000);
    if (!m_net)
        m_net = new QNetworkAccessManager(this);
    QNetworkReply* reply = m_net->post(request, multi);
    multi->setParent(reply);
    m_reply = reply;
    m_cancelled = false;
    connect(reply, &QNetworkReply::uploadProgress, this, &SubjectFinder::upload);
    m_busy = true;
    emit status(tr("Bild wird an OpenAI geschickt … (bis zu einer Minute)"));
    const QSize original = m_image.size();
    connect(reply, &QNetworkReply::finished, this, [this, reply, content, original] {
        reply->deleteLater();
        const QByteArray body = reply->readAll();
        const int code = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (reply->error() != QNetworkReply::NoError || code != 200) {
            fail(ai::explainFailure(QStringLiteral("OpenAI"), code, body, reply->errorString()));
            return;
        }
        const QJsonObject answer = QJsonDocument::fromJson(body).object();
        const QJsonObject usage = answer.value(QStringLiteral("usage")).toObject();
        if (!usage.isEmpty())
            emit tokens(usage.value(QStringLiteral("input_tokens")).toInt(-1), usage.value(QStringLiteral("output_tokens")).toInt(-1));
        const QJsonArray data = answer.value(QStringLiteral("data")).toArray();
        QImage result;
        if (!data.isEmpty())
            result.loadFromData(QByteArray::fromBase64(data.first().toObject().value(QStringLiteral("b64_json")).toString().toLatin1()));
        if (result.isNull()) {
            fail(tr("OpenAI hat kein Bild geliefert."));
            return;
        }
        // nur der Umriss zählt: Deckkraft als Maske
        const QImage cut = aiopt::unpadFromCloud(result, content, original).convertToFormat(QImage::Format_ARGB32);
        QImage mask(cut.size(), QImage::Format_Grayscale8);
        for (int y = 0; y < cut.height(); ++y) {
            const auto* src = reinterpret_cast<const QRgb*>(cut.constScanLine(y));
            uchar* dst = mask.scanLine(y);
            for (int x = 0; x < cut.width(); ++x)
                dst[x] = uchar(qAlpha(src[x]));
        }
        m_busy = false;
        emit found(mask);
    });
}

} // namespace vek
