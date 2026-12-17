// Stil des ganzen Dokuments in «Einfach» (ROKA 16.12.2026, Teil B, Punkt 3): Farbrollen, Paletten, Schriftpaare, «Farbe
// überall ändern», «Farben aus Fotos». Die Oberfläche steht in SimpleStylesPane.cpp.
#include "SimpleStyles.h"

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
#include "Transaction.h"
#include "Vectorizer.h"

#include <QFontDatabase>
#include <QHash>
#include <QIcon>
#include <QJsonArray>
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

const QList<Palette>& palettes()
{
    static QList<Palette> list;
    static QString language;
    const QString now = SimpleSidebar::tr("Hauptfarbe"); // Sprache der Oberfläche gewechselt: Namen neu
    if (!list.isEmpty() && language == now)
        return list;
    language = now;
    list.clear();
    auto add = [](const char* id, const QString& name, const char* main, const char* second, const char* accent, const char* bg, const char* text) {
        Palette p;
        p.id = QString::fromLatin1(id);
        p.name = name;
        const char* colors[] = {main, second, accent, bg, text};
        for (int i = 0; i < RoleCount; ++i)
            p.colors[std::size_t(i)] = Color::fromHex(QString::fromLatin1(colors[i])).value_or(Color(0, 0, 0));
        list << p;
    };
    // Eigene Zusammenstellungen: Haupt, Zweit, Akzent, Hintergrund, Text
    add("bergsee", SimpleSidebar::tr("Bergsee"), "#1f6f8b", "#99c4c8", "#f2a65a", "#f7f9f9", "#14262e");
    add("wald", SimpleSidebar::tr("Wald"), "#2f5d3a", "#8fb07a", "#e3b23c", "#f6f4ec", "#1c2a1f");
    add("sonnenaufgang", SimpleSidebar::tr("Sonnenaufgang"), "#e4572e", "#f3a712", "#29335c", "#fff8f0", "#2b2118");
    add("lavendel", SimpleSidebar::tr("Lavendel"), "#6b5b95", "#b8a9c9", "#f7a072", "#faf7fc", "#2e2540");
    add("kueste", SimpleSidebar::tr("Küste"), "#0f4c75", "#3282b8", "#f9a826", "#f4f8fb", "#1b262c");
    add("terrakotta", SimpleSidebar::tr("Terrakotta"), "#c0603a", "#e9c46a", "#2a9d8f", "#fbf5ee", "#3d2b1f");
    add("nachtblau", SimpleSidebar::tr("Nachtblau"), "#f2c14e", "#5c80bc", "#e76f51", "#1b2438", "#f3f1ec");
    add("minze", SimpleSidebar::tr("Minze"), "#2a9d8f", "#bfe7e1", "#ff7f50", "#ffffff", "#1f3a3d");
    add("kirschbluete", SimpleSidebar::tr("Kirschblüte"), "#d6547d", "#f6c1cc", "#6e9a77", "#fff7f8", "#3b2730");
    add("schiefer", SimpleSidebar::tr("Schiefer"), "#3d5a80", "#98c1d9", "#ee6c4d", "#f5f7fa", "#293241");
    add("honig", SimpleSidebar::tr("Honig"), "#e09f3e", "#f4d58d", "#7a1e22", "#fffbf2", "#3a2a12");
    add("waldbeere", SimpleSidebar::tr("Waldbeere"), "#7b2d5f", "#d6a2c0", "#f0b429", "#fbf6f9", "#2b1325");
    add("gletscher", SimpleSidebar::tr("Gletscher"), "#4a7c9b", "#cfe3ec", "#e07a5f", "#f9fcfd", "#1d3341");
    add("senf-petrol", SimpleSidebar::tr("Senf und Petrol"), "#19647e", "#e2b13c", "#d1495b", "#fdfaf3", "#17262b");
    add("pfirsich", SimpleSidebar::tr("Pfirsich"), "#f28c66", "#ffd3b5", "#4e8098", "#fff9f5", "#3b2a26");
    add("olive", SimpleSidebar::tr("Olive"), "#6b7f3a", "#c9d29b", "#b5523b", "#f8f7f0", "#262b17");
    add("koralle", SimpleSidebar::tr("Koralle"), "#ff6f59", "#254441", "#43aa8b", "#fffaf6", "#254441");
    add("mitternacht", SimpleSidebar::tr("Mitternacht"), "#8e7dbe", "#4ecdc4", "#ffd166", "#1a1a2e", "#eeeef5");
    add("sand", SimpleSidebar::tr("Sand"), "#b08968", "#ddb892", "#7f5539", "#faf6f0", "#3b2f25");
    add("pop", SimpleSidebar::tr("Pop"), "#ff4f79", "#ffd23f", "#3bceac", "#ffffff", "#1b1b3a");
    add("smaragd", SimpleSidebar::tr("Smaragd"), "#0b7a5a", "#a8d5ba", "#f4b942", "#f5faf7", "#0e2a20");
    add("graphit", SimpleSidebar::tr("Graphit"), "#333a45", "#8a96a3", "#ff8c42", "#f4f5f7", "#1d2128");
    add("himbeere", SimpleSidebar::tr("Himbeere"), "#c2185b", "#f8bbd0", "#00897b", "#fff8fb", "#2c1320");
    add("herbst", SimpleSidebar::tr("Herbst"), "#b6482b", "#e0a458", "#5b7553", "#fbf4ea", "#33221a");
    add("eisblau", SimpleSidebar::tr("Eisblau"), "#5fa8d3", "#cae9ff", "#f9844a", "#ffffff", "#1b4965");
    add("schokolade", SimpleSidebar::tr("Schokolade"), "#6f4e37", "#c8a27c", "#e9b44c", "#fbf7f2", "#2b1d14");
    add("neonnacht", SimpleSidebar::tr("Neonnacht"), "#ff3cac", "#2b86c5", "#f9f871", "#16131f", "#f4f2fa");
    add("salbei", SimpleSidebar::tr("Salbei"), "#7d9d8c", "#d8e2dc", "#c97b63", "#fbfaf6", "#2f3b35");
    add("signalrot", SimpleSidebar::tr("Signalrot"), "#d62828", "#f77f00", "#003049", "#fdf3e1", "#003049");
    add("pastell", SimpleSidebar::tr("Pastell"), "#8ecae6", "#ffb5a7", "#9bd1bd", "#fffdf8", "#3a4a5a");
    add("schwarz-weiss", SimpleSidebar::tr("Schwarz-Weiss"), "#111111", "#6b6b6b", "#e63946", "#ffffff", "#111111");
    add("koenigsblau", SimpleSidebar::tr("Königsblau"), "#1d3557", "#457b9d", "#e9c46a", "#f1faee", "#1d3557");
    // Dreimal so viele (ROKA 17.12.2026); Text auf Hintergrund mindestens 7:1, Hauptfarbe auf Hintergrund mindestens 3:1
    add("alpenrose", SimpleSidebar::tr("Alpenrose"), "#c2456b", "#f2b5c4", "#3f7d6e", "#fff8f9", "#2d1a22");
    add("seegras", SimpleSidebar::tr("Seegras"), "#3e7c6b", "#a7d3c4", "#e9a03b", "#f5faf8", "#16302a");
    add("bernstein", SimpleSidebar::tr("Bernstein"), "#c27f04", "#f6d28b", "#2e4a62", "#fffaf0", "#2b2108");
    add("tiefsee", SimpleSidebar::tr("Tiefsee"), "#0b4f6c", "#01baef", "#fbbf24", "#f2f9fc", "#0a2330");
    add("heidelbeere", SimpleSidebar::tr("Heidelbeere"), "#4c3b8f", "#a99ad6", "#f29e4c", "#f8f6fd", "#1d1638");
    add("kupfer", SimpleSidebar::tr("Kupfer"), "#b0623b", "#e8b08f", "#2f5d62", "#fcf6f1", "#2e1b12");
    add("morgentau", SimpleSidebar::tr("Morgentau"), "#4f8fa0", "#d4ecf1", "#e7826a", "#fbfdfe", "#1f3a44");
    add("feldblume", SimpleSidebar::tr("Feldblume"), "#8a5fbf", "#f4c95d", "#4f9d69", "#fdfbf6", "#2a2135");
    add("espresso", SimpleSidebar::tr("Espresso"), "#4b3226", "#a47551", "#e3b04b", "#f7f1ea", "#1e130d");
    add("zitrus", SimpleSidebar::tr("Zitrus"), "#2d936c", "#fce38a", "#f7b32b", "#fffdf3", "#1f2a1c");
    add("polarnacht", SimpleSidebar::tr("Polarnacht"), "#7fdbda", "#a78bfa", "#fbbf24", "#0f1b2d", "#eef4fa");
    add("marine", SimpleSidebar::tr("Marine"), "#1f3b73", "#6c8ebf", "#f2a541", "#f5f7fb", "#111c33");
    add("rosenholz", SimpleSidebar::tr("Rosenholz"), "#9e4f5a", "#d9a5a9", "#6b8f71", "#fbf5f4", "#2d1619");
    add("limette", SimpleSidebar::tr("Limette"), "#5a8a12", "#d7f0a1", "#f26b38", "#fbfdf5", "#1e2a0c");
    add("kakao", SimpleSidebar::tr("Kakao"), "#7b4b2a", "#d9b38c", "#c44536", "#faf5ef", "#2a170b");
    add("aquarell", SimpleSidebar::tr("Aquarell"), "#4f8f9e", "#f4b6c2", "#f6d186", "#fefcfb", "#2a3a40");
    add("vulkan", SimpleSidebar::tr("Vulkan"), "#ff6b35", "#f7c59f", "#2ec4b6", "#1a1110", "#f6efe9");
    add("pinie", SimpleSidebar::tr("Pinie"), "#355e3b", "#9cbf9b", "#d4a373", "#f6f8f3", "#152418");
    add("magnolie", SimpleSidebar::tr("Magnolie"), "#b06f8b", "#f3dfe6", "#7a9e9f", "#fffbfc", "#3a2530");
    add("indigo", SimpleSidebar::tr("Indigo"), "#283c8c", "#8091d6", "#f0b429", "#f5f6fc", "#111a40");
    add("safran", SimpleSidebar::tr("Safran"), "#b07a05", "#fbe3a1", "#8c2f39", "#fffbf0", "#2e2205");
    add("nebel", SimpleSidebar::tr("Nebel"), "#5b697d", "#c7d0db", "#f7882f", "#f8f9fb", "#232a33");
    add("paprika", SimpleSidebar::tr("Paprika"), "#c1121f", "#fdbf6f", "#386641", "#fff8f0", "#2b0a0d");
    add("lagune", SimpleSidebar::tr("Lagune"), "#007f80", "#bde8e8", "#f49d37", "#f4fbfb", "#0e3131");
    add("granit", SimpleSidebar::tr("Granit"), "#9aa5b1", "#5c6b7a", "#f6c445", "#1c2026", "#eef0f3");
    add("mohn", SimpleSidebar::tr("Mohn"), "#e63946", "#f1c0c4", "#1d3557", "#fff8f8", "#1d1416");
    add("rhabarber", SimpleSidebar::tr("Rhabarber"), "#b8336a", "#f4c3c2", "#7a9b57", "#fdf7f7", "#2e0f1c");
    add("ozeanwind", SimpleSidebar::tr("Ozeanwind"), "#2a6f97", "#a9d6e5", "#ff9f1c", "#f6fbfd", "#102a3a");
    add("malve", SimpleSidebar::tr("Malve"), "#915f8a", "#d8bfd8", "#c7a34b", "#fbf8fb", "#2b1d29");
    add("moos", SimpleSidebar::tr("Moos"), "#5b6b2f", "#b9c48b", "#c7682f", "#f8f8f1", "#20260f");
    add("sternennacht", SimpleSidebar::tr("Sternennacht"), "#ffd166", "#7b9acc", "#ef476f", "#11182b", "#f3f4f8");
    add("tulpe", SimpleSidebar::tr("Tulpe"), "#d0436d", "#ffd6e0", "#2a9134", "#fffafb", "#2f1420");
    add("kiesel", SimpleSidebar::tr("Kiesel"), "#7a6f62", "#d6cec3", "#3f7cac", "#faf8f5", "#2a2520");
    add("petrol", SimpleSidebar::tr("Petrol"), "#126e82", "#51c4d3", "#f8b400", "#f3fafb", "#0b2e36");
    add("wildkirsche", SimpleSidebar::tr("Wildkirsche"), "#8c1c3b", "#e7a1b0", "#f2c14e", "#fdf6f8", "#2a0814");
    add("sonnenblume", SimpleSidebar::tr("Sonnenblume"), "#4a6c2f", "#ffe8a3", "#f4b400", "#fffcf2", "#262008");
    add("arktis", SimpleSidebar::tr("Arktis"), "#2f86bd", "#d0ebff", "#ff7b54", "#ffffff", "#13324a");
    add("zimt", SimpleSidebar::tr("Zimt"), "#a0522d", "#e8c39e", "#476c9b", "#fbf6f0", "#2d170a");
    add("jade", SimpleSidebar::tr("Jade"), "#00796b", "#80cbc4", "#ffb300", "#f3faf9", "#062b26");
    add("aubergine", SimpleSidebar::tr("Aubergine"), "#c48fd1", "#6c3f7a", "#f9c74f", "#1e1224", "#f5eff7");
    add("pfingstrose", SimpleSidebar::tr("Pfingstrose"), "#c4506b", "#f7c8d0", "#6c8e5e", "#fff9fa", "#331a20");
    add("savanne", SimpleSidebar::tr("Savanne"), "#a8742c", "#e9d3a8", "#5d7a3a", "#fcf8f0", "#2c210f");
    add("kobalt", SimpleSidebar::tr("Kobalt"), "#0047ab", "#7fa7e0", "#ffb627", "#f4f7fd", "#0b1f45");
    add("papaya", SimpleSidebar::tr("Papaya"), "#e0683a", "#ffd0b8", "#326273", "#fffaf7", "#2b211c");
    add("schilf", SimpleSidebar::tr("Schilf"), "#6f7d4e", "#d9dfc6", "#b5654a", "#f9faf5", "#262b1d");
    add("grapefruit", SimpleSidebar::tr("Grapefruit"), "#e2394c", "#ffc4ba", "#2b7a78", "#fffafa", "#2a1416");
    add("dunkelwald", SimpleSidebar::tr("Dunkelwald"), "#8fbf7f", "#4f7a55", "#e9c46a", "#121c15", "#eef4ee");
    add("gewitter", SimpleSidebar::tr("Gewitter"), "#3c4f76", "#9fb1cf", "#f4d35e", "#f5f7fa", "#151d2e");
    add("aprikose", SimpleSidebar::tr("Aprikose"), "#c96a38", "#fcd5b5", "#3a7d7c", "#fffaf5", "#2e1f15");
    add("lagerfeuer", SimpleSidebar::tr("Lagerfeuer"), "#d1495b", "#edae49", "#00798c", "#fdf7ee", "#2c1d16");
    add("blaubeere-joghurt", SimpleSidebar::tr("Blaubeere und Joghurt"), "#5b5f97", "#ffc1cc", "#a2d6c4", "#fbfbff", "#23253f");
    add("bambus", SimpleSidebar::tr("Bambus"), "#4f7a38", "#a7c957", "#bc4749", "#f7f9f1", "#1e2b16");
    add("lehm", SimpleSidebar::tr("Lehm"), "#9a6a50", "#e2c2a8", "#5e6472", "#faf6f2", "#2b211b");
    add("ultramarin", SimpleSidebar::tr("Ultramarin"), "#7b8cff", "#3b4bc8", "#ffd23f", "#0d1030", "#eef0ff");
    add("regenwald", SimpleSidebar::tr("Regenwald"), "#1b5e20", "#66bb6a", "#ffca28", "#f3f8f3", "#0b250d");
    add("schneeberg", SimpleSidebar::tr("Schneeberg"), "#557794", "#e3ecf3", "#c8553d", "#fbfcfd", "#1d2a36");
    add("bonbon", SimpleSidebar::tr("Bonbon"), "#e0447f", "#70d6ff", "#ffd670", "#fffdfd", "#2e1a2a");
    add("tabak", SimpleSidebar::tr("Tabak"), "#8a5a44", "#c89f7a", "#4f6d7a", "#f8f3ee", "#2a1a12");
    add("seerose", SimpleSidebar::tr("Seerose"), "#c46a92", "#b8e0d2", "#6a8caf", "#fcfbfd", "#2e2533");
    add("nordlicht", SimpleSidebar::tr("Nordlicht"), "#3ddc97", "#43aaff", "#ff5d8f", "#0b1a1f", "#eaf6f3");
    add("gerste", SimpleSidebar::tr("Gerste"), "#9c7a12", "#efe0a1", "#6b4226", "#fdfbf3", "#2a220a");
    add("burgund", SimpleSidebar::tr("Burgund"), "#7d1d3f", "#c98fa3", "#e0a458", "#fbf6f7", "#2b0a16");
    add("tuerkis", SimpleSidebar::tr("Türkis"), "#0f8f76", "#a3e4d7", "#e67e22", "#f4fcfa", "#0e3029");
    add("kaminrot", SimpleSidebar::tr("Kaminrot"), "#e76f51", "#f4a261", "#2a9d8f", "#1d1412", "#f7efe9");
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
    const QString now = SimpleSidebar::tr("Klassisch");
    if (!list.isEmpty() && language == now)
        return list;
    language = now;
    list.clear();
    auto add = [](const char* id, const QString& name, const char* heading, const char* body, std::optional<bool> bold) {
        list << FontPair{QString::fromLatin1(id), name, QString::fromUtf8(heading), QString::fromUtf8(body), bold};
    };
    // Nur Familien aus packaging/fonts/fonts-approved.json
    add("klassisch", SimpleSidebar::tr("Klassisch"), "Playfair Display", "Source Sans 3", std::nullopt);
    add("modern", SimpleSidebar::tr("Modern"), "Montserrat", "Merriweather", true);
    add("plakat", SimpleSidebar::tr("Plakat"), "Bebas Neue", "Lato", false);
    add("kraeftig", SimpleSidebar::tr("Kräftig"), "Oswald", "Open Sans", std::nullopt);
    add("elegant", SimpleSidebar::tr("Elegant"), "Cormorant Garamond", "Montserrat", std::nullopt);
    add("freundlich", SimpleSidebar::tr("Freundlich"), "Fredoka", "Nunito", std::nullopt);
    add("verspielt", SimpleSidebar::tr("Verspielt"), "Pacifico", "Poppins", false);
    add("handschrift", SimpleSidebar::tr("Handschrift"), "Caveat", "Inter", true);
    add("zeitung", SimpleSidebar::tr("Zeitung"), "DM Serif Display", "Inter", false);
    add("technik", SimpleSidebar::tr("Technik"), "Space Grotesk", "IBM Plex Sans", true);
    add("retro", SimpleSidebar::tr("Retro"), "Abril Fatface", "Lato", false);
    add("schlicht", SimpleSidebar::tr("Schlicht"), "Work Sans", "Source Serif 4", true);
    add("buch", SimpleSidebar::tr("Buch"), "Libre Baskerville", "Source Sans 3", true);
    add("sport", SimpleSidebar::tr("Sport"), "Anton", "Roboto", false);
    add("festlich", SimpleSidebar::tr("Festlich"), "Great Vibes", "Raleway", false);
    add("schule", SimpleSidebar::tr("Schule"), "Lilita One", "Atkinson Hyperlegible", false);
    add("natur", SimpleSidebar::tr("Natur"), "Fraunces", "Karla", true);
    add("stadt", SimpleSidebar::tr("Stadt"), "Archivo Black", "Archivo", false);
    add("vintage", SimpleSidebar::tr("Vintage"), "Alfa Slab One", "Bitter", false);
    add("zart", SimpleSidebar::tr("Zart"), "Josefin Sans", "Lora", std::nullopt);
    add("business", SimpleSidebar::tr("Business"), "Raleway", "PT Serif", true);
    add("froehlich", SimpleSidebar::tr("Fröhlich"), "Luckiest Guy", "Nunito", false);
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

int applyPalette(Editor& editor, const Palette& palette)
{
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
    int changed = applyMapping(editor, fn, SimpleSidebar::tr("Farbpalette «%1»").arg(palette.name), [&](Transaction&, QJsonObject& options) {
        // Ohne Seitenhintergrund im Dokument: ein nicht weisser Grund der Palette wird die Hintergrundfarbe der Seiten
        // (sonst stünde z. B. helle Schrift einer dunklen Palette auf weissem Papier)
        if (!hasBackground && !nearWhite(background)) {
            options[QStringLiteral("doc/background/type")] = 1;
            options[QStringLiteral("doc/background/color")] = background.toQColor().name();
        }
        QJsonObject stored = options.value(kStoredKey).toObject();
        stored[QStringLiteral("palette")] = paletteJson(palette);
        options[kStoredKey] = stored;
    });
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
        // Gespeicherte Palette nachführen (neue Elemente)
        QJsonObject stored = options.value(kStoredKey).toObject();
        if (stored.contains(QStringLiteral("palette"))) {
            QJsonObject p = stored.value(QStringLiteral("palette")).toObject();
            QJsonArray colors = p.value(QStringLiteral("colors")).toArray();
            if (colors.size() == RoleCount) {
                colors[int(role)] = color.toHex();
                p[QStringLiteral("colors")] = colors;
                stored[QStringLiteral("palette")] = p;
                options[kStoredKey] = stored;
            }
        }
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
    // Grösse des Fliesstexts: die mit den meisten Zeichen; alle gleich gross (eine Klasse) = nur grosse Titel
    QHash<int, double> chars;
    double smallest = 1e9, largest = 0;
    QList<const TextObject*> texts;
    for (const DrawObject* o : doc.allObjects())
        if (const auto* t = node_cast<TextObject>(o); t && !t->isFollower() && recolorable(editor, *t)) {
            texts << t;
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs) {
                    chars[int(std::lround(r.format.sizePt * 10))] += r.text.size();
                    if (!r.text.isEmpty()) {
                        smallest = std::min(smallest, r.format.sizePt);
                        largest = std::max(largest, r.format.sizePt);
                    }
                }
        }
    double body = 0, most = -1;
    for (auto it = chars.cbegin(); it != chars.cend(); ++it)
        if (it.value() > most) {
            most = it.value();
            body = it.key() / 10.0;
        }
    const bool oneClass = largest <= smallest * 1.1;
    const QStringList titleNames{SimpleSidebar::tr("Überschrift"), SimpleSidebar::tr("Untertitel")};
    auto isHeading = [&](const TextParagraph& p, const TextObject& t) {
        const double size = paragraphSize(p);
        if (headingName(p.style) || titleNames.contains(t.name()))
            return true;
        return oneClass ? size >= 24.0 : size >= body * 1.25 - 1e-6;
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
        const bool heading = headingName(p.name) || (oneClass ? p.chars.sizePt >= 24.0 : p.chars.sizePt >= body * 1.25 - 1e-6);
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
    stored[QStringLiteral("fonts")] = fontsJson(pair);
    options[kStoredKey] = stored;
    if (options != doc.masterPage().options())
        tx.modify<Page>(doc.masterPage().id(), [&options](Page& p) { p.setOptions(options); });
    if (tx.isEmpty())
        return 0;
    tx.commit();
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
