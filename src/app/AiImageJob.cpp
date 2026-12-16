#include "AiImageJob.h"

#include "AiImageDialog.h"

#include <QBuffer>
#include <QHttpMultiPart>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

#include <algorithm>
#include <memory>

namespace vek {

namespace {

QByteArray pngOf(const QImage& image)
{
    QByteArray png;
    QBuffer buffer(&png);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");
    return png;
}

QImage decodeEvent(const QJsonObject& event)
{
    QImage img;
    img.loadFromData(QByteArray::fromBase64(event.value(QStringLiteral("b64_json")).toString().toLatin1()));
    return img;
}

} // namespace

AiImageJob::AiImageJob(const Request& request, QWidget* window) : QObject(window), m_request(request), m_window(window)
{
    m_model = request.model.trimmed().isEmpty() ? aiopt::imageModels(request.account.kind).value(0) : request.model.trimmed();
}

AiImageJob::~AiImageJob()
{
    if (m_reply)
        m_reply->abort();
}

void AiImageJob::abort()
{
    if (m_reply)
        m_reply->abort();
}

void AiImageJob::start()
{
    m_clock.start();
    m_images.clear();
    m_net = new QNetworkAccessManager(this);
    m_progress = new AiProgressWindow(m_request.title, m_window);
    m_progress->setAttribute(Qt::WA_DeleteOnClose);
    m_progress->onCancel = [this] {
        abort();
        emit cancelled();
    };
    m_progress->show();
    if (m_request.account.kind == QLatin1String("gemini"))
        sendGemini();
    else
        sendOpenAi(false);
}

QByteArray AiImageJob::openAiGenerateBody(const Request& request, const QString& model, bool stream)
{
    const QSize size = request.size.isEmpty() ? QSize(1024, 1024) : request.size;
    QJsonObject body{{QStringLiteral("model"), model},
                     {QStringLiteral("prompt"), request.prompt},
                     {QStringLiteral("n"), std::max(1, request.count)},
                     {QStringLiteral("size"), QStringLiteral("%1x%2").arg(size.width()).arg(size.height())},
                     {QStringLiteral("output_format"), QStringLiteral("png")}};
    if (!request.quality.isEmpty())
        body.insert(QStringLiteral("quality"), request.quality);
    if (stream) {
        body.insert(QStringLiteral("stream"), true);
        body.insert(QStringLiteral("partial_images"), 1);
    }
    return QJsonDocument(body).toJson(QJsonDocument::Compact);
}

QByteArray AiImageJob::geminiGenerateBody(const Request& request)
{
    // Nur Text hin, Bild zurück; das Seitenverhältnis über imageConfig
    QJsonObject config{{QStringLiteral("responseModalities"), QJsonArray{QStringLiteral("TEXT"), QStringLiteral("IMAGE")}}};
    if (!request.aspect.isEmpty())
        config.insert(QStringLiteral("imageConfig"), QJsonObject{{QStringLiteral("aspectRatio"), request.aspect}});
    const QJsonObject body{
        {QStringLiteral("contents"), QJsonArray{QJsonObject{{QStringLiteral("parts"), QJsonArray{QJsonObject{{QStringLiteral("text"), request.prompt}}}}}}},
        {QStringLiteral("generationConfig"), config}};
    return QJsonDocument(body).toJson(QJsonDocument::Compact);
}

void AiImageJob::deliver(const QList<QImage>& images)
{
    emit finishedAll(images);
    emit finished(images.first());
}

void AiImageJob::sendOpenAi(bool retry)
{
    if (generating()) {
        // Bild aus dem Text: JSON an images/generations; Zwischenbilder nur bei einem einzigen Bild
        const bool stream = !m_noStream && m_request.count <= 1;
        QString base = m_request.account.baseUrl.isEmpty() ? QStringLiteral("https://api.openai.com/v1") : m_request.account.baseUrl;
        while (base.endsWith(QLatin1Char('/')))
            base.chop(1);
        QNetworkRequest request{QUrl(base + QStringLiteral("/images/generations"))};
        request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
        request.setRawHeader("Authorization", "Bearer " + m_request.account.key.toUtf8());
        request.setTransferTimeout(360000);
        const QSize size = m_request.size.isEmpty() ? QSize(1024, 1024) : m_request.size;
        if (!retry && m_progress) {
            const int n = std::max(1, m_request.count);
            m_progress->setDetail(tr("OpenAI · Modell %1 · %n Bild(er) %2 × %3 Pixel", nullptr, n).arg(m_model).arg(size.width()).arg(size.height()));
            // mehrere Bilder entstehen nebeneinander, dauern aber etwas länger
            const int one = m_request.quality == QLatin1String("low") ? 25 : m_request.quality == QLatin1String("high") ? 90 : 50;
            m_progress->setExpectedSeconds(one + (n - 1) * one / 3);
            m_progress->setTokenEstimate(aiopt::estimateTokens(m_request.prompt), QStringLiteral("OpenAI"));
            m_progress->log(tr("Anfrage an OpenAI, Modell %1: %n Bild(er) mit %2 × %3 Pixel", nullptr, n)
                                .arg(m_model)
                                .arg(size.width())
                                .arg(size.height()));
            m_progress->log(tr("Auftrag: %1").arg(m_request.prompt));
        }
        QNetworkReply* reply = m_net->post(request, openAiGenerateBody(m_request, m_model, stream));
        m_reply = reply;
        auto raw = std::make_shared<QByteArray>();
        auto pending = std::make_shared<QByteArray>();
        auto streamed = std::make_shared<QImage>();
        auto usage = std::make_shared<std::pair<int, int>>(-1, -1);
        connect(reply, &QNetworkReply::readyRead, this, [this, reply, raw, pending, streamed, usage, stream] {
            const QByteArray chunk = reply->readAll();
            *raw += chunk;
            if (!stream || reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() != 200)
                return;
            *pending += chunk;
            for (const QJsonObject& event : aiopt::takeSseEvents(*pending)) {
                const bool hasImage = event.contains(QStringLiteral("b64_json"));
                if (event.value(QStringLiteral("type")).toString().contains(QLatin1String("partial"))) {
                    if (m_progress && hasImage)
                        m_progress->setPartialImage(decodeEvent(event), event.value(QStringLiteral("partial_image_index")).toInt(), 1);
                } else if (hasImage) {
                    *streamed = decodeEvent(event);
                }
                const QJsonObject u = event.value(QStringLiteral("usage")).toObject();
                if (!u.isEmpty())
                    *usage = {u.value(QStringLiteral("input_tokens")).toInt(-1), u.value(QStringLiteral("output_tokens")).toInt(-1)};
            }
        });
        connect(reply, &QNetworkReply::finished, this, [this, reply, raw, streamed, usage, stream] {
            reply->deleteLater();
            const QByteArray body = *raw + reply->readAll();
            const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            m_reply = nullptr;
            if (reply->error() == QNetworkReply::OperationCanceledError)
                return;
            if (stream && status == 400 && (body.contains("stream") || body.contains("partial_images"))) {
                m_noStream = true;
                if (m_progress)
                    m_progress->log(tr("Dieses Modell liefert keine Zwischenbilder; neuer Versuch am Stück."));
                sendOpenAi(true);
                return;
            }
            const QJsonObject json = QJsonDocument::fromJson(body).object();
            if (usage->first < 0 && usage->second < 0) {
                const QJsonObject u = json.value(QStringLiteral("usage")).toObject();
                *usage = {u.value(QStringLiteral("input_tokens")).toInt(-1), u.value(QStringLiteral("output_tokens")).toInt(-1)};
            }
            if (m_progress && (usage->first >= 0 || usage->second >= 0))
                m_progress->setTokens(usage->first, usage->second);
            if (reply->error() != QNetworkReply::NoError || status != 200) {
                const QString message = ai::explainFailure(QStringLiteral("OpenAI"), status, body, reply->errorString());
                if (m_progress)
                    m_progress->finish(false, message);
                emit failed(message);
                return;
            }
            QList<QImage> images;
            if (!streamed->isNull())
                images << *streamed;
            for (const QJsonValue& v : json.value(QStringLiteral("data")).toArray())
                if (QImage img = decodeEvent(v.toObject()); !img.isNull())
                    images << img;
            if (images.isEmpty()) {
                const QString message = tr("OpenAI hat kein Bild geliefert.");
                if (m_progress)
                    m_progress->finish(false, message);
                emit failed(message);
                return;
            }
            if (m_progress)
                m_progress->finish(true, tr("%n Bild(er) erhalten (%1 × %2 Pixel).", nullptr, int(images.size()))
                                             .arg(images.first().width())
                                             .arg(images.first().height()));
            deliver(images);
        });
        return;
    }
    const QByteArray image = pngOf(m_request.image);
    const QByteArray mask = m_request.mask.isNull() ? QByteArray() : pngOf(m_request.mask);
    auto* multi = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    auto field = [multi](const QString& name, const QByteArray& value) {
        QHttpPart part;
        part.setHeader(QNetworkRequest::ContentDispositionHeader, QStringLiteral("form-data; name=\"%1\"").arg(name));
        part.setBody(value);
        multi->append(part);
    };
    auto file = [multi](const QString& name, const QString& fileName, const QByteArray& png) {
        QHttpPart part;
        part.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("image/png"));
        part.setHeader(QNetworkRequest::ContentDispositionHeader, QStringLiteral("form-data; name=\"%1\"; filename=\"%2\"").arg(name, fileName));
        part.setBody(png);
        multi->append(part);
    };
    field(QStringLiteral("model"), m_model.toUtf8());
    field(QStringLiteral("prompt"), m_request.prompt.toUtf8());
    field(QStringLiteral("output_format"), "png");
    if (!m_request.quality.isEmpty())
        field(QStringLiteral("quality"), m_request.quality.toLatin1());
    field(QStringLiteral("size"), QStringLiteral("%1x%2").arg(m_request.image.width()).arg(m_request.image.height()).toLatin1());
    if (m_model.startsWith(QLatin1String("gpt-image-1")))
        field(QStringLiteral("input_fidelity"), m_request.highFidelity ? "high" : "low");
    const bool stream = !m_noStream;
    if (stream) {
        field(QStringLiteral("stream"), "true");
        field(QStringLiteral("partial_images"), "1");
    }
    file(QStringLiteral("image[]"), QStringLiteral("bild.png"), image);
    if (!mask.isEmpty())
        file(QStringLiteral("mask"), QStringLiteral("maske.png"), mask);
    QString base = m_request.account.baseUrl.isEmpty() ? QStringLiteral("https://api.openai.com/v1") : m_request.account.baseUrl;
    while (base.endsWith(QLatin1Char('/')))
        base.chop(1);
    QNetworkRequest request{QUrl(base + QStringLiteral("/images/edits"))};
    request.setRawHeader("Authorization", "Bearer " + m_request.account.key.toUtf8());
    request.setTransferTimeout(360000);
    if (!retry && m_progress) {
        m_progress->setDetail(tr("OpenAI · Modell %1 · Bild %2 × %3 Pixel").arg(m_model).arg(m_request.image.width()).arg(m_request.image.height()));
        m_progress->setExpectedSeconds(m_request.quality == QLatin1String("low") ? 25 : 70);
        m_progress->setTokenEstimate(aiopt::estimateTokens(m_request.prompt), QStringLiteral("OpenAI"));
        m_progress->log(tr("Anfrage an OpenAI, Modell %1, Bild %2 × %3 Pixel (%4 kB)")
                            .arg(m_model)
                            .arg(m_request.image.width())
                            .arg(m_request.image.height())
                            .arg((image.size() + mask.size()) / 1000));
        m_progress->log(tr("Auftrag: %1").arg(m_request.prompt));
    }
    QNetworkReply* reply = m_net->post(request, multi);
    multi->setParent(reply);
    m_reply = reply;
    connect(reply, &QNetworkReply::uploadProgress, this, [this](qint64 sent, qint64 total) {
        if (m_progress)
            m_progress->setUpload(sent, total);
    });
    auto raw = std::make_shared<QByteArray>();
    auto pending = std::make_shared<QByteArray>();
    auto streamed = std::make_shared<QImage>();
    auto usage = std::make_shared<std::pair<int, int>>(-1, -1);
    connect(reply, &QNetworkReply::readyRead, this, [this, reply, raw, pending, streamed, usage, stream] {
        const QByteArray chunk = reply->readAll();
        *raw += chunk;
        if (!stream || reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() != 200)
            return;
        *pending += chunk;
        for (const QJsonObject& event : aiopt::takeSseEvents(*pending)) {
            const QString type = event.value(QStringLiteral("type")).toString();
            const bool hasImage = event.contains(QStringLiteral("b64_json"));
            if (type.contains(QLatin1String("partial"))) {
                if (m_progress && hasImage) {
                    const QImage part = decodeEvent(event);
                    m_progress->setPartialImage(m_request.partialCrop.isEmpty() ? part : part.copy(m_request.partialCrop),
                                                event.value(QStringLiteral("partial_image_index")).toInt(), 1);
                }
            } else if (hasImage) {
                *streamed = decodeEvent(event);
            }
            const QJsonObject u = event.value(QStringLiteral("usage")).toObject();
            if (!u.isEmpty())
                *usage = {u.value(QStringLiteral("input_tokens")).toInt(-1), u.value(QStringLiteral("output_tokens")).toInt(-1)};
        }
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, raw, streamed, usage, stream] {
        reply->deleteLater();
        const QByteArray body = *raw + reply->readAll();
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        m_reply = nullptr;
        if (reply->error() == QNetworkReply::OperationCanceledError)
            return;
        if (stream && status == 400 && (body.contains("stream") || body.contains("partial_images"))) {
            m_noStream = true;
            if (m_progress)
                m_progress->log(tr("Dieses Modell liefert keine Zwischenbilder; neuer Versuch am Stück."));
            sendOpenAi(true);
            return;
        }
        if (m_progress && (usage->first >= 0 || usage->second >= 0))
            m_progress->setTokens(usage->first, usage->second);
        if (reply->error() != QNetworkReply::NoError || status != 200) {
            const QString message = ai::explainFailure(QStringLiteral("OpenAI"), status, body, reply->errorString());
            if (m_progress)
                m_progress->finish(false, message);
            emit failed(message);
            return;
        }
        QImage result = *streamed;
        if (result.isNull()) {
            const QJsonArray data = QJsonDocument::fromJson(body).object().value(QStringLiteral("data")).toArray();
            if (!data.isEmpty())
                result.loadFromData(QByteArray::fromBase64(data.first().toObject().value(QStringLiteral("b64_json")).toString().toLatin1()));
        }
        if (result.isNull()) {
            const QString message = tr("OpenAI hat kein Bild geliefert.");
            if (m_progress)
                m_progress->finish(false, message);
            emit failed(message);
            return;
        }
        if (m_progress)
            m_progress->finish(true, tr("Bild erhalten (%1 × %2 Pixel).").arg(result.width()).arg(result.height()));
        emit finished(result);
    });
}

void AiImageJob::sendGemini()
{
    QNetworkRequest request{QUrl(aiopt::geminiEndpoint(m_request.account.baseUrl, m_model))};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("x-goog-api-key", m_request.account.key.toUtf8());
    request.setTransferTimeout(360000);
    const int count = std::max(1, m_request.count);
    if (m_progress && generating()) {
        // Gemini liefert je Anfrage ein Bild: die Varianten nacheinander
        if (m_images.isEmpty()) {
            m_progress->setDetail(tr("Google Gemini · Modell %1 · %n Bild(er)", nullptr, count).arg(m_model));
            m_progress->setExpectedSeconds(20 * count);
            m_progress->setTokenEstimate(aiopt::estimateTokens(m_request.prompt) * count, QStringLiteral("Google Gemini"));
            m_progress->log(tr("Auftrag: %1").arg(m_request.prompt));
        }
        if (count > 1)
            m_progress->log(tr("Bild %1 von %2 …").arg(m_images.size() + 1).arg(count));
    } else if (m_progress) {
        m_progress->setDetail(tr("Google Gemini · Modell %1 · Bild %2 × %3 Pixel").arg(m_model).arg(m_request.image.width()).arg(m_request.image.height()));
        m_progress->setExpectedSeconds(30);
        m_progress->setTokenEstimate(aiopt::estimateTokens(m_request.prompt), QStringLiteral("Google Gemini"));
        m_progress->log(tr("Auftrag: %1").arg(m_request.prompt));
    }
    const QByteArray body = generating() ? geminiGenerateBody(m_request)
                                         : aiopt::geminiRequest(m_request.prompt, pngOf(m_request.image.convertToFormat(QImage::Format_RGB888)));
    QNetworkReply* reply = m_net->post(request, body);
    m_reply = reply;
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        const QByteArray body = reply->readAll();
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        m_reply = nullptr;
        if (reply->error() == QNetworkReply::OperationCanceledError)
            return;
        if (reply->error() != QNetworkReply::NoError || status != 200) {
            const QString message = ai::explainFailure(QStringLiteral("Google Gemini"), status, body, reply->errorString());
            if (m_progress)
                m_progress->finish(false, message);
            emit failed(message);
            return;
        }
        QString said;
        const QImage result = aiopt::geminiImage(body, &said);
        if (result.isNull()) {
            const QString message = said.isEmpty() ? tr("Gemini hat kein Bild geliefert.") : tr("Gemini hat kein Bild geliefert: %1").arg(said);
            // Beim Erzeugen zählen die schon gelieferten Bilder
            if (generating() && !m_images.isEmpty()) {
                if (m_progress) {
                    m_progress->log(message);
                    m_progress->finish(true, tr("%n Bild(er) erhalten.", nullptr, int(m_images.size())));
                }
                deliver(m_images);
                return;
            }
            if (m_progress)
                m_progress->finish(false, message);
            emit failed(message);
            return;
        }
        if (generating()) {
            m_images << result;
            if (m_images.size() < std::max(1, m_request.count)) {
                sendGemini();
                return;
            }
            if (m_progress)
                m_progress->finish(true, tr("%n Bild(er) erhalten (%1 × %2 Pixel).", nullptr, int(m_images.size())).arg(result.width()).arg(result.height()));
            deliver(m_images);
            return;
        }
        if (m_progress)
            m_progress->finish(true, tr("Bild erhalten (%1 × %2 Pixel).").arg(result.width()).arg(result.height()));
        emit finished(result);
    });
}

} // namespace vek
