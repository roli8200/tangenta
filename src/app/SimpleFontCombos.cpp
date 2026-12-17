// «Einfach» › Text › Schriftkombinationen (ROKA 16.12.2026, Teil B, Punkt 4): eigene Textgestaltungen aus TANGENTA-
// Objekten, je eine Gruppe aus bearbeitbaren Texten und wenigen Formen. Masse in Einheiten (100 = Breite der Gestaltung),
// Höhe einer Textzeile = Höhe der Glyphen. Texte aus SimpleSidebar::tr(), Schriften aus fonts-approved.json.
#include "SimpleFontCombos.h"
#include "ElementData.h"

#include "Canvas.h"
#include "CiDialogs.h"
#include "Editor.h"
#include "GroupObject.h"
#include "RectangleObject.h"
#include "Serialization.h"
#include "SimpleGraphics.h"
#include "SimpleSidebar.h"
#include "SimpleStyles.h"
#include "SimpleUsage.h"
#include "TextObject.h"
#include "Theme.h"

#include <QApplication>
#include <QToolButton>
#include <QJsonArray>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QScrollBar>
#include <QPainter>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <functional>

namespace vek::simple::combos {

namespace {

// Schriftarten der Entwürfe; jede mit einer Vorzugsliste aus fonts-approved.json
enum class Face { Condensed, Heavy, SerifDisplay, Serif, Sans, Script, Brush, Hand, Slab, Round, Elegant, Mono };

const QStringList& preferences(Face face)
{
    static const QHash<int, QStringList> lists{
        {int(Face::Condensed), {QStringLiteral("Bebas Neue"), QStringLiteral("Oswald"), QStringLiteral("Anton"), QStringLiteral("League Gothic"),
                                QStringLiteral("Fjalla One"), QStringLiteral("Barlow Condensed")}},
        {int(Face::Heavy), {QStringLiteral("Archivo Black"), QStringLiteral("Anton"), QStringLiteral("Montserrat"), QStringLiteral("Rubik"),
                            QStringLiteral("Poppins")}},
        {int(Face::SerifDisplay), {QStringLiteral("Playfair Display"), QStringLiteral("DM Serif Display"), QStringLiteral("Abril Fatface"),
                                   QStringLiteral("Libre Baskerville"), QStringLiteral("Noto Serif"), QStringLiteral("Liberation Serif")}},
        {int(Face::Serif), {QStringLiteral("Lora"), QStringLiteral("Merriweather"), QStringLiteral("Source Serif 4"), QStringLiteral("PT Serif"),
                            QStringLiteral("Noto Serif"), QStringLiteral("Caladea"), QStringLiteral("Liberation Serif")}},
        {int(Face::Sans), {QStringLiteral("Montserrat"), QStringLiteral("Inter"), QStringLiteral("Poppins"), QStringLiteral("Raleway"),
                           QStringLiteral("Lato"), QStringLiteral("Open Sans"), QStringLiteral("Roboto"), QStringLiteral("Noto Sans"),
                           QStringLiteral("Carlito"), QStringLiteral("Liberation Sans"), QStringLiteral("DejaVu Sans")}},
        {int(Face::Script), {QStringLiteral("Great Vibes"), QStringLiteral("Parisienne"), QStringLiteral("Allura"), QStringLiteral("Dancing Script"),
                             QStringLiteral("Alex Brush")}},
        {int(Face::Brush), {QStringLiteral("Pacifico"), QStringLiteral("Kaushan Script"), QStringLiteral("Yellowtail"), QStringLiteral("Dancing Script"),
                            QStringLiteral("Caveat")}},
        {int(Face::Hand), {QStringLiteral("Caveat"), QStringLiteral("Permanent Marker"), QStringLiteral("Kalam"), QStringLiteral("Patrick Hand")}},
        {int(Face::Slab), {QStringLiteral("Alfa Slab One"), QStringLiteral("Zilla Slab"), QStringLiteral("Arvo"), QStringLiteral("Bitter"),
                           QStringLiteral("Rokkitt")}},
        {int(Face::Round), {QStringLiteral("Fredoka"), QStringLiteral("Lilita One"), QStringLiteral("Nunito"), QStringLiteral("Quicksand"),
                            QStringLiteral("Comfortaa"), QStringLiteral("Rubik")}},
        {int(Face::Elegant), {QStringLiteral("Cinzel"), QStringLiteral("Cormorant Garamond"), QStringLiteral("Playfair Display"), QStringLiteral("Noto Serif")}},
        {int(Face::Mono), {QStringLiteral("Space Mono"), QStringLiteral("JetBrains Mono"), QStringLiteral("IBM Plex Mono"), QStringLiteral("Courier Prime"),
                           QStringLiteral("Cascadia Code"), QStringLiteral("Liberation Mono")}},
    };
    static const QStringList none;
    const auto it = lists.constFind(int(face));
    return it == lists.constEnd() ? none : *it;
}

// Titelschriften (mit «Schriften des Dokuments» die Titelschrift); übrige = Textschrift
bool headingFace(Face face)
{
    return face != Face::Sans && face != Face::Serif && face != Face::Mono;
}

// Erste vorhandene Schrift der Liste (merkt sich das Ergebnis); keine: Schreibschriften kursiv in einer Antiqua, die
// übrigen in der kräftigen Schrift der Elemente
struct Resolved {
    QString family;
    bool italicFallback = false;
};
Resolved resolve(Face face)
{
    static QHash<int, Resolved> cache;
    if (const auto it = cache.constFind(int(face)); it != cache.constEnd())
        return *it;
    Resolved r;
    for (const QString& f : preferences(face))
        if (docstyle::fontAvailable(f)) {
            r.family = f;
            break;
        }
    if (r.family.isEmpty()) {
        if (face == Face::Script || face == Face::Brush || face == Face::Hand) {
            r = resolve(Face::SerifDisplay);
            r.italicFallback = true;
        } else if (face == Face::Serif || face == Face::SerifDisplay || face == Face::Elegant) {
            r.family = QStringLiteral("Serif");
            for (const QString& f : preferences(Face::Serif))
                if (docstyle::fontAvailable(f)) {
                    r.family = f;
                    break;
                }
        } else {
            r.family = displayFontFamily();
        }
    }
    cache.insert(int(face), r);
    return r;
}

struct TextOptions {
    bool bold = false;
    bool italic = false;
    double tracking = 0;    // 1/1000 Geviert
    double rotate = 0;      // Grad (Bildschirm)
    TextParagraph::Align align = TextParagraph::Align::Center;
    double lineSpacing = 92;
    bool hollow = false;    // nur Umriss in der Farbe
    double hollowWidth = 0.9; // Einheiten
    bool strike = false;
    bool uniform = false;   // Höhe = Höhe von «Hg» in dieser Schrift (Zeilen einer Tabelle gleich gross, auf einer Grundlinie)
};

TextOptions optionsFrom(const QJsonObject& j)
{
    TextOptions o;
    o.bold = j.value(QLatin1String("bold")).toBool();
    o.italic = j.value(QLatin1String("italic")).toBool();
    o.tracking = j.value(QLatin1String("tracking")).toDouble(o.tracking);
    o.rotate = j.value(QLatin1String("rotate")).toDouble(o.rotate);
    o.align = TextParagraph::Align(j.value(QLatin1String("align")).toInt(int(o.align)));
    o.lineSpacing = j.value(QLatin1String("lineSpacing")).toDouble(o.lineSpacing);
    o.hollow = j.value(QLatin1String("hollow")).toBool();
    o.hollowWidth = j.value(QLatin1String("hollowWidth")).toDouble(o.hollowWidth);
    o.strike = j.value(QLatin1String("strike")).toBool();
    o.uniform = j.value(QLatin1String("uniform")).toBool();
    return o;
}

class Builder {
public:
    Builder(double width, const ElementColors& colors, const std::optional<Fonts>& fonts)
        : u(width / 100.0)
        , c(colors)
        , m_fonts(fonts)
        , m_group(std::make_unique<GroupObject>())
    {
        // Schrift: im CI-Dokument dunkle Schrift des CI, sonst die Textfarbe des Dokuments (dunkle Palette: hell)
        ink = colors.ci ? colors.dark : colors.text;
        muted = mixColor(ink, lightnessOf(ink) > 0.5 ? Color(0, 0, 0) : Color(255, 255, 255), 0.35);
        onInk = lightnessOf(ink) > 0.5 ? Color(0x22, 0x22, 0x22) : Color(255, 255, 255);
    }

    const double u;
    const ElementColors& c;
    Color ink;
    Color muted;
    Color onInk; // Schrift auf einer Fläche in der Schriftfarbe
    QStringList texts;

    static Color clear() { return Color(0, 0, 0, 0); }
    // Die Farbe aus options, die sich von bg am deutlichsten abhebt (Kontrast nach WCAG)
    static Color best(const Color& bg, const QList<Color>& options) { return elementdata::bestContrast(bg, options); }

    static double lightnessOf(const Color& col) { return col.toQColor().lightnessF(); }

    static Style fill(const Color& color)
    {
        Style s;
        s.fill = Fill::solid(color);
        s.stroke.reset();
        return s;
    }

    void rect(double x, double y, double w, double h, const Color& color, double radius = 0, std::optional<Color> border = std::nullopt,
              double borderWidth = 0)
    {
        attachDetachedChild(*m_group, rectObject(x, y, w, h, color, radius, border, borderWidth));
    }
    std::unique_ptr<DrawObject> rectObject(double x, double y, double w, double h, const Color& color, double radius = 0,
                                           std::optional<Color> border = std::nullopt, double borderWidth = 0) const
    {
        auto r = std::make_unique<RectangleObject>(QSizeF(w * u, h * u));
        if (radius > 0) {
            r->setCornersLinked(true);
            for (RectangleObject::Corner k : {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight, RectangleObject::BottomLeft})
                r->setCornerRadius(k, std::min(radius, std::min(w, h) / 2.0) * u);
        }
        r->setTransform(QTransform::fromTranslate(x * u, y * u));
        Style s = fill(color);
        if (border) {
            if (color.a == 0)
                s.fill = Fill::none();
            s.stroke = *border;
            s.strokeWidth = borderWidth * u;
        }
        r->setStyle(s);
        return r;
    }

    // Text um (x, cy): x = Mitte (zentriert), linker bzw. rechter Rand; Glyphenhöhe height, höchstens maxWidth breit.
    // Ergebnis: belegtes Rechteck in Einheiten
    std::unique_ptr<DrawObject> pillFor(const QString& s, Face face, double x, double cy, double height, double maxWidth, const TextOptions& o,
                                        double padX, double padY, const Color& color)
    {
        const QRectF r = measure(s, face, x, cy, height, maxWidth, o).adjusted(-padX, -padY, padX, padY);
        return rectObject(r.x(), r.y(), r.width(), r.height(), color, r.height() / 2);
    }
    std::unique_ptr<DrawObject> highlightFor(const QString& s, Face face, double x, double cy, double height, double maxWidth, const TextOptions& o,
                                             const Color& color)
    {
        const QRectF r = measure(s, face, x, cy, height, maxWidth, o);
        return rectObject(r.left() - 2.5, r.top() + r.height() * 0.5, r.width() + 5, r.height() * 0.58, color, 1);
    }
    std::unique_ptr<DrawObject> ruleFor(const QString& s, Face face, double x, double cy, double height, double maxWidth, const TextOptions& o,
                                        const Color& color, int side)
    {
        const QRectF r = measure(s, face, x, cy, height, maxWidth, o);
        if (side == 0)
            return rectObject(12, 3.75, std::max(4.0, r.left() - 16), 0.5, color);
        return rectObject(r.right() + 4, 3.75, std::max(4.0, 88 - r.right() - 4), 0.5, color);
    }
    std::unique_ptr<TextObject> textFor(const QString& s, Face face, double x, double cy, double height, double maxWidth, const Color& color,
                                        const TextOptions& o)
    {
        return build(s, face, x, cy, height, maxWidth, color, o, nullptr);
    }
    // Rechteck, das text() belegen würde (ohne etwas anzulegen)
    QRectF measure(const QString& s, Face face, double x, double cy, double height, double maxWidth, const TextOptions& o = {})
    {
        QRectF box;
        build(s, face, x, cy, height, maxWidth, Color(0, 0, 0), o, &box);
        return box;
    }
    // Fläche um ein Rechteck (Einheiten) mit Rand padX/padY; radius < 0 = halbe Höhe (Pille)
    void pill(const QRectF& around, double padX, double padY, const Color& color, double radius = -1)
    {
        const QRectF r = around.adjusted(-padX, -padY, padX, padY);
        rect(r.x(), r.y(), r.width(), r.height(), color, radius < 0 ? r.height() / 2 : radius);
    }

private:
    std::unique_ptr<TextObject> build(const QString& s, Face face, double x, double cy, double height, double maxWidth, const Color& color,
                                      const TextOptions& o, QRectF* box)
    {
        const Resolved r = resolve(face);
        QString family = r.family;
        bool italic = o.italic || r.italicFallback;
        if (m_fonts) {
            family = headingFace(face) ? m_fonts->heading : m_fonts->body;
            italic = o.italic;
        }
        // Kräftige Titel: fett, ausser die Schrift ist schon schwer (sonst würde sie künstlich fetter)
        static const QStringList heavy{QStringLiteral("Archivo Black"), QStringLiteral("Anton"), QStringLiteral("Bebas Neue"), QStringLiteral("Alfa Slab One"),
                                       QStringLiteral("Abril Fatface"), QStringLiteral("Lilita One"), QStringLiteral("Luckiest Guy"),
                                       QStringLiteral("League Gothic"), QStringLiteral("Fjalla One"), QStringLiteral("Titan One")};
        const bool bold = o.bold || (face == Face::Heavy && !heavy.contains(family));
        auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        CharFormat f(family, 20.0, bold, italic);
        f.tracking = o.tracking;
        f.strikeout = o.strike;
        if (!o.hollow)
            f.color = color;
        t->setPlainText(s, f);
        t->applyToParagraphs([&o](TextParagraph& p) {
            p.align = o.align;
            p.lineSpacing = o.lineSpacing;
        });
        Style st = fill(color);
        if (o.hollow) {
            st.fill = Fill::none();
            st.stroke = color;
            st.join = Style::Join::Round;
        }
        t->setStyle(st);
        t->setName(QString(s).replace(QLatin1Char('\n'), QLatin1Char(' ')));
        t->setSampleText(t->plainText()); // Mustertext, bis er geändert wird (Vor dem Druck prüfen)
        QRectF ink = t->path().boundingRect();
        if (ink.isEmpty())
            ink = t->boundingRect();
        // Gleichmässig: Bezug ist «Hg» in derselben Schrift (gleiche Grundlinie wie der Text)
        QRectF ref;
        if (o.uniform) {
            TextObject probe(TextObject::Kind::Artistic);
            probe.setPlainText(QStringLiteral("Hg"), f);
            ref = probe.path().boundingRect();
        }
        if (ink.width() > 0 && ink.height() > 0) {
            const double h = o.uniform && ref.height() > 0 ? ref.height() : ink.height();
            const double factor = std::min(height * u / h, maxWidth * u / ink.width());
            t->applyToAll([factor](CharFormat& cf) { cf.sizePt *= factor; });
            ink = t->path().boundingRect();
            if (ink.isEmpty())
                ink = t->boundingRect();
            ref = QRectF(ref.topLeft() * factor, ref.size() * factor);
        }
        if (o.hollow) {
            Style h = t->style();
            h.strokeWidth = o.hollowWidth * u;
            t->setStyle(h);
        }
        const double ax = o.align == TextParagraph::Align::Left ? ink.left() : o.align == TextParagraph::Align::Right ? ink.right() : ink.center().x();
        const double ay = o.uniform && !ref.isEmpty() ? ref.center().y() : ink.center().y();
        const QPointF target(x * u, cy * u);
        QTransform m = QTransform::fromTranslate(target.x() - ax, target.y() - ay);
        if (o.rotate != 0)
            m = m * QTransform::fromTranslate(-target.x(), -target.y()) * QTransform().rotate(o.rotate) * QTransform::fromTranslate(target.x(), target.y());
        t->applyTransform(m);
        if (box) {
            const QRectF placed = t->path().boundingRect();
            *box = QRectF(placed.topLeft() / u, placed.size() / u);
        }
        return t;
    }

public:
    std::unique_ptr<GroupObject> finish(const QString& name)
    {
        m_group->setName(name);
        return std::move(m_group);
    }

private:
    std::optional<Fonts> m_fonts;
    std::unique_ptr<GroupObject> m_group;
};

} // namespace

namespace {
const QList<elementdata::Entry>& entries()
{
    return elementdata::entries(QStringLiteral("textdesigns"));
}
QJsonArray categoryList()
{
    return elementdata::readJson(QStringLiteral("textdesigns"), QStringLiteral("index.json")).value(QLatin1String("categories")).toArray();
}
} // namespace

QStringList categories()
{
    QStringList out;
    for (const QJsonValue c : categoryList())
        out << c.toObject().value(QLatin1String("key")).toString();
    return out;
}

QString categoryName(const QString& key)
{
    for (const QJsonValue c : categoryList())
        if (c.toObject().value(QLatin1String("key")).toString() == key)
            return elementdata::text(c.toObject().value(QLatin1String("name")));
    return {};
}

QStringList inCategory(const QString& key)
{
    for (const QJsonValue c : categoryList())
        if (c.toObject().value(QLatin1String("key")).toString() == key) {
            QStringList out;
            for (const QJsonValue id : c.toObject().value(QLatin1String("items")).toArray())
                out << id.toString();
            return out;
        }
    return {};
}

QString categoryOf(const QString& id)
{
    const elementdata::Entry* e = elementdata::entry(QStringLiteral("textdesigns"), id);
    return e ? e->extra.value(QLatin1String("category")).toString() : QString();
}

std::optional<Fonts> documentFonts(const Editor& editor)
{
    if (const std::optional<docstyle::FontPair> ci = docstyle::ciFontPair(editor))
        return Fonts{ci->heading, ci->body};
    if (const docstyle::Stored stored = docstyle::stored(editor.document()); stored.fonts)
        return Fonts{stored.fonts->heading, stored.fonts->body};
    return std::nullopt;
}

QStringList ids()
{
    QStringList out;
    for (const elementdata::Entry& e : entries())
        out << e.id;
    return out;
}

QString name(const QString& id)
{
    const elementdata::Entry* e = elementdata::entry(QStringLiteral("textdesigns"), id);
    return e ? e->name : QString();
}

std::unique_ptr<GroupObject> make(const QString& id, double width, const ElementColors& colors, const std::optional<Fonts>& fonts)
{
    std::unique_ptr<DrawObject> o = elementdata::make(QStringLiteral("textdesigns"), id, width, colors, fonts ? fonts->heading : QString(),
                                                      fonts ? fonts->body : QString());
    if (!dynamic_cast<GroupObject*>(o.get()))
        return {};
    return std::unique_ptr<GroupObject>(static_cast<GroupObject*>(o.release()));
}

QStringList texts(const QString& id)
{
    QStringList out;
    for (const QJsonValue c : elementdata::objectTemplate(QStringLiteral("textdesigns"), id).value(QLatin1String("children")).toArray()) {
        const QJsonObject op = c.toObject().value(QLatin1String("$op")).toObject();
        if (op.value(QLatin1String("kind")).toString() == QLatin1String("text"))
            out << elementdata::text(op.value(QLatin1String("s")));
    }
    return out;
}

QHash<QString, Color> roles(const ElementColors& colors)
{
    Builder b(100.0, colors, std::nullopt);
    return {{QStringLiteral("ink"), b.ink}, {QStringLiteral("muted"), b.muted}, {QStringLiteral("onInk"), b.onInk}};
}

std::unique_ptr<DrawObject> part(const QJsonObject& op, double width, const ElementColors& colors, const std::optional<Fonts>& fonts)
{
    Builder b(width, colors, fonts);
    const QString kind = op.value(QLatin1String("kind")).toString();
    const QString s = op.value(QLatin1String("s")).toString();
    const Face face = Face(std::clamp(op.value(QLatin1String("face")).toInt(), 0, int(Face::Mono)));
    const double x = op.value(QLatin1String("x")).toDouble(), cy = op.value(QLatin1String("cy")).toDouble();
    const double h = op.value(QLatin1String("h")).toDouble(), mw = op.value(QLatin1String("mw")).toDouble();
    const Color color = Color::fromHex(op.value(QLatin1String("color")).toString()).value_or(b.ink);
    const TextOptions o = optionsFrom(op.value(QLatin1String("o")).toObject());
    if (kind == QLatin1String("text"))
        return b.textFor(s, face, x, cy, h, mw, color, o);
    if (kind == QLatin1String("pill"))
        return b.pillFor(s, face, x, cy, h, mw, o, op.value(QLatin1String("padX")).toDouble(), op.value(QLatin1String("padY")).toDouble(), color);
    if (kind == QLatin1String("highlight"))
        return b.highlightFor(s, face, x, cy, h, mw, o, color);
    if (kind == QLatin1String("rule"))
        return b.ruleFor(s, face, x, cy, h, mw, o, color, op.value(QLatin1String("side")).toInt());
    return {};
}

QStringList wantedFamilies()
{
    QStringList out;
    for (int f = 0; f <= int(Face::Mono); ++f)
        for (const QString& family : preferences(Face(f)))
            if (!out.contains(family))
                out << family;
    return out;
}

// --- Abschnitt im Register «Text» -------------------------------------------------------------------------------------

CombosPane::CombosPane(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
    , m_ids(ids())
{
    setObjectName(QStringLiteral("simpleCombos"));
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(6);
    // Schalter als Chip wie die Kategorien im Register «Vorlagen» (im dunklen Schema gut sichtbar)
    m_documentFonts = new QToolButton(this);
    m_documentFonts->setObjectName(QStringLiteral("simpleComboDocumentFonts"));
    m_documentFonts->setProperty("chip", true);
    m_documentFonts->setCheckable(true);
    m_documentFonts->setCursor(Qt::PointingHandCursor);
    m_documentFonts->hide();
    connect(m_documentFonts, &QToolButton::toggled, this, [this] { updateContext(); });
    box->addWidget(m_documentFonts, 0, Qt::AlignLeft);
    if (!elementdata::available(QStringLiteral("textdesigns"))) {
        // Datenpaket fehlt (data/elements-textdesigns.rcc): Hinweis statt leerer Rubriken
        auto* missing = new QLabel(elementdata::missingHint(SimpleSidebar::tr("Textdesigns"), QStringLiteral("textdesigns")), this);
        missing->setObjectName(QStringLiteral("simpleDataMissing-textdesigns"));
        missing->setWordWrap(true);
        theme::bind(missing, [missing] { missing->setStyleSheet(theme::hintStyle()); });
        box->addWidget(missing);
    }
    auto itemsOf = [this](const QStringList& ids) {
        QList<int> items;
        for (const QString& id : ids)
            if (const int i = m_ids.indexOf(id); i >= 0)
                items << i;
        return items;
    };
    auto newTiles = [this](QWidget* parent) {
        auto* view = new TileView(*this, 2, false, parent);
        view->setAspect(0.62);
        connect(view, &TileView::elementActivated, this, [this](const QString& id) { insert(id); });
        m_views << view;
        return view;
    };
    // Übersicht: je Rubrik Überschrift, «Alle anzeigen ›» und vier Kacheln (ROKA 17.12.2026)
    m_overview = new QWidget(this);
    m_overview->setObjectName(QStringLiteral("simpleCombosOverview"));
    auto* overview = new QVBoxLayout(m_overview);
    overview->setContentsMargins(0, 0, 0, 0);
    overview->setSpacing(4);
    for (const QString& key : categories()) {
        const QList<int> items = itemsOf(inCategory(key));
        auto* head = new QHBoxLayout;
        head->setContentsMargins(0, overview->count() == 0 ? 0 : 6, 0, 0);
        QLabel* label = new QLabel(categoryName(key), m_overview);
        QFont lf = label->font();
        lf.setBold(true);
        label->setFont(lf);
        label->setObjectName(QStringLiteral("simpleComboCategory-") + key);
        head->addWidget(label, 1);
        auto* all = new QToolButton(m_overview);
        all->setObjectName(QStringLiteral("simpleComboShowAll"));
        all->setProperty("category", key);
        all->setText(SimpleSidebar::tr("Alle anzeigen ›"));
        all->setToolTip(SimpleSidebar::tr("Alle %1 Kombinationen «%2» zeigen").arg(items.size()).arg(categoryName(key)));
        all->setCursor(Qt::PointingHandCursor);
        all->setAutoRaise(true);
        connect(all, &QToolButton::clicked, this, [this, key] { openCategory(key); });
        head->addWidget(all, 0, Qt::AlignBottom);
        overview->addLayout(head);
        TileView* view = newTiles(m_overview);
        view->setObjectName(QStringLiteral("simpleCombosOverview-") + key);
        view->setItems(items.mid(0, 4));
        overview->addWidget(view);
        m_overviewTiles.insert(key, view);
    }
    box->addWidget(m_overview);
    // «Alle anzeigen»: eine Rubrik ganz
    m_groupPage = new QWidget(this);
    m_groupPage->setObjectName(QStringLiteral("simpleCombosGroup"));
    auto* group = new QVBoxLayout(m_groupPage);
    group->setContentsMargins(0, 0, 0, 0);
    group->setSpacing(4);
    auto* head = new QHBoxLayout;
    auto* back = new QToolButton(m_groupPage);
    back->setObjectName(QStringLiteral("simpleCombosBack"));
    back->setText(SimpleSidebar::tr("‹ Alle Kombinationen"));
    back->setToolTip(SimpleSidebar::tr("Zurück zur Übersicht der Schriftkombinationen"));
    back->setCursor(Qt::PointingHandCursor);
    back->setAutoRaise(true);
    connect(back, &QToolButton::clicked, this, [this] { showOverview(); });
    head->addWidget(back);
    head->addStretch(1);
    m_groupTitle = new QLabel(m_groupPage);
    QFont tf = m_groupTitle->font();
    tf.setBold(true);
    m_groupTitle->setFont(tf);
    head->addWidget(m_groupTitle);
    group->addLayout(head);
    m_tiles = newTiles(m_groupPage);
    m_tiles->setObjectName(QStringLiteral("simpleCombosAll"));
    group->addWidget(m_tiles);
    m_groupPage->hide();
    box->addWidget(m_groupPage);
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(0);
    connect(m_timer, &QTimer::timeout, this, [this] {
        // Einige Vorschaubilder je Durchgang, damit das Register beim ersten Öffnen nicht hängt
        for (int n = 0; n < 4 && !m_queue.isEmpty(); ++n) {
            const Request r = m_queue.takeFirst();
            const QString key = cacheKey(r.item, r.size, r.dpr);
            if (!m_cache.contains(key))
                m_cache.insert(key, render(r.item, r.size, r.dpr));
        }
        refreshViews();
        if (!m_queue.isEmpty())
            m_timer->start();
    });
    // Farben und Schriften des Dokuments: Vorschaubilder neu (nur sichtbar)
    connect(&m_bar.editor(), &Editor::documentChanged, this, [this] {
        if (isVisible())
            updateContext();
    });
    connect(&m_bar.editor(), &Editor::documentReplaced, this, [this] { updateContext(); });
    theme::bind(this, [this] {
        // «Alle anzeigen ›» und «‹ Alle Kombinationen» wie in den Registern «Elemente» und «Layouts»
        setStyleSheet(theme::css(QStringLiteral("QToolButton#simpleComboShowAll { border: none; background: transparent; color: @accent;"
                                                " padding: 2px 2px; font-size: 11px; }"
                                                "QToolButton#simpleComboShowAll:hover { text-decoration: underline; }"
                                                "QToolButton#simpleCombosBack { border: none; background: transparent; color: @accent;"
                                                " padding: 3px 2px; font-weight: bold; }")));
        m_cache.clear();
        refreshViews();
    });
    updateContext();
}

void CombosPane::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    updateContext();
}

std::optional<Fonts> CombosPane::fontsInUse() const
{
    if (m_documentFonts->isHidden() || !m_documentFonts->isChecked())
        return std::nullopt;
    return documentFonts(m_bar.editor());
}

void CombosPane::updateContext()
{
    const Editor& ed = m_bar.editor();
    const std::optional<Fonts> fonts = documentFonts(ed);
    const bool ci = ed.hasCi();
    // Schalter: im CI-Dokument «In den Schriften des CI» (an; erzwungen, wenn das CI keine fremden Schriften erlaubt),
    // mit Schriftpaar «In den Schriften des Dokuments»
    {
        const QSignalBlocker block(m_documentFonts);
        m_documentFonts->setVisible(fonts.has_value());
        if (fonts) {
            const QString text = ci ? SimpleSidebar::tr("In den Schriften des CI") : SimpleSidebar::tr("In den Schriften des Dokuments");
            if (m_documentFonts->text() != text) {
                m_documentFonts->setText(text);
                m_documentFonts->setChecked(ci); // Vorgabe beim Wechsel der Art
            }
            const bool forced = !docstyle::foreignFontsAllowed(ed);
            if (forced)
                m_documentFonts->setChecked(true);
            m_documentFonts->setEnabled(!forced);
            m_documentFonts->setToolTip(SimpleSidebar::tr("Titel in %1, Text in %2").arg(fonts->heading, fonts->body));
        }
    }
    const ElementColors c = elementColors(ed);
    const std::optional<Fonts> used = fontsInUse();
    const QString context = c.primary.toHex() + c.second.toHex() + c.text.toHex() + c.dark.toHex() + c.light.toHex()
                            + (used ? used->heading + QLatin1Char('|') + used->body : QString());
    if (context == m_context)
        return;
    m_context = context;
    m_cache.clear();
    m_queue.clear();
    refreshViews();
}

QString CombosPane::cacheKey(int item, const QSize& size, qreal dpr) const
{
    return QStringLiteral("%1|%2x%3@%4").arg(item).arg(size.width()).arg(size.height()).arg(dpr);
}

QPixmap CombosPane::render(int item, const QSize& size, qreal dpr) const
{
    const ElementColors colors = elementColors(m_bar.editor());
    std::unique_ptr<GroupObject> group = make(m_ids.value(item), 100.0, colors, fontsInUse());
    const QSize px(std::max(1, int(std::lround(size.width() * dpr))), std::max(1, int(std::lround(size.height() * dpr))));
    QPixmap pm(px);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    // Papier: weiss; ist die Schrift des Dokuments hell (dunkle Palette), dessen Hintergrund
    Color paper(255, 255, 255);
    const Color ink = colors.ci ? colors.dark : colors.text;
    if (ink.toQColor().lightnessF() > 0.6) {
        const docstyle::Stored stored = docstyle::stored(m_bar.editor().document());
        paper = stored.palette ? stored.palette->colors[std::size_t(docstyle::Role::Background)] : Color(0x2b, 0x2f, 0x36);
    }
    const QRectF r(0, 0, size.width(), size.height());
    p.setPen(Qt::NoPen);
    p.setBrush(paper.toQColor());
    p.drawRoundedRect(r, 5, 5);
    if (group) {
        const QImage img = ciui::renderObjects(QJsonArray{serial::toJson(*group, serial::Ids::Drop)}, int(std::max(px.width(), px.height())));
        if (!img.isNull()) {
            const QSizeF fit = QSizeF(img.size()).scaled(r.size() * 0.84, Qt::KeepAspectRatio);
            p.drawImage(QRectF(r.center().x() - fit.width() / 2, r.center().y() - fit.height() / 2, fit.width(), fit.height()), img);
        }
    }
    return pm;
}

QString CombosPane::tileId(int item) const
{
    return m_ids.value(item);
}

QString CombosPane::tileName(int item) const
{
    return name(m_ids.value(item));
}

QString CombosPane::tileToolTip(int item) const
{
    return SimpleSidebar::tr("%1 – klicken fügt ein, Doppelklick auf einen Text ändert ihn").arg(tileName(item));
}

QPixmap CombosPane::tileThumbnail(int item, const QSize& size, qreal dpr)
{
    const QString key = cacheKey(item, size, dpr);
    if (const auto it = m_cache.constFind(key); it != m_cache.constEnd())
        return *it;
    // Ziehbild und kleine Grössen gleich, sonst nach und nach
    if (size.width() <= 48) {
        const QPixmap pm = render(item, size, dpr);
        m_cache.insert(key, pm);
        return pm;
    }
    if (std::none_of(m_queue.cbegin(), m_queue.cend(), [&](const Request& r) { return r.item == item && r.size == size && r.dpr == dpr; }))
        m_queue.append({item, size, dpr});
    m_timer->start();
    return {};
}

QString CombosPane::tileDragData(int item) const
{
    return QStringLiteral("text:") + m_ids.value(item);
}

void CombosPane::flushThumbnails()
{
    refreshViews();
    QApplication::processEvents();
    while (!m_queue.isEmpty()) {
        const Request r = m_queue.takeFirst();
        const QString key = cacheKey(r.item, r.size, r.dpr);
        if (!m_cache.contains(key))
            m_cache.insert(key, render(r.item, r.size, r.dpr));
    }
    refreshViews();
}

void CombosPane::refreshViews()
{
    for (TileView* v : std::as_const(m_views))
        if (v->isVisibleTo(this))
            v->refresh();
}

TileView* CombosPane::overviewTiles(const QString& category) const
{
    return m_overviewTiles.value(category);
}

void CombosPane::openCategory(const QString& key)
{
    QList<int> items;
    for (const QString& id : inCategory(key))
        if (const int i = m_ids.indexOf(id); i >= 0)
            items << i;
    if (items.isEmpty())
        return;
    m_category = key;
    m_groupTitle->setText(categoryName(key));
    m_tiles->setItems(items);
    m_overview->hide();
    m_groupPage->show();
    m_tiles->refresh();
    scrollToTop();
}

void CombosPane::showOverview()
{
    m_category.clear();
    m_groupPage->hide();
    m_overview->show();
    refreshViews();
    scrollToTop();
}

void CombosPane::scrollToTop()
{
    // Das Register rollt als Ganzes: den Anfang des Abschnitts zeigen
    for (QWidget* w = parentWidget(); w; w = w->parentWidget())
        if (auto* area = qobject_cast<QScrollArea*>(w)) {
            if (area->widget() && area->widget()->isAncestorOf(this))
                area->verticalScrollBar()->setValue(std::max(0, mapTo(area->widget(), QPoint(0, 0)).y() - 30));
            break;
        }
}

NodeId CombosPane::insert(const QString& id, std::optional<QPointF> at)
{
    Editor& ed = m_bar.editor();
    // Etwa drei Fünftel der Seitenbreite
    const double width = std::clamp(ed.currentPage().size().width() * 0.6, 30.0, 400.0);
    std::unique_ptr<GroupObject> group = make(id, width, elementColors(ed), fontsInUse());
    if (!group)
        return InvalidNodeId;
    if (m_bar.canvas().toolId() != ToolId::Pick)
        m_bar.canvas().setTool(ToolId::Pick);
    return ed.insertCentered(std::move(group), at, SimpleSidebar::tr("%1 einfügen").arg(name(id)));
}

} // namespace vek::simple::combos
