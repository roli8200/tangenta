// Stil des ganzen Dokuments in «Einfach» (ROKA 16.12.2026, Teil B, Punkt 3): Farbrollen, Paletten, Schriftpaare, «Farbe
// überall ändern», «Farben aus Fotos». Die Oberfläche steht in SimpleStylesPane.cpp.
#include "SimpleStyles.h"
#include "ElementData.h"

#include "BundledFonts.h"
#include "ChartObject.h"
#include "CiCascade.h"
#include "Document.h"
#include "Editor.h"
#include "GroupObject.h"
#include "Icons.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "MockupObject.h"
#include "Page.h"
#include "SimpleElements.h"
#include "SimpleGraphics.h"
#include "SimpleSidebar.h"
#include "StyleSheet.h"
#include "SuperClipObject.h"
#include "TableObject.h"
#include "TextObject.h"
#include "Theme.h"
#include "Transaction.h"
#include "Vectorizer.h"

#include <QFontDatabase>
#include <QHash>
#include <QIcon>
#include <QJsonArray>
#include <QPainterPath>
#include <QMessageBox>
#include <QPushButton>
#include <QSet>

#include <algorithm>
#include <cmath>
#include <functional>
#include <memory>

namespace vek::simple::docstyle {

namespace {

using graphics::labDistance;
using graphics::labOf;

// Fast gleiche Farben (Kantenglättung, Rundungen) gehören zusammen; Tönungen (heller, dunkler) bleiben eigene Gruppen und
// folgen beim Umfärben über den Farbton ihrer Rolle
constexpr double kSameColor = 6.0;
constexpr double kColorful = 15.0;  // Buntheit (Chroma in Lab), ab der eine Farbe als bunt gilt
const QString kStoredKey = QStringLiteral("simpleStyle");

Color opaque(const Color& c)
{
    return Color(c.r, c.g, c.b);
}

quint32 rgbKey(const Color& c)
{
    return (quint32(c.r) << 16) | (quint32(c.g) << 8) | quint32(c.b);
}

double chroma(const Color& c)
{
    const graphics::LabColor l = labOf(c);
    return std::hypot(l.a, l.b);
}

double lightness(const Color& c)
{
    return labOf(c).L;
}

// Farbabstand in Lab, Helligkeit voll gewichtet (ΔE 1976)
double deltaE(const Color& a, const Color& b)
{
    const graphics::LabColor p = labOf(a), q = labOf(b);
    return std::sqrt((p.L - q.L) * (p.L - q.L) + (p.a - q.a) * (p.a - q.a) + (p.b - q.b) * (p.b - q.b));
}

bool nearWhite(const Color& c)
{
    return lightness(c) > 96.0 && chroma(c) < 6.0;
}

// Seite eines Objekts (Masterseite: die erste Seite) und deren Grösse
QSizeF pageSizeOf(const Document& doc, const Node& node)
{
    for (const Node* n = &node; n; n = n->parent())
        if (const auto* page = node_cast<Page>(n))
            return page->master() && doc.pageCount() > 0 ? doc.page(0).size() : page->size();
    return doc.pageCount() > 0 ? doc.page(0).size() : Page::A4;
}

bool onBackgroundLayer(const Node& node)
{
    for (const Node* n = node.parent(); n; n = n->parent())
        if (const auto* layer = node_cast<Layer>(n))
            return layer->name() == Editor::backgroundLayerName();
    return false;
}

bool hiddenInTree(const Node& node)
{
    for (const Node* n = &node; n; n = n->parent())
        if (const auto* o = node_cast<DrawObject>(n); o && o->hidden())
            return true;
    return false;
}

// Rahmen eines leeren (oder mit einem Bild gefüllten) Fotorahmens: grauer Platzhalter, keine Farbe des Entwurfs
bool photoFrameShape(const Node& node)
{
    const auto* clip = node.parent() ? node_cast<SuperClipObject>(node.parent()) : nullptr;
    return clip && node.indexInParent() == 0 && SimpleSidebar::isPhotoFrame(*clip);
}

// Ein Objekt, dessen Farben der Stil nicht anfasst: Fotos, Mockups (zeigen den Entwurf), Platzhalter der Fotorahmen
bool skipped(const DrawObject& o)
{
    return node_cast<ImageObject>(&o) || node_cast<MockupObject>(&o) || photoFrameShape(o);
}

bool linkedColor(const StyleSheet& sheet, const QString& name)
{
    return !name.isEmpty() && sheet.color(name);
}

// --- Farben eines Objekts nach einer Abbildung -----------------------------------------------------------------------

using ColorFn = std::function<std::optional<Color>(const Color&)>;

bool mapOne(Color& c, const ColorFn& fn)
{
    const std::optional<Color> n = fn(c);
    if (!n || *n == c)
        return false;
    c = *n;
    return true;
}

// Neue Werte eines Objekts (ohne Kinder); nur gesetzt, was sich ändert. Die Schattenfarbe (meist Schwarz) bleibt.
struct Remapped {
    std::optional<Style> style;
    std::optional<QList<TextParagraph>> paragraphs;
    std::optional<BlockShadow> block;
    std::optional<Extrusion> extrusion;
    std::optional<ContourEffect> contour;
    std::optional<Color> accent;
    std::optional<TableObject::Look> look;
    std::optional<QList<Color>> chartColors;
    int ciKept = 0; // Stellen, die als Hausfarbe des CI verknüpft sind und bleiben

    bool any() const { return style || paragraphs || block || extrusion || contour || accent || look || chartColors; }
    void applyTo(DrawObject& o) const
    {
        if (style)
            o.setStyle(*style);
        if (paragraphs)
            if (auto* t = node_cast<TextObject>(&o))
                t->setParagraphs(*paragraphs);
        if (block)
            o.setBlockShadow(*block);
        if (extrusion)
            o.setExtrusion(*extrusion);
        if (contour)
            o.setContour(*contour);
        if (accent)
            if (auto* g = node_cast<GroupObject>(&o))
                g->setAccent(*accent);
        if (look)
            if (auto* t = node_cast<TableObject>(&o))
                t->setLook(*look);
        if (chartColors)
            if (auto* c = node_cast<ChartObject>(&o))
                c->setColors(*chartColors);
    }
};

Remapped remap(const DrawObject& o, const ColorFn& fn, const StyleSheet& sheet)
{
    Remapped r;
    Style s = o.style();
    bool styleChanged = false;
    const bool fillLinked = linkedColor(sheet, o.fillColorStyle());
    const bool strokeLinked = linkedColor(sheet, o.strokeColorStyle());
    // Füllung: gleichmässig, Verlaufsstufen, Maschen, zweifarbige Muster
    auto mapFill = [&](Fill& f) {
        bool changed = false;
        switch (f.type) {
        case Fill::Type::Solid: changed = mapOne(f.color, fn); break;
        case Fill::Type::Linear:
        case Fill::Type::Radial:
        case Fill::Type::Conical:
            for (GradientStop& st : f.stops)
                changed = mapOne(st.color, fn) || changed;
            break;
        case Fill::Type::Mesh:
            for (Color& c : f.mesh.colors)
                changed = mapOne(c, fn) || changed;
            break;
        case Fill::Type::Pattern:
            if (f.pattern.kind != PatternFill::Kind::Bitmap) {
                changed = mapOne(f.pattern.fg, fn) || changed;
                changed = mapOne(f.pattern.bg, fn) || changed;
            }
            break;
        case Fill::Type::None: break;
        }
        return changed;
    };
    if (fillLinked) {
        Fill probe = s.fill;
        if (mapFill(probe))
            ++r.ciKept;
    } else {
        styleChanged = mapFill(s.fill) || styleChanged;
    }
    if (s.stroke) {
        Color c = *s.stroke;
        if (mapOne(c, fn)) {
            if (strokeLinked) {
                ++r.ciKept;
            } else {
                s.stroke = c;
                styleChanged = true;
            }
        }
    }
    if (styleChanged)
        r.style = s;
    if (const auto* t = node_cast<TextObject>(&o); t && !t->isFollower()) {
        QList<TextParagraph> paragraphs = t->paragraphs();
        bool changed = false;
        for (TextParagraph& p : paragraphs)
            for (TextRun& run : p.runs)
                if (run.format.color) {
                    Color c = *run.format.color;
                    if (!mapOne(c, fn))
                        continue;
                    if (linkedColor(sheet, run.format.colorStyle)) {
                        ++r.ciKept;
                    } else {
                        run.format.color = c;
                        changed = true;
                    }
                }
        if (changed)
            r.paragraphs = paragraphs;
    }
    if (BlockShadow b = o.blockShadow(); b.active && mapOne(b.color, fn))
        r.block = b;
    if (Extrusion e = o.extrusion(); e.active && mapOne(e.color, fn))
        r.extrusion = e;
    if (ContourEffect c = o.contour(); c.active) {
        const bool a = mapOne(c.endFill, fn);
        const bool b = mapOne(c.endStroke, fn);
        if (a || b)
            r.contour = c;
    }
    if (const auto* g = node_cast<GroupObject>(&o); g && g->accent()) {
        Color c = *g->accent();
        if (mapOne(c, fn))
            r.accent = c;
    }
    if (const auto* t = node_cast<TableObject>(&o); t && t->look().accent) {
        TableObject::Look look = t->look();
        if (mapOne(*look.accent, fn))
            r.look = look;
    }
    if (const auto* chart = node_cast<ChartObject>(&o); chart && !chart->colors().isEmpty()) {
        QList<Color> colors = chart->colors();
        bool changed = false;
        for (Color& c : colors)
            changed = mapOne(c, fn) || changed;
        if (changed)
            r.chartColors = colors;
    }
    return r;
}

// Darf der Stil dieses Objekt umfärben? Gesperrte bleiben, ausser dem Seitenhintergrund (Ebene «Hintergrund» ist
// gesperrt, damit man ihn nicht verschiebt; seine Farbe gehört zum Stil)
bool recolorable(const Editor& editor, const DrawObject& o)
{
    if (skipped(o))
        return false;
    if (onBackgroundLayer(o))
        return true;
    for (const Node* n = o.parent(); n; n = n->parent())
        if (const auto* layer = node_cast<Layer>(n); layer && layer->locked())
            return false; // gesperrte Ebene (z. B. «CI: …» auf der Masterseite)
    return !editor.isLocked(o.id());
}

// Abbildung auf alle Objekte, die Stile und die Dokumentpalette anwenden; ein Rückgängig-Schritt. Rückgabe: geänderte
// Objekte; ciKept: Stellen mit Hausfarbe, die blieben. extra: weitere Änderungen in derselben Transaktion
int applyMapping(Editor& editor, const ColorFn& fn, const QString& label, const std::function<void(Transaction&, QJsonObject&)>& extra = {},
                 int* ciKept = nullptr)
{
    Document& doc = editor.document();
    const StyleSheet sheet = doc.styles();
    const ci::Link link = editor.ciLink();
    Transaction tx(doc, label);
    int changed = 0;
    int kept = 0;
    for (const DrawObject* o : doc.allObjects()) {
        if (!recolorable(editor, *o))
            continue;
        const Remapped r = remap(*o, fn, sheet);
        kept += r.ciKept;
        if (!r.any())
            continue;
        tx.modify<DrawObject>(o->id(), [&r](DrawObject& d) { r.applyTo(d); });
        ++changed;
    }
    // Stile (ohne Farbstile: das sind die Hausfarben; ohne gesperrte CI-Stile)
    StyleSheet styles = sheet;
    bool stylesChanged = false;
    for (ParagraphStyle& p : styles.paragraphs)
        if (p.chars.color && p.chars.colorStyle.isEmpty() && !link.isLocked(ci::Kind::Paragraph, p.name))
            stylesChanged = mapOne(*p.chars.color, fn) || stylesChanged;
    for (CharacterStyle& c : styles.characters)
        if (c.chars.color && c.chars.colorStyle.isEmpty() && !link.isLocked(ci::Kind::Character, c.name))
            stylesChanged = mapOne(*c.chars.color, fn) || stylesChanged;
    for (ObjectStyle& o : styles.objects) {
        if (o.style.fill.type == Fill::Type::Solid)
            stylesChanged = mapOne(o.style.fill.color, fn) || stylesChanged;
        if (o.style.stroke)
            stylesChanged = mapOne(*o.style.stroke, fn) || stylesChanged;
    }
    // Dokumentpalette (Hausfarben des CI bleiben)
    const QList<Color> ciColors = link.colors();
    QList<Color> palette = doc.paletteColors();
    bool paletteChanged = false;
    for (Color& c : palette)
        if (!ciColors.contains(c))
            paletteChanged = mapOne(c, fn) || paletteChanged;
    QJsonObject options = doc.masterPage().options();
    const QJsonObject before = options;
    if (stylesChanged)
        options[QStringLiteral("styles")] = styles.toJson();
    if (paletteChanged) {
        QJsonArray json;
        for (const Color& c : std::as_const(palette))
            json.append(c.toHex());
        options[QStringLiteral("palette")] = json;
    }
    // Hintergrundfarbe der Seiten
    if (options.value(QStringLiteral("doc/background/type")).toInt() == 1)
        if (std::optional<Color> c = Color::fromHex(options.value(QStringLiteral("doc/background/color")).toString()); c && mapOne(*c, fn))
            options[QStringLiteral("doc/background/color")] = c->toQColor().name();
    if (extra)
        extra(tx, options);
    if (options != before)
        tx.modify<Page>(doc.masterPage().id(), [&options](Page& p) { p.setOptions(options); });
    if (ciKept)
        *ciKept = kept;
    if (tx.isEmpty())
        return 0;
    tx.commit();
    return changed;
}

QJsonObject paletteJson(const Palette& p)
{
    QJsonArray colors;
    for (const Color& c : p.colors)
        colors.append(c.toHex());
    return {{QStringLiteral("id"), p.id}, {QStringLiteral("name"), p.name}, {QStringLiteral("colors"), colors}};
}

QJsonObject fontsJson(const FontPair& f)
{
    QJsonObject o{{QStringLiteral("id"), f.id}, {QStringLiteral("name"), f.name}, {QStringLiteral("heading"), f.heading}, {QStringLiteral("body"), f.body}};
    if (f.headingBold)
        o[QStringLiteral("headingBold")] = *f.headingBold;
    return o;
}

// --- Farben sammeln ------------------------------------------------------------------------------------------------

struct Sample {
    Color color;
    double weight = 0;
    double textArea = 0;
    double chars = 0;
    double background = 0;
};

void collect(const Editor& editor, QList<Sample>& out)
{
    const Document& doc = editor.document();
    const QJsonObject options = doc.masterPage().options();
    double pagesArea = 0;
    for (int i = 0; i < doc.pageCount(); ++i)
        pagesArea += doc.page(i).size().width() * doc.page(i).size().height();
    if (options.value(QStringLiteral("doc/background/type")).toInt() == 1)
        if (const std::optional<Color> c = Color::fromHex(options.value(QStringLiteral("doc/background/color")).toString()))
            out << Sample{opaque(*c), pagesArea, 0, 0, pagesArea};
    auto add = [&out](const Color& c, double weight, double textArea = 0, double chars = 0, double background = 0) {
        if (c.a < 40 || weight <= 0)
            return;
        out << Sample{opaque(c), weight, textArea, chars, background};
    };
    for (const DrawObject* o : doc.allObjects()) {
        if (o->childCount() > 0 || skipped(*o) || hiddenInTree(*o))
            continue;
        const QRectF b = o->boundingRect();
        const QSizeF page = pageSizeOf(doc, *o);
        const double pageArea = std::max(1.0, page.width() * page.height());
        const double area = std::clamp(b.width() * b.height(), 0.0, pageArea * 1.2);
        const Style& s = o->style();
        if (const auto* t = node_cast<TextObject>(o)) {
            if (t->isFollower())
                continue;
            double total = 0;
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs)
                    total += r.text.size();
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs) {
                    std::optional<Color> c = r.format.color;
                    if (!c && s.fill.type == Fill::Type::Solid)
                        c = s.fill.color;
                    if (!c || r.text.isEmpty())
                        continue;
                    const double share = r.text.size() / std::max(1.0, total);
                    const double textArea = area * 0.4 * share;
                    add(*c, textArea, textArea, r.text.size());
                }
        } else {
            // Seitenhintergrund: Ebene «Hintergrund» oder (fast) die ganze Seite
            const bool background = onBackgroundLayer(*o) || area >= pageArea * 0.85;
            const double bg = background ? area : 0;
            switch (s.fill.type) {
            case Fill::Type::Solid: add(s.fill.color, area, 0, 0, bg); break;
            case Fill::Type::Linear:
            case Fill::Type::Radial:
            case Fill::Type::Conical:
                for (const GradientStop& st : s.fill.stops)
                    add(st.color, area / std::max<qsizetype>(1, s.fill.stops.size()), 0, 0, bg / std::max<qsizetype>(1, s.fill.stops.size()));
                break;
            case Fill::Type::Mesh:
                for (const Color& c : s.fill.mesh.colors)
                    add(c, area / std::max<qsizetype>(1, s.fill.mesh.colors.size()));
                break;
            case Fill::Type::Pattern:
                if (s.fill.pattern.kind != PatternFill::Kind::Bitmap) {
                    add(s.fill.pattern.fg, area / 2, 0, 0, bg / 2);
                    add(s.fill.pattern.bg, area / 2, 0, 0, bg / 2);
                }
                break;
            case Fill::Type::None: break;
            }
            if (const auto* table = node_cast<TableObject>(o); table && table->look().accent)
                add(*table->look().accent, area * 0.3);
        }
        if (s.stroke && s.strokeWidth > 0)
            add(*s.stroke, (b.width() + b.height()) * 2.0 * s.strokeWidth);
        if (o->blockShadow().active)
            add(o->blockShadow().color, area * 0.3);
        if (o->extrusion().active)
            add(o->extrusion().color, area * 0.3);
    }
}

} // namespace

// --- Rollen ------------------------------------------------------------------------------------------------------------

QString roleName(Role role)
{
    switch (role) {
    case Role::Main: return SimpleSidebar::tr("Hauptfarbe");
    case Role::Second: return SimpleSidebar::tr("Zweitfarbe");
    case Role::Accent: return SimpleSidebar::tr("Akzent");
    case Role::Background: return SimpleSidebar::tr("Hintergrund");
    case Role::Text: return SimpleSidebar::tr("Text");
    }
    return {};
}

QString roleShort(Role role)
{
    switch (role) {
    case Role::Main: return SimpleSidebar::tr("Haupt", "Farbrolle, kurz");
    case Role::Second: return SimpleSidebar::tr("Zweit", "Farbrolle, kurz");
    case Role::Accent: return SimpleSidebar::tr("Akzent", "Farbrolle, kurz");
    case Role::Background: return SimpleSidebar::tr("Grund", "Farbrolle Hintergrund, kurz");
    case Role::Text: return SimpleSidebar::tr("Text", "Farbrolle, kurz");
    }
    return {};
}

bool Roles::isEmpty() const
{
    return std::none_of(colors.begin(), colors.end(), [](const std::optional<Color>& c) { return c.has_value(); });
}

Analysis analyze(const Editor& editor)
{
    QList<Sample> samples;
    collect(editor, samples);
    std::stable_sort(samples.begin(), samples.end(), [](const Sample& a, const Sample& b) { return a.weight > b.weight; });
    Analysis out;
    for (const Sample& s : std::as_const(samples)) {
        ColorGroup* into = nullptr;
        double best = kSameColor;
        for (ColorGroup& g : out.groups)
            if (const double d = deltaE(g.color, s.color); d < best) {
                best = d;
                into = &g;
            }
        if (!into) {
            out.groups.append(ColorGroup{s.color, 0, 0, 0, 0, {}, std::nullopt});
            into = &out.groups.last();
        }
        into->weight += s.weight;
        into->textArea += s.textArea;
        into->chars += s.chars;
        into->background += s.background;
        if (!into->members.contains(s.color))
            into->members << s.color;
    }
    std::stable_sort(out.groups.begin(), out.groups.end(), [](const ColorGroup& a, const ColorGroup& b) { return a.weight > b.weight; });
    double total = 0;
    for (const ColorGroup& g : std::as_const(out.groups))
        total += g.weight;
    auto take = [&out](int index, Role role) {
        if (index < 0)
            return;
        out.groups[index].role = role;
        out.roles.colors[std::size_t(role)] = out.groups[index].color;
    };
    // Gewählte Palette (Stil des Dokuments): ihre Farben behalten ihre Rollen, auch wenn z. B. eine zarte Zweitfarbe
    // weniger Fläche hat als eine Tönung der Hauptfarbe
    if (const Stored stored = docstyle::stored(editor.document()); stored.palette) {
        for (const Role role : {Role::Background, Role::Text, Role::Main, Role::Second, Role::Accent}) {
            const Color wanted = opaque(stored.palette->colors[std::size_t(role)]);
            if (out.roles.at(role))
                continue;
            for (int i = 0; i < out.groups.size(); ++i)
                if (!out.groups[i].role && out.groups[i].members.contains(wanted)) {
                    out.groups[i].color = wanted; // die Palettenfarbe vertritt ihre Gruppe
                    take(i, role);
                    break;
                }
        }
    }
    // Hintergrund: meiste Fläche als Seitenhintergrund
    int background = -1;
    for (int i = 0; i < out.groups.size() && !out.roles.at(Role::Background); ++i)
        if (!out.groups[i].role && out.groups[i].background > 0 && (background < 0 || out.groups[i].background > out.groups[background].background))
            background = i;
    take(background, Role::Background);
    for (int i = 0; i < out.groups.size(); ++i)
        if (out.groups[i].role == Role::Background)
            background = i;
    if (background >= 0) {
        const QJsonObject options = editor.document().masterPage().options();
        if (options.value(QStringLiteral("doc/background/type")).toInt() == 1)
            if (const std::optional<Color> c = Color::fromHex(options.value(QStringLiteral("doc/background/color")).toString()))
                out.pageBackground = out.groups[background].members.contains(opaque(*c));
    }
    // Text: meiste Zeichen, und die Gruppe ist überwiegend Schrift (oder unbunt)
    int text = -1;
    for (int i = 0; i < out.groups.size() && !out.roles.at(Role::Text); ++i) {
        const ColorGroup& g = out.groups[i];
        if (out.groups[i].role || g.chars <= 0)
            continue;
        if (g.textArea < g.weight * 0.5 && chroma(g.color) >= kColorful)
            continue;
        if (text < 0 || g.chars > out.groups[text].chars)
            text = i;
    }
    take(text, Role::Text);
    // Haupt- und Zweitfarbe: die schwersten bunten Gruppen, sonst die schwersten übrigen (ohne fast Weiss); Akzent: die
    // kräftigste übrige bunte
    QList<int> rest;
    for (int i = 0; i < out.groups.size(); ++i)
        if (!out.groups[i].role && out.groups[i].weight >= total * 0.002 && !nearWhite(out.groups[i].color))
            rest << i;
    auto pick = [&](bool colorful) {
        for (int i : std::as_const(rest))
            if (!out.groups[i].role && (!colorful || chroma(out.groups[i].color) >= kColorful))
                return i;
        return -1;
    };
    if (!out.roles.at(Role::Main)) {
        int main = pick(true);
        if (main < 0)
            main = pick(false);
        take(main, Role::Main);
    }
    if (!out.roles.at(Role::Second)) {
        int second = pick(true);
        if (second < 0)
            second = pick(false);
        take(second, Role::Second);
    }
    // Akzente sind oft klein (Punkt, Stern): hier zählt schon ein Bruchteil der Fläche
    int accent = -1;
    double score = 0;
    for (int i = 0; i < out.groups.size() && !out.roles.at(Role::Accent); ++i)
        if (!out.groups[i].role && out.groups[i].weight >= total * 0.0002 && chroma(out.groups[i].color) >= kColorful)
            if (const double sc = chroma(out.groups[i].color) * std::sqrt(out.groups[i].weight); sc > score) {
                score = sc;
                accent = i;
            }
    take(accent, Role::Accent);
    return out;
}

Color mapTint(const Color& c, const Color& from, const Color& to)
{
    if (opaque(c) == opaque(from))
        return Color(to.r, to.g, to.b, c.a);
    const graphics::LabColor lc = labOf(c), lf = labOf(from), lt = labOf(to);
    // Helligkeit: der Abstand zur Ausgangsfarbe im Verhältnis zum Platz bis Weiss bzw. Schwarz
    const double d = lc.L - lf.L;
    const double L = d >= 0 ? lt.L + d * (100.0 - lt.L) / std::max(1.0, 100.0 - lf.L) : lt.L + d * lt.L / std::max(1.0, lf.L);
    // Buntheit im Verhältnis zur Ausgangsfarbe, Farbton der Zielfarbe
    const double cf = std::hypot(lf.a, lf.b), cc = std::hypot(lc.a, lc.b);
    const double f = cf < 4.0 ? 1.0 : std::clamp(cc / cf, 0.0, 1.6);
    return graphics::colorOfLab({std::clamp(L, 0.0, 100.0), lt.a * f, lt.b * f}, c.a);
}

// --- Paletten ----------------------------------------------------------------------------------------------------------

// Paletten und Schriftpaare aus den Daten (ROKA 17.12.2026: data/elements-palettes.rcc, tools/element-export)
const QJsonObject& paletteData()
{
    static QJsonObject data;
    static int generation = -1;
    if (generation != elementdata::generation()) {
        data = elementdata::readJson(QStringLiteral("palettes"), QStringLiteral("index.json"));
        generation = elementdata::generation();
    }
    return data;
}

const QList<Palette>& palettes()
{
    static QList<Palette> list;
    static QString language;
    const QString now = SimpleSidebar::tr("Hauptfarbe") + QString::number(elementdata::generation()); // Sprache gewechselt: Namen neu
    if (!list.isEmpty() && language == now)
        return list;
    language = now;
    list.clear();
    for (const QJsonValue v : paletteData().value(QLatin1String("palettes")).toArray()) {
        const QJsonObject o = v.toObject();
        Palette p;
        p.id = o.value(QLatin1String("id")).toString();
        p.name = elementdata::text(o.value(QLatin1String("name")));
        const QJsonArray colors = o.value(QLatin1String("colors")).toArray();
        for (int i = 0; i < RoleCount; ++i)
            p.colors[std::size_t(i)] = Color::fromHex(colors.at(i).toString()).value_or(Color(0, 0, 0));
        list << p;
    }
    return list;
}

const Palette* findPalette(const QString& id)
{
    for (const Palette& p : palettes())
        if (p.id == id)
            return &p;
    return nullptr;
}

std::optional<Palette> ciPalette(const Editor& editor)
{
    const ci::Link link = editor.ciLink();
    if (link.isEmpty())
        return std::nullopt;
    QList<Color> colorful, neutral;
    for (const Color& c : link.colors())
        (chroma(c) >= kColorful ? colorful : neutral) << opaque(c);
    if (colorful.isEmpty() && neutral.isEmpty())
        return std::nullopt;
    Palette p;
    p.id = QStringLiteral("ci");
    p.name = SimpleSidebar::tr("Hausfarben «%1»").arg(link.name);
    const QList<Color> all = colorful + neutral;
    p.colors[std::size_t(Role::Main)] = all.value(0);
    p.colors[std::size_t(Role::Second)] = all.value(1, all.value(0));
    p.colors[std::size_t(Role::Accent)] = all.value(2, all.value(1, all.value(0)));
    // Hintergrund: Weiss, wenn erlaubt, sonst die hellste; Text: Textfarbe des CI, sonst die dunkelste
    Color lightest(255, 255, 255), darkest(0, 0, 0);
    double light = -1, dark = 101;
    for (const Color& c : all) {
        if (lightness(c) > light) {
            light = lightness(c);
            lightest = c;
        }
        if (lightness(c) < dark) {
            dark = lightness(c);
            darkest = c;
        }
    }
    p.colors[std::size_t(Role::Background)] = link.allowsColor(Color(255, 255, 255)) ? Color(255, 255, 255) : lightest;
    p.colors[std::size_t(Role::Text)] = link.textColor().value_or(darkest);
    return p;
}

QList<Color> photoColors(const Editor& editor, int max, const QString& imageKey)
{
    // Bilder: die der aktuellen Seite zuerst, höchstens 12 (bzw. nur das angegebene)
    QStringList keys;
    if (!imageKey.isEmpty())
        keys << imageKey;
    std::function<void(const Node&)> walk = [&](const Node& n) {
        if (const auto* img = node_cast<ImageObject>(&n)) {
            if (!keys.contains(img->key()))
                keys << img->key();
            return;
        }
        for (int i = 0; i < n.childCount(); ++i)
            walk(*n.child(i));
    };
    if (imageKey.isEmpty()) {
        walk(editor.currentPage());
        for (const DrawObject* o : editor.document().allObjects())
            if (const auto* img = node_cast<ImageObject>(o); img && !keys.contains(img->key()))
                keys << img->key();
    }
    while (keys.size() > 12)
        keys.removeLast();
    if (keys.isEmpty())
        return {};
    static QHash<QString, QList<Color>> cache;
    const QString cacheKey = keys.join(QLatin1Char('|')) + QLatin1Char('#') + QString::number(max);
    if (const auto it = cache.constFind(cacheKey); it != cache.constEnd())
        return *it;
    QList<QImage> images;
    for (const QString& key : std::as_const(keys))
        images << imagepool::displayImage(key, QSize(96, 96));
    QList<Color> out;
    for (const trace::PaletteEntry& e : trace::dominantColors(images, std::max(max + 2, 6))) {
        const Color c = Color::fromQColor(e.color);
        if (std::none_of(out.cbegin(), out.cend(), [&c](const Color& o) { return labDistance(o, c) < 10.0; }))
            out << opaque(c);
        if (out.size() >= max)
            break;
    }
    if (cache.size() > 64)
        cache.clear();
    cache.insert(cacheKey, out);
    return out;
}

std::optional<Palette> photoPalette(const Editor& editor, const QString& imageKey)
{
    const QList<Color> colors = photoColors(editor, 8, imageKey);
    if (colors.size() < 2)
        return std::nullopt;
    QList<Color> byChroma = colors;
    std::stable_sort(byChroma.begin(), byChroma.end(), [](const Color& a, const Color& b) {
        // kräftig und mittelhell zuerst
        auto score = [](const Color& c) { return chroma(c) - std::abs(lightness(c) - 55.0) * 0.3; };
        return score(a) > score(b);
    });
    Color lightest = colors.first(), darkest = colors.first();
    for (const Color& c : colors) {
        if (lightness(c) > lightness(lightest))
            lightest = c;
        if (lightness(c) < lightness(darkest))
            darkest = c;
    }
    Palette p;
    p.id = QStringLiteral("photos");
    p.name = SimpleSidebar::tr("Farben aus Fotos");
    const Color main = byChroma.value(0);
    Color second = byChroma.value(1, main);
    for (const Color& c : std::as_const(byChroma))
        if (labDistance(c, main) > 24.0) {
            second = c;
            break;
        }
    Color accent = mixColor(main, Color(255, 255, 255), 0.45);
    for (const Color& c : std::as_const(byChroma))
        if (labDistance(c, main) > 24.0 && labDistance(c, second) > 24.0) {
            accent = c;
            break;
        }
    p.colors[std::size_t(Role::Main)] = main;
    p.colors[std::size_t(Role::Second)] = second;
    p.colors[std::size_t(Role::Accent)] = accent;
    // Hintergrund ganz hell (aufgehellt, falls nötig), Text ganz dunkel: gut lesbar
    p.colors[std::size_t(Role::Background)] = lightness(lightest) >= 92.0 ? lightest : mixColor(lightest, Color(255, 255, 255), 0.75);
    p.colors[std::size_t(Role::Text)] = lightness(darkest) <= 25.0 ? darkest : mixColor(darkest, Color(0, 0, 0), 0.6);
    return p;
}

// --- Schriftpaare --------------------------------------------------------------------------------------------------

const QList<FontPair>& fontPairs()
{
    static QList<FontPair> list;
    static QString language;
    const QString now = SimpleSidebar::tr("Klassisch") + QString::number(elementdata::generation());
    if (!list.isEmpty() && language == now)
        return list;
    language = now;
    list.clear();
    for (const QJsonValue v : paletteData().value(QLatin1String("fontPairs")).toArray()) {
        const QJsonObject o = v.toObject();
        std::optional<bool> bold;
        if (o.contains(QLatin1String("headingBold")))
            bold = o.value(QLatin1String("headingBold")).toBool();
        list << FontPair{o.value(QLatin1String("id")).toString(), elementdata::text(o.value(QLatin1String("name"))),
                         o.value(QLatin1String("heading")).toString(), o.value(QLatin1String("body")).toString(), bold};
    }
    return list;
}

const FontPair* findFontPair(const QString& id)
{
    for (const FontPair& p : fontPairs())
        if (p.id == id)
            return &p;
    return nullptr;
}

std::optional<FontPair> ciFontPair(const Editor& editor)
{
    const ci::Link link = editor.ciLink();
    if (link.isEmpty())
        return std::nullopt;
    const StyleSheet sheet = editor.styles();
    QString heading, body;
    // Titelstil (grösster Absatzstil des CI) und Grundstil
    double biggest = 0;
    for (const ParagraphStyle& p : sheet.paragraphs) {
        if (!link.find(ci::Kind::Paragraph, p.name))
            continue;
        if (p.chars.sizePt > biggest) {
            biggest = p.chars.sizePt;
            heading = p.chars.family;
        }
        if (p.name == link.baseParagraphStyle())
            body = p.chars.family;
    }
    const QStringList fonts = link.fonts();
    if (heading.isEmpty())
        heading = fonts.value(0);
    if (body.isEmpty())
        body = fonts.value(1, heading);
    if (heading.isEmpty())
        return std::nullopt;
    return FontPair{QStringLiteral("ci"), SimpleSidebar::tr("Schriften «%1»").arg(link.name), heading, body, std::nullopt};
}

bool fontAvailable(const QString& family)
{
    if (family.isEmpty())
        return false;
    if (QFontDatabase::hasFamily(TextObject::resolvedFamily(family)))
        return true;
    bundledfonts::loadForDocument({family});
    return QFontDatabase::hasFamily(TextObject::resolvedFamily(family));
}

bool pairAvailable(const FontPair& pair)
{
    return fontAvailable(pair.heading) && fontAvailable(pair.body);
}

bool foreignColorsAllowed(const Editor& editor)
{
    const ci::Link link = editor.ciLink();
    return link.isEmpty() || link.foreignColors;
}

bool foreignFontsAllowed(const Editor& editor)
{
    const ci::Link link = editor.ciLink();
    return link.isEmpty() || link.foreignFonts;
}

// --- Brandings -----------------------------------------------------------------------------------------------------------

const QList<BrandingCategory>& brandingCategories()
{
    static QList<BrandingCategory> list;
    static QString language;
    const QString now = SimpleSidebar::tr("Hauptfarbe") + QString::number(elementdata::generation());
    if (!list.isEmpty() && language == now)
        return list;
    language = now;
    list.clear();
    for (const QJsonValue v : paletteData().value(QLatin1String("brandingCategories")).toArray()) {
        const QJsonObject o = v.toObject();
        list << BrandingCategory{o.value(QLatin1String("id")).toString(), elementdata::text(o.value(QLatin1String("name")))};
    }
    return list;
}

const QList<Branding>& brandings()
{
    static QList<Branding> list;
    static QString language;
    const QString now = SimpleSidebar::tr("Hauptfarbe") + QString::number(elementdata::generation());
    if (!list.isEmpty() && language == now)
        return list;
    language = now;
    list.clear();
    for (const QJsonValue v : paletteData().value(QLatin1String("brandings")).toArray()) {
        const QJsonObject o = v.toObject();
        const Palette* palette = findPalette(o.value(QLatin1String("palette")).toString());
        const FontPair* fonts = findFontPair(o.value(QLatin1String("fontPair")).toString());
        if (!palette || !fonts)
            continue;
        Branding b;
        b.id = o.value(QLatin1String("id")).toString();
        b.name = o.contains(QLatin1String("name")) ? elementdata::text(o.value(QLatin1String("name"))) : palette->name;
        b.category = o.value(QLatin1String("category")).toString();
        b.palette = *palette;
        b.fonts = *fonts;
        list << b;
    }
    return list;
}

const Branding* findBranding(const QString& id)
{
    for (const Branding& b : brandings())
        if (b.id == id)
            return &b;
    return nullptr;
}

QList<const Branding*> brandingsIn(const QString& category)
{
    QList<const Branding*> out;
    for (const Branding& b : brandings())
        if (b.category == category)
            out << &b;
    return out;
}

std::optional<Branding> ciBranding(const Editor& editor)
{
    const std::optional<Palette> palette = ciPalette(editor);
    const std::optional<FontPair> fonts = ciFontPair(editor);
    if (!palette && !fonts)
        return std::nullopt;
    Branding b;
    b.id = QStringLiteral("ci");
    b.name = SimpleSidebar::tr("CI «%1»").arg(editor.ciLink().name);
    b.ci = true;
    b.hasPalette = palette.has_value();
    b.hasFonts = fonts.has_value();
    if (palette)
        b.palette = *palette;
    else
        b.palette.colors = {Color(0x4a, 0x6f, 0xa5), Color(0x9a, 0xb0, 0xc8), Color(0xf6, 0xb9, 0x3b), Color(255, 255, 255), Color(0x1f, 0x29, 0x37)};
    if (fonts)
        b.fonts = *fonts;
    else
        b.fonts = FontPair{QStringLiteral("ci"), b.name, QStringLiteral("Inter"), QStringLiteral("Inter"), std::nullopt};
    return b;
}

bool brandingAvailable(const Branding& branding)
{
    return !branding.hasFonts || pairAvailable(branding.fonts);
}

std::optional<FontPair> documentFonts(const Editor& editor)
{
    QHash<QString, double> chars;
    QString heading;
    double biggest = 0;
    for (const DrawObject* o : editor.document().allObjects()) {
        const auto* t = node_cast<TextObject>(o);
        if (!t || t->isFollower() || skipped(*o) || hiddenInTree(*o))
            continue;
        for (const TextParagraph& p : t->paragraphs())
            for (const TextRun& r : p.runs) {
                if (r.text.trimmed().isEmpty() || r.format.family.isEmpty())
                    continue;
                chars[r.format.family] += r.text.size();
                if (r.format.sizePt > biggest) {
                    biggest = r.format.sizePt;
                    heading = r.format.family;
                }
            }
    }
    if (chars.isEmpty()) {
        if (const Stored s = stored(editor.document()); s.fonts)
            return s.fonts;
        return std::nullopt;
    }
    QString body;
    double most = -1;
    for (auto it = chars.cbegin(); it != chars.cend(); ++it)
        if (it.value() > most || (it.value() == most && it.key() < body)) {
            most = it.value();
            body = it.key();
        }
    return FontPair{QStringLiteral("document"), QString(), heading, body, std::nullopt};
}

// --- Anwenden ----------------------------------------------------------------------------------------------------------

namespace {

// Abbildung der Farben nach Rollen: jede Farbe einer Rollengruppe geht auf die neue Farbe der Rolle (Tönungen relativ);
// übrige getönte Gruppen (auch zarte Tönungen) folgen der nächsten Rolle (Haupt, Zweit, Akzent). Weiss, Grau und Schwarz
// ohne Rolle bleiben. target: neue Farbe einer Rolle, leer = bleibt
ColorFn roleMapping(const Analysis& analysis, const std::function<std::optional<Color>(Role)>& target)
{
    auto targetOf = std::make_shared<QHash<quint32, Color>>(); // Farbe (ohne Deckkraft) -> neue Farbe
    QList<int> roleGroups;
    for (int i = 0; i < analysis.groups.size(); ++i) {
        const ColorGroup& g = analysis.groups[i];
        if (!g.role)
            continue;
        roleGroups << i;
        if (const std::optional<Color> to = target(*g.role))
            for (const Color& m : g.members)
                targetOf->insert(rgbKey(m), mapTint(m, g.color, *to));
    }
    // Nächste Rolle nach dem Farbton (eine Tönung hat den Farbton ihrer Farbe, aber eine andere Helligkeit)
    auto hue = [](const Color& c) {
        const graphics::LabColor l = labOf(c);
        return std::atan2(l.b, l.a) * 180.0 / 3.14159265358979;
    };
    for (const ColorGroup& g : analysis.groups) {
        if (g.role || chroma(g.color) < 4.0)
            continue;
        const ColorGroup* nearest = nullptr;
        double best = 1e9;
        for (int i : std::as_const(roleGroups)) {
            const ColorGroup& r = analysis.groups[i];
            if (*r.role == Role::Background || *r.role == Role::Text || chroma(r.color) < 4.0)
                continue;
            double d = std::abs(hue(r.color) - hue(g.color));
            d = std::min(d, 360.0 - d);
            if (d < best) {
                best = d;
                nearest = &r;
            }
        }
        if (!nearest)
            continue;
        const std::optional<Color> roleTo = target(*nearest->role);
        if (!roleTo)
            continue;
        const Color to = mapTint(g.color, nearest->color, *roleTo);
        for (const Color& m : g.members)
            targetOf->insert(rgbKey(m), mapTint(m, g.color, to));
    }
    return [targetOf](const Color& c) -> std::optional<Color> {
        const auto it = targetOf->constFind(rgbKey(c));
        if (it == targetOf->constEnd())
            return std::nullopt;
        return Color(it->r, it->g, it->b, c.a);
    };
}

} // namespace

namespace {

// Palette aus dem Dokument abgeleitet (Dokumente ohne gespeicherten Stil): die Farben der Rollen aus der Analyse, übrige
// aus dem CI bzw. einer ruhigen Grundpalette
Palette derivedPalette(const Editor& editor, const Analysis& analysis)
{
    Palette p;
    p.id = QStringLiteral("own");
    p.name = SimpleSidebar::tr("Eigene Farben");
    p.colors = {Color(0x4a, 0x6f, 0xa5), Color(0xf6, 0xb9, 0x3b), Color(0xd1, 0x49, 0x5b), Color(255, 255, 255), Color(0x1f, 0x29, 0x37)};
    if (editor.hasCi())
        if (const std::optional<Palette> c = ciPalette(editor))
            p.colors = c->colors;
    for (int i = 0; i < RoleCount; ++i)
        if (const std::optional<Color> c = analysis.roles.at(Role(i)))
            p.colors[std::size_t(i)] = *c;
    return p;
}

} // namespace

CurrentStyle currentStyle(const Editor& editor)
{
    CurrentStyle style;
    const Stored st = stored(editor.document());
    style.palette = st.palette ? *st.palette : derivedPalette(editor, analyze(editor));
    if (const std::optional<FontPair> f = documentFonts(editor))
        style.fonts = *f;
    else if (const std::optional<FontPair> c = editor.hasCi() ? ciFontPair(editor) : std::nullopt)
        style.fonts = *c;
    else {
        style.fonts.id = QStringLiteral("default");
        style.fonts.heading = style.fonts.body = QStringLiteral("Public Sans");
    }
    style.brandingId = st.brandingId;
    style.name = st.brandingName;
    style.modified = st.modified;
    // Ältere Dokumente: Palette und Schriftpaar eines Brandings wiedererkennen
    if (style.name.isEmpty() && st.palette && st.fonts)
        for (const Branding& b : brandings())
            if (b.palette.id == st.palette->id && b.fonts.id == st.fonts->id) {
                style.brandingId = b.id;
                style.name = b.name;
                break;
            }
    style.own = style.name.isEmpty();
    if (style.own)
        style.name = SimpleSidebar::tr("Eigener Stil");
    return style;
}

namespace {

// --- Lesbare Schrift nach dem Umfärben ---------------------------------------------------------------------------------
// ROKA 24.12.2026: «Wald» färbte den Titel hellgrün auf Weiss (2,4 : 1), dunkle Paletten liessen Mengentext dunkel auf
// dunklem Grund, Überschriften blieben hellgrün auf einem gelben Verlauf. Nach dem Umfärben bekommt eine Schrift mit zu
// wenig Kontrast eine lesbare Farbe, wenn das Umfärben sie schwächer gemacht oder ihre Farbe geändert hat: bunte Schrift
// behält ihren Farbton und wird dunkler bzw. heller, neutrale nimmt die Text- oder Hintergrundfarbe der Palette. Der Grund
// ist die oberste deckende Fläche unter der Schrift (Masterseite, Seite, Gruppen; bei linearen Verläufen die Farbe an der
// Stelle, bei anderen jede Stufe), sonst der Seitenhintergrund. Schrift auf Fotos, Fotorahmen, Mustern, über hellen und dunklen Flächen zugleich und durchsichtige
// Schrift (Wasserzeichen) bleiben, wie sie sind.

constexpr double kTitleContrast = 3.0; // grosse Schrift (ab 18 pt, fett ab 14 pt; WCAG, wie die Druckprüfung)
constexpr double kTextContrast = 4.5;  // Mengentext

double contrastOf(const Color& a, const Color& b)
{
    return theme::contrast(opaque(a).toQColor(), opaque(b).toQColor());
}

// Schwächster Kontrast von ink zu den Farben des Grunds
double contrastOf(const Color& ink, const QList<Color>& ground)
{
    double weakest = 99.0;
    for (const Color& g : ground)
        weakest = std::min(weakest, contrastOf(ink, g));
    return weakest;
}

// Eine Fläche unter der Schrift: ihre Farben (Verlauf: jede Stufe); leer = unklar (Foto, Fotorahmen, Tabelle, Muster,
// durchsichtig)
struct Patch {
    QPainterPath area;
    QList<Color> colors;
    // Linearer Verlauf: die Farbe an der Stelle selbst (Video 76: Untertitel oben links auf dem dunklen Teil eines Bands,
    // das nach rechts unten hell wird). Sonst gelten alle Farben
    std::optional<Fill> linear;
    QTransform toLocal; // Dokument -> lokal
    QRectF bounds;      // lokales Begrenzungsrechteck der Grundform (Bezug der Verlaufsachse)

    QList<Color> colorsAt(const QPointF& at) const
    {
        if (!linear || colors.isEmpty())
            return colors;
        const QPointF local = toLocal.map(at);
        auto inBounds = [this](const QPointF& u) { return QPointF(bounds.left() + u.x() * bounds.width(), bounds.top() + u.y() * bounds.height()); };
        const QPointF s = inBounds(linear->start), d = inBounds(linear->end) - s;
        const double len2 = QPointF::dotProduct(d, d);
        if (len2 < 1e-12)
            return colors;
        const double t = std::clamp(QPointF::dotProduct(local - s, d) / len2, 0.0, 1.0);
        const QList<GradientStop>& stops = linear->stops;
        if (t <= stops.first().position)
            return {stops.first().color};
        for (qsizetype i = 0; i + 1 < stops.size(); ++i) {
            const GradientStop &a = stops[i], &b = stops[i + 1];
            if (t > b.position)
                continue;
            const double span = b.position - a.position, f = span > 1e-9 ? (t - a.position) / span : 1.0;
            auto mix = [f](int x, int y) { return int(std::lround(x + (y - x) * f)); };
            return {Color(mix(a.color.r, b.color.r), mix(a.color.g, b.color.g), mix(a.color.b, b.color.b), mix(a.color.a, b.color.a))};
        }
        return {stops.last().color};
    }
};

std::optional<Patch> patchOf(const DrawObject& o)
{
    const bool unclear = node_cast<ImageObject>(&o) || node_cast<MockupObject>(&o) || node_cast<SuperClipObject>(&o) ||
                         node_cast<TableObject>(&o) || node_cast<ChartObject>(&o) || o.transparency().isActive() ||
                         o.blendMode() != BlendMode::Normal;
    const Fill& f = o.style().fill;
    if (!unclear && f.type == Fill::Type::None)
        return std::nullopt;
    Patch patch;
    patch.area = o.path();
    if (patch.area.isEmpty())
        return std::nullopt;
    if (unclear)
        return patch;
    if (f.type == Fill::Type::Solid) {
        if (f.color.a >= 240)
            patch.colors << f.color;
    } else if ((f.type == Fill::Type::Linear || f.type == Fill::Type::Radial || f.type == Fill::Type::Conical) && !f.stops.isEmpty()) {
        bool solid = true;
        for (const GradientStop& st : f.stops) {
            patch.colors << st.color;
            solid = solid && st.color.a >= 240;
        }
        if (!solid)
            patch.colors.clear();
        bool invertible = false;
        const QTransform inverse = o.transform().inverted(&invertible);
        if (f.type == Fill::Type::Linear && !patch.colors.isEmpty() && invertible && o.envelopes().isEmpty()) {
            patch.linear = f;
            patch.linear->sortStops();
            patch.toLocal = inverse;
            patch.bounds = o.localPath().boundingRect();
        }
    }
    return patch;
}

double textTarget(const TextObject& t)
{
    const double scale = std::sqrt(std::abs(t.transform().determinant()));
    for (const TextParagraph& p : t.paragraphs())
        for (const TextRun& run : p.runs)
            if (!run.text.trimmed().isEmpty() && run.format.sizePt * scale < (run.format.bold ? 14.0 : 18.0))
                return kTextContrast;
    return kTitleContrast;
}

// Grund unter der Schrift an fünf Stellen der Schriftfläche: alle Farben dort; leer = unklar (Foto o. ä., oder helle und
// dunkle Flächen zugleich: dort hilft keine einzelne Schriftfarbe)
QList<Color> groundOf(const TextObject& t, const QList<Patch>& below, const Color& page)
{
    QRectF r = t.path().boundingRect();
    if (r.isEmpty())
        r = t.boundingRect();
    if (r.isEmpty())
        return {};
    QList<Color> colors;
    for (const QPointF& f : {QPointF(0.5, 0.5), QPointF(0.2, 0.3), QPointF(0.8, 0.3), QPointF(0.2, 0.7), QPointF(0.8, 0.7)}) {
        const QPointF at(r.left() + f.x() * r.width(), r.top() + f.y() * r.height());
        QList<Color> here{page};
        for (qsizetype i = below.size() - 1; i >= 0; --i)
            if (below[i].area.contains(at)) {
                if (below[i].colors.isEmpty())
                    return {};
                here = below[i].colorsAt(at);
                break;
            }
        for (const Color& c : std::as_const(here))
            if (!colors.contains(c))
                colors << c;
    }
    double lo = 100, hi = 0;
    for (const Color& c : std::as_const(colors)) {
        lo = std::min(lo, lightness(c));
        hi = std::max(hi, lightness(c));
    }
    if (lo < 50.0 && hi >= 50.0 && hi - lo > 40.0)
        return {};
    return colors;
}

// Farben der Schrift (Läufe ohne eigene Farbe: Füllung des Textobjekts)
QList<Color> inksOf(const TextObject& t)
{
    QList<Color> inks;
    for (const TextParagraph& p : t.paragraphs())
        for (const TextRun& run : p.runs) {
            if (run.text.trimmed().isEmpty())
                continue;
            std::optional<Color> ink = run.format.color;
            if (!ink && t.style().fill.type == Fill::Type::Solid)
                ink = t.style().fill.color;
            if (ink && !inks.contains(*ink))
                inks << *ink;
        }
    return inks;
}

// Schwächste Stelle der Schrift auf ihrem Grund; leer = keine Farbe zu prüfen
std::optional<double> weakestContrast(const TextObject& t, const QList<Color>& ground)
{
    std::optional<double> weakest;
    for (const Color& ink : inksOf(t))
        weakest = std::min(weakest.value_or(99.0), contrastOf(ink, ground));
    return weakest;
}

struct TextGround {
    NodeId id = InvalidNodeId;
    QList<Color> ground;
    double target = kTextContrast;
};

void collectTexts(const Editor& editor, const DrawObject& o, QList<Patch>& below, const Color& page, QList<TextGround>& out)
{
    if (o.hidden())
        return;
    if (const auto* t = node_cast<TextObject>(&o)) {
        if (!t->isFollower() && recolorable(editor, *t) && !t->plainText().trimmed().isEmpty() && !t->transparency().isActive() &&
            t->blendMode() == BlendMode::Normal)
            if (QList<Color> ground = groundOf(*t, below, page); !ground.isEmpty())
                out << TextGround{t->id(), ground, textTarget(*t)};
        return;
    }
    if (node_cast<GroupObject>(&o) && !node_cast<SuperClipObject>(&o)) {
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* child = node_cast<DrawObject>(o.child(i)))
                collectTexts(editor, *child, below, page, out);
        return;
    }
    if (std::optional<Patch> p = patchOf(o))
        below << *p;
}

// Alle Schriften mit klarem Grund, Seite für Seite (die Masterseite liegt unter jeder Seite)
QList<TextGround> textGrounds(const Editor& editor)
{
    const Document& doc = editor.document();
    const QJsonObject options = doc.masterPage().options();
    Color page(255, 255, 255);
    if (options.value(QStringLiteral("doc/background/type")).toInt() == 1)
        if (const std::optional<Color> c = Color::fromHex(options.value(QStringLiteral("doc/background/color")).toString()))
            page = *c;
    auto walk = [&](const Page& p, QList<Patch>& below, QList<TextGround>& out) {
        for (int l = 0; l < p.childCount(); ++l) {
            const auto* layer = node_cast<Layer>(p.child(l));
            if (!layer || !layer->visible() || !layer->printable())
                continue;
            for (int i = 0; i < layer->childCount(); ++i)
                if (const auto* o = node_cast<DrawObject>(layer->child(i)))
                    collectTexts(editor, *o, below, page, out);
        }
    };
    QList<TextGround> out;
    QList<Patch> master;
    walk(doc.masterPage(), master, out);
    for (int i = 0; i < doc.pageCount(); ++i) {
        QList<Patch> below = master;
        walk(doc.page(i), below, out);
    }
    return out;
}

// Vor dem Umfärben: Kontrast (schwächste Stelle) und Farben jeder Schrift
struct TextBefore {
    double contrast = 0.0;
    QList<Color> inks;
};

QHash<NodeId, TextBefore> textContrasts(const Editor& editor)
{
    QHash<NodeId, TextBefore> out;
    for (const TextGround& g : textGrounds(editor))
        if (const auto* t = editor.document().findAs<TextObject>(g.id))
            if (const std::optional<double> c = weakestContrast(*t, g.ground))
                out.insert(g.id, TextBefore{*c, inksOf(*t)});
    return out;
}

// Lesbare Farbe für ink auf dem Grund (mindestens need zu jeder seiner Farben), heller (lighter) bzw. dunkler
Color readableInk(const Color& ink, const QList<Color>& ground, double need, const Palette& palette, bool lighter)
{
    const Color black(0, 0, 0), white(255, 255, 255);
    if (chroma(ink) < kColorful) {
        const Color text = palette.colors[std::size_t(Role::Text)], back = palette.colors[std::size_t(Role::Background)];
        const bool textIsLighter = contrastOf(text, black) > contrastOf(back, black);
        const Color pick = lighter == textIsLighter ? text : back;
        if (contrastOf(pick, ground) >= need)
            return Color(pick.r, pick.g, pick.b, ink.a);
    }
    const graphics::LabColor lab = labOf(ink);
    for (int step = 1; step <= 100; ++step) {
        const double L = lighter ? lab.L + step : lab.L - step;
        if (L < 0.0 || L > 100.0)
            break;
        const Color c = graphics::colorOfLab({L, lab.a, lab.b}, ink.a);
        if (contrastOf(c, ground) >= need)
            return c;
    }
    return lighter ? Color(255, 255, 255, ink.a) : Color(0, 0, 0, ink.a);
}

// Richtung für eine schwache Schrift: helle Schrift wird heller, dunkle dunkler. Die Seite wechselt sie nur, wenn es auf
// ihrer Seite nicht reicht (nicht einmal Weiss bzw. Schwarz) und die andere deutlich besser ist (dunkler Untertitel auf
// dunklem Grün). Sonst leer: Die Schrift bleibt, wie sie ist (heller Titel auf einem Band von Dunkel- nach Hellgrün, auf dem
// Schwarz und Weiss gleich schwach wären, Video 76)
std::optional<bool> readableSide(const Color& ink, const QList<Color>& ground, double need)
{
    const Color black(0, 0, 0), white(255, 255, 255);
    double mean = 0.0;
    for (const Color& c : ground)
        mean += contrastOf(c, black);
    mean /= std::max<qsizetype>(1, ground.size());
    const bool lighter = contrastOf(ink, black) > mean;
    const double own = contrastOf(lighter ? white : black, ground), other = contrastOf(lighter ? black : white, ground);
    if (own >= need)
        return lighter;
    if (other >= need && other >= own + 1.0)
        return !lighter;
    return std::nullopt;
}

// Nach dem Umfärben (before: textContrasts davor). Nötig ist die Lesbarkeit von vorher, höchstens 4,5 : 1 (3 : 1 für
// grosse Schrift) und mindestens 3 : 1. Liegt eine Schrift darunter und hat das Umfärben sie schwächer gemacht oder ihre
// Farbe geändert, wird sie gut lesbar (4,5 : 1). Hausfarben des CI bleiben
int keepTextReadable(Editor& editor, const QHash<NodeId, TextBefore>& before, const Palette& palette, const QString& label)
{
    Document& doc = editor.document();
    const StyleSheet sheet = doc.styles();
    Transaction tx(doc, label);
    int changed = 0;
    for (const TextGround& g : textGrounds(editor)) {
        const auto* t = doc.findAs<TextObject>(g.id);
        const auto old = before.constFind(g.id);
        if (!t || old == before.constEnd())
            continue;
        const std::optional<double> now = weakestContrast(*t, g.ground);
        const double need = std::max(kTitleContrast, std::min(g.target, old->contrast));
        // knapp an der Grenze zählt schon (die Druckprüfung misst den gezeichneten Grund, das weicht um Hundertstel ab)
        if (!now || *now >= need + 0.1 || (*now >= old->contrast - 0.005 && inksOf(*t) == old->inks))
            continue;
        // Ziel: gut lesbar wie Mengentext (4,5 : 1), mit etwas Luft über der Grenze
        const double aim = std::max(need, kTextContrast) + 0.05;
        QList<TextParagraph> paragraphs = t->paragraphs();
        bool runsChanged = false, usesFill = false;
        for (TextParagraph& p : paragraphs)
            for (TextRun& run : p.runs) {
                if (run.text.trimmed().isEmpty())
                    continue;
                if (!run.format.color) {
                    usesFill = true;
                    continue;
                }
                if (linkedColor(sheet, run.format.colorStyle) || contrastOf(*run.format.color, g.ground) >= need + 0.1)
                    continue;
                if (const std::optional<bool> lighter = readableSide(*run.format.color, g.ground, need)) {
                    run.format.color = readableInk(*run.format.color, g.ground, aim, palette, *lighter);
                    runsChanged = true;
                }
            }
        std::optional<Style> style;
        if (usesFill && t->style().fill.type == Fill::Type::Solid && !linkedColor(sheet, t->fillColorStyle()) &&
            contrastOf(t->style().fill.color, g.ground) < need + 0.1)
            if (const std::optional<bool> lighter = readableSide(t->style().fill.color, g.ground, need)) {
                Style s = t->style();
                s.fill.color = readableInk(s.fill.color, g.ground, aim, palette, *lighter);
                style = s;
            }
        if (!runsChanged && !style)
            continue;
        tx.modify<TextObject>(g.id, [&](TextObject& o) {
            if (runsChanged)
                o.setParagraphs(paragraphs);
            if (style)
                o.setStyle(*style);
        });
        ++changed;
    }
    if (tx.isEmpty())
        return 0;
    tx.commit();
    return changed;
}

} // namespace

int applyPalette(Editor& editor, const Palette& palette)
{
    Document& doc = editor.document();
    const std::size_t mark = doc.undoMark();
    const QHash<NodeId, TextBefore> readable = textContrasts(editor);
    const Analysis analysis = analyze(editor);
    // Dunkler oder bunter Grund (Plakat in Rot mit weisser Schrift) und eine helle Palette: hell und dunkel bleiben, wie
    // sie sind, sonst stünde die helle Schrift auf hellem Grund. Der Grund nimmt dann die Hauptfarbe (bunt) bzw. die
    // Textfarbe (dunkel) der Palette, die Schrift deren Hintergrund; die Hauptfarbe weicht auf den Akzent aus
    const std::optional<Color> ground = analysis.roles.at(Role::Background);
    const bool swap = ground && lightness(*ground) < 50.0 && lightness(palette.colors[std::size_t(Role::Background)]) >= 50.0;
    auto roleTarget = [&](Role role) -> std::optional<Color> {
        auto pick = [&palette](Role r) { return palette.colors[std::size_t(r)]; };
        if (!swap)
            return pick(role);
        const bool colorfulGround = chroma(*ground) >= kColorful;
        switch (role) {
        case Role::Background: return colorfulGround ? pick(Role::Main) : pick(Role::Text);
        case Role::Text: return pick(Role::Background);
        case Role::Main: return colorfulGround ? pick(Role::Accent) : pick(Role::Main);
        default: return pick(role);
        }
    };
    const ColorFn fn = roleMapping(analysis, roleTarget);
    const Color background = palette.colors[std::size_t(Role::Background)];
    const bool hasBackground = analysis.roles.at(Role::Background).has_value();
    const QString label = SimpleSidebar::tr("Farbpalette «%1»").arg(palette.name);
    int changed = applyMapping(editor, fn, label, [&](Transaction&, QJsonObject& options) {
        // Ohne Seitenhintergrund im Dokument: ein nicht weisser Grund der Palette wird die Hintergrundfarbe der Seiten
        // (sonst stünde z. B. helle Schrift einer dunklen Palette auf weissem Papier)
        if (!hasBackground && !nearWhite(background)) {
            options[QStringLiteral("doc/background/type")] = 1;
            options[QStringLiteral("doc/background/color")] = background.toQColor().name();
        }
        QJsonObject stored = options.value(kStoredKey).toObject();
        stored[QStringLiteral("palette")] = paletteJson(palette);
        // Eine Palette für sich ist kein Branding mehr (applyBranding setzt den Namen danach wieder)
        stored.remove(QStringLiteral("brandingId"));
        stored.remove(QStringLiteral("branding"));
        stored.remove(QStringLiteral("modified"));
        options[kStoredKey] = stored;
    });
    // Schrift, die sich nach dem Umfärben kaum noch abhebt, wird lesbar (derselbe Rückgängig-Schritt)
    if (keepTextReadable(editor, readable, palette, label) > 0)
        doc.mergeUndo(mark, label);
    return changed;
}

int applyRole(Editor& editor, Role role, const Color& color)
{
    const Analysis analysis = analyze(editor);
    const ColorFn fn = roleMapping(analysis, [role, &color](Role r) -> std::optional<Color> {
        if (r == role)
            return color;
        return std::nullopt;
    });
    const bool missingBackground = role == Role::Background && !analysis.roles.at(Role::Background);
    return applyMapping(editor, fn, SimpleSidebar::tr("%1 ändern").arg(roleName(role)), [&](Transaction&, QJsonObject& options) {
        if (missingBackground) {
            options[QStringLiteral("doc/background/type")] = 1;
            options[QStringLiteral("doc/background/color")] = color.toQColor().name();
        }
        // Stil des Dokuments nachführen: ohne gespeicherte Palette zuerst aus dem Dokument ableiten (alte Dokumente), dann die
        // Rolle setzen. Auch ohne Objekte: die Rolle ist gesetzt, neue Elemente nehmen die Farbe
        QJsonObject stored = options.value(kStoredKey).toObject();
        Palette p = stored.contains(QStringLiteral("palette")) ? docstyle::stored(editor.document()).palette.value_or(derivedPalette(editor, analysis))
                                                                : derivedPalette(editor, analysis);
        p.colors[std::size_t(role)] = color;
        p.id = QStringLiteral("custom");
        stored[QStringLiteral("palette")] = paletteJson(p);
        if (!stored.value(QStringLiteral("branding")).toString().isEmpty())
            stored[QStringLiteral("modified")] = true;
        options[kStoredKey] = stored;
    });
}

namespace {

bool headingName(const QString& name)
{
    static const QStringList words{QStringLiteral("titel"), QStringLiteral("überschrift"), QStringLiteral("headline"), QStringLiteral("title"),
                                   QStringLiteral("heading"), QStringLiteral("zwischentitel"), QStringLiteral("untertitel"), QStringLiteral("subtitle")};
    const QString lower = name.toLower();
    return std::any_of(words.cbegin(), words.cend(), [&lower](const QString& w) { return lower.contains(w); });
}

double paragraphSize(const TextParagraph& p)
{
    double size = 0;
    for (const TextRun& r : p.runs)
        if (!r.text.trimmed().isEmpty() || p.runs.size() == 1)
            size = std::max(size, r.format.sizePt);
    return size;
}

} // namespace

int applyFontPair(Editor& editor, const FontPair& pair)
{
    bundledfonts::loadForDocument({pair.heading, pair.body});
    Document& doc = editor.document();
    const ci::Link link = editor.ciLink();
    // Grösse des Fliesstexts: die mit den meisten Zeichen; alle gleich gross (eine Klasse) = nur grosse Titel. Je Seite:
    // eine Karte mit langen Preislisten in 8 pt macht den Fliesstext des Flyers daneben (10 pt) nicht zum Titel (Video 76)
    struct Sizes {
        QHash<int, double> chars;
        double smallest = 1e9, largest = 0;
        double body = 0;
        bool oneClass = true;
        void add(const TextObject& t)
        {
            for (const TextParagraph& p : t.paragraphs())
                for (const TextRun& r : p.runs) {
                    chars[int(std::lround(r.format.sizePt * 10))] += r.text.size();
                    if (!r.text.isEmpty()) {
                        smallest = std::min(smallest, r.format.sizePt);
                        largest = std::max(largest, r.format.sizePt);
                    }
                }
        }
        void finish()
        {
            double most = -1;
            for (auto it = chars.cbegin(); it != chars.cend(); ++it)
                if (it.value() > most) {
                    most = it.value();
                    body = it.key() / 10.0;
                }
            oneClass = largest <= smallest * 1.1;
        }
        bool heading(double size) const { return oneClass ? size >= 24.0 : size >= body * 1.25 - 1e-6; }
    };
    QHash<const Page*, Sizes> pages;
    Sizes all;
    QList<const TextObject*> texts;
    for (const DrawObject* o : doc.allObjects())
        if (const auto* t = node_cast<TextObject>(o); t && !t->isFollower() && recolorable(editor, *t)) {
            texts << t;
            pages[doc.pageOf(t->id())].add(*t);
            all.add(*t);
        }
    for (Sizes& s : pages)
        s.finish();
    all.finish();
    // Absatzstile gelten im ganzen Dokument: Fliesstext ist die grösste Fliesstext-Grösse der Seiten
    for (const Sizes& s : std::as_const(pages))
        if (!s.oneClass)
            all.body = std::max(all.body, s.body);
    const QStringList titleNames{SimpleSidebar::tr("Überschrift"), SimpleSidebar::tr("Untertitel")};
    auto isHeading = [&](const TextParagraph& p, const TextObject& t) {
        if (headingName(p.style) || titleNames.contains(t.name()))
            return true;
        return pages.value(doc.pageOf(t.id()), all).heading(paragraphSize(p));
    };
    Transaction tx(doc, SimpleSidebar::tr("Schriftpaar «%1»").arg(pair.name));
    int changed = 0;
    for (const TextObject* t : std::as_const(texts)) {
        QList<TextParagraph> paragraphs = t->paragraphs();
        bool any = false;
        for (TextParagraph& p : paragraphs) {
            const bool heading = isHeading(p, *t);
            for (TextRun& r : p.runs) {
                const QString family = heading ? pair.heading : pair.body;
                if (r.format.family != family) {
                    r.format.family = family;
                    any = true;
                }
                if (heading && pair.headingBold && r.format.bold != *pair.headingBold) {
                    r.format.bold = *pair.headingBold;
                    any = true;
                }
            }
        }
        if (!any)
            continue;
        tx.modify<TextObject>(t->id(), [&paragraphs](TextObject& o) { o.setParagraphs(paragraphs); });
        ++changed;
    }
    // Absatzstile (ohne gesperrte des CI)
    StyleSheet sheet = doc.styles();
    bool stylesChanged = false;
    for (ParagraphStyle& p : sheet.paragraphs) {
        if (link.isLocked(ci::Kind::Paragraph, p.name))
            continue;
        const bool heading = headingName(p.name) || all.heading(p.chars.sizePt);
        const QString family = heading ? pair.heading : pair.body;
        if (p.chars.family != family) {
            p.chars.family = family;
            stylesChanged = true;
        }
        if (heading && pair.headingBold && p.chars.bold != *pair.headingBold) {
            p.chars.bold = *pair.headingBold;
            stylesChanged = true;
        }
    }
    QJsonObject options = doc.masterPage().options();
    if (stylesChanged)
        options[QStringLiteral("styles")] = sheet.toJson();
    QJsonObject stored = options.value(kStoredKey).toObject();
    if (!stored.value(QStringLiteral("branding")).toString().isEmpty() && stored.value(QStringLiteral("fonts")).toObject() != fontsJson(pair))
        stored[QStringLiteral("modified")] = true;
    stored[QStringLiteral("fonts")] = fontsJson(pair);
    options[kStoredKey] = stored;
    if (options != doc.masterPage().options())
        tx.modify<Page>(doc.masterPage().id(), [&options](Page& p) { p.setOptions(options); });
    if (tx.isEmpty())
        return 0;
    tx.commit();
    return changed;
}

int applyBranding(Editor& editor, const Branding& branding)
{
    Document& doc = editor.document();
    const std::size_t mark = doc.undoMark();
    int changed = 0;
    if (branding.hasPalette && (branding.ci || foreignColorsAllowed(editor)))
        changed += applyPalette(editor, branding.palette);
    if (branding.hasFonts && (branding.ci || foreignFontsAllowed(editor)))
        changed += applyFontPair(editor, branding.fonts);
    // Name des Brandings im Stil des Dokuments (nicht angepasst)
    {
        QJsonObject options = doc.masterPage().options();
        QJsonObject stored = options.value(kStoredKey).toObject();
        stored[QStringLiteral("brandingId")] = branding.id;
        stored[QStringLiteral("branding")] = branding.name;
        stored.remove(QStringLiteral("modified"));
        options[kStoredKey] = stored;
        if (options != doc.masterPage().options()) {
            Transaction tx(doc, SimpleSidebar::tr("Branding «%1»").arg(branding.name));
            tx.modify<Page>(doc.masterPage().id(), [&options](Page& p) { p.setOptions(options); });
            tx.commit();
        }
    }
    doc.mergeUndo(mark, SimpleSidebar::tr("Branding «%1»").arg(branding.name));
    return changed;
}

Usage colorUsage(const Editor& editor, const Color& color)
{
    Usage u;
    const StyleSheet sheet = editor.styles();
    const Color target = opaque(color);
    const ColorFn probe = [&target](const Color& c) -> std::optional<Color> {
        if (opaque(c) != target)
            return std::nullopt;
        return c == Color(0, 0, 0, c.a) ? Color(1, 1, 1, c.a) : Color(0, 0, 0, c.a); // irgendeine andere Farbe: zählt als Treffer
    };
    for (const DrawObject* o : editor.document().allObjects()) {
        if (!recolorable(editor, *o))
            continue;
        const Remapped r = remap(*o, probe, sheet);
        if (r.any() || r.ciKept > 0)
            ++u.objects;
        if (r.ciKept > 0)
            ++u.ciLinked;
    }
    return u;
}

int replaceColor(Editor& editor, const Color& from, const Color& to)
{
    const Color source = opaque(from);
    const ColorFn fn = [&source, &to](const Color& c) -> std::optional<Color> {
        if (opaque(c) != source)
            return std::nullopt;
        return Color(to.r, to.g, to.b, c.a);
    };
    return applyMapping(editor, fn, SimpleSidebar::tr("Farbe überall ändern"));
}

bool replaceColorAsking(Editor& editor, const Color& from, const Color& to, QWidget* parent, int* changed)
{
    if (changed)
        *changed = 0;
    const Usage usage = colorUsage(editor, from);
    if (usage.objects == 0)
        return false;
    if (usage.ciLinked > 0) {
        QMessageBox box(parent);
        box.setObjectName(QStringLiteral("simpleReplaceCiQuestion"));
        box.setProperty("helpTopic", QStringLiteral("simple-color-replace"));
        box.setWindowTitle(SimpleSidebar::tr("Farbe überall ändern"));
        box.setIconPixmap(icon(QStringLiteral("color-palettes")).pixmap(48, 48));
        box.setTextFormat(Qt::RichText);
        const QString name = editor.ciLink().name;
        if (usage.ciLinked >= usage.objects) {
            box.setText(QStringLiteral("<b>%1</b>").arg(SimpleSidebar::tr("Diese Farbe ist eine Hausfarbe des CI «%1».").arg(name).toHtmlEscaped()));
            box.setInformativeText(SimpleSidebar::tr("Alle Objekte in dieser Farbe sind mit der Hausfarbe verbunden und behalten sie. Ändern Sie "
                                                     "die Hausfarbe im CI-Paket, ziehen alle nach."));
            box.addButton(QMessageBox::Ok);
            box.exec();
            return false;
        }
        box.setText(QStringLiteral("<b>%1</b>").arg(SimpleSidebar::tr("Diese Farbe ist auch eine Hausfarbe des CI «%1».").arg(name).toHtmlEscaped()));
        box.setInformativeText(SimpleSidebar::tr("Mit der Hausfarbe verknüpft: %n Objekt(e). Sie bleiben mit dem CI verbunden und behalten ihre Farbe; "
                                                 "die übrigen Stellen bekommen die neue Farbe.",
                                                 nullptr, usage.ciLinked));
        QPushButton* others = box.addButton(SimpleSidebar::tr("Übrige ändern"), QMessageBox::AcceptRole);
        others->setObjectName(QStringLiteral("simpleReplaceOthers"));
        QPushButton* cancel = box.addButton(SimpleSidebar::tr("Abbrechen"), QMessageBox::RejectRole);
        cancel->setObjectName(QStringLiteral("simpleReplaceCancel"));
        box.setDefaultButton(others);
        box.setEscapeButton(cancel);
        box.exec();
        if (box.clickedButton() != others)
            return false;
    }
    const int n = replaceColor(editor, from, to);
    if (changed)
        *changed = n;
    return n > 0;
}

Stored stored(const Document& doc)
{
    Stored s;
    const QJsonObject o = doc.masterPage().options().value(kStoredKey).toObject();
    s.brandingId = o.value(QStringLiteral("brandingId")).toString();
    s.brandingName = o.value(QStringLiteral("branding")).toString();
    s.modified = o.value(QStringLiteral("modified")).toBool();
    if (const QJsonObject p = o.value(QStringLiteral("palette")).toObject(); !p.isEmpty()) {
        const QJsonArray colors = p.value(QStringLiteral("colors")).toArray();
        if (colors.size() == RoleCount) {
            Palette palette;
            palette.id = p.value(QStringLiteral("id")).toString();
            palette.name = p.value(QStringLiteral("name")).toString();
            bool ok = true;
            for (int i = 0; i < RoleCount; ++i) {
                const std::optional<Color> c = Color::fromHex(colors[i].toString());
                ok = ok && c.has_value();
                palette.colors[std::size_t(i)] = c.value_or(Color());
            }
            if (ok)
                s.palette = palette;
        }
    }
    if (const QJsonObject f = o.value(QStringLiteral("fonts")).toObject(); !f.isEmpty()) {
        FontPair pair;
        pair.id = f.value(QStringLiteral("id")).toString();
        pair.name = f.value(QStringLiteral("name")).toString();
        pair.heading = f.value(QStringLiteral("heading")).toString();
        pair.body = f.value(QStringLiteral("body")).toString();
        if (f.contains(QStringLiteral("headingBold")))
            pair.headingBold = f.value(QStringLiteral("headingBold")).toBool();
        if (!pair.heading.isEmpty() && !pair.body.isEmpty())
            s.fonts = pair;
    }
    return s;
}

} // namespace vek::simple::docstyle
