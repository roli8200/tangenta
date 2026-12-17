// «Einfach» › Elemente › Grafiken: Datenpaket mit Fluent Emoji (MIT), OpenMoji (CC BY-SA 4.0) und Simple Icons (CC0),
// deutsche Stichwörter und Themen (resources/elements/graphics-keywords.txt), Einfügen als Vektorobjekte (SVG-Import)
// und «Farben ändern» für mehrfarbige Gruppen
#include "SimpleGraphics.h"
#include "ResourcePacks.h"
#include "StartupTrace.h"

#include "CurveObject.h"
#include "Editor.h"
#include "GroupObject.h"
#include "Language.h"
#include "Serialization.h"
#include "SuperClipObject.h"
#include "SimpleColorPopup.h"
#include "SimpleSidebar.h"
#include "SvgImport.h"
#include "TextObject.h"
#include "Theme.h"
#include "Transaction.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFrame>
#include <QFile>
#include <QFileInfo>
#include <QGridLayout>
#include <QHash>
#include <QLabel>
#include <QLocale>
#include <QPainter>
#include <QScreen>
#include <QSet>
#include <QToolButton>
#include <QVBoxLayout>
#include <QtEndian>

#include <algorithm>
#include <array>
#include <cmath>

#ifndef VEK_GRAPHICS_SOURCE
#define VEK_GRAPHICS_SOURCE ""
#endif

namespace vek::simple::graphics {

namespace {

constexpr int kBlockCache = 8; // zuletzt entpackte Blöcke

// Themen der Seite «Grafiken» (Reihenfolge der Seite). subgroups: Unicode-Untergruppen bzw. «Gruppe/Untergruppe» der
// Extras; dazu die Mitglieder aus der Stichwortdatei («=Thema|…»)
struct SetSpec {
    const char* id;
    const char* name;
    const char* english;
    const char* subgroups;
};

const SetSpec kSets[] = {
    {"logos", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Logos und Social Media"), "logos social media brands brand marke", "extras-openmoji/brand"},
    {"smileys", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Smileys"), "smileys smiley emoji faces",
     "face-smiling face-affection face-tongue face-hand face-neutral-skeptical face-sleepy face-unwell face-hat face-glasses face-concerned "
     "face-negative face-costume cat-face monkey-face extras-openmoji/smileys-emotion"},
    {"hearts", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Herzen und Gefühle"), "hearts love emotions", "heart emotion"},
    {"people", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Menschen und Gesten"), "people hands gestures persons",
     "hand-fingers-open hand-fingers-partial hand-single-finger hand-fingers-closed hands hand-prop body-parts person person-gesture "
     "person-role person-fantasy person-activity person-resting family person-symbol extras-openmoji/people extras-openmoji/interaction"},
    {"animals", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tiere"), "animals",
     "animal-mammal animal-bird animal-amphibian animal-reptile animal-marine animal-bug extras-openmoji/animals-nature"},
    {"nature", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Natur und Pflanzen"), "nature plants flowers landscape",
     "plant-flower plant-other place-geographic extras-openmoji/gardening extras-openmoji/climate-environment"},
    {"weather", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wetter und Himmel"), "weather sky", "sky-weather"},
    {"food", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Essen"), "food",
     "food-fruit food-vegetable food-prepared food-asian food-sweet extras-openmoji/food-drink extras-unicode/food-drink"},
    {"drinks", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Getränke und Geschirr"), "drinks dishware", "drink dishware"},
    {"celebration", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Feste und Feiern"), "party celebration birthday wedding", "event award-medal"},
    {"christmas", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Weihnachten und Winter"), "christmas winter", ""},
    {"easter", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ostern und Frühling"), "easter spring", ""},
    {"carnival", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fasnacht und Party"), "carnival party costume", ""},
    {"swiss", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schweiz und 1. August"), "switzerland swiss national day", ""},
    {"school", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schule und Lernen"), "school education learning", ""},
    {"sport", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sport und Spiel"), "sport games", "sport game person-sport"},
    {"travel", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Reisen und Orte"), "travel places buildings",
     "place-map place-building place-religious place-other hotel extras-openmoji/travel-places"},
    {"vehicles", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fahrzeuge und Verkehr"), "vehicles transport traffic",
     "transport-ground transport-water transport-air transport-sign"},
    {"music", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Musik und Kunst"), "music art", "music musical-instrument arts-crafts sound"},
    {"office", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Büro und Geld"), "office business money", "office book-paper writing mail money phone computer"},
    {"tech", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Technik und Werkzeug"), "technology tools science",
     "light-video science tool lock extras-openmoji/technology extras-openmoji/ui-element"},
    {"home", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Haushalt und Kleidung"), "household home clothing fashion",
     "household clothing other-object time extras-openmoji/objects"},
    {"health", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gesundheit und Notfall"), "health medical emergency",
     "medical extras-openmoji/healthcare extras-openmoji/emergency"},
    {"symbols", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Symbole und Zeichen"), "symbols signs",
     "arrow av-symbol religion zodiac gender math punctuation currency other-symbol keycap alphanum geometric warning "
     "extras-openmoji/symbol-other extras-openmoji/symbols extras-openmoji/queer-symbols extras-unicode/symbol-other "
     "extras-unicode/regional-indicator"},
    {"flags", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flaggen"), "flags", "flag country-flag subdivision-flag extras-openmoji/flags extras-unicode/subdivision-flag"},
};

// Social Media und bekannte Marken zuerst (Slugs von Simple Icons; fehlende werden übergangen)
const char* const kSocial[] = {"instagram", "facebook", "whatsapp", "youtube", "tiktok", "x", "threads", "telegram", "signal",
                               "messenger", "snapchat", "pinterest", "linkedin", "bluesky", "mastodon", "discord", "reddit", "tumblr",
                               "twitch", "vimeo", "spotify", "soundcloud", "applemusic", "wechat", "line", "viber", "medium", "substack",
                               "patreon", "kofi", "github", "gitlab", "google", "gmail", "googlemaps", "apple", "android", "paypal", "twint",
                               "strava", "komoot", "tripadvisor", "airbnb", "bookingdotcom", "netflix", "zoom", "dropbox", "wikipedia",
                               "wordpress", "shopify", "etsy", "ebay", "amazon"};

struct Library {
    QString path;
    QList<Graphic> graphics;
    QList<Source> sources;
    QList<std::pair<qint64, quint32>> blocks; // Versatz in der Datei, Länge komprimiert
    QHash<QString, int> ids;                  // «fc-1F600»
    QHash<QString, int> byName;               // «fc:grinning face», «si:github»
    QList<Set> sets;
    QHash<int, QList<int>> setsOf;            // Grafik -> Themen (Indizes in sets)
    QList<int> overview;
    QList<std::pair<int, QByteArray>> cache;  // entpackte Blöcke
};

struct Words {
    QHash<QString, QStringList> names;        // englischer Name (klein) -> deutscher Name, Suchwörter
    QHash<QString, int> order;                // englischer Name (klein) -> Reihenfolge in der Datei
    QHash<QString, QString> categories;       // Untergruppe -> deutsche Wörter
    QHash<QString, QStringList> members;      // Thema -> englische Namen bzw. Slugs (klein)
    QHash<QString, QStringList> showcase;     // Thema -> «fc:name»
};

const Words& words()
{
    static const Words w = [] {
        Words out;
        resourcepacks::ensure(QStringLiteral("data/elements.rcc"));
        QFile f(QStringLiteral(":/elements/graphics-keywords.txt"));
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
            return out;
        while (!f.atEnd()) {
            const QString line = QString::fromUtf8(f.readLine()).trimmed();
            if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
                continue;
            const int bar = int(line.indexOf(QLatin1Char('|')));
            if (bar <= 0)
                continue;
            const QString key = line.left(bar).trimmed();
            const QString value = line.mid(bar + 1).trimmed();
            auto list = [&value](QChar sep) {
                QStringList l;
                for (const QString& part : value.split(sep, Qt::SkipEmptyParts))
                    if (const QString t = part.trimmed(); !t.isEmpty())
                        l << t;
                return l;
            };
            if (key.startsWith(QLatin1Char('@'))) {
                out.categories.insert(key.mid(1), list(QLatin1Char(',')).join(QLatin1Char(' ')));
            } else if (key.startsWith(QLatin1Char('='))) {
                QStringList l = list(QLatin1Char(';'));
                for (QString& s : l)
                    s = s.toLower();
                out.members.insert(key.mid(1), l);
            } else if (key.startsWith(QLatin1Char('!'))) {
                out.showcase.insert(key.mid(1), list(QLatin1Char(';')));
            } else {
                out.names.insert(key.toLower(), list(QLatin1Char(',')));
                out.order.insert(key.toLower(), int(out.order.size()));
            }
        }
        return out;
    }();
    return w;
}

QString findPack()
{
    if (qEnvironmentVariableIsSet("TANGENTA_GRAPHICS_PACK")) {
        const QString file = qEnvironmentVariable("TANGENTA_GRAPHICS_PACK");
        return QFileInfo(file).isFile() ? file : QString();
    }
    QStringList candidates;
    if (QCoreApplication::instance()) {
        const QString app = QCoreApplication::applicationDirPath();
        candidates << app + QStringLiteral("/graphics") << app + QStringLiteral("/../share/tangenta/graphics")
                   << app + QStringLiteral("/../Resources/graphics");
    }
    if (const QString source = QStringLiteral(VEK_GRAPHICS_SOURCE); !source.isEmpty())
        candidates << source;
    for (const QString& dir : std::as_const(candidates)) {
        const QString file = QDir(dir).filePath(QStringLiteral("graphics.pack"));
        if (QFileInfo(file).isFile())
            return QDir::cleanPath(file);
    }
    return {};
}

std::optional<Collection> collectionOf(const QString& key)
{
    if (key == QLatin1String("fc"))
        return Collection::FluentColor;
    if (key == QLatin1String("ff"))
        return Collection::FluentFlat;
    if (key == QLatin1String("om"))
        return Collection::OpenMoji;
    if (key == QLatin1String("si"))
        return Collection::SimpleIcons;
    return std::nullopt;
}

// Inhaltsverzeichnis des Pakets lesen; false = kein gültiges Paket
bool readIndex(Library& lib)
{
    QFile f(lib.path);
    if (!f.open(QIODevice::ReadOnly))
        return false;
    const QByteArray head = f.read(16);
    if (head.size() != 16 || !head.startsWith("TGFXPACK"))
        return false;
    const quint32 version = qFromBigEndian<quint32>(head.constData() + 8);
    const quint32 size = qFromBigEndian<quint32>(head.constData() + 12);
    if (version != 1 || size < 8 || qint64(size) > f.size())
        return false;
    const QByteArray text = qUncompress(f.read(size));
    if (text.isEmpty() || !text.startsWith("#TGFX"))
        return false;
    qsizetype start = 0;
    while (start < text.size()) {
        qsizetype end = text.indexOf('\n', start);
        if (end < 0)
            end = text.size();
        const QByteArray line = text.mid(start, end - start);
        start = end + 1;
        if (line.isEmpty() || line.startsWith('#'))
            continue;
        const QList<QByteArray> cols = line.split('\t');
        if (cols[0] == "B" && cols.size() >= 3) {
            lib.blocks.append({16 + qint64(size) + cols[1].toLongLong(), cols[2].toUInt()}); // ab dem Ende des Verzeichnisses
        } else if (cols[0] == "S" && cols.size() >= 6) {
            lib.sources.append({QString::fromUtf8(cols[1]), QString::fromUtf8(cols[2]), QString::fromUtf8(cols[3]), QString::fromUtf8(cols[4]),
                                QString::fromUtf8(cols[5])});
        } else if (cols[0] == "E" && cols.size() >= 12) {
            const std::optional<Collection> c = collectionOf(QString::fromLatin1(cols[1]));
            if (!c)
                continue;
            Graphic g;
            g.collection = *c;
            g.key = QString::fromUtf8(cols[2]);
            g.block = cols[3].toInt();
            g.offset = cols[4].toUInt();
            g.length = cols[5].toUInt();
            g.order = cols[6].toInt();
            g.group = QString::fromUtf8(cols[7]);
            g.subgroup = QString::fromUtf8(cols[8]);
            g.name = QString::fromUtf8(cols[9]);
            g.tags = QString::fromUtf8(cols[10]);
            const QList<QByteArray> extra = cols[11].split(' ');
            if (g.collection == Collection::SimpleIcons) {
                g.brand = Color::fromHex(QLatin1Char('#') + QString::fromLatin1(extra.value(0)));
                g.license = QString::fromLatin1(extra.value(1));
            }
            lib.graphics << g;
        }
    }
    // Blöcke müssen in der Datei liegen (Grösse einmal: auf einem Netzlaufwerk kostet jede Abfrage)
    const qint64 fileSize = f.size();
    for (const auto& [offset, length] : std::as_const(lib.blocks))
        if (offset < 16 || offset + qint64(length) > fileSize)
            return false;
    return !lib.graphics.isEmpty();
}

void buildSets(Library& lib)
{
    const Words& w = words();
    for (int i = 0; i < lib.graphics.size(); ++i) {
        const Graphic& g = lib.graphics[i];
        const QString coll = collectionKey(g.collection);
        lib.ids.insert(coll + QLatin1Char('-') + g.key, i);
        lib.byName.insert(coll + QLatin1Char(':') + (g.collection == Collection::SimpleIcons ? g.key : g.name.toLower()), i);
    }
    // Untergruppe -> Themen
    QHash<QString, QList<int>> bySubgroup;
    for (int s = 0; s < int(std::size(kSets)); ++s)
        for (const QString& token : QString::fromLatin1(kSets[s].subgroups).split(QLatin1Char(' '), Qt::SkipEmptyParts))
            bySubgroup[token] << s;
    QHash<QString, QList<int>> byMember; // englischer Name (klein) -> Themen
    for (int s = 0; s < int(std::size(kSets)); ++s)
        for (const QString& m : w.members.value(QString::fromLatin1(kSets[s].id)))
            byMember[m] << s;
    QList<QList<int>> members(int(std::size(kSets)));
    const int logos = 0;
    for (int i = 0; i < lib.graphics.size(); ++i) {
        const Graphic& g = lib.graphics[i];
        QList<int> in;
        if (g.collection == Collection::SimpleIcons)
            in << logos;
        for (int s : bySubgroup.value(g.subgroup))
            if (!in.contains(s))
                in << s;
        for (int s : bySubgroup.value(g.group + QLatin1Char('/') + g.subgroup))
            if (!in.contains(s))
                in << s;
        if (g.collection != Collection::SimpleIcons)
            for (int s : byMember.value(g.name.toLower()))
                if (!in.contains(s))
                    in << s;
        for (int s : std::as_const(in))
            members[s] << i;
    }
    for (int s = 0; s < int(std::size(kSets)); ++s) {
        QList<int> items = members[s];
        const bool isLogos = s == logos;
        // Reihenfolge: Plastisch, Gezeichnet, Flach je in Unicode-Reihenfolge; Logos: Social Media, dann A–Z
        auto rank = [](Collection c) {
            switch (c) {
            case Collection::FluentColor: return 0;
            case Collection::OpenMoji: return 1;
            case Collection::FluentFlat: return 2;
            case Collection::SimpleIcons: return 3;
            }
            return 4;
        };
        QHash<QString, int> social;
        for (int k = 0; k < int(std::size(kSocial)); ++k)
            social.insert(QString::fromLatin1(kSocial[k]), k);
        std::stable_sort(items.begin(), items.end(), [&](int a, int b) {
            const Graphic& ga = lib.graphics[a];
            const Graphic& gb = lib.graphics[b];
            if (isLogos) {
                const int sa = ga.collection == Collection::SimpleIcons ? social.value(ga.key, 1000) : 2000;
                const int sb = gb.collection == Collection::SimpleIcons ? social.value(gb.key, 1000) : 2000;
                if (sa != sb)
                    return sa < sb;
                return QString::compare(ga.name, gb.name, Qt::CaseInsensitive) < 0;
            }
            if (rank(ga.collection) != rank(gb.collection))
                return rank(ga.collection) < rank(gb.collection);
            return ga.order < gb.order;
        });
        if (items.isEmpty())
            continue;
        Set set;
        set.id = QString::fromLatin1(kSets[s].id);
        set.name = SimpleSidebar::tr(kSets[s].name);
        set.english = QString::fromLatin1(kSets[s].english);
        set.items = items;
        set.logos = isLogos;
        for (const QString& entry : w.showcase.value(set.id)) {
            const int i = lib.byName.value(entry.section(QLatin1Char(':'), 0, 0) + QLatin1Char(':')
                                               + entry.section(QLatin1Char(':'), 1).trimmed().toLower(),
                                           -1);
            if (i >= 0 && !set.showcase.contains(i))
                set.showcase << i;
        }
        // Ohne Schaufenster: abwechselnd aus den Sammlungen
        for (int k = 0; set.showcase.size() < 4 && k < items.size(); ++k) {
            const int i = items[(k * 37) % items.size()];
            if (!set.showcase.contains(i))
                set.showcase << i;
        }
        const int index = int(lib.sets.size());
        for (int i : std::as_const(items))
            lib.setsOf[i] << index;
        lib.sets << set;
    }
    for (const QString& entry : w.showcase.value(QStringLiteral("overview"))) {
        const int i = lib.byName.value(entry.section(QLatin1Char(':'), 0, 0) + QLatin1Char(':')
                                           + entry.section(QLatin1Char(':'), 1).trimmed().toLower(),
                                       -1);
        if (i >= 0)
            lib.overview << i;
    }
    for (const Set& s : std::as_const(lib.sets))
        for (int i : s.showcase)
            if (lib.overview.size() < 8 && !lib.overview.contains(i))
                lib.overview << i;
}

Library load()
{
    startuptrace::Scope startupTrace("graphics.pack: Index lesen");
    Library lib;
    lib.path = findPack();
    if (lib.path.isEmpty() || !readIndex(lib)) {
        Library empty;
        empty.path.clear();
        return empty;
    }
    buildSets(lib);
    return lib;
}

std::unique_ptr<Library>& holder()
{
    static std::unique_ptr<Library> lib;
    return lib;
}

Library& lib()
{
    std::unique_ptr<Library>& l = holder();
    if (!l)
        l = std::make_unique<Library>(load());
    return *l;
}

QByteArray block(int index)
{
    Library& l = lib();
    if (index < 0 || index >= l.blocks.size())
        return {};
    for (int k = 0; k < l.cache.size(); ++k)
        if (l.cache[k].first == index) {
            if (k > 0)
                l.cache.move(k, 0);
            return l.cache.first().second;
        }
    QFile f(l.path);
    if (!f.open(QIODevice::ReadOnly) || !f.seek(l.blocks[index].first))
        return {};
    const QByteArray data = qUncompress(f.read(l.blocks[index].second));
    if (data.isEmpty())
        return {};
    l.cache.prepend({index, data});
    while (l.cache.size() > kBlockCache)
        l.cache.removeLast();
    return data;
}

bool germanUi()
{
    // Die Sprache der Oberfläche steht in den Einstellungen (teuer): für tausende Namen kurz merken
    static QElapsedTimer age;
    static bool german = false;
    if (!age.isValid() || age.elapsed() > 2000) {
        german = uiLocale().language() == QLocale::German;
        age.start();
    }
    return german;
}

QString capitalized(QString s)
{
    if (!s.isEmpty())
        s[0] = s[0].toUpper();
    return s;
}

// --- Farben: CIE Lab (D65) -------------------------------------------------------------------------------------------

struct Lab {
    double L = 0, a = 0, b = 0;
};

double toLinear(double c)
{
    c /= 255.0;
    return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
}

double fromLinear(double c)
{
    const double v = c <= 0.0031308 ? 12.92 * c : 1.055 * std::pow(c, 1.0 / 2.4) - 0.055;
    return std::clamp(v * 255.0, 0.0, 255.0);
}

Lab toLab(const Color& c)
{
    const double r = toLinear(c.r), g = toLinear(c.g), b = toLinear(c.b);
    double x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.95047;
    double y = 0.2126 * r + 0.7152 * g + 0.0722 * b;
    double z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.08883;
    auto f = [](double t) { return t > 0.008856 ? std::cbrt(t) : 7.787 * t + 16.0 / 116.0; };
    x = f(x);
    y = f(y);
    z = f(z);
    return {116.0 * y - 16.0, 500.0 * (x - y), 200.0 * (y - z)};
}

Color fromLab(const Lab& lab, std::uint8_t alpha)
{
    const double y = (lab.L + 16.0) / 116.0;
    const double x = lab.a / 500.0 + y;
    const double z = y - lab.b / 200.0;
    auto f = [](double t) { return t * t * t > 0.008856 ? t * t * t : (t - 16.0 / 116.0) / 7.787; };
    const double X = f(x) * 0.95047, Y = f(y), Z = f(z) * 1.08883;
    const double r = 3.2406 * X - 1.5372 * Y - 0.4986 * Z;
    const double g = -0.9689 * X + 1.8758 * Y + 0.0415 * Z;
    const double b = 0.0557 * X - 0.2040 * Y + 1.0570 * Z;
    return Color(std::uint8_t(std::lround(fromLinear(r))), std::uint8_t(std::lround(fromLinear(g))), std::uint8_t(std::lround(fromLinear(b))), alpha);
}

// Abstand zweier Farben für das Zusammenfassen: Helligkeit zählt halb (Schattierungen einer Farbe gehören zusammen)
double distance(const Lab& p, const Lab& q)
{
    const double dl = (p.L - q.L) * 0.5;
    return std::sqrt(dl * dl + (p.a - q.a) * (p.a - q.a) + (p.b - q.b) * (p.b - q.b));
}

constexpr double kSameColor = 16.0;

double luminance(const Color& c)
{
    return 0.2126 * toLinear(c.r) + 0.7152 * toLinear(c.g) + 0.0722 * toLinear(c.b);
}

// Farben einer Grafik mit Gewicht (Fläche bzw. Konturlänge)
struct Sample {
    Color color;
    double weight;
};

// Gruppen und SuperClips (Beschneidungspfade des SVG-Imports) durchlaufen; ein ausgeblendeter Rahmen zählt nicht
bool hiddenFrame(const DrawObject& parent, int index)
{
    const auto* clip = node_cast<SuperClipObject>(&parent);
    return clip && index == 0 && clip->frameHidden();
}

void collect(const DrawObject& o, QList<Sample>& out)
{
    if (o.childCount() > 0) {
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* child = node_cast<DrawObject>(o.child(i)); child && !hiddenFrame(o, i))
                collect(*child, out);
        return;
    }
    const QRectF b = o.boundingRect();
    const double area = std::max(1e-4, b.width() * b.height());
    const Style& s = o.style();
    auto add = [&out](const Color& c, double weight) {
        if (c.a >= 40)
            out << Sample{c, weight};
    };
    if (s.fill.type == Fill::Type::Solid)
        add(s.fill.color, area);
    else if (s.fill.isGradient())
        for (const GradientStop& st : s.fill.stops)
            add(st.color, area / std::max<qsizetype>(1, s.fill.stops.size()));
    if (s.stroke && s.strokeWidth > 0)
        add(*s.stroke, (b.width() + b.height()) * 2.0 * s.strokeWidth);
    if (const auto* text = node_cast<TextObject>(&o))
        for (const TextParagraph& p : text->paragraphs())
            for (const TextRun& r : p.runs)
                if (r.format.color)
                    add(*r.format.color, area / 4.0);
}

struct Cluster {
    Color color; // schwerste Farbe
    Lab lab;
    double weight = 0;
};

QList<Cluster> clusters(const DrawObject& o)
{
    QList<Sample> samples;
    collect(o, samples);
    std::stable_sort(samples.begin(), samples.end(), [](const Sample& a, const Sample& b) { return a.weight > b.weight; });
    QList<Cluster> out;
    for (const Sample& s : std::as_const(samples)) {
        const Lab lab = toLab(s.color);
        bool placed = false;
        for (Cluster& c : out)
            if (distance(c.lab, lab) < kSameColor) {
                c.weight += s.weight;
                placed = true;
                break;
            }
        if (!placed)
            out << Cluster{Color(s.color.r, s.color.g, s.color.b), lab, s.weight};
    }
    std::stable_sort(out.begin(), out.end(), [](const Cluster& a, const Cluster& b) { return a.weight > b.weight; });
    return out;
}

// Gehört c zur Hauptfarbe from (gleiche Zuordnung wie clusters: die erste passende in der Reihenfolge des Aufbaus)?
int clusterOf(const QList<Cluster>& all, const Lab& lab)
{
    // Aufbaureihenfolge war nach Gewicht der ersten Farbe; hier genügt die nächstgelegene unter den passenden
    int best = -1;
    double bestDistance = kSameColor;
    for (int k = 0; k < all.size(); ++k) {
        const double d = distance(all[k].lab, lab);
        if (d < bestDistance) {
            bestDistance = d;
            best = k;
        }
    }
    return best;
}

Color shifted(const Color& c, const Lab& from, const Lab& to)
{
    const Lab l = toLab(c);
    Lab out{std::clamp(to.L + (l.L - from.L), 0.0, 100.0), to.a + (l.a - from.a), to.b + (l.b - from.b)};
    return fromLab(out, c.a);
}

void recolorTree(DrawObject& o, const QList<Cluster>& all, int target, const Lab& from, const Lab& to, bool& changed)
{
    if (o.childCount() > 0) {
        for (int i = 0; i < o.childCount(); ++i)
            if (auto* child = dynamic_cast<DrawObject*>(o.child(i)); child && !hiddenFrame(o, i))
                recolorTree(*child, all, target, from, to, changed);
        return;
    }
    Style s = o.style();
    bool any = false;
    auto map = [&](Color& c) {
        if (c.a < 40 || clusterOf(all, toLab(c)) != target)
            return;
        const Color n = shifted(c, from, to);
        if (!(n == c)) {
            c = n;
            any = true;
        }
    };
    if (s.fill.type == Fill::Type::Solid)
        map(s.fill.color);
    else if (s.fill.isGradient())
        for (GradientStop& st : s.fill.stops)
            map(st.color);
    if (s.stroke)
        map(*s.stroke);
    if (any) {
        o.setStyle(s);
        changed = true;
    }
    if (auto* text = dynamic_cast<TextObject*>(&o)) {
        QList<TextParagraph> paragraphs = text->paragraphs();
        bool runs = false;
        for (TextParagraph& p : paragraphs)
            for (TextRun& r : p.runs)
                if (r.format.color) {
                    Color c = *r.format.color;
                    const Color before = c;
                    map(c);
                    if (!(c == before)) {
                        r.format.color = c;
                        runs = true;
                    }
                }
        if (runs) {
            text->setParagraphs(paragraphs);
            changed = true;
        }
    }
}

void forLeaves(DrawObject& o, const std::function<void(DrawObject&)>& fn)
{
    if (o.childCount() > 0) {
        for (int i = 0; i < o.childCount(); ++i)
            if (auto* child = dynamic_cast<DrawObject*>(o.child(i)))
                forLeaves(*child, fn);
        return;
    }
    fn(o);
}

QIcon colorsIcon(const QList<Color>& colors, qreal dpr)
{
    const int w = 26, h = 16;
    QPixmap pm(QSize(int(w * dpr), int(h * dpr)));
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const int n = std::min<int>(4, int(colors.size()));
    p.setPen(QPen(theme::color(theme::Ui::Bar), 1.2));
    for (int k = n - 1; k >= 0; --k) {
        p.setBrush(colors[k].toQColor());
        p.drawEllipse(QRectF(1 + k * 6.0, 2.0, 12.0, 12.0));
    }
    if (n == 0) {
        p.setPen(QPen(theme::color(theme::Ui::MutedText), 1));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QRectF(1, 2, 12, 12));
    }
    return QIcon(pm);
}

const GroupObject* selectedGroup(const Editor& editor)
{
    const QList<const DrawObject*> objects = editor.selectedObjects();
    if (objects.size() != 1)
        return nullptr;
    const auto* group = node_cast<GroupObject>(objects.first());
    return group && !group->accent() ? group : nullptr;
}

// Aufklapper «Farben der Grafik»: je Hauptfarbe ein Feld; Klick wählt die neue Farbe
class ColorsPopup final : public QFrame {
public:
    ColorsPopup(Editor& editor, std::function<void()> changed, QWidget* parent)
        : QFrame(parent, Qt::Popup)
        , m_editor(editor)
        , m_changed(std::move(changed))
    {
        setObjectName(QStringLiteral("simpleGraphicColors"));
        setAttribute(Qt::WA_DeleteOnClose);
        setFrameShape(QFrame::StyledPanel);
        static const QString kSheet = QStringLiteral(R"(
            QFrame#simpleGraphicColors { background: @menu; border: 1px solid @menuBorder; border-radius: 6px; }
            QFrame#simpleGraphicColors QLabel#graphicColorsHint { color: @mutedText; }
            QFrame#simpleGraphicColors QToolButton { border: 1px solid transparent; border-radius: 6px; padding: 2px; background: transparent; }
            QFrame#simpleGraphicColors QToolButton:hover { border-color: @accent; background: @hover; }
        )");
        theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });
        auto* box = new QVBoxLayout(this);
        box->setContentsMargins(12, 10, 12, 12);
        box->setSpacing(6);
        auto* title = new QLabel(SimpleSidebar::tr("Farben der Grafik"), this);
        QFont f = title->font();
        f.setWeight(QFont::DemiBold);
        title->setFont(f);
        box->addWidget(title);
        m_grid = new QGridLayout;
        m_grid->setSpacing(4);
        box->addLayout(m_grid);
        auto* hint = new QLabel(SimpleSidebar::tr("Eine Farbe anklicken und ersetzen."), this);
        hint->setObjectName(QStringLiteral("graphicColorsHint"));
        box->addWidget(hint);
        fill();
    }

    void popupAt(QWidget* anchor)
    {
        adjustSize();
        QPoint pos = anchor->mapToGlobal(QPoint(0, anchor->height() + 2));
        if (const QScreen* screen = anchor->screen()) {
            const QRect avail = screen->availableGeometry();
            if (pos.y() + height() > avail.bottom())
                pos.setY(anchor->mapToGlobal(QPoint(0, 0)).y() - height() - 2);
            pos.setX(std::clamp(pos.x(), avail.left(), std::max(avail.left(), avail.right() - width())));
        }
        move(pos);
        show();
    }

private:
    void fill()
    {
        while (QLayoutItem* item = m_grid->takeAt(0)) {
            if (QWidget* w = item->widget())
                w->deleteLater();
            delete item;
        }
        const GroupObject* group = selectedGroup(m_editor);
        const QList<Color> colors = group ? mainColors(*group) : QList<Color>();
        for (int k = 0; k < colors.size(); ++k) {
            const Color c = colors[k];
            auto* b = new QToolButton(this);
            b->setObjectName(QStringLiteral("graphicColorSwatch"));
            b->setProperty("color", c.toHex());
            QPixmap pm(QSize(30, 30) * devicePixelRatioF());
            pm.setDevicePixelRatio(devicePixelRatioF());
            pm.fill(Qt::transparent);
            {
                QPainter p(&pm);
                p.setRenderHint(QPainter::Antialiasing);
                p.setPen(QPen(QColor(0, 0, 0, 70), 1));
                p.setBrush(c.toQColor());
                p.drawEllipse(QRectF(1.5, 1.5, 27, 27));
            }
            b->setIcon(QIcon(pm));
            b->setIconSize(QSize(30, 30));
            b->setFixedSize(38, 38);
            b->setToolTip(SimpleSidebar::tr("%1 ersetzen").arg(c.toHex().toUpper()));
            b->setAccessibleName(c.toHex());
            b->setCursor(Qt::PointingHandCursor);
            connect(b, &QToolButton::clicked, this, [this, b, c] {
                auto* chooser = new SimpleColorPopup(m_editor, SimpleSidebar::tr("Neue Farbe"), false, b);
                connect(chooser, &SimpleColorPopup::colorChosen, this, [this, c](std::optional<Color> to, const QString&) {
                    if (!to)
                        return;
                    apply(c, *to);
                });
                chooser->popup(b);
            });
            m_grid->addWidget(b, k / 4, k % 4);
        }
        adjustSize();
    }

    void apply(const Color& from, const Color& to)
    {
        const GroupObject* group = selectedGroup(m_editor);
        if (!group || m_editor.isLocked(group->id()))
            return;
        Transaction tx(m_editor.document(), SimpleSidebar::tr("Farben ändern"));
        tx.modifySubtree<DrawObject>(group->id(), [&](DrawObject& o) { recolor(o, from, to); });
        tx.commit();
        if (m_changed)
            m_changed();
        fill();
    }

    Editor& m_editor;
    std::function<void()> m_changed;
    QGridLayout* m_grid = nullptr;
};

} // namespace

// --- Paket ----------------------------------------------------------------------------------------------------------

QString packPath()
{
    return lib().path;
}

bool available()
{
    return !lib().graphics.isEmpty();
}

void reload()
{
    holder().reset();
}

const QList<Graphic>& all()
{
    return lib().graphics;
}

const QList<Source>& sources()
{
    return lib().sources;
}

QByteArray svg(int index)
{
    const QList<Graphic>& g = all();
    if (index < 0 || index >= g.size())
        return {};
    const QByteArray data = block(g[index].block);
    if (qsizetype(g[index].offset) + qsizetype(g[index].length) > data.size())
        return {};
    return data.mid(g[index].offset, g[index].length);
}

QString collectionKey(Collection c)
{
    switch (c) {
    case Collection::FluentColor: return QStringLiteral("fc");
    case Collection::FluentFlat: return QStringLiteral("ff");
    case Collection::OpenMoji: return QStringLiteral("om");
    case Collection::SimpleIcons: return QStringLiteral("si");
    }
    return {};
}

QString collectionName(Collection c)
{
    switch (c) {
    case Collection::FluentColor: return SimpleSidebar::tr("Plastisch");
    case Collection::FluentFlat: return SimpleSidebar::tr("Flach");
    case Collection::OpenMoji: return SimpleSidebar::tr("Gezeichnet");
    case Collection::SimpleIcons: return SimpleSidebar::tr("Logos");
    }
    return {};
}

QString elementId(int index)
{
    const QList<Graphic>& g = all();
    if (index < 0 || index >= g.size())
        return {};
    return QStringLiteral("gfx-") + collectionKey(g[index].collection) + QLatin1Char('-') + g[index].key;
}

int indexOfId(const QString& id)
{
    if (!id.startsWith(QLatin1String("gfx-")))
        return -1;
    return lib().ids.value(id.mid(4), -1);
}

// --- Namen und Suche ------------------------------------------------------------------------------------------------

QString englishName(int index)
{
    const QList<Graphic>& g = all();
    if (index < 0 || index >= g.size())
        return {};
    return g[index].collection == Collection::SimpleIcons ? g[index].name : capitalized(g[index].name);
}

QString displayName(int index)
{
    const QList<Graphic>& g = all();
    if (index < 0 || index >= g.size())
        return {};
    if (g[index].collection != Collection::SimpleIcons && germanUi())
        if (const QStringList w = words().names.value(g[index].name.toLower()); !w.isEmpty())
            return w.first();
    return englishName(index);
}

QString keywords(int index)
{
    const QList<Graphic>& g = all();
    if (index < 0 || index >= g.size())
        return {};
    const Graphic& gr = g[index];
    QStringList out{QString(gr.tags).replace(QLatin1Char(','), QLatin1Char(' '))};
    if (gr.collection != Collection::SimpleIcons)
        out << words().names.value(gr.name.toLower()).join(QLatin1Char(' '));
    switch (gr.collection) {
    case Collection::FluentColor: out << QStringLiteral("plastisch farbverlauf fluent emoji 3d color"); break;
    case Collection::FluentFlat: out << QStringLiteral("flach fluent emoji flat"); break;
    case Collection::OpenMoji: out << QStringLiteral("gezeichnet openmoji emoji drawn"); break;
    case Collection::SimpleIcons: out << QStringLiteral("logo marke brand"); break;
    }
    return out.join(QLatin1Char(' '));
}

QString categoryWords(int index)
{
    const QList<Graphic>& g = all();
    if (index < 0 || index >= g.size())
        return {};
    const Graphic& gr = g[index];
    QStringList out{QString(gr.subgroup).replace(QLatin1Char('-'), QLatin1Char(' ')), words().categories.value(gr.subgroup)};
    for (int s : lib().setsOf.value(index))
        out << lib().sets[s].name << lib().sets[s].english;
    return out.join(QLatin1Char(' '));
}

int rank(int index)
{
    const QList<Graphic>& g = all();
    if (index < 0 || index >= g.size())
        return 1 << 30;
    if (g[index].collection != Collection::SimpleIcons)
        if (const auto it = words().order.constFind(g[index].name.toLower()); it != words().order.constEnd())
            return *it;
    return 100000 + g[index].order;
}

// --- Themen -----------------------------------------------------------------------------------------------------------

const QList<Set>& sets()
{
    return lib().sets;
}

const Set* findSet(const QString& id)
{
    for (const Set& s : lib().sets)
        if (s.id == id)
            return &s;
    return nullptr;
}

QList<int> overview()
{
    return lib().overview;
}

QString primarySet(int index)
{
    const QList<int> in = lib().setsOf.value(index);
    return in.isEmpty() ? QString() : lib().sets[in.first()].name;
}

// --- Objekte ----------------------------------------------------------------------------------------------------------

std::unique_ptr<DrawObject> make(int index, double width)
{
    const QByteArray data = svg(index);
    if (data.isEmpty() || width <= 0)
        return {};
    svg::Import imported = svg::read(data);
    if (!imported.group || imported.group->childCount() == 0)
        return {};
    const Graphic& g = all()[index];
    std::unique_ptr<DrawObject> out;
    if (imported.group->childCount() == 1) {
        std::unique_ptr<Node> only = serial::fromJson(serial::toJson(*imported.group->child(0), serial::Ids::Drop), serial::Ids::Drop);
        out.reset(dynamic_cast<DrawObject*>(only.release()));
    } else {
        out = std::move(imported.group);
    }
    if (!out)
        return {};
    // Konturen wachsen mit der Grafik (auch später beim Vergrössern), wie im Original
    forLeaves(*out, [](DrawObject& d) {
        Style s = d.style();
        if (s.stroke && !s.scaleWithObject) {
            s.scaleWithObject = true;
            d.setStyle(s);
        }
    });
    const QRectF b = out->boundingRect();
    if (b.width() <= 0 || b.height() <= 0)
        return {};
    const double s = width / std::max(b.width(), b.height());
    out->applyTransform(QTransform::fromTranslate(-b.left(), -b.top()) * QTransform::fromScale(s, s));
    // Weichzeichner (Lichter, Schatten) im Verhältnis zur neuen Grösse
    forLeaves(*out, [s](DrawObject& d) {
        Ramp r = d.effect(Effect::Blur);
        if (r.isActive()) {
            r.from *= s;
            r.to *= s;
            d.setEffect(Effect::Blur, r);
        }
    });
    if (g.collection == Collection::SimpleIcons) {
        // Logo in der Markenfarbe; sehr helle Marken (weiss) dunkel, sonst wären sie auf weissem Papier unsichtbar
        Color c = g.brand.value_or(Color(0, 0, 0));
        if (luminance(c) > 0.82)
            c = Color(0x2b, 0x2f, 0x36);
        forLeaves(*out, [c](DrawObject& d) {
            Style st = d.style();
            st.fill = Fill::solid(c);
            st.stroke.reset();
            d.setStyle(st);
        });
    }
    out->setName(displayName(index));
    return out;
}

// --- Farben ändern ----------------------------------------------------------------------------------------------------

QList<Color> mainColors(const DrawObject& object, int max)
{
    QList<Color> out;
    for (const Cluster& c : clusters(object))
        if (out.size() < max)
            out << c.color;
    return out;
}

bool recolor(DrawObject& object, const Color& from, const Color& to, int max)
{
    QList<Cluster> all = clusters(object);
    while (all.size() > max)
        all.removeLast();
    int target = -1;
    for (int k = 0; k < all.size(); ++k)
        if (Color(all[k].color.r, all[k].color.g, all[k].color.b) == Color(from.r, from.g, from.b))
            target = k;
    if (target < 0)
        return false;
    bool changed = false;
    recolorTree(object, all, target, all[target].lab, toLab(to), changed);
    return changed;
}

LabColor labOf(const Color& c)
{
    const Lab l = toLab(c);
    return {l.L, l.a, l.b};
}

Color colorOfLab(const LabColor& lab, std::uint8_t alpha)
{
    return fromLab(Lab{lab.L, lab.a, lab.b}, alpha);
}

double labDistance(const Color& a, const Color& b)
{
    return distance(toLab(a), toLab(b));
}

bool colorsApplicable(const Editor& editor)
{
    const GroupObject* group = selectedGroup(editor);
    return group && mainColors(*group, 2).size() >= 2;
}

QToolButton* colorsButton(Editor& editor, QWidget* parent, std::function<void()> changed)
{
    auto* b = new QToolButton(parent);
    b->setObjectName(QStringLiteral("compactGraphicColors"));
    b->setText(SimpleSidebar::tr("Farben ändern"));
    b->setToolTip(SimpleSidebar::tr("Die Farben der Grafik einzeln ersetzen"));
    b->setAccessibleName(b->text());
    b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    b->setIconSize(QSize(26, 16));
    b->setAutoRaise(true);
    QObject::connect(b, &QToolButton::clicked, b, [&editor, b, changed] {
        if (!colorsApplicable(editor))
            return;
        auto* popup = new ColorsPopup(editor, changed, b);
        popup->popupAt(b);
    });
    refreshColorsButton(b, editor);
    return b;
}

void refreshColorsButton(QToolButton* button, const Editor& editor)
{
    if (!button)
        return;
    const GroupObject* group = selectedGroup(editor);
    button->setIcon(colorsIcon(group ? mainColors(*group, 4) : QList<Color>(), button->devicePixelRatioF()));
}

} // namespace vek::simple::graphics
