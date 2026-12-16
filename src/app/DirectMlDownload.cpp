#include "DirectMlDownload.h"

#include "ZipRange.h"
#include "directml-source.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QTimer>

namespace vek::directml {

Source source()
{
    Source s;
    s.version = QStringLiteral(VEK_DIRECTML_VERSION);
    s.url = QStringLiteral(VEK_DIRECTML_URL);
    s.packageBytes = VEK_DIRECTML_PACKAGE_BYTES;
    s.entry = QStringLiteral(VEK_DIRECTML_DLL_ENTRY);
    s.sha256 = QByteArrayLiteral(VEK_DIRECTML_DLL_SHA256);
    s.bytes = VEK_DIRECTML_DLL_BYTES;
    s.packed = VEK_DIRECTML_DLL_PACKED;
    s.licenseEntry = QStringLiteral(VEK_DIRECTML_LICENSE_ENTRY);
    s.licenseSha256 = QByteArrayLiteral(VEK_DIRECTML_LICENSE_SHA256);
    s.licenseBytes = VEK_DIRECTML_LICENSE_BYTES;
    s.licenseFile = QStringLiteral(VEK_DIRECTML_LICENSE_FILE);
    return s;
}

namespace {

QByteArray sha256Hex(const QByteArray& data)
{
    return QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex();
}

struct Reply {
    int status = 0;
    qint64 total = -1;         // Dateigrösse (Content-Range bzw. Content-Length)
    bool rangeIgnored = false; // Bereich verlangt, aber 200 und die ganze Datei bekommen
    QByteArray body;
};

// GET, optional mit Bereich: first >= 0: bytes=first-last; first < 0: die letzten «last» Bytes; first == -2 ohne
// Bereich. sink: Antwort in die Datei statt in den Speicher.
bool get(QNetworkAccessManager* net, const Source& s, qint64 first, qint64 last, QIODevice* sink, Reply* out,
         const std::function<void(qint64, qint64)>& progress, const std::function<bool()>& cancelled, QString* error)
{
    QNetworkRequest request{QUrl(s.url)};
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setHeader(QNetworkRequest::UserAgentHeader,
                      QStringLiteral("TANGENTA/%1 (DirectML)").arg(QCoreApplication::applicationVersion()));
    request.setTransferTimeout(60000);
    const bool ranged = first != -2;
    if (first >= 0)
        request.setRawHeader("Range", QStringLiteral("bytes=%1-%2").arg(first).arg(last).toLatin1());
    else if (ranged)
        request.setRawHeader("Range", QStringLiteral("bytes=-%1").arg(last).toLatin1());
    QNetworkReply* reply = net->get(request);
    QEventLoop loop;
    bool aborted = false;
    QObject::connect(reply, &QNetworkReply::metaDataChanged, &loop, [&] {
        out->status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (ranged && out->status == 200) { // Server kann keine Bereiche: nicht 200 MB in den Speicher laden
            out->rangeIgnored = true;
            aborted = true;
            reply->abort();
        }
    });
    QObject::connect(reply, &QNetworkReply::readyRead, &loop, [&] {
        if (aborted)
            return;
        const QByteArray chunk = reply->readAll();
        if (sink)
            sink->write(chunk);
        else
            out->body += chunk;
    });
    QObject::connect(reply, &QNetworkReply::downloadProgress, &loop, [&](qint64 got, qint64 total) {
        if (progress && !aborted)
            progress(got, total);
    });
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QTimer cancelCheck;
    QObject::connect(&cancelCheck, &QTimer::timeout, &loop, [&] {
        if (cancelled && cancelled()) {
            aborted = true;
            reply->abort();
        }
    });
    cancelCheck.start(200);
    if (!reply->isFinished())
        loop.exec();
    if (!aborted) {
        const QByteArray rest = reply->readAll();
        if (sink)
            sink->write(rest);
        else
            out->body += rest;
    }
    out->status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    static const QRegularExpression contentRange(QStringLiteral("/(\\d+)\\s*$"));
    const QString range = QString::fromLatin1(reply->rawHeader("Content-Range"));
    if (const QRegularExpressionMatch m = contentRange.match(range); m.hasMatch())
        out->total = m.captured(1).toLongLong();
    else if (out->status == 200)
        out->total = reply->header(QNetworkRequest::ContentLengthHeader).toLongLong();
    const QNetworkReply::NetworkError code = reply->error();
    const QString text = reply->errorString();
    reply->deleteLater();
    if (out->rangeIgnored)
        return false;
    if (cancelled && cancelled()) {
        *error = QStringLiteral("abgebrochen");
        return false;
    }
    if (code != QNetworkReply::NoError) {
        *error = text;
        return false;
    }
    return true;
}

// Ein Eintrag aus dem Paket: über eine Lesefunktion (Teilabruf oder Datei), dann Grösse und Prüfsumme
using ReadRange = std::function<bool(qint64 first, qint64 last, QByteArray* data, QString* error)>;

bool extractEntry(const std::vector<ziprange::Entry>& entries, qint64 fileSize, const QString& name, const QByteArray& sha256,
                  qint64 bytes, const ReadRange& read, QByteArray* out, QString* error)
{
    const ziprange::Entry* e = ziprange::find(entries, name.toStdString());
    if (!e) {
        *error = QStringLiteral("%1 fehlt im Paket").arg(name);
        return false;
    }
    uint64_t first = 0, last = 0;
    ziprange::span(*e, uint64_t(fileSize), &first, &last);
    QByteArray local;
    if (!read(qint64(first), qint64(last), &local, error))
        return false;
    std::vector<uint8_t> data;
    std::string why;
    if (!ziprange::extract(reinterpret_cast<const uint8_t*>(local.constData()), size_t(local.size()), *e, &data, &why)) {
        *error = QStringLiteral("%1: %2").arg(name, QString::fromStdString(why));
        return false;
    }
    *out = QByteArray(reinterpret_cast<const char*>(data.data()), qsizetype(data.size()));
    if (out->size() != bytes || sha256Hex(*out) != sha256) {
        *error = QStringLiteral("%1: Prüfsumme stimmt nicht").arg(name);
        return false;
    }
    return true;
}

// Zentralverzeichnis über read: zuerst das Ende, reicht es nicht, ab dem Beginn des Verzeichnisses
bool directory(qint64 fileSize, QByteArray tail, const ReadRange& read, std::vector<ziprange::Entry>* entries, QString* error)
{
    for (int round = 0; round < 2; ++round) {
        uint64_t needFrom = 0;
        std::string why;
        const qint64 tailOffset = fileSize - tail.size();
        const ziprange::Status st = ziprange::readDirectory(reinterpret_cast<const uint8_t*>(tail.constData()), size_t(tail.size()),
                                                            uint64_t(tailOffset), uint64_t(fileSize), entries, &needFrom, &why);
        if (st == ziprange::Status::Ok)
            return true;
        if (st == ziprange::Status::Error || round == 1) {
            *error = QString::fromStdString(why.empty() ? std::string("Zentralverzeichnis nicht gefunden") : why);
            return false;
        }
        if (!read(qint64(needFrom), fileSize - 1, &tail, error))
            return false;
    }
    return false;
}

bool store(const QString& folder, const Source& s, const QByteArray& dll, const QByteArray& license, QString* error)
{
    QDir().mkpath(folder);
    const QString target = QDir(folder).filePath(dllName());
    QFile part(target + QStringLiteral(".part"));
    if (!part.open(QIODevice::WriteOnly) || part.write(dll) != dll.size()) {
        *error = QStringLiteral("kann %1 nicht schreiben").arg(QDir::toNativeSeparators(part.fileName()));
        part.remove();
        return false;
    }
    part.close();
    QFile::remove(target);
    if (!part.rename(target)) {
        *error = QStringLiteral("kann %1 nicht ablegen").arg(QDir::toNativeSeparators(target));
        part.remove();
        return false;
    }
    QFile lic(QDir(folder).filePath(s.licenseFile));
    if (lic.open(QIODevice::WriteOnly))
        lic.write(license);
    return true;
}

} // namespace

bool present(const QString& folder, const Source& s)
{
    QFile f(QDir(folder).filePath(dllName()));
    if (f.size() != s.bytes || !f.open(QIODevice::ReadOnly))
        return false;
    QCryptographicHash hash(QCryptographicHash::Sha256);
    hash.addData(&f);
    return hash.result().toHex() == s.sha256;
}

bool fetch(QNetworkAccessManager* net, const QString& folder, const Source& s,
           const std::function<void(qint64, qint64)>& progress, const std::function<bool()>& cancelled, QString* error,
           QStringList* log)
{
    QString why;
    auto note = [log](const QString& line) {
        if (log)
            *log << line;
    };
    const qint64 expected = s.packed + s.licenseBytes;
    qint64 before = 0; // für den Fortschritt: schon geladene Bytes der Einträge
    const ReadRange remote = [&](qint64 first, qint64 last, QByteArray* data, QString* err) {
        Reply r;
        const auto step = [&](qint64 got, qint64) {
            if (progress)
                progress(std::min(before + got, expected), expected);
        };
        if (!get(net, s, first, last, nullptr, &r, step, cancelled, err))
            return false;
        if (r.status != 206) {
            *err = QStringLiteral("HTTP %1 statt 206").arg(r.status);
            return false;
        }
        before += r.body.size();
        *data = r.body;
        return true;
    };
    // 1. Teilabruf: Ende des Pakets, dann nur DLL und Lizenz
    Reply tail;
    bool ranged = get(net, s, -1, qint64(ziprange::kTailBytes), nullptr, &tail, {}, cancelled, &why);
    if (ranged && tail.status == 206 && tail.total > 0) {
        std::vector<ziprange::Entry> entries;
        QByteArray dll, license;
        if (directory(tail.total, tail.body, remote, &entries, &why)
            && extractEntry(entries, tail.total, s.entry, s.sha256, s.bytes, remote, &dll, &why)
            && extractEntry(entries, tail.total, s.licenseEntry, s.licenseSha256, s.licenseBytes, remote, &license, &why)) {
            note(QStringLiteral("DirectML %1: Teilabruf %2 (%3 Bytes)").arg(s.version, s.url).arg(before + tail.body.size()));
            return store(folder, s, dll, license, error);
        }
        note(QStringLiteral("DirectML: Teilabruf fehlgeschlagen (%1)").arg(why));
    } else if (cancelled && cancelled()) {
        *error = QStringLiteral("abgebrochen");
        return false;
    } else {
        note(QStringLiteral("DirectML: Teilabruf nicht möglich (%1), lade das ganze Paket")
                 .arg(tail.rangeIgnored ? QStringLiteral("Server ohne Bereiche") : why));
    }
    if (cancelled && cancelled()) {
        *error = QStringLiteral("abgebrochen");
        return false;
    }
    // 2. Rückfall: das ganze Paket in eine Datei, daraus die Einträge
    QDir().mkpath(folder);
    QFile package(QDir(folder).filePath(QStringLiteral("DirectML.nupkg.part")));
    if (!package.open(QIODevice::ReadWrite | QIODevice::Truncate)) {
        *error = QStringLiteral("kann %1 nicht schreiben").arg(QDir::toNativeSeparators(package.fileName()));
        return false;
    }
    Reply full;
    const auto step = [&](qint64 got, qint64 total) {
        if (progress)
            progress(got, total > 0 ? total : s.packageBytes);
    };
    const bool ok = get(net, s, -2, 0, &package, &full, step, cancelled, &why) && full.status == 200;
    const qint64 size = package.size();
    const ReadRange local = [&package](qint64 first, qint64 last, QByteArray* data, QString* err) {
        if (!package.seek(first)) {
            *err = QStringLiteral("Paket zu kurz");
            return false;
        }
        *data = package.read(last - first + 1);
        return true;
    };
    std::vector<ziprange::Entry> entries;
    QByteArray dll, license;
    bool done = false;
    if (ok && size > 0) {
        package.seek(std::max<qint64>(0, size - qint64(ziprange::kTailBytes)));
        const QByteArray end = package.readAll();
        done = directory(size, end, local, &entries, &why) && extractEntry(entries, size, s.entry, s.sha256, s.bytes, local, &dll, &why)
               && extractEntry(entries, size, s.licenseEntry, s.licenseSha256, s.licenseBytes, local, &license, &why);
    } else if (why.isEmpty()) {
        why = QStringLiteral("HTTP %1").arg(full.status);
    }
    package.close();
    package.remove();
    if (!done) {
        *error = why;
        note(QStringLiteral("DirectML: Laden fehlgeschlagen (%1)").arg(why));
        return false;
    }
    note(QStringLiteral("DirectML %1: ganzes Paket %2 (%3 Bytes)").arg(s.version, s.url).arg(size));
    return store(folder, s, dll, license, error);
}

} // namespace vek::directml
