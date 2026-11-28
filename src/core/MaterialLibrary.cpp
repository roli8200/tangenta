#include "MaterialLibrary.h"

#include "Hdri3D.h"
#include "ImagePool.h"

#include <QBuffer>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QImageReader>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMutex>
#include <QSaveFile>
#include <QStandardPaths>

#include <miniz.h>

namespace vek::d3::library {

namespace {

struct State {
    QMutex mutex;
    QStringList paths;
    QString user;
    QString language = QStringLiteral("de");
};

State& state()
{
    static State s;
    return s;
}

// --- Gerechnete Materialien ------------------------------------------------------------------------

struct Proc {
    const char* key;
    const char* name;
    const char* category;
    Texture::Kind kind;
    Color c1, c2, c3;
    double scale, bump;
    double gloss, rough, metal, refl;
    Texture::Mapping mapping;
};

using K = Texture::Kind;
using M = Texture::Mapping;

const QList<Proc>& procs()
{
    static const QList<Proc> list = {
        {"eiche", QT_TRANSLATE_NOOP("QObject", "Eiche"), "wood", K::Wood, {196, 150, 98}, {150, 105, 60}, {0, 0, 0}, 30, 15, 30, 45, 0, 0, M::Box},
        {"nussbaum", QT_TRANSLATE_NOOP("QObject", "Nussbaum"), "wood", K::Wood, {120, 78, 48}, {72, 44, 26}, {0, 0, 0}, 30, 15, 40, 35, 0, 0, M::Box},
        {"kiefer", QT_TRANSLATE_NOOP("QObject", "Kiefer"), "wood", K::Wood, {226, 190, 135}, {190, 140, 80}, {0, 0, 0}, 40, 10, 25, 50, 0, 0, M::Box},
        {"dielen", QT_TRANSLATE_NOOP("QObject", "Dielenboden"), "floor", K::Planks, {190, 140, 90}, {140, 95, 55}, {40, 28, 18}, 120, 30, 35, 45, 0, 0, M::Box},
        {"fischgraet", QT_TRANSLATE_NOOP("QObject", "Fischgrätparkett"), "floor", K::Herringbone, {200, 150, 95}, {150, 100, 60}, {50, 35, 22}, 60, 25, 45, 35, 0, 0, M::Box},
        {"kork", QT_TRANSLATE_NOOP("QObject", "Kork"), "nature", K::Cork, {196, 150, 100}, {150, 100, 60}, {80, 50, 30}, 30, 40, 10, 80, 0, 0, M::Box},
        {"granit-grau", QT_TRANSLATE_NOOP("QObject", "Granit grau"), "stone", K::Granite, {150, 150, 152}, {40, 40, 44}, {225, 225, 225}, 40, 10, 80, 12, 0, 6, M::Box},
        {"granit-rot", QT_TRANSLATE_NOOP("QObject", "Granit rot"), "stone", K::Granite, {170, 90, 80}, {40, 30, 30}, {220, 200, 190}, 40, 10, 80, 12, 0, 6, M::Box},
        {"marmor-weiss", QT_TRANSLATE_NOOP("QObject", "Marmor weiss"), "stone", K::Marble, {242, 240, 235}, {120, 120, 128}, {0, 0, 0}, 35, 0, 85, 6, 0, 8, M::Box},
        {"marmor-schwarz", QT_TRANSLATE_NOOP("QObject", "Marmor schwarz"), "stone", K::Marble, {28, 28, 30}, {200, 200, 200}, {0, 0, 0}, 35, 0, 90, 5, 0, 10, M::Box},
        {"malachit", QT_TRANSLATE_NOOP("QObject", "Malachit"), "stone", K::Malachite, {20, 110, 70}, {70, 190, 120}, {0, 0, 0}, 40, 0, 85, 8, 0, 6, M::Box},
        {"beton", QT_TRANSLATE_NOOP("QObject", "Beton"), "wall", K::Concrete, {170, 168, 162}, {130, 128, 124}, {80, 80, 80}, 60, 35, 10, 85, 0, 0, M::Box},
        {"putz", QT_TRANSLATE_NOOP("QObject", "Putz"), "wall", K::Stucco, {236, 232, 222}, {205, 200, 190}, {0, 0, 0}, 25, 60, 5, 90, 0, 0, M::Box},
        {"terrazzo", QT_TRANSLATE_NOOP("QObject", "Terrazzo"), "floor", K::Terrazzo, {232, 228, 220}, {190, 90, 70}, {60, 70, 80}, 60, 5, 70, 15, 0, 4, M::Box},
        {"backstein", QT_TRANSLATE_NOOP("QObject", "Backstein"), "wall", K::Bricks, {165, 70, 50}, {120, 50, 38}, {200, 195, 185}, 40, 50, 10, 80, 0, 0, M::Box},
        {"klinker", QT_TRANSLATE_NOOP("QObject", "Klinker gelb"), "wall", K::Bricks, {215, 180, 120}, {170, 130, 80}, {120, 115, 108}, 40, 50, 15, 70, 0, 0, M::Box},
        {"fliesen", QT_TRANSLATE_NOOP("QObject", "Fliesen weiss"), "floor", K::Tiles, {245, 245, 242}, {225, 225, 222}, {150, 150, 150}, 20, 40, 90, 8, 0, 5, M::Box},
        {"sechseck", QT_TRANSLATE_NOOP("QObject", "Sechseckfliesen"), "floor", K::Hexagons, {60, 120, 130}, {40, 90, 100}, {225, 225, 220}, 20, 40, 85, 10, 0, 4, M::Box},
        {"edelstahl", QT_TRANSLATE_NOOP("QObject", "Edelstahl gebürstet"), "metal", K::Brushed, {206, 206, 204}, {168, 169, 170}, {0, 0, 0}, 40, 10, 85, 30, 100, 0, M::Box},
        {"hammerschlag", QT_TRANSLATE_NOOP("QObject", "Hammerschlag"), "metal", K::Hammered, {150, 160, 165}, {110, 118, 122}, {0, 0, 0}, 12, 70, 90, 25, 100, 0, M::Box},
        {"rost", QT_TRANSLATE_NOOP("QObject", "Rost"), "metal", K::Rust, {140, 140, 145}, {140, 70, 35}, {60, 30, 15}, 40, 40, 60, 40, 60, 0, M::Box},
        {"riffelblech", QT_TRANSLATE_NOOP("QObject", "Riffelblech"), "metal", K::DiamondPlate, {190, 194, 198}, {0, 0, 0}, {0, 0, 0}, 30, 80, 85, 25, 100, 0, M::Box},
        {"lochblech", QT_TRANSLATE_NOOP("QObject", "Lochblech"), "metal", K::Perforated, {180, 184, 188}, {0, 0, 0}, {15, 15, 15}, 15, 60, 80, 30, 100, 0, M::Box},
        {"lack-rot", QT_TRANSLATE_NOOP("QObject", "Metallic-Lack rot"), "plastic", K::Flakes, {170, 20, 25}, {255, 120, 110}, {0, 0, 0}, 20, 15, 100, 10, 30, 10, M::Box},
        {"lack-blau", QT_TRANSLATE_NOOP("QObject", "Metallic-Lack blau"), "plastic", K::Flakes, {20, 50, 150}, {120, 170, 255}, {0, 0, 0}, 20, 15, 100, 10, 30, 10, M::Box},
        {"gold-gebuerstet", QT_TRANSLATE_NOOP("QObject", "Gold gebürstet"), "metal", K::Brushed, {255, 226, 155}, {214, 178, 108}, {0, 0, 0}, 40, 10, 90, 25, 100, 0, M::Box},
        {"leder-braun", QT_TRANSLATE_NOOP("QObject", "Leder braun"), "fabric", K::Leather, {120, 70, 40}, {90, 50, 28}, {50, 28, 15}, 25, 50, 40, 55, 0, 0, M::Box},
        {"leder-schwarz", QT_TRANSLATE_NOOP("QObject", "Leder schwarz"), "fabric", K::Leather, {35, 32, 30}, {25, 22, 20}, {10, 10, 10}, 25, 50, 50, 45, 0, 0, M::Box},
        {"leinen", QT_TRANSLATE_NOOP("QObject", "Leinen"), "fabric", K::Fabric, {215, 205, 185}, {190, 180, 160}, {150, 140, 125}, 25, 60, 5, 90, 0, 0, M::Box},
        {"jeans", QT_TRANSLATE_NOOP("QObject", "Jeans"), "fabric", K::Fabric, {50, 75, 120}, {150, 170, 200}, {30, 45, 75}, 15, 60, 5, 90, 0, 0, M::Box},
        {"carbon", QT_TRANSLATE_NOOP("QObject", "Carbon"), "plastic", K::Carbon, {30, 30, 32}, {70, 70, 74}, {0, 0, 0}, 25, 40, 100, 15, 0, 8, M::Box},
        {"korb", QT_TRANSLATE_NOOP("QObject", "Korbgeflecht"), "nature", K::Basket, {210, 170, 110}, {170, 125, 70}, {70, 50, 30}, 30, 60, 20, 70, 0, 0, M::Box},
        {"lava", QT_TRANSLATE_NOOP("QObject", "Lava"), "nature", K::Lava, {45, 30, 28}, {25, 18, 16}, {255, 110, 20}, 50, 40, 20, 70, 0, 0, M::Box},
        {"wasser", QT_TRANSLATE_NOOP("QObject", "Wasseroberfläche"), "nature", K::Ripples, {60, 130, 170}, {120, 190, 220}, {0, 0, 0}, 40, 40, 100, 3, 0, 20, M::Box},
        {"schuppen", QT_TRANSLATE_NOOP("QObject", "Schuppen"), "nature", K::Scales, {60, 140, 90}, {30, 80, 50}, {15, 40, 25}, 20, 50, 70, 25, 0, 0, M::Box},
        {"tarnmuster", QT_TRANSLATE_NOOP("QObject", "Tarnmuster"), "other", K::Camouflage, {110, 115, 70}, {70, 60, 40}, {40, 45, 30}, 60, 0, 10, 80, 0, 0, M::Box},
        {"punkte", QT_TRANSLATE_NOOP("QObject", "Punkte"), "other", K::Dots, {245, 245, 245}, {220, 40, 40}, {0, 0, 0}, 10, 10, 60, 20, 0, 0, M::Box},
        {"karo", QT_TRANSLATE_NOOP("QObject", "Karo"), "other", K::Checker, {240, 240, 240}, {30, 30, 30}, {0, 0, 0}, 10, 0, 60, 20, 0, 0, M::Box},
        {"wolken", QT_TRANSLATE_NOOP("QObject", "Wolken"), "other", K::Clouds, {90, 150, 220}, {250, 250, 252}, {0, 0, 0}, 50, 0, 20, 60, 0, 0, M::Box},
    };
    return list;
}

QString procId(const Proc& p) { return QStringLiteral("proc:") + QLatin1String(p.key); }

// Grundmaterialien ohne Muster (Material::preset): Schlüssel, Name, Kategorie, Vorlage
struct Basic {
    const char* key;
    const char* name;
    const char* category;
    int preset;
};

const QList<Basic>& basics()
{
    static const QList<Basic> list = {
        {"diamant", QT_TRANSLATE_NOOP("QObject", "Diamant"), "stone", 14},
        {"glas", QT_TRANSLATE_NOOP("QObject", "Glas klar"), "other", 8},
        {"kristallglas", QT_TRANSLATE_NOOP("QObject", "Kristallglas"), "other", 8},
        {"milchglas", QT_TRANSLATE_NOOP("QObject", "Milchglas"), "other", 10},
        {"chrom", QT_TRANSLATE_NOOP("QObject", "Chrom"), "metal", 4},
        {"kupfer", QT_TRANSLATE_NOOP("QObject", "Kupfer"), "metal", 6},
        {"wachs", QT_TRANSLATE_NOOP("QObject", "Kerzenwachs"), "other", 1},
        {"jade", QT_TRANSLATE_NOOP("QObject", "Jade"), "stone", 3},
        {"seife", QT_TRANSLATE_NOOP("QObject", "Seife"), "other", 1},
    };
    return list;
}

QJsonObject readMeta(const QString& dir)
{
    QFile f(dir + QStringLiteral("/meta.json"));
    if (!f.open(QIODevice::ReadOnly))
        return {};
    return QJsonDocument::fromJson(f.readAll()).object();
}

Entry entryFromMeta(const QJsonObject& m, const QString& dir, bool user)
{
    Entry e;
    e.id = m.value(QStringLiteral("id")).toString();
    const QJsonObject names = m.value(QStringLiteral("names")).toObject();
    const QString lang = state().language;
    e.name = names.value(lang).toString();
    if (e.name.isEmpty())
        e.name = names.value(QStringLiteral("en")).toString(m.value(QStringLiteral("name")).toString(e.id));
    e.category = m.value(QStringLiteral("category")).toString(QStringLiteral("other"));
    e.source = m.value(QStringLiteral("source")).toString();
    e.license = m.value(QStringLiteral("license")).toString(QStringLiteral("CC0"));
    e.url = m.value(QStringLiteral("url")).toString();
    e.size = m.value(QStringLiteral("size_mm")).toDouble(0.0);
    e.directory = dir;
    for (const char* name : {"preview.jpg", "preview.png", "preview.webp"})
        if (QFile::exists(dir + QLatin1Char('/') + QLatin1String(name))) {
            e.preview = dir + QLatin1Char('/') + QLatin1String(name);
            break;
        }
    e.userInstalled = user;
    return e;
}

// Einträge aller Bibliotheksordner (sub = materials/environments); Benutzerordner zuletzt, gewinnt
QList<Entry> scan(const QString& sub)
{
    QStringList roots;
    QString user;
    {
        QMutexLocker l(&state().mutex);
        roots = state().paths;
        user = state().user;
    }
    QList<Entry> out;
    QHash<QString, qsizetype> index;
    auto add = [&](const QString& root, bool isUser) {
        const QDir base(root + QLatin1Char('/') + sub);
        if (!base.exists())
            return;
        for (const QString& d : base.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name)) {
            const QString dir = base.filePath(d);
            const QJsonObject m = readMeta(dir);
            if (m.isEmpty())
                continue;
            Entry e = entryFromMeta(m, dir, isUser);
            if (e.id.isEmpty())
                continue;
            if (const auto it = index.constFind(e.id); it != index.constEnd())
                out[*it] = e;
            else
                index.insert(e.id, out.size()), out << e;
        }
    };
    for (const QString& r : roots)
        add(r, false);
    if (!user.isEmpty())
        add(user, true);
    return out;
}

QString firstExisting(const QString& dir, const QStringList& names)
{
    for (const QString& n : names)
        if (QFile::exists(dir + QLatin1Char('/') + n))
            return dir + QLatin1Char('/') + n;
    return {};
}

QString addImageFile(const QString& path)
{
    if (path.isEmpty())
        return {};
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    return imagepool::add(f.readAll());
}

bool writeFile(const QString& path, const QByteArray& data)
{
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly))
        return false;
    f.write(data);
    return f.commit();
}

bool writeMeta(const QString& dir, const Entry& meta, const QString& kind)
{
    QJsonObject names{{QStringLiteral("en"), meta.name}};
    QJsonObject m{{QStringLiteral("id"), meta.id},       {QStringLiteral("names"), names},
                  {QStringLiteral("category"), meta.category}, {QStringLiteral("source"), meta.source},
                  {QStringLiteral("license"), meta.license.isEmpty() ? QStringLiteral("CC0") : meta.license},
                  {QStringLiteral("url"), meta.url},     {QStringLiteral("size_mm"), meta.size},
                  {QStringLiteral("kind"), kind}};
    return writeFile(dir + QStringLiteral("/meta.json"), QJsonDocument(m).toJson());
}

QString targetDir(const QString& sub, const QString& id, QString* error)
{
    const QString user = userDirectory();
    if (user.isEmpty()) {
        if (error)
            *error = QObject::tr("Kein Ordner für heruntergeladene Materialien.");
        return {};
    }
    const QString dir = user + QLatin1Char('/') + sub + QLatin1Char('/') + folderName(id);
    if (!QDir().mkpath(dir)) {
        if (error)
            *error = QObject::tr("Ordner %1 lässt sich nicht anlegen.").arg(dir);
        return {};
    }
    return dir;
}

// Bild als JPEG ablegen (Karten als Daten: Qualität hoch, keine Farbraumänderung)
bool storeImage(const QString& path, const QByteArray& data)
{
    QImage img = QImage::fromData(data);
    if (img.isNull())
        return false;
    QBuffer buf;
    buf.open(QIODevice::WriteOnly);
    if (!img.convertToFormat(QImage::Format_RGB888).save(&buf, "JPG", 92))
        return false;
    return writeFile(path, buf.data());
}

} // namespace

QString categoryName(const QString& c)
{
    static const QHash<QString, const char*> names = {
        {QStringLiteral("wood"), QT_TRANSLATE_NOOP("QObject", "Holz")},
        {QStringLiteral("stone"), QT_TRANSLATE_NOOP("QObject", "Stein")},
        {QStringLiteral("wall"), QT_TRANSLATE_NOOP("QObject", "Wand")},
        {QStringLiteral("floor"), QT_TRANSLATE_NOOP("QObject", "Boden")},
        {QStringLiteral("metal"), QT_TRANSLATE_NOOP("QObject", "Metall")},
        {QStringLiteral("fabric"), QT_TRANSLATE_NOOP("QObject", "Stoff und Leder")},
        {QStringLiteral("plastic"), QT_TRANSLATE_NOOP("QObject", "Kunststoff und Lack")},
        {QStringLiteral("nature"), QT_TRANSLATE_NOOP("QObject", "Natur")},
        {QStringLiteral("other"), QT_TRANSLATE_NOOP("QObject", "Sonstiges")},
        {QStringLiteral("studio"), QT_TRANSLATE_NOOP("QObject", "Studio")},
        {QStringLiteral("outdoor"), QT_TRANSLATE_NOOP("QObject", "Draussen")},
        {QStringLiteral("indoor"), QT_TRANSLATE_NOOP("QObject", "Innenraum")},
    };
    const char* n = names.value(c, nullptr);
    return n ? QObject::tr(n) : c;
}

void setSearchPaths(const QStringList& paths)
{
    QMutexLocker l(&state().mutex);
    state().paths = paths;
}

QStringList searchPaths()
{
    QMutexLocker l(&state().mutex);
    return state().paths;
}

void setLanguage(const QString& code)
{
    QMutexLocker l(&state().mutex);
    state().language = code;
}

void setUserDirectory(const QString& path)
{
    QMutexLocker l(&state().mutex);
    state().user = path;
}

QString userDirectory()
{
    QMutexLocker l(&state().mutex);
    return state().user;
}

QString folderName(const QString& id)
{
    QString s = id;
    for (QChar& c : s)
        if (!(c.isLetterOrNumber() || c == QLatin1Char('-') || c == QLatin1Char('_')))
            c = QLatin1Char('_');
    return s;
}

QList<Entry> materials()
{
    QList<Entry> out;
    for (const Proc& p : procs()) {
        Entry e;
        e.id = procId(p);
        e.name = QObject::tr(p.name);
        e.category = QLatin1String(p.category);
        e.source = QStringLiteral("TANGENTA");
        e.license = QStringLiteral("CC0");
        e.procedural = true;
        out << e;
    }
    for (const Basic& b : basics()) {
        Entry e;
        e.id = QStringLiteral("proc:") + QLatin1String(b.key);
        e.name = QObject::tr(b.name);
        e.category = QLatin1String(b.category);
        e.source = QStringLiteral("TANGENTA");
        e.license = QStringLiteral("CC0");
        e.procedural = true;
        out << e;
    }
    out << scan(QStringLiteral("materials"));
    return out;
}

QList<Entry> environments() { return scan(QStringLiteral("environments")); }

std::optional<Entry> find(const QString& id)
{
    for (const Entry& e : materials())
        if (e.id == id)
            return e;
    for (const Entry& e : environments())
        if (e.id == id)
            return e;
    return std::nullopt;
}

std::optional<Material> material(const QString& id, const Material& current, double tileSize)
{
    for (const Proc& p : procs()) {
        if (procId(p) != id)
            continue;
        Material m;
        m.color = p.c1;
        m.side = std::nullopt;
        m.gloss = p.gloss;
        m.roughness = p.rough;
        m.metal = p.metal;
        m.reflection = p.refl;
        m.transparency = id == QLatin1String("proc:wasser") ? 70.0 : 0.0;
        m.ior = id == QLatin1String("proc:wasser") ? 1.33 : 1.5;
        Q_UNUSED(current);
        m.texture.kind = p.kind;
        m.texture.mapping = p.mapping;
        m.texture.color2 = p.c2;
        m.texture.color3 = p.c3;
        m.texture.scale = tileSize > 0 ? tileSize * p.scale / 40.0 : p.scale;
        m.texture.bump = p.bump;
        return m;
    }
    for (const Basic& b : basics()) {
        if (QStringLiteral("proc:") + QLatin1String(b.key) != id)
            continue;
        Material m = Material::preset(b.preset, current);
        m.texture = Texture();
        if (id == QLatin1String("proc:kristallglas"))
            m.ior = 1.6, m.dispersion = 15, m.transparency = 100, m.roughness = 0;
        if (id == QLatin1String("proc:wachs"))
            m.color = Color(245, 232, 205), m.roughness = 45, m.gloss = 30, m.translucency = 85, m.scatterDistance = 6;
        if (id == QLatin1String("proc:jade"))
            m.color = Color(45, 125, 80), m.roughness = 10, m.gloss = 60, m.reflection = 5, m.translucency = 80, m.scatterDistance = 9;
        if (id == QLatin1String("proc:seife"))
            m.color = Color(250, 205, 220), m.roughness = 35, m.gloss = 40, m.translucency = 70, m.scatterDistance = 4;
        return m;
    }
    const std::optional<Entry> e = find(id);
    if (!e || e->directory.isEmpty())
        return std::nullopt;
    const QString dir = e->directory;
    Material m;
    m.color = Color(255, 255, 255);
    m.gloss = 60.0;
    m.roughness = 50.0; // Rauheitskarte gilt unverändert
    // Polierter Stein (Marmor, Onyx, Granit, Travertin, Terrazzo): klare Spiegelung auf der Oberfläche
    for (const char* polished : {"marble", "onyx", "granite", "travertine", "terrazzo"})
        if (id.contains(QLatin1String(polished), Qt::CaseInsensitive))
            m.reflection = 4.0;
    // Marmor, Onyx und Travertin lassen Licht ein Stück weit hinein
    for (const char* translucent : {"marble", "onyx", "travertine"})
        if (id.contains(QLatin1String(translucent), Qt::CaseInsensitive))
            m.translucency = 45.0, m.scatterDistance = 4.0;
    m.texture.kind = Texture::Kind::Image;
    m.texture.mapping = Texture::Mapping::Box;
    m.texture.scale = tileSize > 0 ? tileSize : (e->size > 0 ? e->size : 200.0);
    m.texture.image = addImageFile(firstExisting(dir, {QStringLiteral("color.jpg"), QStringLiteral("color.png")}));
    if (m.texture.image.isEmpty())
        return std::nullopt;
    m.texture.normalMap = addImageFile(firstExisting(dir, {QStringLiteral("normal.jpg"), QStringLiteral("normal.png")}));
    m.texture.roughnessMap = addImageFile(firstExisting(dir, {QStringLiteral("roughness.jpg"), QStringLiteral("roughness.png")}));
    m.texture.metalMap = addImageFile(firstExisting(dir, {QStringLiteral("metalness.jpg"), QStringLiteral("metalness.png")}));
    if (!m.texture.metalMap.isEmpty())
        m.metal = 100.0;
    return m;
}

QString environment(const QString& id)
{
    for (const Entry& e : environments()) {
        if (e.id != id)
            continue;
        QFile f(firstExisting(e.directory, {QStringLiteral("environment.hdr")}));
        if (!f.open(QIODevice::ReadOnly))
            return {};
        return hdrpool::add(f.readAll());
    }
    return {};
}

bool installMaterial(const Entry& meta, const QHash<QString, QByteArray>& maps, const QByteArray& preview, QString* error)
{
    if (!maps.contains(QStringLiteral("color"))) {
        if (error)
            *error = QObject::tr("Die Farbkarte fehlt.");
        return false;
    }
    const QString dir = targetDir(QStringLiteral("materials"), meta.id, error);
    if (dir.isEmpty())
        return false;
    for (auto it = maps.begin(); it != maps.end(); ++it)
        if (!storeImage(dir + QLatin1Char('/') + it.key() + QStringLiteral(".jpg"), it.value())) {
            if (error)
                *error = QObject::tr("Karte %1 lässt sich nicht lesen.").arg(it.key());
            return false;
        }
    if (!preview.isEmpty())
        storeImage(dir + QStringLiteral("/preview.jpg"), preview);
    return writeMeta(dir, meta, QStringLiteral("material"));
}

bool installAmbientCgZip(const Entry& meta, const QByteArray& zip, const QByteArray& preview, QString* error)
{
    mz_zip_archive a;
    mz_zip_zero_struct(&a);
    if (!mz_zip_reader_init_mem(&a, zip.constData(), size_t(zip.size()), 0)) {
        if (error)
            *error = QObject::tr("Das heruntergeladene Archiv ist beschädigt.");
        return false;
    }
    QHash<QString, QByteArray> maps;
    const mz_uint count = mz_zip_reader_get_num_files(&a);
    for (mz_uint i = 0; i < count; ++i) {
        mz_zip_archive_file_stat st;
        if (!mz_zip_reader_file_stat(&a, i, &st) || st.m_is_directory)
            continue;
        const QString name = QString::fromUtf8(st.m_filename);
        QString key;
        if (name.contains(QLatin1String("_Color.")))
            key = QStringLiteral("color");
        else if (name.contains(QLatin1String("_NormalGL.")))
            key = QStringLiteral("normal");
        else if (name.contains(QLatin1String("_Roughness.")))
            key = QStringLiteral("roughness");
        else if (name.contains(QLatin1String("_Metalness.")))
            key = QStringLiteral("metalness");
        if (key.isEmpty())
            continue;
        size_t size = 0;
        void* data = mz_zip_reader_extract_to_heap(&a, i, &size, 0);
        if (data) {
            maps.insert(key, QByteArray(static_cast<const char*>(data), qsizetype(size)));
            mz_free(data);
        }
    }
    mz_zip_reader_end(&a);
    return installMaterial(meta, maps, preview, error);
}

bool installEnvironment(const Entry& meta, const QByteArray& hdr, const QByteArray& preview, QString* error)
{
    if (parseHdr(hdr, error).isNull())
        return false;
    const QString dir = targetDir(QStringLiteral("environments"), meta.id, error);
    if (dir.isEmpty())
        return false;
    if (!writeFile(dir + QStringLiteral("/environment.hdr"), hdr)) {
        if (error)
            *error = QObject::tr("Die Umgebung lässt sich nicht speichern.");
        return false;
    }
    if (!preview.isEmpty())
        storeImage(dir + QStringLiteral("/preview.jpg"), preview);
    return writeMeta(dir, meta, QStringLiteral("environment"));
}

bool remove(const QString& id)
{
    const QString user = userDirectory();
    if (user.isEmpty())
        return false;
    bool any = false;
    for (const char* sub : {"materials", "environments"}) {
        QDir d(user + QLatin1Char('/') + QLatin1String(sub) + QLatin1Char('/') + folderName(id));
        if (d.exists())
            any |= d.removeRecursively();
    }
    return any;
}

} // namespace vek::d3::library
