// Texteffekte in «Einfach» (ROKA 16.12.2026, Teil B, Punkt 4): Galerie mit Vorschau und einem Regler «Stärke», gebaut
// auf hinterlegtem Schatten, Textkontur, Blockschatten und Hülle (keine eigenen Zeichenwege, alles bleibt in PDF und SVG
// wie in «Fortgeschritten»).
#include "SimpleTextEffects.h"

#include "CiDialogs.h"
#include "Document.h"
#include "Editor.h"
#include "Icons.h"
#include "RectangleObject.h"
#include "Serialization.h"
#include "SimpleGraphics.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "TextObject.h"
#include "Theme.h"
#include "Transaction.h"

#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>
#include <QSignalBlocker>
#include <QSlider>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace vek::simple::texteffects {

namespace {

constexpr double kPi = std::numbers::pi;

// Geviert des Textes in Seiten-mm: Schriftgrösse des ersten Laufs mal Skalierung der Transformation
double emOf(const TextObject& t)
{
    const double pt = [&t] {
        for (const TextParagraph& p : t.paragraphs())
            for (const TextRun& r : p.runs)
                if (!r.text.isEmpty())
                    return r.format.sizePt;
        return t.paragraphs().isEmpty() || t.paragraphs().first().runs.isEmpty() ? 12.0 : t.paragraphs().first().runs.first().format.sizePt;
    }();
    const QTransform& m = t.transform();
    const double scale = std::sqrt(std::max(1e-9, std::abs(m.m11() * m.m22() - m.m12() * m.m21())));
    return std::max(0.2, pt * 25.4 / 72.0 * scale);
}

// Farbe des Textes: erster Lauf mit eigener Farbe, sonst die Füllung, sonst die Kontur (hohler Text)
Color textColor(const TextObject& t)
{
    for (const TextParagraph& p : t.paragraphs())
        for (const TextRun& r : p.runs)
            if (r.format.color && !r.text.isEmpty())
                return *r.format.color;
    const Style& s = t.style();
    if (s.fill.type == Fill::Type::Solid)
        return s.fill.color;
    if (s.stroke)
        return *s.stroke;
    return Color(0, 0, 0);
}

double chroma(const Color& c)
{
    const graphics::LabColor l = graphics::labOf(c);
    return std::hypot(l.a, l.b);
}

double lightness(const Color& c)
{
    return graphics::labOf(c).L;
}

bool allRunsUncolored(const TextObject& t)
{
    for (const TextParagraph& p : t.paragraphs())
        for (const TextRun& r : p.runs)
            if (r.format.color && !r.text.isEmpty())
                return false;
    return true;
}

bool isHollow(const TextObject& t)
{
    return t.style().fill.isNone() && t.style().stroke && allRunsUncolored(t);
}

// Zweite Farbe für Kontur, Hintergrund und Block: deutlich anders als die Schrift
Color contrastColor(const Color& text, const ElementColors& colors)
{
    for (const Color& c : {colors.second, colors.primary, colors.dark, Color(255, 209, 102)})
        if (graphics::labDistance(c, text) > 30.0)
            return c;
    return lightness(text) > 50 ? Color(0x1f, 0x29, 0x37) : Color(255, 209, 102);
}

// Stil-Effekte entfernen: Schatten, Blockschatten, Kontur; hohler Text wird wieder gefüllt
void resetStyle(TextObject& t)
{
    Style s = t.style();
    if (isHollow(t)) {
        const Color c = *s.stroke;
        const QString ref = t.strokeColorStyle();
        QList<TextParagraph> paragraphs = t.paragraphs();
        for (TextParagraph& p : paragraphs)
            for (TextRun& r : p.runs) {
                r.format.color = c;
                r.format.colorStyle = ref;
            }
        t.setParagraphs(paragraphs);
        s.fill = Fill::solid(c);
        t.setStrokeColorStyle(QString());
    }
    s.stroke.reset();
    s.behindFill = false;
    t.setStyle(s);
    t.setShadow(DropShadow{});
    t.setBlockShadow(BlockShadow{});
}

// Text hohl machen: Läufe ohne eigene Farbe, keine Füllung, Kontur in der Textfarbe (ein Farbstil wandert mit)
void makeHollow(TextObject& t, double width)
{
    const Color c = textColor(t);
    QString ref;
    QList<TextParagraph> paragraphs = t.paragraphs();
    for (TextParagraph& p : paragraphs)
        for (TextRun& r : p.runs) {
            if (ref.isEmpty() && !r.format.colorStyle.isEmpty())
                ref = r.format.colorStyle;
            r.format.color.reset();
            r.format.colorStyle.clear();
        }
    t.setParagraphs(paragraphs);
    Style s = t.style();
    s.fill = Fill::none();
    s.stroke = c;
    s.strokeWidth = width;
    s.join = Style::Join::Round;
    s.behindFill = false;
    s.dash = 0;
    t.setStyle(s);
    t.setFillColorStyle(QString());
    t.setStrokeColorStyle(ref);
}

Envelope envelope(const QRectF& box, const std::function<QPointF(double)>& top, const std::function<QPointF(double)>& bottom)
{
    Envelope e;
    e.mode = Envelope::Mode::Unconstrained;
    e.mapping = Envelope::Mapping::Standard;
    e.box = box;
    const int n = Envelope::kSamples;
    const QPointF tl = top(0.0), tr = top(1.0), bl = bottom(0.0), br = bottom(1.0);
    for (int i = 0; i < n; ++i) {
        const double t = double(i) / (n - 1);
        e.top << top(t);
        e.bottom << bottom(t);
        e.left << tl + (bl - tl) * t;
        e.right << tr + (br - tr) * t;
    }
    return e;
}

// Grösster Bogen (Bogenmass der Mittellinie): fast ein Kreis, aber der innere Rand bleibt grösser als null
double maxArc(const QRectF& box)
{
    return std::min(2.0 * kPi * 0.92, 2.0 * box.width() / std::max(1e-6, box.height()) * 0.85);
}

std::optional<Envelope> shapeEnvelope(const QRectF& box, const QString& id, int amount)
{
    const double W = box.width(), H = box.height();
    const double x0 = box.left(), y0 = box.top(), y1 = box.bottom();
    const double s = std::clamp(std::abs(amount) / 100.0, 0.0, 1.0);
    if (W <= 1e-6 || H <= 1e-6 || s < 0.01)
        return std::nullopt;
    if (id == QLatin1String("arc")) {
        const double phi = s * maxArc(box);
        const double rm = W / phi;
        const bool up = amount > 0;
        const QPointF c(box.center().x(), box.center().y() + (up ? rm : -rm));
        // Oben herum: aussen = oberer Rand; unten herum: innen = oberer Rand
        auto at = [c, phi, up](double t, double r) {
            const double th = (t - 0.5) * phi;
            return up ? QPointF(c.x() + r * std::sin(th), c.y() - r * std::cos(th)) : QPointF(c.x() + r * std::sin(th), c.y() + r * std::cos(th));
        };
        const double outer = rm + H / 2, inner = rm - H / 2;
        return envelope(box, [&](double t) { return at(t, up ? outer : inner); }, [&](double t) { return at(t, up ? inner : outer); });
    }
    if (id == QLatin1String("wave")) {
        const double a = H * (0.06 + 0.44 * s);
        return envelope(box, [=](double t) { return QPointF(x0 + t * W, y0 + a * std::sin(2 * kPi * t)); },
                        [=](double t) { return QPointF(x0 + t * W, y1 + a * std::sin(2 * kPi * t)); });
    }
    if (id == QLatin1String("bulge")) {
        const double b = H * (0.05 + 0.45 * s);
        return envelope(box, [=](double t) { return QPointF(x0 + t * W, y0 - b * std::sin(kPi * t)); },
                        [=](double t) { return QPointF(x0 + t * W, y1 + b * std::sin(kPi * t)); });
    }
    if (id == QLatin1String("perspective")) {
        const double k = 0.05 + 0.55 * s;
        return envelope(box, [=](double t) { return QPointF(x0 + W * k / 2 + t * W * (1 - k), y0); },
                        [=](double t) { return QPointF(x0 + t * W, y1); });
    }
    return std::nullopt;
}

// Form aus einer Hülle erkennen (die eigenen Formen oben; andere Hüllen heissen «Bogen» o. ä. nur, wenn sie so aussehen)
std::pair<QString, int> shapeOf(const TextObject& t)
{
    if (!t.hasEnvelope())
        return {QStringLiteral("straight"), 0};
    const Envelope& e = t.envelopes().last();
    if (!e.isActive())
        return {QStringLiteral("straight"), 0};
    const int n = Envelope::kSamples, mid = n / 2, q1 = n / 4, q3 = 3 * n / 4;
    const QRectF box = e.box;
    const double H = std::max(1e-6, box.height());
    auto sag = [mid](const QList<QPointF>& edge) { return edge[mid].y() - (edge.first().y() + edge.last().y()) / 2.0; };
    const double sagTop = sag(e.top), sagBottom = sag(e.bottom);
    const double topChord = QLineF(e.top.first(), e.top.last()).length();
    const double bottomChord = QLineF(e.bottom.first(), e.bottom.last()).length();
    const double lineTop = (e.top.first().y() + e.top.last().y()) / 2.0;
    const double w1 = e.top[q1].y() - lineTop, w3 = e.top[q3].y() - lineTop;
    auto pct = [](double v) { return int(std::lround(std::clamp(v, 0.0, 1.0) * 100.0)); };
    if (std::abs(sagTop) < H * 0.02 && std::abs(sagBottom) < H * 0.02) {
        if (w1 * w3 < 0 && std::abs(w1) > H * 0.03)
            return {QStringLiteral("wave"), pct((std::abs(w1) / H - 0.06) / 0.44)};
        if (topChord < bottomChord * 0.97)
            return {QStringLiteral("perspective"), pct(((1.0 - topChord / std::max(1e-6, bottomChord)) - 0.05) / 0.55)};
        return {QStringLiteral("straight"), 0};
    }
    if (sagTop < 0 && sagBottom > 0)
        return {QStringLiteral("bulge"), pct((std::min(-sagTop, sagBottom) / H - 0.05) / 0.45)};
    // Bogen: Pfeilhöhe zur Sehne des oberen Randes, φ = 4·atan(2·Pfeilhöhe/Sehne)
    const double phi = 4.0 * std::atan(2.0 * std::abs(sagTop) / std::max(1e-6, topChord));
    const double s = std::clamp(phi / std::max(1e-6, maxArc(box)), 0.0, 1.0);
    return {QStringLiteral("arc"), int(std::lround((sagTop < 0 ? 1 : -1) * s * 100.0))};
}

// Stärke aus einem Wert: v = em · (base + span · s)
int amountFrom(double value, double em, double base, double span)
{
    return int(std::lround(std::clamp((value / std::max(1e-6, em) - base) / span, 0.0, 1.0) * 100.0));
}

qreal screenRatio(const QWidget* w)
{
    return w && w->screen() ? w->screen()->devicePixelRatio() : qApp->devicePixelRatio();
}

QIcon effectsIcon()
{
    // «A» mit versetztem Schatten in den Farben der Leiste
    const QColor ink = theme::color(theme::Ui::BarText);
    QPixmap pm(QSize(22, 22) * 2);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    QFont f = qApp->font();
    f.setPixelSize(17);
    f.setBold(true);
    QPainterPath a;
    a.addText(0, 0, f, QStringLiteral("A"));
    const QRectF r = a.boundingRect();
    a.translate(11 - r.center().x() - 1.2, 11 - r.center().y() - 1.2);
    QColor shadow = ink;
    shadow.setAlphaF(0.35);
    p.fillPath(a.translated(2.4, 2.4), shadow);
    p.fillPath(a, ink);
    // Funke oben rechts
    QPainterPath spark;
    spark.moveTo(18.5, 1.5);
    spark.lineTo(19.4, 3.6);
    spark.lineTo(21.5, 4.5);
    spark.lineTo(19.4, 5.4);
    spark.lineTo(18.5, 7.5);
    spark.lineTo(17.6, 5.4);
    spark.lineTo(15.5, 4.5);
    spark.lineTo(17.6, 3.6);
    spark.closeSubpath();
    p.fillPath(spark, theme::color(theme::Ui::Accent));
    return QIcon(pm);
}

} // namespace

const QList<Effect>& effects()
{
    static QList<Effect> list;
    static QString language;
    const QString now = SimpleSidebar::tr("Schatten");
    if (!list.isEmpty() && language == now)
        return list;
    language = now;
    list = {
        {QStringLiteral("none"), Kind::Style, SimpleSidebar::tr("Keiner", "Texteffekt"), SimpleSidebar::tr("Ohne Effekt"), 0, 100, 0},
        {QStringLiteral("shadow"), Kind::Style, SimpleSidebar::tr("Schatten"), SimpleSidebar::tr("Schatten schräg unter dem Text"), 0, 100, 45},
        {QStringLiteral("lift"), Kind::Style, SimpleSidebar::tr("Anheben"), SimpleSidebar::tr("Weicher Schatten: der Text schwebt über der Seite"), 0, 100, 50},
        {QStringLiteral("hollow"), Kind::Style, SimpleSidebar::tr("Hohl"), SimpleSidebar::tr("Nur der Umriss der Buchstaben"), 0, 100, 40},
        {QStringLiteral("outline"), Kind::Style, SimpleSidebar::tr("Kontur", "Texteffekt"), SimpleSidebar::tr("Farbiger Rand um die Buchstaben"), 0, 100, 35},
        {QStringLiteral("glow"), Kind::Style, SimpleSidebar::tr("Leuchten"), SimpleSidebar::tr("Weicher Schein in der Farbe des Textes"), 0, 100, 55},
        {QStringLiteral("splice"), Kind::Style, SimpleSidebar::tr("Versetzt"), SimpleSidebar::tr("Hohle Buchstaben über einer versetzten Farbfläche"), 0, 100, 40},
        {QStringLiteral("highlight"), Kind::Style, SimpleSidebar::tr("Hintergrund"), SimpleSidebar::tr("Farbfläche hinter dem Text zum Hervorheben"), 0, 100, 40},
        {QStringLiteral("block"), Kind::Style, SimpleSidebar::tr("Block"), SimpleSidebar::tr("Massiver Schatten wie aus einem Block geschnitten"), 0, 100, 40},
        {QStringLiteral("straight"), Kind::Shape, SimpleSidebar::tr("Gerade"), SimpleSidebar::tr("Ohne Verformung"), 0, 100, 0},
        {QStringLiteral("arc"), Kind::Shape, SimpleSidebar::tr("Bogen"), SimpleSidebar::tr("Text im Bogen; Regler nach links: unten herum"), -100, 100, 35},
        {QStringLiteral("wave"), Kind::Shape, SimpleSidebar::tr("Welle"), SimpleSidebar::tr("Text in einer Welle"), 0, 100, 35},
        {QStringLiteral("bulge"), Kind::Shape, SimpleSidebar::tr("Wölbung"), SimpleSidebar::tr("Text in der Mitte höher"), 0, 100, 60},
        {QStringLiteral("perspective"), Kind::Shape, SimpleSidebar::tr("Perspektive"), SimpleSidebar::tr("Text läuft nach hinten weg"), 0, 100, 45},
    };
    return list;
}

const Effect* find(const QString& id)
{
    for (const Effect& e : effects())
        if (e.id == id)
            return &e;
    return nullptr;
}

State stateOf(const TextObject& t)
{
    State st;
    const double em = emOf(t);
    const Style& s = t.style();
    const DropShadow& d = t.shadow();
    const BlockShadow& b = t.blockShadow();
    const bool shadow = d.active && !d.inner && !d.perspective;
    if (isHollow(t) && shadow && d.feather < 1e-6) {
        st.style = QStringLiteral("splice");
        st.styleAmount = amountFrom(std::abs(d.offset.x()), em, 0.03, 0.09);
    } else if (isHollow(t)) {
        st.style = QStringLiteral("hollow");
        st.styleAmount = amountFrom(s.strokeWidth, em, 0.012, 0.05);
    } else if (s.stroke && s.behindFill && s.strokeWidth > 0) {
        st.style = QStringLiteral("outline");
        st.styleAmount = amountFrom(s.strokeWidth, em, 0.04, 0.30);
    } else if (b.active && QLineF(QPointF(), b.offset).length() < 1e-6) {
        st.style = QStringLiteral("highlight");
        st.styleAmount = amountFrom(b.expand, em, 0.10, 0.35);
    } else if (b.active) {
        st.style = QStringLiteral("block");
        st.styleAmount = amountFrom(std::abs(b.offset.x()), em, 0.03, 0.12);
    } else if (shadow && QLineF(QPointF(), d.offset).length() < 1e-6) {
        st.style = QStringLiteral("glow");
        st.styleAmount = amountFrom(d.feather, em, 0.05, 0.35);
    } else if (shadow && std::abs(d.offset.x()) < 1e-6) {
        st.style = QStringLiteral("lift");
        st.styleAmount = amountFrom(d.feather, em, 0.10, 0.30);
    } else if (shadow) {
        st.style = QStringLiteral("shadow");
        st.styleAmount = amountFrom(std::abs(d.offset.x()), em, 0.015, 0.07);
    }
    const auto [shape, amount] = shapeOf(t);
    st.shape = shape;
    st.shapeAmount = amount;
    return st;
}

void apply(TextObject& t, const QString& id, int amount, const ElementColors& colors)
{
    const Effect* effect = find(id);
    if (!effect)
        return;
    const double s = std::clamp(std::abs(amount) / 100.0, 0.0, 1.0);
    if (effect->kind == Kind::Shape) {
        // Hülle um die Glyphen ohne Verformung; Gerade = keine Hülle
        const QRectF box = t.localPath().boundingRect();
        const std::optional<Envelope> e = shapeEnvelope(box, id, amount);
        t.setEnvelopes(e ? QList<Envelope>{*e} : QList<Envelope>{});
        return;
    }
    const double em = emOf(t);
    resetStyle(t);
    const Color ink = textColor(t);
    if (id == QLatin1String("shadow")) {
        DropShadow d;
        d.active = true;
        const double off = em * (0.015 + 0.07 * s);
        d.offset = QPointF(off, off);
        d.feather = em * (0.01 + 0.08 * s);
        d.opacity = 35.0 + 40.0 * s;
        d.color = Color(0, 0, 0);
        d.blend = BlendMode::Multiply;
        t.setShadow(d);
    } else if (id == QLatin1String("lift")) {
        DropShadow d;
        d.active = true;
        d.offset = QPointF(0.0, em * (0.02 + 0.06 * s));
        d.feather = em * (0.10 + 0.30 * s);
        d.opacity = 28.0 + 22.0 * s;
        d.color = Color(0, 0, 0);
        d.blend = BlendMode::Multiply;
        t.setShadow(d);
    } else if (id == QLatin1String("glow")) {
        DropShadow d;
        d.active = true;
        d.offset = QPointF(0.0, 0.0);
        d.feather = em * (0.05 + 0.35 * s);
        d.opacity = 65.0 + 35.0 * s;
        // Bunte Schrift leuchtet in ihrer Farbe, unbunte in der Hauptfarbe des Dokuments
        d.color = chroma(ink) >= 20.0 ? ink : colors.primary;
        d.blend = BlendMode::Normal;
        t.setShadow(d);
    } else if (id == QLatin1String("hollow")) {
        makeHollow(t, em * (0.012 + 0.05 * s));
    } else if (id == QLatin1String("outline")) {
        Style st = t.style();
        st.stroke = contrastColor(ink, colors);
        st.strokeWidth = em * (0.04 + 0.30 * s);
        st.behindFill = true;
        st.join = Style::Join::Round;
        st.dash = 0;
        t.setStyle(st);
        t.setStrokeColorStyle(QString());
    } else if (id == QLatin1String("splice")) {
        makeHollow(t, em * (0.012 + 0.02 * s));
        DropShadow d;
        d.active = true;
        const double off = em * (0.03 + 0.09 * s);
        d.offset = QPointF(off, off);
        d.feather = 0.0;
        d.opacity = 100.0;
        d.color = contrastColor(ink, colors);
        d.blend = BlendMode::Normal;
        t.setShadow(d);
    } else if (id == QLatin1String("highlight")) {
        BlockShadow b;
        b.active = true;
        b.offset = QPointF(0.0, 0.0);
        b.expand = em * (0.10 + 0.35 * s);
        b.removeHoles = true;
        b.useOutline = true;
        b.color = contrastColor(ink, colors);
        t.setBlockShadow(b);
    } else if (id == QLatin1String("block")) {
        BlockShadow b;
        b.active = true;
        const double off = em * (0.03 + 0.12 * s);
        b.offset = QPointF(off, off);
        b.useOutline = true;
        // Bunte Schrift: dunklere Stufe derselben Farbe; unbunte: die Zweitfarbe des Dokuments
        b.color = chroma(ink) >= 20.0 && lightness(ink) > 25.0 ? mixColor(ink, Color(0, 0, 0), 0.45) : contrastColor(ink, colors);
        t.setBlockShadow(b);
    }
}

bool applyToSelection(Editor& editor, const QString& id, int amount)
{
    const Effect* effect = find(id);
    if (!effect)
        return false;
    QList<NodeId> ids;
    for (const TextObject* t : editor.selectedTexts())
        if (!editor.isLocked(t->id()))
            ids << t->id();
    if (ids.isEmpty())
        return false;
    const ElementColors colors = elementColors(editor);
    Transaction tx(editor.document(), SimpleSidebar::tr("Texteffekt «%1»").arg(effect->name));
    for (NodeId id2 : std::as_const(ids))
        tx.modify<TextObject>(id2, [&](TextObject& t) { apply(t, id, amount, colors); });
    if (tx.isEmpty())
        return true;
    tx.commit();
    return true;
}

QPixmap preview(const TextObject& text, const QString& id, int amount, const ElementColors& colors, const QSize& size, qreal dpr)
{
    // Muster: die ersten Zeichen der ersten Zeile in Schrift und Farbe des Textes, ohne dessen übrige Effekte
    QString sample;
    for (const TextParagraph& p : text.paragraphs()) {
        for (const TextRun& r : p.runs)
            sample += r.text;
        if (!sample.trimmed().isEmpty())
            break;
        sample.clear();
    }
    sample = sample.trimmed().section(QLatin1Char(' '), 0, 1);
    if (sample.size() > 9)
        sample = sample.left(8).trimmed() + QStringLiteral("…");
    if (sample.isEmpty())
        sample = QStringLiteral("Abc");
    const Color ink = textColor(text);
    CharFormat f;
    for (const TextParagraph& p : text.paragraphs())
        if (!p.runs.isEmpty()) {
            f = p.runs.first().format;
            break;
        }
    f.sizePt = 40.0;
    f.color = Color(ink.r, ink.g, ink.b);
    f.colorStyle.clear();
    f.underline = false;
    f.strikeout = false;
    f.hyperlink.clear();
    TextObject t(TextObject::Kind::Artistic);
    t.setPlainText(sample, f);
    Style st;
    st.fill = Fill::solid(Color(ink.r, ink.g, ink.b));
    st.stroke.reset();
    t.setStyle(st);
    apply(t, id, amount, colors);
    // Rand für Schatten, Schein und Bogen: ein unsichtbares Rechteck um alles
    const QRectF bounds = t.path().boundingRect();
    const double em = emOf(t);
    const QRectF padded = bounds.adjusted(-em * 0.45, -em * 0.45, em * 0.55, em * 0.55);
    RectangleObject pad(padded.size());
    pad.setTransform(QTransform::fromTranslate(padded.left(), padded.top()));
    Style none;
    none.fill = Fill::none();
    none.stroke.reset();
    pad.setStyle(none);
    const QJsonArray objects{serial::toJson(pad, serial::Ids::Drop), serial::toJson(t, serial::Ids::Drop)};
    const QSize px = size * dpr;
    const QImage img = ciui::renderObjects(objects, int(std::max(px.width(), px.height()) * 1.0));
    QPixmap pm(px);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    // Papier: weiss; helle Schrift auf Grau, damit sie zu sehen ist
    const QColor paper = lightness(ink) > 80.0 ? QColor(0x5a, 0x61, 0x6b) : QColor(255, 255, 255);
    const QRectF r(0.5, 0.5, size.width() - 1.0, size.height() - 1.0);
    p.setPen(QPen(QColor(0, 0, 0, 40), 1));
    p.setBrush(paper);
    p.drawRoundedRect(r, 6, 6);
    if (!img.isNull()) {
        const QSizeF fit = QSizeF(img.size()).scaled(QSizeF(size) * 0.92, Qt::KeepAspectRatio);
        const QRectF target(r.center().x() - fit.width() / 2, r.center().y() - fit.height() / 2, fit.width(), fit.height());
        p.drawImage(target, img);
    }
    return pm;
}

// --- Aufklapper ----------------------------------------------------------------------------------------------------

EffectsPopup::EffectsPopup(Editor& editor, QWidget* parent)
    : QFrame(parent, Qt::Popup)
    , m_editor(editor)
{
    setObjectName(QStringLiteral("simpleTextEffects"));
    setAttribute(Qt::WA_DeleteOnClose);
    setFrameShape(QFrame::StyledPanel);
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral(
            "QFrame#simpleTextEffects { background: @menu; border: 1px solid @menuBorder; border-radius: 6px; }"
            "QFrame#simpleTextEffects QLabel { color: @menuText; }"
            "QFrame#simpleTextEffects QLabel#simpleTextEffectsHeading { font-weight: bold; }"
            "QFrame#simpleTextEffects QToolButton { border: 1px solid transparent; border-radius: 8px; padding: 2px; color: @menuText; background: transparent; }"
            "QFrame#simpleTextEffects QToolButton:hover { border-color: @hoverBorder; background: @hover; }"
            "QFrame#simpleTextEffects QToolButton:checked { border: 2px solid @accent; background: @checked; }")));
    });
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(10, 8, 10, 10);
    box->setSpacing(6);
    const QList<const TextObject*> texts = editor.selectedTexts();
    const TextObject* text = texts.isEmpty() ? nullptr : texts.first();
    const State state = text ? stateOf(*text) : State{};
    const ElementColors colors = elementColors(editor);
    const qreal dpr = screenRatio(parent);
    const QSize tileSize(88, 50);
    for (const Kind kind : {Kind::Style, Kind::Shape}) {
        auto* heading = new QLabel(kind == Kind::Style ? SimpleSidebar::tr("Stil") : SimpleSidebar::tr("Form"), this);
        heading->setObjectName(QStringLiteral("simpleTextEffectsHeading"));
        box->addWidget(heading);
        auto* grid = new QGridLayout;
        grid->setSpacing(4);
        int i = 0;
        for (const Effect& e : effects()) {
            if (e.kind != kind)
                continue;
            auto* b = new QToolButton(this);
            b->setObjectName(QStringLiteral("simpleTextEffect-") + e.id);
            b->setCheckable(true);
            b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
            b->setText(e.name);
            b->setToolTip(e.tip);
            b->setAccessibleName(e.name);
            b->setCursor(Qt::PointingHandCursor);
            b->setIconSize(tileSize);
            const bool active = kind == Kind::Style ? state.style == e.id : state.shape == e.id;
            const int amount = active && e.adjustable() ? (kind == Kind::Style ? state.styleAmount : state.shapeAmount) : e.standard;
            if (text)
                b->setIcon(QIcon(preview(*text, e.id, amount, colors, tileSize, dpr)));
            b->setChecked(active);
            connect(b, &QToolButton::clicked, this, [this, id = e.id] { choose(id); });
            grid->addWidget(b, i / 3, i % 3);
            m_tiles.insert(e.id, b);
            ++i;
        }
        box->addLayout(grid);
    }
    // Ein Regler für den gewählten Effekt
    auto* row = new QHBoxLayout;
    row->setSpacing(8);
    m_strengthLabel = new QLabel(this);
    m_strength = new QSlider(Qt::Horizontal, this);
    m_strength->setObjectName(QStringLiteral("simpleTextEffectStrength"));
    m_strength->setMinimumWidth(130);
    m_strength->setAccessibleName(SimpleSidebar::tr("Stärke"));
    m_strengthValue = new QLabel(this);
    m_strengthValue->setMinimumWidth(m_strengthValue->fontMetrics().horizontalAdvance(QStringLiteral("−100")) + 4);
    m_strengthValue->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    row->addWidget(m_strengthLabel);
    row->addWidget(m_strength, 1);
    row->addWidget(m_strengthValue);
    box->addLayout(row);
    // Ziehen: laufend anwenden, beim Loslassen ein Rückgängig-Schritt; Klick in die Schiene und Pfeiltasten: je einer
    connect(m_strength, &QSlider::sliderPressed, this, [this] { m_mark = m_editor.document().undoMark(); });
    connect(m_strength, &QSlider::valueChanged, this, [this](int v) {
        m_strengthValue->setText(QString::number(v).replace(QLatin1Char('-'), QChar(0x2212)));
        if (m_focus.isEmpty())
            return;
        applyToSelection(m_editor, m_focus, v);
        emit changed();
    });
    connect(m_strength, &QSlider::sliderReleased, this, [this] {
        if (const Effect* e = texteffects::find(m_focus))
            m_editor.document().mergeUndo(m_mark, SimpleSidebar::tr("Texteffekt «%1»").arg(e->name));
    });
    // Regler zuerst auf dem Stil, sonst auf der Form
    QString focus = state.style != QLatin1String("none") ? state.style : state.shape != QLatin1String("straight") ? state.shape : QString();
    setFocusEffect(focus);
}

void EffectsPopup::setFocusEffect(const QString& id)
{
    m_focus.clear(); // während des Einstellens nichts anwenden
    const Effect* e = texteffects::find(id);
    const QSignalBlocker block(m_strength);
    if (!e || !e->adjustable()) {
        m_strengthLabel->setText(SimpleSidebar::tr("Stärke"));
        m_strength->setEnabled(false);
        m_strength->setRange(0, 100);
        m_strength->setValue(0);
        m_strengthValue->setText(QString());
        return;
    }
    const QList<const TextObject*> texts = m_editor.selectedTexts();
    const State state = texts.isEmpty() ? State{} : stateOf(*texts.first());
    const int value = e->kind == Kind::Style ? (state.style == id ? state.styleAmount : e->standard) : (state.shape == id ? state.shapeAmount : e->standard);
    m_strengthLabel->setText(SimpleSidebar::tr("Stärke: %1").arg(e->name));
    m_strength->setEnabled(true);
    m_strength->setRange(e->minimum, e->maximum);
    m_strength->setSingleStep(5);
    m_strength->setPageStep(10);
    m_strength->setValue(value);
    m_strengthValue->setText(QString::number(value).replace(QLatin1Char('-'), QChar(0x2212)));
    m_focus = id;
}

void EffectsPopup::choose(const QString& id)
{
    const Effect* e = texteffects::find(id);
    if (!e)
        return;
    applyToSelection(m_editor, id, e->standard);
    sync();
    // «Keiner» bzw. «Gerade»: der Regler geht auf den Effekt der anderen Art, falls einer da ist
    QString focus = id;
    if (!e->adjustable()) {
        const QList<const TextObject*> texts = m_editor.selectedTexts();
        const State state = texts.isEmpty() ? State{} : stateOf(*texts.first());
        focus = e->kind == Kind::Style ? (state.shape != QLatin1String("straight") ? state.shape : QString())
                                       : (state.style != QLatin1String("none") ? state.style : QString());
    }
    setFocusEffect(focus);
    emit changed();
}

void EffectsPopup::sync()
{
    const QList<const TextObject*> texts = m_editor.selectedTexts();
    const State state = texts.isEmpty() ? State{} : stateOf(*texts.first());
    for (auto it = m_tiles.cbegin(); it != m_tiles.cend(); ++it) {
        const Effect* e = texteffects::find(it.key());
        it.value()->setChecked(e && (e->kind == Kind::Style ? state.style == e->id : state.shape == e->id));
    }
}

void EffectsPopup::popup(QWidget* anchor)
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

QToolButton* button(Editor& editor, QWidget* parent, std::function<void()> changed)
{
    auto* b = new QToolButton(parent);
    b->setObjectName(QStringLiteral("compactTextEffects"));
    b->setText(SimpleSidebar::tr("Effekte"));
    b->setToolTip(SimpleSidebar::tr("Texteffekte: Schatten, Hohl, Kontur, Leuchten, Hintergrund, Bogen …"));
    b->setAccessibleName(b->text());
    b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    b->setIconSize(QSize(22, 22));
    b->setIcon(effectsIcon());
    b->setAutoRaise(true);
    theme::bind(b, [b] { b->setIcon(effectsIcon()); });
    QObject::connect(b, &QToolButton::clicked, b, [&editor, b, changed] {
        if (editor.selectedTexts().isEmpty())
            return;
        auto* popup = new EffectsPopup(editor, b);
        QObject::connect(popup, &EffectsPopup::changed, b, [changed] {
            if (changed)
                changed();
        });
        popup->popup(b);
    });
    refreshButton(b, editor);
    return b;
}

void refreshButton(QToolButton* button, const Editor& editor)
{
    bool any = false;
    for (const TextObject* t : editor.selectedTexts())
        any = any || !editor.isLocked(t->id());
    button->setEnabled(any);
}

} // namespace vek::simple::texteffects
