// Register «Elemente» der Perspektive «Einfach» (ROKA 15.12.2026): Einträge, Suche und die Objekte selbst
#include "SimpleElements.h"
#include "ElementData.h"
#include "SimpleLibrary.h"

#include "CiCascade.h"
#include "CurveObject.h"
#include "Editor.h"
#include "EllipseObject.h"
#include "GroupObject.h"
#include "MediaLibrary.h"
#include "Options.h"
#include "PathOps.h"
#include "Patterns.h"
#include "PerfectShape.h"
#include "PolygonObject.h"
#include "RectangleObject.h"
#include "RectangleTool.h"
#include "SimpleDownload.h"
#include "SimpleGraphics.h"
#include "SimpleLibrary.h"
#include "SimpleMockups.h"
#include "SimpleSidebar.h"
#include "SimpleStyles.h"
#include "SuperClipObject.h"
#include "SimpleChartGallery.h"
#include "SimpleTables.h"
#include "TableObject.h"
#include "TextObject.h"

#include <QCoreApplication>
#include <QJsonObject>
#include <QFontDatabase>
#include <QPainterPath>

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <tuple>

namespace vek::simple {

namespace {


// Farbe zwischen a und b (t = 0 … 1)
Color mix(const Color& a, const Color& b, double t)
{
    auto m = [t](int x, int y) { return std::uint8_t(std::clamp(int(std::lround(x + (y - x) * t)), 0, 255)); };
    return Color(m(a.r, b.r), m(a.g, b.g), m(a.b, b.b));
}

double saturation(const Color& c)
{
    return c.toQColor().hsvSaturationF();
}

double lightness(const Color& c)
{
    return c.toQColor().lightnessF();
}

// Bunte Farbe (nicht fast weiss, schwarz oder grau)
bool chromatic(const Color& c)
{
    return saturation(c) >= 0.22 && lightness(c) > 0.12 && lightness(c) < 0.92;
}

QString displayFont()
{
    static const QString family = [] {
        const QStringList wanted{QStringLiteral("Montserrat"), QStringLiteral("Poppins"),       QStringLiteral("Nunito Sans"),
                                 QStringLiteral("Nunito"),     QStringLiteral("Raleway"),       QStringLiteral("Open Sans"),
                                 QStringLiteral("Roboto"),     QStringLiteral("Lato"),          QStringLiteral("Source Sans 3"),
                                 QStringLiteral("Noto Sans"),  QStringLiteral("DejaVu Sans"),   QStringLiteral("Liberation Sans"),
                                 QStringLiteral("Segoe UI")};
        for (const QString& f : wanted)
            if (QFontDatabase::hasFamily(f))
                return f;
        const QStringList all = QFontDatabase::families();
        return all.isEmpty() ? QStringLiteral("Sans Serif") : all.first();
    }();
    return family;
}

int perfectKind(const QString& name)
{
    for (int k = 0; k < perfect::count(); ++k)
        if (perfect::info(k).name == name)
            return k;
    return 0;
}


// Namen der Diagramme für die Übersetzung, mit Unterscheidung (Diagramm «Kreis» ist nicht die Form «Kreis»)
[[maybe_unused]] const struct {
    const char* source;
    const char* comment;
} kChartNames[] = {
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Säulen", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Balken", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Linie", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Fläche", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Kreis", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Ring", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Fortschritt", "Diagramm"),
};

// --- Hintergründe ------------------------------------------------------------------------------------------------------


// --- Formen ---------------------------------------------------------------------------------------------------------------

constexpr std::array<RectangleObject::Corner, 4> kCorners{RectangleObject::TopLeft, RectangleObject::TopRight,
                                                          RectangleObject::BottomRight, RectangleObject::BottomLeft};

std::unique_ptr<RectangleObject> roundRect(const QSizeF& size, double radius)
{
    auto r = std::make_unique<RectangleObject>(size);
    r->setCornersLinked(true);
    for (RectangleObject::Corner c : kCorners)
        r->setCornerRadius(c, radius);
    return r;
}

// Grundform eines Elements in der Breite w (ohne Stil)
std::unique_ptr<DrawObject> shapeOf(const QString& id, double w, const Editor& editor)
{
    if (id == QLatin1String("rect"))
        return std::make_unique<RectangleObject>(QSizeF(w, w * 0.62));
    if (id == QLatin1String("roundrect"))
        return roundRect(QSizeF(w, w * 0.62), w * 0.1);
    if (id == QLatin1String("circle"))
        return std::make_unique<EllipseObject>(QSizeF(w, w));
    // Polygone liegen mit ihren Ecken auf der Ellipse im Rahmen: Rahmen so, dass die Form selbst w breit ist
    if (id == QLatin1String("triangle")) // gleichseitig
        return std::make_unique<PolygonObject>(QSizeF(w * 2.0 / std::sqrt(3.0), w * 2.0 / std::sqrt(3.0)), PolygonObject::Kind::Polygon, 3, 0);
    if (id == QLatin1String("star"))
        return std::make_unique<PolygonObject>(QSizeF(w / std::cos(std::numbers::pi / 10), w / std::cos(std::numbers::pi / 10)),
                                               PolygonObject::Kind::Star, editor.shapeDefaults().starPoints, editor.shapeDefaults().starSharpness);
    if (id == QLatin1String("polygon"))
        return std::make_unique<PolygonObject>(QSizeF(w, w), PolygonObject::Kind::Polygon, std::max(3, editor.shapeDefaults().polygonPoints), 0);
    if (id == QLatin1String("heart"))
        return std::make_unique<PerfectShapeObject>(perfectKind(QObject::tr("Herz")), QSizeF(w, w * 0.9));
    if (id == QLatin1String("arrow"))
        return std::make_unique<PerfectShapeObject>(perfectKind(QObject::tr("Pfeil nach rechts")), QSizeF(w, w * 0.5));
    if (id == QLatin1String("callout"))
        return std::make_unique<PerfectShapeObject>(perfectKind(QObject::tr("Ovale Legende")), QSizeF(w, w * 0.6));
    if (id.startsWith(QLatin1String("perfect-"))) {
        const int kind = id.mid(8).toInt();
        if (kind < 0 || kind >= perfect::count())
            return {};
        // Seitenverhältnis nach Art: Pfeile und Banner breit, Flussdiagramm wie eine Karte, sonst quadratisch
        double h = w;
        switch (perfect::info(kind).category) {
        case perfect::Category::Arrow: h = kind == perfectKind(QObject::tr("Pfeil nach oben")) || kind == perfectKind(QObject::tr("Pfeil nach unten"))
                                               || kind == perfectKind(QObject::tr("Doppelpfeil senkrecht")) ? w * 1.6
                                           : kind == perfectKind(QObject::tr("Vierfachpfeil")) ? w : w * 0.5;
            break;
        case perfect::Category::Flowchart: h = w * 0.62; break;
        case perfect::Category::Banner: h = perfect::info(kind).name.contains(QObject::tr("Band"), Qt::CaseInsensitive) ? w * 0.4 : w; break;
        case perfect::Category::Callout: h = w * 0.62; break;
        default: break;
        }
        if (perfect::info(kind).name == QObject::tr("Parallelogramm") || perfect::info(kind).name == QObject::tr("Trapez")
            || perfect::info(kind).name == QObject::tr("Zylinder"))
            h = w * 0.62;
        return std::make_unique<PerfectShapeObject>(kind, QSizeF(w, h));
    }
    return {};
}

double lineWidth(double w)
{
    return std::clamp(w * 0.012, 0.35, 4.0);
}

Style frameStyle()
{
    Style s;
    s.fill = Fill::solid(Color(0xdc, 0xe0, 0xe6));
    s.stroke.reset();
    return s;
}

// Leerer SuperClip mit der Form shape als Rahmen
std::unique_ptr<SuperClipObject> photoFrame(std::unique_ptr<DrawObject> shape, const QString& name = QString())
{
    shape->setStyle(frameStyle());
    shape->setName(SimpleSidebar::tr("Rahmen"));
    auto clip = std::make_unique<SuperClipObject>();
    clip->setName(name.isEmpty() ? SimpleSidebar::tr("Fotorahmen") : name);
    attachDetachedChild(*clip, std::move(shape));
    return clip;
}

std::unique_ptr<DrawObject> gridOf(const QString& id, const Editor& editor)
{
    const QRectF area = marginArea(editor);
    const QList<QRectF> cells = gridCells(id, area, gridGap(area));
    if (cells.isEmpty())
        return {};
    auto group = std::make_unique<GroupObject>();
    group->setName(SimpleSidebar::tr("Raster mit %n Fotos", nullptr, int(cells.size())));
    int n = 0;
    for (const QRectF& r : cells) {
        auto shape = std::make_unique<RectangleObject>(r.size());
        shape->setTransform(QTransform::fromTranslate(r.left(), r.top()));
        attachDetachedChild(*group, photoFrame(std::move(shape), SimpleSidebar::tr("Foto %1").arg(++n)));
    }
    return group;
}

} // namespace

// --- Farben ---------------------------------------------------------------------------------------------------------------

std::unique_ptr<SuperClipObject> makePhotoFrame(std::unique_ptr<DrawObject> shape, const QString& name)
{
    return photoFrame(std::move(shape), name);
}

QString displayFontFamily()
{
    return displayFont();
}

Color mixColor(const Color& a, const Color& b, double t)
{
    return mix(a, b, t);
}

Color defaultPrimary()
{
    return Color(0x13, 0x8d, 0x90); // Petrol
}

ElementColors elementColors(const Editor& editor)
{
    ElementColors c;
    c.primary = defaultPrimary();
    c.second = Color(0xf6, 0xb9, 0x3b); // Bernstein
    c.dark = Color(0x1f, 0x29, 0x37);
    c.light = Color(255, 255, 255);
    c.text = editor.newTextStyle().fill.representativeColor().value_or(Color(0, 0, 0));
    c.font = displayFont();
    const ci::Link link = editor.ciLink();
    if (link.isEmpty()) {
        // Stil des Dokuments (Register «Marke» › Farbpalette, Schriftpaar; SimpleStyles.h): neue Elemente in seinen Farben
        const docstyle::Stored style = docstyle::stored(editor.document());
        if (style.palette) {
            using docstyle::Role;
            const auto role = [&style](Role r) { return style.palette->colors[std::size_t(r)]; };
            c.primary = role(Role::Main);
            c.second = role(Role::Second);
            c.text = role(Role::Text);
            if (lightness(role(Role::Text)) < 0.45)
                c.dark = role(Role::Text);
            if (lightness(role(Role::Background)) > 0.85)
                c.light = role(Role::Background);
        }
        if (style.fonts && docstyle::fontAvailable(style.fonts->heading))
            c.font = style.fonts->heading;
        return c;
    }
    c.ci = true;
    QList<Color> colorful;
    for (const Color& col : link.colors())
        if (chromatic(col) && !colorful.contains(col))
            colorful << col;
    if (!colorful.isEmpty())
        c.primary = colorful.first();
    if (colorful.size() > 1)
        c.second = colorful.at(1);
    else if (!link.foreignColors)
        c.second = c.primary;
    if (const std::optional<Color> d = link.textColor())
        c.dark = *d;
    else if (const std::optional<Color> d = link.darkestColor())
        c.dark = *d;
    c.text = c.primary;
    if (!link.allowsColor(Color(255, 255, 255))) {
        // Hellste CI-Farbe statt Weiss
        Color lightest = c.light;
        double best = -1;
        for (const Color& col : link.colors())
            if (lightness(col) > best) {
                best = lightness(col);
                lightest = col;
            }
        c.light = lightest;
    }
    const QString family = editor.textDefaults(TextObject::Kind::Artistic).family;
    if (!family.isEmpty() && link.allowsFont(family))
        c.font = family;
    else if (const QStringList fonts = link.fonts(); !fonts.isEmpty())
        c.font = fonts.first();
    return c;
}

// --- Abschnitte -----------------------------------------------------------------------------------------------------------

QString sectionName(Section section)
{
    switch (section) {
    case Section::Shapes: return SimpleSidebar::tr("Formen");
    case Section::Lines: return SimpleSidebar::tr("Linien");
    case Section::Strokes: return SimpleSidebar::tr("Striche und Akzente");
    case Section::Graphics: return SimpleSidebar::tr("Grafiken");
    case Section::Icons: return SimpleSidebar::tr("Symbole");
    case Section::Stickers: return SimpleSidebar::tr("Abzeichen und Sticker");
    case Section::Frames: return SimpleSidebar::tr("Rahmen und Raster");
    case Section::Tables: return SimpleSidebar::tr("Tabellen");
    case Section::Charts: return SimpleSidebar::tr("Diagramme");
    case Section::Backgrounds: return SimpleSidebar::tr("Hintergründe");
    case Section::Mockups: return SimpleSidebar::tr("Mockups");
    case Section::More: return SimpleSidebar::tr("Mehr");
    }
    return {};
}

QString sectionKey(Section section)
{
    static const char* const keys[] = {"shapes", "lines", "strokes", "graphics", "icons", "stickers", "frames", "tables", "charts",
                                       "backgrounds", "mockups", "more"};
    return QString::fromLatin1(keys[int(section)]);
}

// --- Katalog --------------------------------------------------------------------------------------------------------------

Catalog::Catalog()
{
    // Formen, Linien, Striche, Sticker, Rahmen und Raster, Hintergründe und «Mehr» aus den Daten (ElementData.h); fehlt
    // ein Paket, bleibt der Abschnitt leer (das Register zeigt einen Hinweis)
    auto add = [this](const QString& id, Section section, const QString& group, const QString& name, const QString& keywords) {
        Element e;
        e.id = id;
        e.section = section;
        e.group = group;
        e.name = name;
        e.keywords = keywords;
        m_elements << e;
    };
    auto addData = [this](Section section, const QString& key) {
        for (const elementdata::Entry& d : elementdata::entries(key)) {
            Element e;
            e.id = d.id;
            e.section = section;
            e.group = d.group;
            e.name = d.name;
            e.keywords = d.keywords;
            e.english = d.english;
            m_elements << e;
        }
    };
    addData(Section::Shapes, QStringLiteral("shapes"));
    addData(Section::Lines, QStringLiteral("lines"));
    addData(Section::Strokes, QStringLiteral("strokes"));
    // Grafiken aus dem Datenpaket (SimpleGraphics.cpp); fehlt das Paket, keine. Bei gleich guten Treffern zuerst plastisch,
    // dann die Logos (vor den gezeichneten Marken von OpenMoji), gezeichnet, flach
    {
        const QList<graphics::Graphic>& all = graphics::all();
        m_elements.reserve(m_elements.size() + all.size());
        for (const graphics::Collection c : {graphics::Collection::FluentColor, graphics::Collection::SimpleIcons, graphics::Collection::OpenMoji,
                                             graphics::Collection::FluentFlat}) {
            QList<int> order;
            for (int i = 0; i < all.size(); ++i)
                if (all[i].collection == c)
                    order << i;
            // die wichtigsten zuerst (Stichwortdatei), Logos alphabetisch wie im Paket
            if (c != graphics::Collection::SimpleIcons)
                std::stable_sort(order.begin(), order.end(), [](int a, int b) { return graphics::rank(a) < graphics::rank(b); });
            for (int i : std::as_const(order)) {
                Element e;
                e.id = graphics::elementId(i);
                e.section = Section::Graphics;
                e.group = graphics::primarySet(i);
                e.name = graphics::displayName(i);
                e.graphic = i;
                m_elements << e;
            }
        }
    }
    // Symbole: die der Stichwortdatei zuerst, je Umriss und gefüllt
    {
        const QList<icons::Icon>& all = icons::all();
        QList<int> order(all.size());
        for (int i = 0; i < all.size(); ++i)
            order[i] = i;
        std::stable_sort(order.begin(), order.end(), [](int a, int b) { return icons::rank(a) < icons::rank(b); });
        for (int i : std::as_const(order)) {
            const icons::Icon& ic = all[i];
            for (const bool filled : {false, true}) {
                if (filled ? ic.filled.isEmpty() : (ic.stroke.isEmpty() && ic.fill.isEmpty()))
                    continue;
                Element e;
                e.id = QStringLiteral("icon-%1-%2").arg(filled ? QLatin1Char('f') : QLatin1Char('o')).arg(ic.name);
                e.section = Section::Icons;
                e.group = icons::categoryName(ic.category);
                e.name = icons::displayName(i);
                e.icon = i;
                e.filled = filled;
                m_elements << e;
            }
        }
    }
    addData(Section::Stickers, QStringLiteral("stickers"));
    addData(Section::Frames, QStringLiteral("frames"));
    // Tabellen nach Zweck und die Galerie der Diagramme (SimpleTables.cpp, SimpleChartGallery.cpp)
    for (const tables::Info& t : tables::all()) {
        add(t.id, Section::Tables, t.group, t.name, t.keywords);
        m_elements.last().english = t.english;
    }
    for (const charts::Info& c : charts::all()) {
        add(c.id, Section::Charts, c.group, c.name, c.keywords);
        m_elements.last().english = c.english;
    }
    addData(Section::Backgrounds, QStringLiteral("backgrounds"));
    // Mockups (SimpleMockups.cpp): nur, wenn die Fotos da sind
    for (const mockups::Info& m : mockups::catalog()) {
        add(m.id, Section::Mockups, mockups::sectionName(m.section), m.name, m.keywords);
        m_elements.last().english = m.english;
    }
    addData(Section::More, QStringLiteral("more"));
    rebuildIndex();
    setBackgroundColors({});
}

void Catalog::rebuildIndex()
{
    m_index.clear();
    for (int i = 0; i < m_elements.size(); ++i)
        m_index.insert(m_elements[i].id, i);
    m_fields.clear();
}

const Element* Catalog::find(const QString& id) const
{
    const int i = indexOf(id);
    return i >= 0 ? &m_elements[i] : nullptr;
}

QList<int> Catalog::section(Section section) const
{
    QList<int> out;
    for (int i = 0; i < m_elements.size(); ++i)
        if (m_elements[i].section == section)
            out << i;
    return out;
}

bool Catalog::setBackgroundColors(const QList<Color>& documentColors)
{
    // Dokument- bzw. CI-Farben zuerst, dann angenehme Grundfarben (helle, mittlere, dunkle; Daten); höchstens 80
    QList<Color> defaults;
    for (const QJsonValue v : elementdata::readJson(QStringLiteral("backgrounds"), QStringLiteral("index.json")).value(QLatin1String("colors")).toArray())
        defaults << Color::fromHex(v.toString()).value_or(Color(255, 255, 255));
    constexpr int kMaxColors = 80;
    QList<Color> colors;
    for (const Color& c : documentColors) {
        const Color opaque(c.r, c.g, c.b);
        if (!colors.contains(opaque))
            colors << opaque;
    }
    for (const Color& c : std::as_const(defaults))
        if (colors.size() < kMaxColors && !colors.contains(c))
            colors << c;
    while (colors.size() > kMaxColors)
        colors.removeLast();
    if (colors == m_backgroundColors && !m_elements.isEmpty() && indexOf(QStringLiteral("bg-solid-") + colors.value(0).toHex().mid(1)) >= 0)
        return false;
    m_backgroundColors = colors;
    m_elements.erase(std::remove_if(m_elements.begin(), m_elements.end(), [](const Element& e) { return e.id.startsWith(QLatin1String("bg-solid-")); }),
                     m_elements.end());
    // nach «Hintergrund entfernen»
    int at = 0;
    for (int i = 0; i < m_elements.size(); ++i)
        if (m_elements[i].id == QLatin1String("bg-none"))
            at = i + 1;
    const QString group = SimpleSidebar::tr("Farben");
    QList<Element> solids;
    for (const Color& c : std::as_const(colors)) {
        Element e;
        e.id = QStringLiteral("bg-solid-") + c.toHex().mid(1).left(6);
        e.section = Section::Backgrounds;
        e.group = group;
        e.name = SimpleSidebar::tr("Farbe %1").arg(c.toHex().left(7).toUpper());
        e.keywords = QStringLiteral("colour color plain solid");
        solids << e;
    }
    for (int i = 0; i < solids.size(); ++i)
        m_elements.insert(at + i, solids[i]);
    rebuildIndex();
    return true;
}

void Catalog::ensureFields() const
{
    if (m_fields.size() == m_elements.size())
        return;
    m_fields.clear();
    m_fields.reserve(m_elements.size());
    QHash<QString, QString> categories; // vereinheitlichte Kategorie der Symbole, einmal je Kategorie
    QHash<QString, QString> sections;
    for (const Element& e : m_elements) {
        if (e.icon >= 0) {
            // Titel: Name in der Sprache der Oberfläche und der englische Name von Tabler
            const icons::Icon& ic = icons::all()[e.icon];
            QString title = e.name;
            const QString english = QString(ic.name).replace(QLatin1Char('-'), QLatin1Char(' '));
            if (title.compare(english, Qt::CaseInsensitive) != 0)
                title += QLatin1Char(' ') + english;
            auto it = categories.find(ic.category);
            if (it == categories.end())
                it = categories.insert(ic.category, templates::foldForSearch(sectionName(e.section) + QLatin1Char(' ') + icons::categoryKeywords(ic.category)));
            m_fields << templates::SearchFields{templates::foldForSearch(title), *it,
                                                templates::foldForSearch(icons::keywords(e.icon) + (e.filled ? QStringLiteral(" filled gefullt") : QStringLiteral(" outline")))};
            continue;
        }
        if (e.graphic >= 0) {
            // Grafiken: Name in der Sprache der Oberfläche und englisch, Themen und Kategorie, Stichwörter beider Sprachen
            QString title = e.name;
            if (const QString english = graphics::englishName(e.graphic); title.compare(english, Qt::CaseInsensitive) != 0)
                title += QLatin1Char(' ') + english;
            m_fields << templates::SearchFields{templates::foldForSearch(title),
                                                templates::foldForSearch(sectionName(e.section) + QLatin1Char(' ') + graphics::categoryWords(e.graphic)),
                                                templates::foldForSearch(graphics::keywords(e.graphic))};
            continue;
        }
        const QString key = e.group + QLatin1Char('|') + sectionName(e.section);
        auto it = sections.find(key);
        if (it == sections.end())
            it = sections.insert(key, templates::foldForSearch(e.group + QLatin1Char(' ') + sectionName(e.section)));
        m_fields << templates::SearchFields{templates::foldForSearch(e.english.isEmpty() ? e.name : e.name + QLatin1Char(' ') + e.english), *it,
                                            templates::foldForSearch(e.keywords)};
    }
}

int Catalog::score(int item, const QStringList& words) const
{
    ensureFields();
    if (item < 0 || item >= m_fields.size())
        return 0;
    return templates::matchScore(words, m_fields[item]);
}

QList<Catalog::Group> Catalog::search(const QString& query, std::optional<Section> within) const
{
    const QStringList words = templates::searchWords(query);
    QList<Group> groups;
    if (words.isEmpty())
        return groups;
    ensureFields();
    QList<QList<std::pair<int, int>>> hits(SectionCount);
    for (int i = 0; i < m_elements.size(); ++i) {
        const Element& e = m_elements[i];
        if (within && e.section != *within)
            continue;
        if (!within && e.id.startsWith(QLatin1String("hand-stroke-")))
            continue; // die handgezeichneten Linien stehen in der Suche über alles schon bei den Strichen
        if (e.section == Section::Backgrounds && e.id.startsWith(QLatin1String("bg-solid-")))
            continue; // Farben finden sich über die Übersicht, nicht über Namen wie «#F4F1EA»
        if (int s = templates::matchScore(words, m_fields[i]); s > 0) {
            // Genau der gesuchte Name (ein Wort des Titels) vor längeren Namen, die nur damit beginnen
            const QStringList titleWords = m_fields[i].title.split(QLatin1Char(' '), Qt::SkipEmptyParts);
            for (const QString& w : words)
                if (titleWords.contains(w))
                    s += 8;
            if (e.filled)
                s = std::max(1, s - 1); // bei Gleichstand der Umriss zuerst
            hits[int(e.section)].append({s, i});
        }
    }
    for (int s = 0; s < SectionCount; ++s) {
        QList<std::pair<int, int>>& list = hits[s];
        if (list.isEmpty())
            continue;
        std::stable_sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        Group g;
        g.section = Section(s);
        g.best = list.first().first;
        for (const auto& [score, item] : std::as_const(list))
            g.items << item;
        groups << g;
    }
    // Abschnitte mit dem besten Treffer zuerst (bei Gleichstand die Reihenfolge des Registers)
    std::stable_sort(groups.begin(), groups.end(), [](const Group& a, const Group& b) { return a.best > b.best; });
    return groups;
}

// --- Objekte ----------------------------------------------------------------------------------------------------------------

QStringList elementIds()
{
    return {QStringLiteral("rect"),  QStringLiteral("roundrect"), QStringLiteral("circle"), QStringLiteral("triangle"), QStringLiteral("star"),
            QStringLiteral("heart"), QStringLiteral("arrow"),     QStringLiteral("line"),   QStringLiteral("callout")};
}

QStringList frameIds()
{
    return {QStringLiteral("frame-circle"), QStringLiteral("frame-arch"), QStringLiteral("frame-rounded"), QStringLiteral("frame-polaroid")};
}

QString elementName(const QString& id)
{
    // Hintergründe heissen als Objekt «Hintergrund» (nur «Hintergrund entfernen» hat einen eigenen Namen)
    if (id.startsWith(QLatin1String("bg-")) && id != QLatin1String("bg-none"))
        return SimpleSidebar::tr("Hintergrund");
    if (id.startsWith(QLatin1String("hand-stroke-")))
        return strokeName(id.mid(5));
    for (const char* key : {"shapes", "lines", "strokes", "stickers", "frames", "backgrounds", "more"})
        if (const elementdata::Entry* e = elementdata::entry(QString::fromLatin1(key), id))
            return e->name;
    if (id.startsWith(QLatin1String("gfx-"))) {
        const int i = graphics::indexOfId(id);
        return i >= 0 ? graphics::displayName(i) : id;
    }
    if (id.startsWith(mockups::prefix()))
        return mockups::name(id);
    if (id.startsWith(QLatin1String("icon-"))) {
        const int i = icons::indexOf(id.mid(7));
        return i >= 0 ? icons::displayName(i) : id;
    }
    if (const tables::Info* t = tables::find(id))
        return t->name;
    if (const charts::Info* c = charts::find(id))
        return c->name;
    return id;
}

QStringList gridIds()
{
    QStringList out;
    for (const library::Item& g : library::grids())
        out << g.id;
    return out;
}

QList<QRectF> gridCells(const QString& id, const QRectF& area, double gap)
{
    return library::gridCells(id, area, gap);
}

QRectF marginArea(const Editor& editor)
{
    const QSizeF size = editor.currentPage().size();
    // Satzspiegel aus den Hilfslinien der Voreinstellung (Masterseite), wie CiEditor
    double left = 0, right = 0, top = 0, bottom = 0;
    for (const Guide& g : editor.document().masterPage().guides()) {
        if (!g.preset)
            continue;
        if (g.isVertical()) {
            const double x = g.anchor.x();
            if (x > 0 && x < size.width() / 2 && (left == 0 || x < left))
                left = x;
            if (x > size.width() / 2 && x < size.width() && (right == 0 || size.width() - x < right))
                right = size.width() - x;
        } else if (g.isHorizontal()) {
            const double y = g.anchor.y();
            if (y > 0 && y < size.height() / 2 && (top == 0 || y < top))
                top = y;
            if (y > size.height() / 2 && y < size.height() && (bottom == 0 || size.height() - y < bottom))
                bottom = size.height() - y;
        }
    }
    const double fallback = std::clamp(std::min(size.width(), size.height()) * 0.06, 3.0, 20.0);
    auto pick = [fallback](double v) { return v > 0 ? v : fallback; };
    QRectF area(pick(left), pick(top), size.width() - pick(left) - pick(right), size.height() - pick(top) - pick(bottom));
    if (area.width() < size.width() * 0.3 || area.height() < size.height() * 0.3)
        area = QRectF(fallback, fallback, size.width() - 2 * fallback, size.height() - 2 * fallback);
    return area;
}

double gridGap(const QRectF& area)
{
    return std::clamp(std::min(area.width(), area.height()) * 0.02, 1.5, 6.0);
}

QRectF backgroundArea(const Editor& editor)
{
    const double bleed = std::max(download::printBleed(), Options::instance().number(QStringLiteral("doc/page/bleed")));
    const QSizeF size = editor.currentPage().size();
    return QRectF(-bleed, -bleed, size.width() + 2 * bleed, size.height() + 2 * bleed);
}

namespace {
// Verlauf bzw. Muster eines Hintergrunds aus den Daten
QJsonObject backgroundSpec(const QString& id, const char* kind)
{
    const elementdata::Entry* e = elementdata::entry(QStringLiteral("backgrounds"), id);
    return e ? e->extra.value(QLatin1String(kind)).toObject() : QJsonObject();
}
int backgroundCount(const char* kind)
{
    int n = 0;
    const QList<elementdata::Entry>& all = elementdata::entries(QStringLiteral("backgrounds"));
    for (const elementdata::Entry& e : all)
        n += e.extra.contains(QLatin1String(kind)) ? 1 : 0;
    return n;
}
constexpr int kDocumentGradients = 2;
} // namespace

int backgroundGradientCount()
{
    return backgroundCount("gradient") + kDocumentGradients;
}

int backgroundPatternCount()
{
    return backgroundCount("pattern");
}

namespace {
// Achse der vier Verlaufsarten (relativ zur Fläche)
constexpr int kGradientKinds = 4;
std::pair<QPointF, QPointF> gradientAxis(int kind)
{
    switch (kind) {
    case 0: return {QPointF(0.5, 0.0), QPointF(0.5, 1.0)};
    case 1: return {QPointF(0.0, 0.0), QPointF(1.0, 1.0)};
    case 2: return {QPointF(0.0, 0.5), QPointF(1.0, 0.5)};
    default: return {QPointF(0.5, 0.45), QPointF(1.25, 0.45)}; // radial: bis in die Ecken
    }
}
} // namespace

Fill backgroundGradient(const Color& from, const Color& to, int kind)
{
    kind = std::clamp(kind, 0, kGradientKinds - 1);
    Fill f = Fill::gradient(kind == 3 ? Fill::Type::Radial : Fill::Type::Linear, from, to);
    std::tie(f.start, f.end) = gradientAxis(kind);
    return f;
}

int backgroundGradientKind(const Fill& fill)
{
    if (fill.type != Fill::Type::Linear && fill.type != Fill::Type::Radial)
        return -1;
    auto same = [](const QPointF& a, const QPointF& b) { return std::abs(a.x() - b.x()) < 1e-6 && std::abs(a.y() - b.y()) < 1e-6; };
    for (int kind = 0; kind < kGradientKinds; ++kind) {
        const auto [start, end] = gradientAxis(kind);
        if ((fill.type == Fill::Type::Radial) == (kind == 3) && same(fill.start, start) && same(fill.end, end))
            return kind;
    }
    return -1;
}

QList<std::pair<QString, QString>> backgroundGradients()
{
    QList<std::pair<QString, QString>> out;
    for (const elementdata::Entry& e : elementdata::entries(QStringLiteral("backgrounds")))
        if (e.id.startsWith(QLatin1String("bg-grad-")))
            out.append({e.id, e.name});
    return out;
}

std::optional<Fill> backgroundFill(const QString& id, const ElementColors& colors)
{
    if (id.startsWith(QLatin1String("bg-solid-"))) {
        if (const std::optional<Color> c = Color::fromHex(QLatin1Char('#') + id.mid(9)))
            return Fill::solid(*c);
        return std::nullopt;
    }
    auto linear = [](const Color& a, const Color& b, int kind) { return backgroundGradient(a, b, kind); };
    if (id == QLatin1String("bg-grad-doc0"))
        return linear(mix(colors.primary, Color(255, 255, 255), 0.55), colors.primary, 3);
    if (id == QLatin1String("bg-grad-doc1"))
        return linear(colors.primary, colors.second, 1);
    if (const QJsonObject g = backgroundSpec(id, "gradient"); !g.isEmpty())
        return linear(Color::fromHex(g.value(QLatin1String("from")).toString()).value_or(Color(255, 255, 255)),
                      Color::fromHex(g.value(QLatin1String("to")).toString()).value_or(Color(255, 255, 255)), g.value(QLatin1String("kind")).toInt());
    if (const QJsonObject spec = backgroundSpec(id, "pattern"); !spec.isEmpty()) {
        const int i = id.mid(11).toInt();
        PatternFill p;
        p.kind = PatternFill::Kind::TwoColor;
        p.index = spec.value(QLatin1String("index")).toInt();
        // Zart: Hauptfarbe aufgehellt auf fast weissem Grund (Text darauf bleibt lesbar); Farbwelten fest
        const std::optional<Color> fg = Color::fromHex(spec.value(QLatin1String("fg")).toString());
        const std::optional<Color> bg = Color::fromHex(spec.value(QLatin1String("bg")).toString());
        p.fg = fg ? *fg : mix(colors.primary, Color(255, 255, 255), i % 3 == 2 ? 0.55 : 0.72);
        p.bg = bg ? *bg : mix(colors.primary, Color(255, 255, 255), 0.95);
        p.tile = spec.value(QLatin1String("tile")).toDouble();
        return Fill::patternFill(p);
    }
    return std::nullopt;
}

QStringList chartIds()
{
    return charts::ids();
}

QString chartAction(const QString& id)
{
    // Jede Vorlage fügt über den Befehl ihrer Art ein (Säulen gruppiert: insertChartColumn …)
    return charts::actionName(id);
}

QStringList tableIds()
{
    return tables::ids();
}

std::unique_ptr<DrawObject> makeElement(const QString& id, const Editor& editor)
{
    const QSizeF page = editor.currentPage().size();
    return makeElement(id, editor, std::max(8.0, page.width() / 3.0), elementColors(editor));
}

std::unique_ptr<DrawObject> makeElement(const QString& id, const Editor& editor, double w, const ElementColors& colors)
{
    // Formen, Linien, Striche, Sticker und Rahmen aus den Daten (ElementData.h)
    if (id.startsWith(QLatin1String("hand-stroke-")))
        return makeStroke(id.mid(5), w, colors);
    if (const QString key = elementdata::sectionOf(id); !key.isEmpty())
        if (std::unique_ptr<DrawObject> o = elementdata::make(key, id, w, colors))
            return o;
    if (id.startsWith(QLatin1String("grid-")))
        return gridOf(id, editor);
    if (id == QLatin1String("table") || id == QLatin1String("more-table"))
        return std::make_unique<TableObject>(QSizeF(w * 1.2, w * 0.6), 3, 3); // 3 × 3 in der Mitte, Breite wie die Formen
    if (id.startsWith(QLatin1String("table-")))
        return tables::make(id, editor, w, colors);
    if (id.startsWith(QLatin1String("gfx-"))) {
        // Grafik mit ihren eigenen Farben; Logos etwas kleiner (wie die Symbole)
        const int i = graphics::indexOfId(id);
        if (i < 0)
            return {};
        return graphics::make(i, w * (graphics::all()[i].collection == graphics::Collection::SimpleIcons ? 0.6 : 0.75));
    }
    if (id.startsWith(QLatin1String("icon-")) && id.size() > 7) {
        const int i = icons::indexOf(id.mid(7));
        if (i < 0)
            return {};
        return icons::make(i, id.at(5) == QLatin1Char('f'), w * 0.6, colors.ci ? colors.primary : colors.text);
    }
    if (id.startsWith(QLatin1String("bg-"))) {
        const std::optional<Fill> fill = backgroundFill(id, colors);
        if (!fill)
            return {};
        const QRectF area = backgroundArea(editor);
        auto r = std::make_unique<RectangleObject>(area.size());
        r->setTransform(QTransform::fromTranslate(area.left(), area.top()));
        Style s;
        s.fill = *fill;
        s.stroke.reset();
        r->setStyle(s);
        r->setName(elementName(id) == SimpleSidebar::tr("Hintergrund") ? SimpleSidebar::tr("Hintergrund") : elementName(id));
        return r;
    }
    if (id == QLatin1String("spiral")) {
        Options& o = Options::instance();
        std::unique_ptr<DrawObject> spiral = RectangleTool::makeSpiral(QRectF(0, 0, w, w), std::max(2, o.integer(QStringLiteral("ws/tools/spiral/revolutions"))),
                                                                      o.flag(QStringLiteral("ws/tools/spiral/logarithmic")),
                                                                      o.integer(QStringLiteral("ws/tools/spiral/expansion")));
        if (!spiral)
            return {};
        Style st;
        st.fill = Fill::none();
        st.stroke = colors.primary;
        st.strokeWidth = lineWidth(w);
        st.cap = Style::Cap::Round;
        spiral->setStyle(st);
        spiral->setName(elementName(id));
        return spiral;
    }
    std::unique_ptr<DrawObject> o = shapeOf(id, w, editor);
    if (!o)
        return {};
    Style style;
    style.fill = Fill::solid(colors.primary);
    style.stroke.reset();
    o->setStyle(style);
    if (id != QLatin1String("rect") && id != QLatin1String("circle"))
        o->setName(elementName(id));
    return o;
}

} // namespace vek::simple
