#include "MaterialDownloader.h"

#include "MaterialLibrary.h"

#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>

#include <algorithm>
#include <memory>

namespace vek {

namespace {

const QByteArray kUserAgent = "TANGENTA";

double defaultSize(const QString& category)
{
    static const QHash<QString, double> sizes{{QStringLiteral("metal"), 500}, {QStringLiteral("plastic"), 300},
                                              {QStringLiteral("stone"), 1000}, {QStringLiteral("floor"), 1000},
                                              {QStringLiteral("wall"), 2000},  {QStringLiteral("fabric"), 300},
                                              {QStringLiteral("wood"), 1000},  {QStringLiteral("nature"), 2000}};
    return sizes.value(category, 500);
}

d3::library::Entry metaFor(const MaterialDownloader::Remote& r)
{
    d3::library::Entry e;
    e.id = r.id;
    e.name = r.name;
    e.category = r.category;
    e.source = r.source == MaterialDownloader::Source::AmbientCg ? QStringLiteral("ambientCG") : QStringLiteral("Poly Haven");
    e.license = QStringLiteral("CC0");
    e.url = r.source == MaterialDownloader::Source::AmbientCg ? QStringLiteral("https://ambientcg.com/a/") + r.assetId
                                                               : QStringLiteral("https://polyhaven.com/a/") + r.assetId;
    e.size = r.size > 0 ? r.size : defaultSize(r.category);
    return e;
}

} // namespace

MaterialDownloader::MaterialDownloader(QObject* parent) : QObject(parent), m_net(new QNetworkAccessManager(this)) {}

QNetworkReply* MaterialDownloader::get(const QUrl& url)
{
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::UserAgentHeader, kUserAgent);
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    req.setTransferTimeout(120000);
    return m_net->get(req);
}

QString MaterialDownloader::categoryForAmbientCg(const QString& assetId)
{
    static const QRegularExpression prefix(QStringLiteral("^([A-Za-z]+)"));
    const QString p = prefix.match(assetId).captured(1).toLower();
    static const QList<std::pair<QStringList, const char*>> map = {
        {{QStringLiteral("woodfloor"), QStringLiteral("tiles"), QStringLiteral("terrazzo"), QStringLiteral("carpet"),
          QStringLiteral("pavingstones"), QStringLiteral("asphalt")},
         "floor"},
        {{QStringLiteral("wood"), QStringLiteral("planks"), QStringLiteral("bark"), QStringLiteral("plywood"), QStringLiteral("chipboard")}, "wood"},
        {{QStringLiteral("metal"), QStringLiteral("corrugatedsteel"), QStringLiteral("foil"), QStringLiteral("metalplates"),
          QStringLiteral("diamondplate"), QStringLiteral("rust"), QStringLiteral("sheetmetal"), QStringLiteral("chainmail")},
         "metal"},
        {{QStringLiteral("plastic"), QStringLiteral("rubber"), QStringLiteral("paint"), QStringLiteral("foam"), QStringLiteral("styrofoam")},
         "plastic"},
        {{QStringLiteral("marble"), QStringLiteral("granite"), QStringLiteral("onyx"), QStringLiteral("travertine"), QStringLiteral("rock"),
          QStringLiteral("rocks"), QStringLiteral("stone")},
         "stone"},
        {{QStringLiteral("bricks"), QStringLiteral("plaster"), QStringLiteral("concrete"), QStringLiteral("facade"),
          QStringLiteral("roofingtiles"), QStringLiteral("wallpaper")},
         "wall"},
        {{QStringLiteral("fabric"), QStringLiteral("leather"), QStringLiteral("wicker")}, "fabric"},
        {{QStringLiteral("ground"), QStringLiteral("grass"), QStringLiteral("gravel"), QStringLiteral("moss"), QStringLiteral("snow"),
          QStringLiteral("ice"), QStringLiteral("lava"), QStringLiteral("sand")},
         "nature"},
    };
    for (const auto& [keys, cat] : map)
        for (const QString& k : keys)
            if (p == k)
                return QLatin1String(cat);
    for (const auto& [keys, cat] : map)
        for (const QString& k : keys)
            if (p.startsWith(k))
                return QLatin1String(cat);
    return QStringLiteral("other");
}

QString MaterialDownloader::categoryForPolyHaven(const QStringList& categories, bool environment)
{
    if (environment) {
        if (categories.contains(QStringLiteral("studio")))
            return QStringLiteral("studio");
        if (categories.contains(QStringLiteral("indoor")))
            return QStringLiteral("indoor");
        return QStringLiteral("outdoor");
    }
    static const QList<std::pair<const char*, const char*>> order = {
        {"metal", "metal"},   {"wood", "wood"},       {"fabric", "fabric"}, {"leather", "fabric"}, {"tiles", "floor"},
        {"floor", "floor"},   {"brick", "wall"},      {"plaster", "wall"},  {"wall", "wall"},      {"rock", "stone"},
        {"terrain", "nature"}, {"bark", "nature"},    {"sand", "nature"},   {"natural", "nature"}};
    for (const auto& [key, cat] : order)
        if (categories.contains(QLatin1String(key)))
            return QLatin1String(cat);
    return QStringLiteral("other");
}

QList<MaterialDownloader::Remote> MaterialDownloader::parseAmbientCg(const QByteArray& json, int* total)
{
    const QJsonObject root = QJsonDocument::fromJson(json).object();
    if (total)
        *total = root.value(QStringLiteral("numberOfResults")).toInt();
    QList<Remote> out;
    for (const QJsonValue& v : root.value(QStringLiteral("foundAssets")).toArray()) {
        const QJsonObject a = v.toObject();
        Remote r;
        r.source = Source::AmbientCg;
        r.assetId = a.value(QStringLiteral("assetId")).toString();
        if (r.assetId.isEmpty())
            continue;
        r.id = QStringLiteral("ambientcg:") + r.assetId;
        r.name = a.value(QStringLiteral("displayName")).toString(r.assetId);
        r.category = categoryForAmbientCg(r.assetId);
        r.size = a.value(QStringLiteral("dimensionX")).toDouble() * 10.0; // cm -> mm
        for (const QJsonValue& t : a.value(QStringLiteral("tags")).toArray())
            r.tags << t.toString();
        const QJsonObject preview = a.value(QStringLiteral("previewImage")).toObject();
        r.preview = QUrl(preview.value(QStringLiteral("256-PNG")).toString(preview.value(QStringLiteral("128-PNG")).toString()));
        if (r.preview.isEmpty())
            r.preview = QUrl(QStringLiteral("https://acg-media.struffelproductions.com/file/ambientCG-Web/media/thumbnail/256-PNG/%1.png")
                                 .arg(r.assetId));
        out << r;
    }
    return out;
}

QList<MaterialDownloader::Remote> MaterialDownloader::parsePolyHaven(const QByteArray& json, bool environments)
{
    const QJsonObject root = QJsonDocument::fromJson(json).object();
    QList<std::pair<int, Remote>> sorted;
    for (auto it = root.begin(); it != root.end(); ++it) {
        const QJsonObject a = it->toObject();
        Remote r;
        r.source = Source::PolyHaven;
        r.environment = environments;
        r.assetId = it.key();
        r.id = QStringLiteral("polyhaven:") + r.assetId;
        r.name = a.value(QStringLiteral("name")).toString(r.assetId);
        QStringList cats;
        for (const QJsonValue& c : a.value(QStringLiteral("categories")).toArray())
            cats << c.toString();
        for (const QJsonValue& t : a.value(QStringLiteral("tags")).toArray())
            r.tags << t.toString();
        r.category = categoryForPolyHaven(cats, environments);
        const QJsonArray dims = a.value(QStringLiteral("dimensions")).toArray();
        if (!dims.isEmpty())
            r.size = dims.at(0).toDouble();
        r.preview = QUrl(QStringLiteral("https://cdn.polyhaven.com/asset_img/thumbs/%1.png?width=256&height=%2")
                             .arg(r.assetId)
                             .arg(environments ? 128 : 256));
        sorted.append({a.value(QStringLiteral("download_count")).toInt(), r});
    }
    // beliebteste zuerst
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    QList<Remote> out;
    for (const auto& s : sorted)
        out << s.second;
    return out;
}

void MaterialDownloader::fetchCatalog(Source source, bool environments, const QString& query, int offset, int limit)
{
    QUrl url;
    if (source == Source::AmbientCg) {
        url = QUrl(QStringLiteral("https://ambientcg.com/api/v2/full_json?type=Material&sort=Popular&include=dimensionsData,previewData,tagData"
                                  "&limit=%1&offset=%2")
                       .arg(limit)
                       .arg(offset));
        if (!query.isEmpty())
            url = QUrl(url.toString() + QStringLiteral("&q=") + QString::fromLatin1(QUrl::toPercentEncoding(query)));
    } else {
        url = QUrl(environments ? QStringLiteral("https://api.polyhaven.com/assets?t=hdris") : QStringLiteral("https://api.polyhaven.com/assets?t=textures"));
    }
    ++m_running;
    QNetworkReply* reply = get(url);
    connect(reply, &QNetworkReply::finished, this, [this, reply, source, environments, query] {
        reply->deleteLater();
        finishOne();
        if (reply->error() != QNetworkReply::NoError) {
            emit failed(QString(), reply->errorString());
            return;
        }
        const QByteArray data = reply->readAll();
        int total = 0;
        QList<Remote> items = source == Source::AmbientCg ? parseAmbientCg(data, &total) : parsePolyHaven(data, environments);
        if (source == Source::PolyHaven) {
            if (!query.isEmpty()) {
                QList<Remote> filtered;
                for (const Remote& r : items)
                    if (r.name.contains(query, Qt::CaseInsensitive) || r.tags.contains(query, Qt::CaseInsensitive))
                        filtered << r;
                items = filtered;
            }
            total = int(items.size());
        }
        emit catalogReady(items, total);
    });
}

void MaterialDownloader::download(const Remote& item, const QString& resolution)
{
    const QString res = resolution.toUpper();
    struct Job {
        Remote item;
        QHash<QString, QByteArray> maps;
        QByteArray preview;
        QByteArray hdr;
        int pending = 0;
        bool failed = false;
    };
    auto job = std::make_shared<Job>();
    job->item = item;
    ++m_running;
    // Teilschritt fertig; beim letzten ablegen
    auto done = [this, job] {
        if (--job->pending > 0 || job->failed)
            return;
        QString error;
        const d3::library::Entry meta = metaFor(job->item);
        bool ok;
        if (job->item.environment)
            ok = d3::library::installEnvironment(meta, job->hdr, job->preview, &error);
        else if (job->item.source == Source::AmbientCg)
            ok = d3::library::installAmbientCgZip(meta, job->maps.value(QStringLiteral("zip")), job->preview, &error);
        else
            ok = d3::library::installMaterial(meta, job->maps, job->preview, &error);
        finishOne();
        if (ok)
            emit installed(job->item.id);
        else
            emit failed(job->item.id, error);
    };
    auto fail = [this, job](const QString& message) {
        if (job->failed)
            return;
        job->failed = true;
        finishOne();
        emit failed(job->item.id, message);
    };
    auto fetch = [this, job, done, fail](const QUrl& url, const QString& key, bool required) {
        ++job->pending;
        QNetworkReply* reply = get(url);
        connect(reply, &QNetworkReply::downloadProgress, this, [this, job](qint64 r, qint64 t) { emit progress(job->item.id, r, t); });
        connect(reply, &QNetworkReply::finished, this, [reply, job, key, required, done, fail] {
            reply->deleteLater();
            if (reply->error() != QNetworkReply::NoError) {
                if (required) {
                    fail(reply->errorString());
                    return;
                }
            } else if (key == QLatin1String("preview")) {
                job->preview = reply->readAll();
            } else if (key == QLatin1String("hdr")) {
                job->hdr = reply->readAll();
            } else {
                job->maps.insert(key, reply->readAll());
            }
            done();
        });
    };
    ++job->pending; // bis alle Anfragen gestellt sind
    if (item.source == Source::AmbientCg) {
        fetch(QUrl(QStringLiteral("https://ambientcg.com/get?file=%1_%2-JPG.zip").arg(item.assetId, res)), QStringLiteral("zip"), true);
        if (!item.preview.isEmpty())
            fetch(item.preview, QStringLiteral("preview"), false);
        done();
        return;
    }
    // Poly Haven: erst die Dateiliste, dann die Karten bzw. das HDRI
    QNetworkReply* list = get(QUrl(QStringLiteral("https://api.polyhaven.com/files/") + item.assetId));
    connect(list, &QNetworkReply::finished, this, [list, job, res, fetch, fail, done] {
        list->deleteLater();
        if (list->error() != QNetworkReply::NoError) {
            fail(list->errorString());
            return;
        }
        const QJsonObject files = QJsonDocument::fromJson(list->readAll()).object();
        const QString r = res.toLower();
        if (job->item.environment) {
            const QString url = files.value(QStringLiteral("hdri")).toObject().value(r).toObject().value(QStringLiteral("hdr")).toObject().value(QStringLiteral("url")).toString();
            if (url.isEmpty()) {
                fail(QObject::tr("Diese Auflösung gibt es nicht."));
                return;
            }
            fetch(QUrl(url), QStringLiteral("hdr"), true);
        } else {
            const QList<std::pair<QString, QString>> maps = {{QStringLiteral("Diffuse"), QStringLiteral("color")},
                                                             {QStringLiteral("nor_gl"), QStringLiteral("normal")},
                                                             {QStringLiteral("Rough"), QStringLiteral("roughness")},
                                                             {QStringLiteral("Metal"), QStringLiteral("metalness")}};
            bool any = false;
            for (const auto& [src, key] : maps) {
                const QJsonObject byRes = files.value(src).toObject().value(r).toObject();
                QString url = byRes.value(QStringLiteral("jpg")).toObject().value(QStringLiteral("url")).toString();
                if (url.isEmpty())
                    url = byRes.value(QStringLiteral("png")).toObject().value(QStringLiteral("url")).toString();
                if (url.isEmpty())
                    continue;
                any = true;
                fetch(QUrl(url), key, key == QLatin1String("color"));
            }
            if (!any) {
                fail(QObject::tr("Diese Auflösung gibt es nicht."));
                return;
            }
        }
        if (!job->item.preview.isEmpty())
            fetch(job->item.preview, QStringLiteral("preview"), false);
        done();
    });
}

} // namespace vek
