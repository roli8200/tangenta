#include "MockupLibrary.h"
#include "StartupTrace.h"

#include <QBuffer>
#include <QCoreApplication>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QImageReader>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMutex>
#include <QMutexLocker>
#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>

namespace vek::mockup {

namespace {

constexpr char kMagic[8] = {'T', 'G', 'M', 'O', 'C', 'K', 'U', 'P'};
constexpr quint32 kVersion = 1;
const QString kFileName = QStringLiteral("mockups.tgm");

QJsonArray pointArray(const QPointF& p)
{
    return {std::round(p.x() * 100.0) / 100.0, std::round(p.y() * 100.0) / 100.0};
}

QPointF arrayPoint(const QJsonValue& v)
{
    const QJsonArray a = v.toArray();
    return a.size() >= 2 ? QPointF(a[0].toDouble(), a[1].toDouble()) : QPointF();
}

QString kindName(Surface::Kind k)
{
    switch (k) {
    case Surface::Kind::Screen: return QStringLiteral("screen");
    case Surface::Kind::Cylinder: return QStringLiteral("cyl");
    default: return QStringLiteral("flat");
    }
}

Surface::Kind kindOf(const QString& name)
{
    if (name == QLatin1String("screen"))
        return Surface::Kind::Screen;
    if (name == QLatin1String("cyl"))
        return Surface::Kind::Cylinder;
    return Surface::Kind::Flat;
}

struct State {
    QMutex mutex;
    bool searched = false;
    bool searchWhenEmpty = true;
    QString overridePath;
    QString path;
    bool loaded = false;
    QList<Entry> entries;
    QHash<QString, int> index;
    qint64 blobStart = 0;
};

State& state()
{
    static State s;
    return s;
}

QString findPack(const State& s)
{
    if (!s.overridePath.isEmpty())
        return QFileInfo::exists(s.overridePath) ? s.overridePath : QString();
    if (!s.searchWhenEmpty)
        return {};
    const QString env = qEnvironmentVariable("TANGENTA_MOCKUPS");
    if (!env.isEmpty())
        return QFileInfo::exists(env) ? env : QString();
    QStringList dirs;
    if (QCoreApplication::instance()) {
        const QString app = QCoreApplication::applicationDirPath();
        dirs << app + QStringLiteral("/mockups") << app + QStringLiteral("/../share/tangenta/mockups")
             << app + QStringLiteral("/../Resources/mockups");
    }
#ifdef VEK_MOCKUPS_SOURCE
    dirs << QStringLiteral(VEK_MOCKUPS_SOURCE);
#endif
    for (const QString& d : std::as_const(dirs)) {
        const QString f = QDir(d).filePath(kFileName);
        if (QFileInfo::exists(f))
            return QDir::cleanPath(f);
    }
    return {};
}

// Inhaltsverzeichnis lesen (einmal)
void ensureLoaded(State& s)
{
    startuptrace::Scope startupTrace("mockups.tgm: Bibliothek öffnen");
    if (s.loaded)
        return;
    s.loaded = true;
    s.entries.clear();
    s.index.clear();
    if (!s.searched) {
        s.path = findPack(s);
        s.searched = true;
    }
    if (s.path.isEmpty())
        return;
    QFile f(s.path);
    if (!f.open(QIODevice::ReadOnly))
        return;
    QDataStream in(&f);
    in.setByteOrder(QDataStream::LittleEndian);
    char magic[8];
    if (in.readRawData(magic, 8) != 8 || !std::equal(magic, magic + 8, kMagic))
        return;
    quint32 version = 0, length = 0;
    in >> version >> length;
    if (version != kVersion || length == 0 || length > 64u * 1024 * 1024)
        return;
    const QByteArray packed = f.read(length);
    if (packed.size() != int(length))
        return;
    const QJsonDocument doc = QJsonDocument::fromJson(qUncompress(packed));
    if (!doc.isObject())
        return;
    s.blobStart = f.pos();
    const qint64 fileSize = f.size();
    for (const QJsonValue& v : doc.object().value(QStringLiteral("items")).toArray()) {
        const QJsonObject o = v.toObject();
        Entry e;
        e.id = o.value(QStringLiteral("id")).toString();
        e.section = o.value(QStringLiteral("section")).toString();
        e.size = QSize(o.value(QStringLiteral("w")).toInt(), o.value(QStringLiteral("h")).toInt());
        const QJsonArray photo = o.value(QStringLiteral("photo")).toArray();
        const QJsonArray mask = o.value(QStringLiteral("mask")).toArray();
        e.photoOffset = qint64(photo.at(0).toDouble());
        e.photoLength = qint64(photo.at(1).toDouble());
        e.maskOffset = qint64(mask.at(0).toDouble());
        e.maskLength = qint64(mask.at(1).toDouble());
        for (const QJsonValue& sv : o.value(QStringLiteral("surfaces")).toArray())
            e.surfaces << Surface::fromJson(sv.toObject());
        const bool inside = e.photoLength > 0 && s.blobStart + e.photoOffset + e.photoLength <= fileSize
                            && s.blobStart + e.maskOffset + e.maskLength <= fileSize;
        if (e.id.isEmpty() || e.surfaces.isEmpty() || !e.size.isValid() || !inside || s.index.contains(e.id))
            continue;
        s.index.insert(e.id, int(s.entries.size()));
        s.entries << e;
    }
}

QByteArray readBlob(const QString& id, bool mask)
{
    State& s = state();
    QMutexLocker lock(&s.mutex);
    ensureLoaded(s);
    const int i = s.index.value(id, -1);
    if (i < 0)
        return {};
    const Entry& e = s.entries[i];
    QFile f(s.path);
    if (!f.open(QIODevice::ReadOnly) || !f.seek(s.blobStart + (mask ? e.maskOffset : e.photoOffset)))
        return {};
    return f.read(mask ? e.maskLength : e.photoLength);
}

QImage decode(const QByteArray& data, int maxSide)
{
    if (data.isEmpty())
        return {};
    QBuffer buffer;
    buffer.setData(data);
    buffer.open(QIODevice::ReadOnly);
    QImageReader reader(&buffer);
    if (maxSide > 0) {
        const QSize full = reader.size();
        if (full.isValid() && std::max(full.width(), full.height()) > maxSide)
            reader.setScaledSize(full.scaled(maxSide, maxSide, Qt::KeepAspectRatio));
    }
    return reader.read();
}

// Kante des Designs nach aussen fortsetzen (pad Bildpunkte), damit die Maske nie einen leeren Rand freilegt
QImage padded(const QImage& design, int pad)
{
    const int w = design.width(), h = design.height();
    QImage out(w + 2 * pad, h + 2 * pad, QImage::Format_ARGB32_Premultiplied);
    out.fill(Qt::white);
    QPainter p(&out);
    p.setCompositionMode(QPainter::CompositionMode_Source);
    p.drawImage(QRect(pad, pad, w, h), design);
    p.drawImage(QRect(pad, 0, w, pad), design, QRect(0, 0, w, 1));
    p.drawImage(QRect(pad, h + pad, w, pad), design, QRect(0, h - 1, w, 1));
    p.drawImage(QRect(0, pad, pad, h), design, QRect(0, 0, 1, h));
    p.drawImage(QRect(w + pad, pad, pad, h), design, QRect(w - 1, 0, 1, h));
    p.fillRect(QRect(0, 0, pad, pad), design.pixelColor(0, 0));
    p.fillRect(QRect(w + pad, 0, pad, pad), design.pixelColor(w - 1, 0));
    p.fillRect(QRect(0, h + pad, pad, pad), design.pixelColor(0, h - 1));
    p.fillRect(QRect(w + pad, h + pad, pad, pad), design.pixelColor(w - 1, h - 1));
    return out;
}

// Punkt auf einer Kante des Zylinders bei s (0..1 gleichmässig über die Breite im Bild): ein waagrechter Kreis um den
// Zylinder erscheint als Ellipsenbogen durch die Enden a, b und die Mitte mid (Rand eines Bechers, einer Dose)
QPointF ellipseEdge(const QPointF& a, const QPointF& mid, const QPointF& b, double s, double arc)
{
    const double m = std::clamp(arc, 0.05, 1.0) * M_PI / 2.0;
    const double x = (2.0 * s - 1.0) * std::sin(m);
    const double frac = (std::sqrt(std::max(0.0, 1.0 - x * x)) - std::cos(m)) / std::max(1e-6, 1.0 - std::cos(m));
    return a + (b - a) * s + (mid - (a + b) / 2.0) * frac;
}

QPointF unit(const QPointF& v)
{
    const double l = std::hypot(v.x(), v.y());
    return l > 1e-9 ? v / l : QPointF();
}

// Design perspektivisch in die Fläche malen (Koordinaten des Fotos in seiner Grösse, schon skaliert)
void warp(QPainter& p, const QImage& design, const Surface& s, const QPolygonF& quad, const QPointF& topMid, const QPointF& bottomMid)
{
    const int pad = std::max(4, std::min(design.width(), design.height()) / 60);
    const QImage src = padded(design, pad);
    const QRectF inner(pad, pad, design.width(), design.height());
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setRenderHint(QPainter::Antialiasing);
    if (s.kind != Surface::Kind::Cylinder) {
        QTransform t;
        if (QTransform::quadToQuad(QPolygonF(inner).mid(0, 4), quad, t)) {
            p.save();
            p.setTransform(t, true); // zur Verschiebung des Ausschnitts dazu
            p.drawImage(QPointF(0, 0), src);
            p.restore();
        }
        return;
    }
    // Zylinder: senkrechte Streifen, jeder für sich perspektivisch; Abwicklung nach dem Bogen (arc)
    const QPointF tl = quad[0], tr = quad[1], br = quad[2], bl = quad[3];
    const int strips = 48;
    const double grow = 2.0; // Bildpunkte über Kanten und Fugen hinaus
    for (int i = 0; i < strips; ++i) {
        const double s0 = double(i) / strips, s1 = double(i + 1) / strips;
        const double u0 = cylinderU(s0, s.arc), u1 = cylinderU(s1, s.arc);
        QPointF t0 = ellipseEdge(tl, topMid, tr, s0, s.arc), t1 = ellipseEdge(tl, topMid, tr, s1, s.arc);
        QPointF b0 = ellipseEdge(bl, bottomMid, br, s0, s.arc), b1 = ellipseEdge(bl, bottomMid, br, s1, s.arc);
        const QRectF from(inner.left() + u0 * inner.width(), inner.top(), (u1 - u0) * inner.width(), inner.height());
        QTransform t;
        if (!QTransform::quadToQuad(QPolygonF(from).mid(0, 4), QPolygonF({t0, t1, b1, b0}), t))
            continue;
        // Ausschnitt: etwas grösser (Fugen), oben/unten und an den äusseren Streifen über den Rand hinaus
        const QPointF up0 = unit(t0 - b0) * grow, up1 = unit(t1 - b1) * grow;
        const QPointF side = unit(t1 - t0) * (i == 0 || i == strips - 1 ? grow : 0.6);
        QPolygonF clip{t0 + up0 - (i == 0 ? side : unit(t1 - t0) * 0.6), t1 + up1 + (i == strips - 1 ? side : unit(t1 - t0) * 0.6),
                       b1 - up1 + (i == strips - 1 ? side : unit(t1 - t0) * 0.6), b0 - up0 - (i == 0 ? side : unit(t1 - t0) * 0.6)};
        p.save();
        QPainterPath clipPath;
        clipPath.addPolygon(clip);
        p.setClipPath(clipPath);
        p.setTransform(t, true);
        p.drawImage(QPointF(0, 0), src);
        p.restore();
    }
}

} // namespace

// --- Fläche ---------------------------------------------------------------------------------------------------------

QJsonObject Surface::toJson() const
{
    QJsonObject o;
    o[QStringLiteral("kind")] = kindName(kind);
    QJsonArray q;
    for (const QPointF& p : quad) {
        q.append(std::round(p.x() * 100.0) / 100.0);
        q.append(std::round(p.y() * 100.0) / 100.0);
    }
    o[QStringLiteral("quad")] = q;
    if (kind == Kind::Cylinder) {
        o[QStringLiteral("topMid")] = pointArray(topMid);
        o[QStringLiteral("bottomMid")] = pointArray(bottomMid);
        o[QStringLiteral("arc")] = arc;
    }
    o[QStringLiteral("aspect")] = aspect;
    if (tint != QColor(255, 255, 255))
        o[QStringLiteral("tint")] = tint.name();
    return o;
}

Surface Surface::fromJson(const QJsonObject& json)
{
    Surface s;
    s.kind = kindOf(json.value(QStringLiteral("kind")).toString());
    const QJsonArray q = json.value(QStringLiteral("quad")).toArray();
    for (int i = 0; i + 1 < q.size() && s.quad.size() < 4; i += 2)
        s.quad << QPointF(q[i].toDouble(), q[i + 1].toDouble());
    while (s.quad.size() < 4)
        s.quad << QPointF();
    if (s.kind == Kind::Cylinder) {
        // ohne Bogenpunkte: gerade Kanten
        s.topMid = json.contains(QStringLiteral("topMid")) ? arrayPoint(json.value(QStringLiteral("topMid"))) : (s.quad[0] + s.quad[1]) / 2;
        s.bottomMid = json.contains(QStringLiteral("bottomMid")) ? arrayPoint(json.value(QStringLiteral("bottomMid"))) : (s.quad[2] + s.quad[3]) / 2;
    }
    s.arc = std::clamp(json.value(QStringLiteral("arc")).toDouble(0.75), 0.05, 1.0);
    s.aspect = std::clamp(json.value(QStringLiteral("aspect")).toDouble(1.0), 0.05, 20.0);
    const QColor tint(json.value(QStringLiteral("tint")).toString());
    s.tint = tint.isValid() ? tint : QColor(255, 255, 255);
    return s;
}

bool Surface::operator==(const Surface& o) const
{
    return kind == o.kind && quad == o.quad && topMid == o.topMid && bottomMid == o.bottomMid && arc == o.arc && aspect == o.aspect
           && tint == o.tint;
}

// --- Bibliothek -----------------------------------------------------------------------------------------------------

QString packPath()
{
    State& s = state();
    QMutexLocker lock(&s.mutex);
    if (!s.searched) {
        s.path = findPack(s);
        s.searched = true;
    }
    return s.path;
}

void setPackPath(const QString& path, bool searchWhenEmpty)
{
    State& s = state();
    QMutexLocker lock(&s.mutex);
    s.overridePath = path;
    s.searchWhenEmpty = searchWhenEmpty;
    s.searched = false;
    s.loaded = false;
    s.entries.clear();
    s.index.clear();
}

bool available()
{
    return !entries().isEmpty();
}

const QList<Entry>& entries()
{
    State& s = state();
    QMutexLocker lock(&s.mutex);
    ensureLoaded(s);
    return s.entries;
}

const Entry* find(const QString& id)
{
    State& s = state();
    QMutexLocker lock(&s.mutex);
    ensureLoaded(s);
    const int i = s.index.value(id, -1);
    return i >= 0 ? &s.entries[i] : nullptr;
}

QStringList sections()
{
    return {QStringLiteral("print"), QStringLiteral("devices"), QStringLiteral("apparel"), QStringLiteral("packaging"), QStringLiteral("wall")};
}

QByteArray photoData(const QString& id)
{
    return readBlob(id, false);
}

QByteArray maskData(const QString& id)
{
    return readBlob(id, true);
}

QImage photo(const QString& id, int maxSide)
{
    return decode(photoData(id), maxSide);
}

QImage mask(const QString& id, int maxSide)
{
    return decode(maskData(id), maxSide);
}

bool writePack(const QString& path, const QList<PackItem>& items, QString* error)
{
    QJsonArray list;
    QByteArray blobs;
    for (const PackItem& item : items) {
        QJsonObject o;
        o[QStringLiteral("id")] = item.id;
        o[QStringLiteral("section")] = item.section;
        o[QStringLiteral("w")] = item.size.width();
        o[QStringLiteral("h")] = item.size.height();
        o[QStringLiteral("photo")] = QJsonArray{double(blobs.size()), double(item.photo.size())};
        blobs += item.photo;
        o[QStringLiteral("mask")] = QJsonArray{double(blobs.size()), double(item.mask.size())};
        blobs += item.mask;
        QJsonArray surfaces;
        for (const Surface& s : item.surfaces)
            surfaces.append(s.toJson());
        o[QStringLiteral("surfaces")] = surfaces;
        list.append(o);
    }
    QJsonObject root;
    root[QStringLiteral("version")] = int(kVersion);
    root[QStringLiteral("items")] = list;
    const QByteArray index = qCompress(QJsonDocument(root).toJson(QJsonDocument::Compact), 9);
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        if (error)
            *error = f.errorString();
        return false;
    }
    QDataStream out(&f);
    out.setByteOrder(QDataStream::LittleEndian);
    out.writeRawData(kMagic, 8);
    out << kVersion << quint32(index.size());
    out.writeRawData(index.constData(), int(index.size()));
    out.writeRawData(blobs.constData(), int(blobs.size()));
    return f.error() == QFile::NoError;
}

// --- Zusammensetzen -----------------------------------------------------------------------------------------------

double cylinderU(double s, double arc)
{
    // Sichtbar ist der Winkel -m..m (m = arc · 90°); im Bild gleichmässig ist sin(θ)
    const double m = std::clamp(arc, 0.05, 1.0) * M_PI / 2.0;
    const double x = std::clamp(2.0 * s - 1.0, -1.0, 1.0) * std::sin(m);
    return (std::asin(x) + m) / (2.0 * m);
}

QSize designSize(const Surface& s, double scale, int maxSide)
{
    if (s.quad.size() < 4)
        return {};
    auto len = [&](int a, int b) { return std::hypot(s.quad[a].x() - s.quad[b].x(), s.quad[a].y() - s.quad[b].y()) * scale; };
    double w = std::max(len(0, 1), len(3, 2));
    double h = std::max(len(0, 3), len(1, 2));
    if (s.kind == Surface::Kind::Cylinder) {
        // Abwicklung: in der Mitte gestaucht, aussen gedehnt
        const double m = std::clamp(s.arc, 0.05, 1.0) * M_PI / 2.0;
        w *= m / std::max(1e-6, std::sin(m)) * 1.3;
    }
    // Etwas mehr als nötig (schräge Flächen), im Seitenverhältnis der echten Fläche
    double side = std::max(w, h * s.aspect) * 1.25;
    side = std::clamp(side, 16.0, double(maxSide));
    double width = side, height = side / s.aspect;
    if (height > maxSide) {
        height = maxSide;
        width = height * s.aspect;
    }
    return QSize(std::max(8, int(std::lround(width))), std::max(8, int(std::lround(height))));
}

QImage compose(const QImage& photoIn, const QImage& maskIn, const QList<Surface>& surfaces, const QList<QImage>& designs, double scale)
{
    QImage out = photoIn.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    if (out.isNull())
        return out;
    QImage maskImage = maskIn.isNull() ? QImage() : maskIn.convertToFormat(QImage::Format_Grayscale8);
    if (!maskImage.isNull() && maskImage.size() != out.size())
        maskImage = maskImage.scaled(out.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    const QRect bounds = out.rect();
    for (int i = 0; i < surfaces.size(); ++i) {
        const Surface& s = surfaces[i];
        if (s.quad.size() < 4)
            continue;
        QPolygonF quad;
        for (const QPointF& p : s.quad)
            quad << p * scale;
        const QPointF topMid = s.topMid * scale, bottomMid = s.bottomMid * scale;
        QRectF area = quad.boundingRect();
        if (s.kind == Surface::Kind::Cylinder)
            area = area.united(QRectF(topMid, bottomMid).normalized()).united(QRectF(topMid, QSizeF(1, 1))).united(QRectF(bottomMid, QSizeF(1, 1)));
        const QRect box = area.toAlignedRect().adjusted(-4, -4, 4, 4).intersected(bounds);
        if (box.isEmpty())
            continue;
        // Design in die Fläche (eigenes Bild in der Grösse des Ausschnitts)
        // Ohne Design: leeres Papier. Wo das Design nicht hinkommt (Deckkraft 0), bleibt das Foto: so stören sich
        // nahe Flächen nicht (die Maske kennt nur «Fläche», nicht welche)
        QImage warped(box.size(), QImage::Format_ARGB32_Premultiplied);
        warped.fill(Qt::transparent);
        QImage design = designs.value(i);
        if (design.isNull()) {
            design = QImage(16, std::max(1, int(std::lround(16 / s.aspect))), QImage::Format_ARGB32_Premultiplied);
            design.fill(Qt::white);
        }
        {
            QPainter p(&warped);
            p.translate(-box.topLeft());
            warp(p, design.convertToFormat(QImage::Format_ARGB32_Premultiplied), s, quad, topMid, bottomMid);
        }
        // Licht: Grauwert des Platzhalters (voll beleuchtet = 240), Farbe des Lichts, Maske
        const double tr = s.tint.redF(), tg = s.tint.greenF(), tb = s.tint.blueF();
        const bool screen = s.kind == Surface::Kind::Screen;
        // Zylinder: Winkel um die Achse je Bildpunkt (aus der Lage zwischen linker und rechter Kante), damit die Fläche zu
        // den Rändern hin dunkler wird und ein weicher Glanzstreifen auf der helleren Seite liegt (glasierte Tasse)
        const bool cylinder = s.kind == Surface::Kind::Cylinder;
        const double maxAngle = std::clamp(s.arc, 0.05, 1.0) * M_PI / 2.0, sinMax = std::sin(maxAngle);
        auto across = [&](const QPointF& pt) {
            const double t = std::clamp((pt.y() - quad[0].y()) / std::max(1.0, quad[3].y() - quad[0].y()), 0.0, 1.0);
            const QPointF left = quad[0] + (quad[3] - quad[0]) * t, right = quad[1] + (quad[2] - quad[1]) * t;
            const QPointF d = right - left;
            return std::clamp(QPointF::dotProduct(pt - left, d) / std::max(1.0, QPointF::dotProduct(d, d)), 0.0, 1.0);
        };
        double glossAngle = 0.0;
        if (cylinder) {
            // Glanz auf der Seite, von der das Licht kommt (hellere Hälfte des Platzhalters)
            const double my = (quad[0].y() + quad[3].y() + quad[1].y() + quad[2].y()) / 4.0;
            auto shadeAt = [&](double f) {
                const QPoint pt = QPointF(quad[0].x() + (quad[1].x() - quad[0].x()) * f, my).toPoint();
                return bounds.contains(pt) ? qGray(out.pixel(pt)) : 0;
            };
            glossAngle = (shadeAt(0.25) >= shadeAt(0.75) ? -0.42 : 0.42) * maxAngle / (M_PI / 2.0) * 1.6;
        }
        for (int y = 0; y < box.height(); ++y) {
            auto* dst = reinterpret_cast<QRgb*>(out.scanLine(box.top() + y)) + box.left();
            const auto* des = reinterpret_cast<const QRgb*>(warped.constScanLine(y));
            const uchar* m = maskImage.isNull() ? nullptr : maskImage.constScanLine(box.top() + y) + box.left();
            for (int x = 0; x < box.width(); ++x) {
                const QRgb d = des[x];
                const int a = m ? m[x] * qAlpha(d) / 255 : 0;
                if (a == 0)
                    continue;
                const QRgb ph = dst[x];
                double shade = (qRed(ph) + qGreen(ph) + qBlue(ph)) / (3.0 * 240.0);
                if (screen)
                    shade = 0.82 + 0.18 * std::min(shade, 1.0) + std::max(0.0, shade - 1.0);
                double gloss = 0.0;
                if (cylinder) {
                    const double angle = std::asin(std::clamp((2.0 * across(QPointF(box.left() + x + 0.5, box.top() + y + 0.5)) - 1.0) * sinMax, -1.0, 1.0));
                    shade *= 0.74 + 0.26 * std::cos(angle); // zum Rand hin von uns weggedreht
                    const double g0 = (angle - glossAngle) / 0.2;
                    gloss = 0.16 * std::exp(-g0 * g0);
                }
                // Design (nicht vormultipliziert) × Licht, dazu der Glanz (aufgehellt wie mit «Negativ multiplizieren»)
                const double un = 255.0 / std::max(1, qAlpha(d));
                double r = std::min(255.0, qRed(d) * un * shade * tr);
                double g = std::min(255.0, qGreen(d) * un * shade * tg);
                double b = std::min(255.0, qBlue(d) * un * shade * tb);
                if (gloss > 0.0) {
                    r += (255.0 - r) * gloss;
                    g += (255.0 - g) * gloss;
                    b += (255.0 - b) * gloss;
                }
                const double k = a / 255.0;
                dst[x] = qRgba(int(qRed(ph) * (1 - k) + r * k + 0.5), int(qGreen(ph) * (1 - k) + g * k + 0.5),
                               int(qBlue(ph) * (1 - k) + b * k + 0.5), 255);
            }
        }
    }
    return out;
}

} // namespace vek::mockup
