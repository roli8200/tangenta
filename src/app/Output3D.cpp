#include "Output3D.h"

#include "Busy.h"
#include "Render3DQueue.h"

#include <QApplication>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QMutex>
#include <QMutexLocker>
#include <QPainter>
#include <QProgressDialog>
#include <QSet>
#include <QTemporaryDir>
#include <QThread>
#include <QTimer>

#include <algorithm>

namespace vek::output3d {

namespace {

constexpr qint64 kShotMemory = 128LL << 20;  // je Ergebnis im Speicher, darüber PNG-Kacheln im Sitzungsordner
constexpr qint64 kCacheMemory = 384LL << 20; // alle gemerkten Ergebnisse im Speicher
constexpr qint64 kCacheDisk = 4LL << 30;     // alle gemerkten Ergebnisse auf der Platte

std::atomic<int> g_tileSize{1024};
std::atomic<int> g_renders{0};
std::atomic<bool> g_busy{false};
std::atomic<bool> g_cancel{false};

struct Cache {
    QMutex mutex;
    QHash<QByteArray, std::shared_ptr<const Shot>> shots;
    QList<QByteArray> order; // zuletzt benutzt hinten
    std::unique_ptr<QTemporaryDir> dir;
    int counter = 0;
};

Cache& cache()
{
    static Cache c;
    return c;
}

// unter cache().mutex
QString newTileFile()
{
    Cache& c = cache();
    if (!c.dir)
        c.dir = std::make_unique<QTemporaryDir>(QDir::temp().filePath(QStringLiteral("tangenta-3d-XXXXXX")));
    if (!c.dir->isValid())
        return {};
    return c.dir->filePath(QStringLiteral("k%1.png").arg(++c.counter));
}

// unter cache().mutex: älteste Ergebnisse vergessen, bis Speicher und Platte reichen (das jüngste bleibt)
void evict()
{
    Cache& c = cache();
    qint64 memory = 0, disk = 0;
    for (const auto& s : std::as_const(c.shots)) {
        memory += s->memoryBytes;
        disk += s->diskBytes;
    }
    while ((memory > kCacheMemory || disk > kCacheDisk) && c.order.size() > 1) {
        const QByteArray key = c.order.takeFirst();
        if (const auto s = c.shots.take(key)) {
            memory -= s->memoryBytes;
            disk -= s->diskBytes;
        }
    }
}

// Im Rechenfaden: Kacheln und Silhouette rechnen und merken
std::shared_ptr<const Shot> compute(const Job& job, const std::atomic<bool>* cancel, std::atomic<int>* permille, QString* error)
{
    auto shot = std::make_shared<Shot>();
    shot->key = job.key;
    shot->area = job.request.area;
    shot->size = job.request.size;
    d3::RenderRequest req = job.request;
    req.cancel = cancel;
    req.progress = nullptr;
    req.backend = Render3DQueue::instance().backend();
    d3::PrintOptions po;
    po.tile = g_tileSize.load();
    po.silhouette = job.silhouette;
    po.progress = [permille](double f) {
        if (permille)
            permille->store(std::clamp(int(f * 1000.0), 0, 1000));
    };
    if (job.vector) {
        // Vektor vereinfacht: flache, schattierte Flächen statt Kacheln
        if (permille)
            permille->store(100);
        const d3::VectorResult v = d3::renderVector(req);
        if (v.render.cancelled) {
            if (error)
                *error = QObject::tr("Die Ausgabe wurde abgebrochen.");
            return nullptr;
        }
        if (v.render.samples == 0) {
            if (error)
                *error = v.render.error.isEmpty() ? QObject::tr("Das 3D-Objekt liess sich nicht rechnen.") : v.render.error;
            return nullptr;
        }
        shot->silhouette = v.silhouette;
        shot->shadow = v.shadow;
        shot->faces = v.faces;
        shot->backend = v.render.backend;
        shot->samples = v.render.samples;
        shot->milliseconds = v.render.milliseconds;
        for (const auto& f : std::as_const(shot->faces))
            shot->memoryBytes += f.path.elementCount() * 24;
        ++g_renders;
        QMutexLocker lock(&cache().mutex);
        cache().shots.insert(shot->key, shot);
        cache().order.removeAll(shot->key);
        cache().order << shot->key;
        evict();
        return shot;
    }
    auto keep = [&shot](QImage&& image, QImage& memory, QString& file) {
        if (image.isNull())
            return;
        const qint64 bytes = image.sizeInBytes();
        if (shot->memoryBytes + bytes > kShotMemory) {
            QString path;
            {
                QMutexLocker lock(&cache().mutex);
                path = newTileFile();
            }
            // PNG mit schwacher Packung: schnell, Schatten und Flächen werden trotzdem klein
            if (!path.isEmpty() && image.save(path, "PNG", 80)) {
                file = path;
                shot->diskBytes += QFileInfo(path).size();
                return;
            }
        }
        memory = std::move(image);
        shot->memoryBytes += bytes;
    };
    const d3::PrintResult r = d3::renderPrint(req, po, [&](d3::PrintTile&& t) {
        Tile tile;
        tile.rect = t.rect;
        tile.bodyRect = t.bodyRect;
        keep(std::move(t.body), tile.body, tile.bodyFile);
        keep(std::move(t.rest), tile.rest, tile.restFile);
        if (tile.hasBody() || tile.hasRest())
            shot->tiles << tile;
        return true;
    });
    if (r.render.cancelled) {
        if (error)
            *error = QObject::tr("Die Ausgabe wurde abgebrochen.");
        return nullptr;
    }
    if (r.render.samples == 0) {
        if (error)
            *error = r.render.error.isEmpty() ? QObject::tr("Das 3D-Objekt liess sich nicht rechnen.") : r.render.error;
        return nullptr;
    }
    shot->silhouette = r.silhouette;
    shot->backend = r.render.backend;
    shot->samples = r.render.samples;
    shot->milliseconds = r.render.milliseconds;
    ++g_renders;
    QMutexLocker lock(&cache().mutex);
    cache().shots.insert(shot->key, shot);
    cache().order.removeAll(shot->key);
    cache().order << shot->key;
    evict();
    return shot;
}

} // namespace

QImage Tile::bodyImage() const
{
    return body.isNull() && !bodyFile.isEmpty() ? QImage(bodyFile) : body;
}

QImage Tile::restImage() const
{
    return rest.isNull() && !restFile.isEmpty() ? QImage(restFile) : rest;
}

Shot::~Shot()
{
    for (const Tile& t : std::as_const(tiles))
        for (const QString& f : {t.bodyFile, t.restFile})
            if (!f.isEmpty())
                QFile::remove(f);
}

std::shared_ptr<const Shot> find(const QByteArray& key)
{
    QMutexLocker lock(&cache().mutex);
    const auto s = cache().shots.value(key);
    if (s) {
        cache().order.removeAll(key);
        cache().order << key;
    }
    return s;
}

std::shared_ptr<const Shot> render(const Job& job, QString* error)
{
    if (auto s = find(job.key))
        return s;
    std::shared_ptr<const Shot> out;
    Render3DQueue::instance().runInWorker([&] { out = compute(job, nullptr, nullptr, error); });
    return out;
}

bool renderAll(QWidget* parent, const QList<Job>& jobs, QString* error)
{
    QList<Job> todo;
    QSet<QByteArray> seen;
    double totalPixels = 0.0;
    for (const Job& j : jobs) {
        if (seen.contains(j.key) || find(j.key))
            continue;
        seen.insert(j.key);
        todo << j;
        totalPixels += double(j.request.size.width()) * j.request.size.height();
    }
    if (todo.isEmpty())
        return true;
    if (!QCoreApplication::instance() || QThread::currentThread() != QCoreApplication::instance()->thread()) {
        // Ausserhalb des Hauptfadens (ohne Fenster): der Reihe nach rechnen
        for (const Job& job : std::as_const(todo))
            if (!render(job, error))
                return false;
        return true;
    }
    busy::Scope scope(QObject::tr("3D-Objekte werden für die Ausgabe gerechnet …"));
    g_cancel = false;
    std::unique_ptr<QProgressDialog> dialog;
    if (qobject_cast<QApplication*>(QCoreApplication::instance())) {
        dialog = std::make_unique<QProgressDialog>(QObject::tr("3D-Objekte werden in Druckauflösung gerechnet …"), QObject::tr("Abbrechen"), 0,
                                                   1000, parent);
        dialog->setObjectName(QStringLiteral("output3d-progress"));
        dialog->setWindowTitle(QObject::tr("Ausgabe vorbereiten"));
        dialog->setWindowModality(Qt::WindowModal);
        dialog->setMinimumDuration(500);
        dialog->setAutoClose(false);
        dialog->setAutoReset(false);
        dialog->setValue(0);
        QObject::connect(dialog.get(), &QProgressDialog::canceled, dialog.get(), [] { g_cancel = true; });
    }
    double donePixels = 0.0;
    bool ok = true;
    QString message;
    for (const Job& job : std::as_const(todo)) {
        auto permille = std::make_shared<std::atomic<int>>(0);
        auto text = std::make_shared<QString>();
        auto result = std::make_shared<std::shared_ptr<const Shot>>();
        g_busy = true;
        const auto done = Render3DQueue::instance().post([job, permille, text, result] { *result = compute(job, &g_cancel, permille.get(), text.get()); });
        const double weight = double(job.request.size.width()) * job.request.size.height();
        QEventLoop loop;
        QTimer poll;
        poll.setInterval(30);
        QObject::connect(&poll, &QTimer::timeout, &loop, [&] {
            if (done->load()) {
                loop.quit();
                return;
            }
            const int v = int((donePixels + weight * permille->load() / 1000.0) / std::max(1.0, totalPixels) * 1000.0);
            if (dialog)
                dialog->setValue(std::clamp(v, 0, 999)); // 1000 schlösse das Fenster
            busy::step(v, 1000);
        });
        poll.start();
        if (!done->load())
            loop.exec();
        poll.stop();
        g_busy = false;
        donePixels += weight;
        if (!*result) {
            ok = false;
            message = text->isEmpty() ? QObject::tr("Das 3D-Objekt liess sich nicht rechnen.") : *text;
            break;
        }
    }
    if (!ok && error)
        *error = g_cancel ? QObject::tr("Die Ausgabe wurde abgebrochen.") : message;
    g_cancel = false;
    return ok;
}

void paint(QPainter& p, const Shot& shot)
{
    if (!shot.faces.isEmpty()) {
        // Vektor vereinfacht: nur Flächen (Schatten darunter, Facetten in der Silhouette)
        p.save();
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        for (const d3::VectorFace& f : shot.shadow) {
            p.setBrush(f.color);
            p.drawPath(f.path);
        }
        p.setClipPath(shot.silhouette, Qt::IntersectClip);
        for (const d3::VectorFace& f : shot.faces) {
            p.setBrush(f.color);
            p.drawPath(f.path);
        }
        p.restore();
        return;
    }
    if (shot.size.isEmpty())
        return;
    const double sx = shot.area.width() / shot.size.width(), sy = shot.area.height() / shot.size.height();
    auto place = [&](const QRect& r) { return QRectF(shot.area.left() + r.x() * sx, shot.area.top() + r.y() * sy, r.width() * sx, r.height() * sy); };
    p.save();
    // Kacheln an Bildpunktgrenzen stossen lassen (ohne Kantenglättung keine hellen Fugen in Bildern)
    p.setRenderHint(QPainter::Antialiasing, false);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    for (const Tile& t : shot.tiles)
        if (t.hasRest())
            p.drawImage(place(t.rect), t.restImage());
    if (!shot.silhouette.isEmpty()) {
        // Körper: von der Silhouette beschnitten, die Kante ist der Vektorpfad
        p.setClipPath(shot.silhouette, Qt::IntersectClip);
        for (const Tile& t : shot.tiles)
            if (t.hasBody())
                p.drawImage(place(t.bodyRect), t.bodyImage());
    }
    p.restore();
}

bool busy()
{
    return g_busy.load();
}

void setTileSize(int px)
{
    g_tileSize = std::clamp(px, 16, 8192);
}

int tileSize()
{
    return g_tileSize.load();
}

int renderCount()
{
    return g_renders.load();
}

void clear()
{
    QMutexLocker lock(&cache().mutex);
    cache().shots.clear();
    cache().order.clear();
}

void requestCancel()
{
    g_cancel = true;
}

} // namespace vek::output3d
