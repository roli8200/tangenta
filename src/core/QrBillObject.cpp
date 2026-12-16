#include "QrBillObject.h"

#include "TableObject.h"
#include "TextObject.h"

#include <QFontMetricsF>
#include <QGlyphRun>
#include <QJsonObject>
#include <QObject>
#include <QPainterPathStroker>
#include <QRawFont>
#include <QTextLayout>

#include <cmath>

namespace vek {

namespace {

using Drawing = QrBillObject::Drawing;

constexpr double kPt = 25.4 / 72.0; // mm je Punkt
constexpr double kUnits = TextObject::kUnitsPerMm;
const Color kInk(0, 0, 0);
const Color kAlert(0xC0, 0x39, 0x2B);

const QString kEdit = QStringLiteral("qrbillEdit");
const QString kAmount = QStringLiteral("qrbillAmount");
const QString kCurrency = QStringLiteral("qrbillCurrency");
const QString kLanguage = QStringLiteral("qrbillLanguage");
const QString kSeparator = QStringLiteral("qrbillSeparator");
const QString kFont = QStringLiteral("qrbillFont");
const QString kBackground = QStringLiteral("qrbillBackground");
const QString kFromOptions = QStringLiteral("qrbillCreditorFromOptions");

// --- Schrift ---------------------------------------------------------------------------

struct FontSpec {
    QString family;
    double pt = 10.0;
    bool bold = false;
};

QFont qtFont(const FontSpec& f)
{
    QFont font(f.family);
    font.setPixelSize(std::max(1, int(std::lround(f.pt * kPt * kUnits))));
    font.setBold(f.bold);
    font.setHintingPreference(QFont::PreferNoHinting);
    font.setKerning(true);
    return font;
}

double ascentOf(const FontSpec& f)
{
    return QFontMetricsF(qtFont(f)).ascent() / kUnits;
}

double descentOf(const FontSpec& f)
{
    return QFontMetricsF(qtFont(f)).descent() / kUnits;
}

double widthOf(const QString& text, const FontSpec& f)
{
    return QFontMetricsF(qtFont(f)).horizontalAdvance(text) / kUnits;
}

// Eine Zeile als Textstück (Umriss in mm, Glyphenläufe für echte Schrift im PDF); x ist die linke bzw. mit
// alignRight die rechte Kante, baseline die Grundlinie. Liefert die Breite.
double addText(QList<TextPiece>& out, const QString& text, const FontSpec& f, double x, double baseline, bool alignRight, const Color& color)
{
    if (text.isEmpty())
        return 0.0;
    QTextLayout layout(text, qtFont(f));
    QTextOption option;
    option.setWrapMode(QTextOption::NoWrap);
    layout.setTextOption(option);
    layout.beginLayout();
    QTextLine line = layout.createLine();
    if (!line.isValid()) {
        layout.endLayout();
        return 0.0;
    }
    line.setLineWidth(1.0e6);
    line.setPosition(QPointF(0.0, 0.0));
    layout.endLayout();
    const double width = line.naturalTextWidth();
    const QPointF shift(x * kUnits - (alignRight ? width : 0.0), baseline * kUnits - line.ascent());
    TextPiece piece;
    piece.color = color;
    QPainterPath units;
    units.setFillRule(Qt::WindingFill);
    for (QGlyphRun run : line.glyphRuns()) {
        QList<QPointF> positions = run.positions();
        for (QPointF& p : positions)
            p += shift;
        run.setPositions(positions);
        const QRawFont raw = run.rawFont();
        const QList<quint32> glyphs = run.glyphIndexes();
        for (int i = 0; i < glyphs.size() && i < positions.size(); ++i)
            units.addPath(raw.pathForGlyph(glyphs[i]).translated(positions[i]));
        piece.runs << run;
    }
    piece.path = QTransform::fromScale(1.0 / kUnits, 1.0 / kUnits).map(units);
    piece.path.setFillRule(Qt::WindingFill);
    out << piece;
    return width / kUnits;
}

// Kürzen mit «…», bis der Text in width passt (force: auch wenn er schon passt)
QString elide(QString text, const FontSpec& f, double width, bool force = false)
{
    const QString dots = QStringLiteral("…");
    if (!force && widthOf(text, f) <= width)
        return text;
    if (text.endsWith(dots))
        text.chop(1);
    while (!text.isEmpty() && widthOf(text.trimmed() + dots, f) > width)
        text.chop(1);
    return text.trimmed() + dots;
}

// Zeilenumbruch an Wortgrenzen (zu lange Wörter, z. B. Rechnungsinformationen, an beliebiger Stelle); höchstens
// maxLines Zeilen, die letzte dann mit «…»
QStringList wrap(const QString& text, const FontSpec& f, double width, int maxLines)
{
    QStringList lines;
    QString current;
    auto fits = [&](const QString& s) { return widthOf(s, f) <= width; };
    for (QString word : text.split(QLatin1Char(' '), Qt::SkipEmptyParts)) {
        const QString candidate = current.isEmpty() ? word : current + QLatin1Char(' ') + word;
        if (fits(candidate)) {
            current = candidate;
            continue;
        }
        if (!current.isEmpty())
            lines << current;
        current.clear();
        // Wort länger als die Zeile: Zeichen für Zeichen umbrechen
        while (!fits(word)) {
            int n = 1;
            while (n < word.size() && fits(word.left(n + 1)))
                ++n;
            lines << word.left(n);
            word = word.mid(n);
        }
        current = word;
    }
    if (!current.isEmpty())
        lines << current;
    if (maxLines > 0 && lines.size() > maxLines) {
        lines = lines.mid(0, maxLines);
        lines.last() = elide(lines.last(), f, width, true);
    }
    return lines;
}

// --- Formen -------------------------------------------------------------------------

// Eckmarken eines leeren Feldes (Linienstärke 0,75 pt, Schenkel 3 mm)
QPainterPath cornerMarks(const QRectF& r)
{
    constexpr double len = 3.0;
    QPainterPath lines;
    auto corner = [&](const QPointF& c, const QPointF& dx, const QPointF& dy) {
        lines.moveTo(c + dy * len);
        lines.lineTo(c);
        lines.lineTo(c + dx * len);
    };
    corner(r.topLeft(), QPointF(1, 0), QPointF(0, 1));
    corner(r.topRight(), QPointF(-1, 0), QPointF(0, 1));
    corner(r.bottomLeft(), QPointF(1, 0), QPointF(0, -1));
    corner(r.bottomRight(), QPointF(-1, 0), QPointF(0, -1));
    QPainterPathStroker stroker;
    stroker.setWidth(0.75 * kPt);
    stroker.setCapStyle(Qt::FlatCap);
    stroker.setJoinStyle(Qt::MiterJoin);
    return stroker.createStroke(lines).simplified();
}

// Gestrichelte waagrechte bzw. senkrechte Linie (0,5 pt) mit einer Lücke für die Schere
QPainterPath dashedLine(const QPointF& a, const QPointF& b, double gapFrom, double gapTo)
{
    constexpr double width = 0.5 * kPt, dash = 1.5, space = 0.75;
    const bool horizontal = std::abs(b.y() - a.y()) < 1e-9;
    const double length = horizontal ? b.x() - a.x() : b.y() - a.y();
    QPainterPath out;
    out.setFillRule(Qt::WindingFill);
    for (double t = 0.0; t < length; t += dash + space) {
        double t0 = t, t1 = std::min(length, t + dash);
        if (t1 > gapFrom && t0 < gapTo) {
            if (t0 < gapFrom)
                t1 = gapFrom;
            else
                continue;
        }
        if (t1 <= t0)
            continue;
        out.addRect(horizontal ? QRectF(a.x() + t0, a.y() - width / 2.0, t1 - t0, width)
                               : QRectF(a.x() - width / 2.0, a.y() + t0, width, t1 - t0));
    }
    return out;
}

// Schere, etwa 5 × 3 mm, Spitzen in Richtung angle (Grad)
QPainterPath scissors(const QPointF& center, double angle)
{
    auto ring = [](const QPointF& c) {
        QPainterPath circle;
        circle.addEllipse(c, 0.6, 0.6);
        QPainterPathStroker s;
        s.setWidth(0.24);
        return s.createStroke(circle);
    };
    auto blade = [](const QPointF& from, const QPointF& to, double w0, double w1) {
        const QLineF l(from, to);
        const QPointF n(-l.dy() / l.length(), l.dx() / l.length());
        QPainterPath p;
        p.addPolygon(QPolygonF{from + n * w0 / 2.0, to + n * w1 / 2.0, to - n * w1 / 2.0, from - n * w0 / 2.0});
        p.closeSubpath();
        return p;
    };
    QPainterPath shape = ring(QPointF(-1.75, -0.8)).united(ring(QPointF(-1.75, 0.8)));
    shape = shape.united(blade(QPointF(-1.25, -0.5), QPointF(2.6, 0.4), 0.42, 0.08));
    shape = shape.united(blade(QPointF(-1.25, 0.5), QPointF(2.6, -0.4), 0.42, 0.08));
    QTransform t;
    t.translate(center.x(), center.y());
    t.rotate(angle);
    return t.map(shape.simplified());
}

// Schweizerkreuz: schwarzes Quadrat 6 mm mit weissem Rand (bis 7 mm frei) und weissem Kreuz als Loch
void addSwissCross(QPainterPath& path, const QRectF& square7)
{
    const QRectF black = square7.adjusted(0.5, 0.5, -0.5, -0.5);
    path.addRect(black);
    const QPointF c = black.center();
    const double a = 0.585, l = 1.95; // halbe Balkenbreite, halbe Kreuzlänge (Verhältnis wie im Landeswappen)
    const QList<QPointF> clockwise{{c.x() - a, c.y() - l}, {c.x() + a, c.y() - l}, {c.x() + a, c.y() - a}, {c.x() + l, c.y() - a},
                                   {c.x() + l, c.y() + a}, {c.x() + a, c.y() + a}, {c.x() + a, c.y() + l}, {c.x() - a, c.y() + l},
                                   {c.x() - a, c.y() + a}, {c.x() - l, c.y() + a}, {c.x() - l, c.y() - a}, {c.x() - a, c.y() - a}};
    // gegenläufig: mit WindingFill ein Loch im Quadrat
    path.moveTo(clockwise.last());
    for (qsizetype i = clockwise.size() - 2; i >= 0; --i)
        path.lineTo(clockwise[i]);
    path.closeSubpath();
}

// Module auf 46 × 46 mm; was das Kreuzfeld (7 × 7 mm) überdeckt, bleibt weiss
QPainterPath qrModules(const qr::Matrix& m, const QRectF& area, const QRectF& cross)
{
    QPainterPath path;
    path.setFillRule(Qt::WindingFill);
    if (m.size == 0)
        return path;
    const double module = area.width() / m.size;
    auto cell = [&](int x, int y) { return QRectF(area.left() + x * module, area.top() + y * module, module, module); };
    path = qr::traceModules(m, [&](int x, int y) { return !cell(x, y).intersects(cross); },
                            [&](int x, int y) { return QPointF(area.left() + x * module, area.top() + y * module); });
    path.setFillRule(Qt::WindingFill);
    // angeschnittene Module: nur der Teil ausserhalb des Kreuzfelds
    for (int y = 0; y < m.size; ++y)
        for (int x = 0; x < m.size; ++x) {
            const QRectF r = cell(x, y);
            if (!m.at(x, y) || !r.intersects(cross))
                continue;
            if (r.top() < cross.top())
                path.addRect(QRectF(r.left(), r.top(), r.width(), cross.top() - r.top()));
            if (r.bottom() > cross.bottom())
                path.addRect(QRectF(r.left(), cross.bottom(), r.width(), r.bottom() - cross.bottom()));
            const double top = std::max(r.top(), cross.top()), bottom = std::min(r.bottom(), cross.bottom());
            if (bottom > top && r.left() < cross.left())
                path.addRect(QRectF(r.left(), top, cross.left() - r.left(), bottom - top));
            if (bottom > top && r.right() > cross.right())
                path.addRect(QRectF(cross.right(), top, r.right() - cross.right(), bottom - top));
        }
    addSwissCross(path, cross);
    return path;
}

// --- Aufbau -------------------------------------------------------------------------

struct Sizes {
    double heading;
    double value;
    double line; // Zeilenabstand in pt
};

struct Block {
    QString heading;
    QList<std::pair<QString, int>> items; // Text und höchstens so viele Zeilen
    QSizeF box;                           // leeres Feld mit Eckmarken unter der Überschrift
};

struct Column {
    QString family;
    double x, top, bottom, width;
};

// Blöcke untereinander setzen (Überschrift, Werte, Leerzeile dazwischen); liefert die untere Kante.
// Ohne out wird nur gemessen.
double placeBlocks(const QList<Block>& blocks, const Column& col, const Sizes& s, double gap, Drawing* out)
{
    const FontSpec hf{col.family, s.heading, true}, vf{col.family, s.value, false};
    const double lineHeight = s.line * kPt;
    double base = col.top + ascentOf(hf);
    double bottom = col.top;
    for (int i = 0; i < blocks.size(); ++i) {
        const Block& b = blocks[i];
        if (i > 0)
            base += gap;
        if (out)
            addText(out->texts, b.heading, hf, col.x, base, false, kInk);
        const double headingBase = base;
        bottom = base + descentOf(hf);
        base += lineHeight;
        for (const auto& [text, maxLines] : b.items) {
            if (text.isEmpty())
                continue;
            for (const QString& line : wrap(text, vf, col.width, maxLines)) {
                if (out)
                    addText(out->texts, line, vf, col.x, base, false, kInk);
                bottom = base + descentOf(vf);
                base += lineHeight;
            }
        }
        if (!b.box.isEmpty()) {
            const QRectF box(col.x, headingBase + descentOf(hf) + 0.8, b.box.width(), b.box.height());
            if (out)
                out->ink.addPath(cornerMarks(box));
            bottom = box.bottom();
            base = box.bottom() + ascentOf(hf);
        }
    }
    return bottom;
}

// Grösste Schrift, bei der alles Platz hat; sonst kleinere Leerzeilen. Liefert die gewählten Grössen.
Sizes setColumn(const std::function<QList<Block>(int)>& blocksFor, int variants, const Column& col, const QList<Sizes>& candidates, Drawing& out)
{
    const double avail = col.bottom;
    for (int v = 0; v < variants; ++v) {
        const QList<Block> blocks = blocksFor(v);
        for (const Sizes& s : candidates)
            if (placeBlocks(blocks, col, s, s.line * kPt, nullptr) <= avail) {
                placeBlocks(blocks, col, s, s.line * kPt, &out);
                return s;
            }
    }
    // Leerzeilen verkleinern
    const QList<Block> blocks = blocksFor(variants - 1);
    const Sizes s = candidates.last();
    double gap = 0.0;
    if (blocks.size() > 1) {
        const double tight = placeBlocks(blocks, col, s, 0.0, nullptr);
        gap = std::clamp((avail - tight) / (blocks.size() - 1), 0.0, s.line * kPt);
    }
    placeBlocks(blocks, col, s, gap, &out);
    return s;
}

QString townLine(const qrbill::Address& a)
{
    const QString country = qrbill::compact(a.country);
    const QString place = QStringList{qrbill::singleLine(a.postalCode), qrbill::singleLine(a.town)}.join(QLatin1Char(' ')).trimmed();
    // Ausserhalb der Schweiz (auch Liechtenstein) mit Landeskennzeichen
    if (!country.isEmpty() && country != QLatin1String("CH") && !place.isEmpty())
        return country + QLatin1Char('-') + place;
    return place;
}

QString streetLine(const qrbill::Address& a)
{
    return QStringList{qrbill::singleLine(a.street), qrbill::singleLine(a.building)}.join(QLatin1Char(' ')).trimmed();
}

QList<std::pair<QString, int>> addressItems(const qrbill::Address& a, bool withStreet)
{
    QList<std::pair<QString, int>> items{{qrbill::singleLine(a.name), 2}};
    if (withStreet)
        items.append({streetLine(a), 1});
    items.append({townLine(a), 1});
    return items;
}

} // namespace

// --- Felder -------------------------------------------------------------------------

const QList<QrBillObject::Field>& QrBillObject::fields()
{
    static const QList<Field> list{
        {QStringLiteral("account"), QT_TRANSLATE_NOOP("QObject", "IBAN")},
        {QStringLiteral("creditorName"), QT_TRANSLATE_NOOP("QObject", "Name (Zahlbar an)")},
        {QStringLiteral("creditorStreet"), QT_TRANSLATE_NOOP("QObject", "Strasse (Zahlbar an)")},
        {QStringLiteral("creditorBuilding"), QT_TRANSLATE_NOOP("QObject", "Hausnummer (Zahlbar an)")},
        {QStringLiteral("creditorPostalCode"), QT_TRANSLATE_NOOP("QObject", "PLZ (Zahlbar an)")},
        {QStringLiteral("creditorTown"), QT_TRANSLATE_NOOP("QObject", "Ort (Zahlbar an)")},
        {QStringLiteral("creditorCountry"), QT_TRANSLATE_NOOP("QObject", "Land (Zahlbar an)")},
        {QStringLiteral("amount"), QT_TRANSLATE_NOOP("QObject", "Betrag")},
        {QStringLiteral("debtorName"), QT_TRANSLATE_NOOP("QObject", "Name (Zahlbar durch)")},
        {QStringLiteral("debtorStreet"), QT_TRANSLATE_NOOP("QObject", "Strasse (Zahlbar durch)")},
        {QStringLiteral("debtorBuilding"), QT_TRANSLATE_NOOP("QObject", "Hausnummer (Zahlbar durch)")},
        {QStringLiteral("debtorPostalCode"), QT_TRANSLATE_NOOP("QObject", "PLZ (Zahlbar durch)")},
        {QStringLiteral("debtorTown"), QT_TRANSLATE_NOOP("QObject", "Ort (Zahlbar durch)")},
        {QStringLiteral("debtorCountry"), QT_TRANSLATE_NOOP("QObject", "Land (Zahlbar durch)")},
        {QStringLiteral("reference"), QT_TRANSLATE_NOOP("QObject", "Referenz")},
        {QStringLiteral("message"), QT_TRANSLATE_NOOP("QObject", "Mitteilung")},
        {QStringLiteral("billing"), QT_TRANSLATE_NOOP("QObject", "Rechnungsinformationen")},
        {QStringLiteral("alternative1"), QT_TRANSLATE_NOOP("QObject", "Alternatives Verfahren 1")},
        {QStringLiteral("alternative2"), QT_TRANSLATE_NOOP("QObject", "Alternatives Verfahren 2")},
    };
    return list;
}

QString QrBillObject::fieldLabel(const QString& id)
{
    for (const Field& f : fields())
        if (f.id == id)
            return QObject::tr(f.label);
    return id;
}

const QStringList& QrBillObject::creditorFields()
{
    static const QStringList list{QStringLiteral("account"),        QStringLiteral("creditorName"),       QStringLiteral("creditorStreet"),
                                  QStringLiteral("creditorBuilding"), QStringLiteral("creditorPostalCode"), QStringLiteral("creditorTown"),
                                  QStringLiteral("creditorCountry")};
    return list;
}

bool QrBillObject::isCreditorField(const QString& id)
{
    return creditorFields().contains(id);
}

QString QrBillObject::missingCreditorText()
{
    return QObject::tr("Zahlungsempfänger fehlt – Extras › Optionen › Global › QR-Rechnung");
}

QString QrBillObject::missingCreditorField()
{
    return QStringLiteral("creditorFromOptions");
}

QString QrBillObject::cellAddress(int row, int column)
{
    QString letters;
    for (int c = column + 1; c > 0; c = (c - 1) / 26)
        letters.prepend(QChar(u'A' + (c - 1) % 26));
    return letters + QString::number(row + 1);
}

QString QrBillObject::CellLink::address() const
{
    return cellAddress(row, column);
}

std::optional<std::pair<int, int>> QrBillObject::parseCellAddress(const QString& address)
{
    const QString s = address.trimmed().toUpper();
    int i = 0, column = 0;
    while (i < s.size() && s.at(i) >= u'A' && s.at(i) <= u'Z')
        column = column * 26 + (s.at(i++).unicode() - u'A' + 1);
    bool ok = false;
    const int row = s.mid(i).toInt(&ok);
    if (i == 0 || !ok || row < 1 || column < 1)
        return std::nullopt;
    return std::pair<int, int>{row - 1, column - 1};
}

QStringList QrBillObject::fontFamilies()
{
    return {QStringLiteral("Arial"), QStringLiteral("Helvetica"), QStringLiteral("Frutiger"), QStringLiteral("Liberation Sans")};
}

QrBillObject::QrBillObject()
{
    Style s;
    s.fill = Fill::solid(Color(0, 0, 0));
    s.stroke.reset();
    setStyle(s);
    m_values.insert(QStringLiteral("creditorCountry"), QStringLiteral("CH"));
    m_values.insert(QStringLiteral("debtorCountry"), QStringLiteral("CH"));
}

void QrBillObject::setValue(const QString& field, const QString& text)
{
    if (text.isEmpty())
        m_values.remove(field);
    else
        m_values.insert(field, text);
}

std::optional<QrBillObject::CellLink> QrBillObject::link(const QString& field) const
{
    const auto it = m_links.constFind(field);
    return it == m_links.constEnd() ? std::nullopt : std::optional<CellLink>(*it);
}

void QrBillObject::setLink(const QString& field, const std::optional<CellLink>& link)
{
    if (link)
        m_links.insert(field, *link);
    else
        m_links.remove(field);
}

// --- Auflösen -----------------------------------------------------------------------

void QrBillObject::resolve(const std::function<const DrawObject*(NodeId)>& lookup, const QString& pageLanguage) const
{
    m_pageLanguage = pageLanguage;
    m_linked.clear();
    m_linkErrors.clear();
    for (auto it = m_links.cbegin(); it != m_links.cend(); ++it) {
        const QString& field = it.key();
        const CellLink& l = it.value();
        const auto* table = node_cast<TableObject>(lookup ? lookup(l.table) : nullptr);
        if (!table) {
            m_linkErrors.insert(field, QObject::tr("%1: Die verknüpfte Tabelle gibt es nicht mehr.").arg(fieldLabel(field)));
            continue;
        }
        if (l.row < 0 || l.column < 0 || l.row >= table->rows() || l.column >= table->columns()) {
            m_linkErrors.insert(field, QObject::tr("%1: Die Zelle %2 liegt ausserhalb der Tabelle.").arg(fieldLabel(field), l.address()));
            continue;
        }
        const auto [row, column] = table->anchorOf(l.row, l.column);
        if (field == QLatin1String("amount")) {
            // Zahl der Zelle (Formeln ausgerechnet) auf Rappen gerundet, sonst der angezeigte Text
            const tablecalc::Value v = table->value(row, column);
            if (v.kind == tablecalc::Value::Kind::Number && std::isfinite(v.number)) {
                m_linked.insert(field, v.number < 0 ? QString::number(v.number, 'f', 2) : qrbill::amountText(std::llround(v.number * 100.0)));
                continue;
            }
        }
        m_linked.insert(field, table->displayText(row, column));
    }
}

QString QrBillObject::resolvedValue(const QString& field) const
{
    const QString raw = m_links.contains(field) ? m_linked.value(field) : m_values.value(field);
    return TextObject::applyMerge(raw, TextObject::mergeRecord());
}

qrbill::Creditor QrBillObject::ownCreditor() const
{
    auto v = [this](const char* id) { return qrbill::singleLine(resolvedValue(QLatin1String(id))); };
    return {v("account"), {v("creditorName"), v("creditorStreet"), v("creditorBuilding"), v("creditorPostalCode"), v("creditorTown"), v("creditorCountry")}};
}

QrBillObject::CreditorSource QrBillObject::creditorSource() const
{
    if (!m_creditorFromOptions)
        return CreditorSource::Own;
    if (!qrbill::optionsCreditor().isEmpty())
        return CreditorSource::Options;
    return ownCreditor().isEmpty() ? CreditorSource::Missing : CreditorSource::Copy;
}

qrbill::Creditor QrBillObject::creditor() const
{
    if (creditorSource() == CreditorSource::Options) {
        const qrbill::Bill b = qrbill::withCreditor({}, qrbill::optionsCreditor());
        return {b.account, b.creditor};
    }
    return ownCreditor();
}

qrbill::Bill QrBillObject::bill() const
{
    auto v = [this](const char* id) { return qrbill::singleLine(resolvedValue(QLatin1String(id))); };
    qrbill::Bill b;
    const qrbill::Creditor c = creditor();
    b.account = c.account;
    b.creditor = c.address;
    b.amount = v("amount");
    b.currency = m_currency;
    b.debtor = {v("debtorName"), v("debtorStreet"), v("debtorBuilding"), v("debtorPostalCode"), v("debtorTown"), v("debtorCountry")};
    b.referenceType = m_referenceType;
    b.reference = v("reference");
    b.message = v("message");
    b.billing = v("billing");
    for (const char* id : {"alternative1", "alternative2"})
        if (!v(id).isEmpty())
            b.alternatives << v(id);
    return b;
}

QString QrBillObject::shownLanguage() const
{
    return qrbill::labelLanguage(m_language.isEmpty() ? m_pageLanguage : m_language);
}

QrBillObject::Key QrBillObject::currentKey() const
{
    Key key;
    key.bill = bill();
    const CreditorSource source = creditorSource();
    // Zahlungsempfänger aus den Optionen, aber nirgends eingetragen: ein deutlicher Befund statt «IBAN fehlt», «Name fehlt» …
    if (source == CreditorSource::Missing)
        key.extra << missingCreditorField() + QLatin1Char('\t') + missingCreditorText();
    // Verweise und Seriendruck: vor den Regeln, je Feld nur der erste Befund
    for (const Field& f : fields()) {
        // Konto und Adresse aus den Optionen: eigene Verweise und Seriendruckfelder zählen nicht
        if (source == CreditorSource::Options && isCreditorField(f.id))
            continue;
        if (m_links.contains(f.id) && !m_linked.contains(f.id)) {
            const QString error = m_linkErrors.value(f.id, QObject::tr("%1: Die verknüpfte Tabelle ist nicht erreichbar.").arg(QObject::tr(f.label)));
            key.extra << f.id + QLatin1Char('\t') + error;
            continue;
        }
        const QStringList names = TextObject::mergeFieldNames(resolvedValue(f.id));
        if (!names.isEmpty())
            key.extra << f.id + QLatin1Char('\t')
                             + QObject::tr("%1: Das Seriendruckfeld {%2} hat hier keinen Wert; im Seriendruck setzt TANGENTA es je Datensatz ein.")
                                   .arg(QObject::tr(f.label), names.first());
    }
    key.sample = source == CreditorSource::Missing && !qrbill::optionsAvailable();
    key.language = shownLanguage();
    key.separator = m_separator;
    key.font = m_font;
    key.background = m_background;
    return key;
}

namespace {

QrBillObject::Drawing buildDrawing(const qrbill::Bill& bill, const QList<qrbill::Problem>& problems, const qr::Matrix& matrix,
                                   const QString& language, QrBillObject::Separator separator, const QString& family, bool background,
                                   bool sample)
{
    using L = qrbill::Label;
    Drawing d;
    d.ink.setFillRule(Qt::WindingFill);
    d.receipt = QRectF(0.0, 0.0, QrBillObject::kReceiptWidth, QrBillObject::kHeight);
    d.payment = QRectF(QrBillObject::kReceiptWidth, 0.0, QrBillObject::kPaymentWidth, QrBillObject::kHeight);
    d.qrRect = QRectF(QrBillObject::kReceiptWidth + 5.0, 17.0, QrBillObject::kQrSize, QrBillObject::kQrSize);
    d.crossRect = QRectF(d.qrRect.center() - QPointF(QrBillObject::kCrossSize, QrBillObject::kCrossSize) / 2.0,
                         QSizeF(QrBillObject::kCrossSize, QrBillObject::kCrossSize));
    if (background)
        d.background.addRect(QRectF(0.0, 0.0, QrBillObject::kWidth, QrBillObject::kHeight));
    auto text = [&](L which) { return qrbill::label(which, language); };

    bool amountOk = true;
    const std::optional<qint64> cents = qrbill::parseAmount(bill.amount, &amountOk);
    const QString amount = cents ? qrbill::amountDisplay(*cents) : amountOk ? QString() : bill.amount;
    const QString currency = qrbill::compact(bill.currency);
    const bool hasReference = bill.referenceType != qrbill::Reference::None && !bill.reference.trimmed().isEmpty();
    const QString reference = qrbill::referenceDisplay(bill.referenceType, bill.reference);
    const FontSpec title{family, 11.0, true};
    const double titleBase = 5.0 + ascentOf(title);

    // Empfangsschein (62 mm): Titel, Angaben 12–68 mm, Betrag 68–82 mm, Annahmestelle 82–100 mm
    addText(d.texts, text(L::Receipt), title, 5.0, titleBase, false, kInk);
    auto receiptBlocks = [&](int variant) {
        // Platz knapp: Strasse und Hausnummer dürfen auf dem Empfangsschein fehlen
        const bool withStreet = variant == 0;
        QList<Block> blocks;
        Block account{text(L::Account), {{qrbill::ibanDisplay(bill.account), 1}}, {}};
        account.items << addressItems(bill.creditor, withStreet);
        blocks << account;
        if (hasReference)
            blocks << Block{text(L::Reference), {{reference, 1}}, {}};
        if (!bill.debtor.isEmpty())
            blocks << Block{text(L::PayableBy), addressItems(bill.debtor, withStreet), {}};
        else
            blocks << Block{text(L::PayableByBlank), {}, QSizeF(52.0, 20.0)};
        return blocks;
    };
    const Sizes receiptSizes = setColumn(receiptBlocks, 2, Column{family, 5.0, 12.0, 68.0, 52.0},
                                         {{6.0, 8.0, 9.0}, {6.0, 7.0, 8.0}, {6.0, 6.0, 7.0}}, d);
    {
        const FontSpec hf{family, receiptSizes.heading, true}, vf{family, receiptSizes.value, false};
        const double headingBase = 68.0 + ascentOf(hf);
        const double valueBase = headingBase + (receiptSizes.value + 3.0) * kPt;
        addText(d.texts, text(L::Currency), hf, 5.0, headingBase, false, kInk);
        addText(d.texts, text(L::Amount), hf, 17.0, headingBase, false, kInk);
        addText(d.texts, currency, vf, 5.0, valueBase, false, kInk);
        if (!amount.isEmpty())
            addText(d.texts, amount, vf, 17.0, valueBase, false, kInk);
        else
            d.ink.addPath(cornerMarks(QRectF(27.0, 68.5, 30.0, 10.0)));
        const FontSpec point{family, 6.0, true};
        addText(d.texts, text(L::AcceptancePoint), point, 57.0, 82.0 + ascentOf(point), true, kInk);
    }

    // Zahlteil (148 mm): Titel, QR-Code 17–63 mm, Betrag 68–90 mm, Angaben rechts 5–90 mm, weitere Informationen unten
    const double px = QrBillObject::kReceiptWidth + 5.0;
    addText(d.texts, text(L::PaymentPart), title, px, titleBase, false, kInk);
    auto paymentBlocks = [&](int) {
        QList<Block> blocks;
        Block account{text(L::Account), {{qrbill::ibanDisplay(bill.account), 1}}, {}};
        account.items << addressItems(bill.creditor, true);
        blocks << account;
        if (hasReference)
            blocks << Block{text(L::Reference), {{reference, 1}}, {}};
        const QString message = qrbill::singleLine(bill.message), billing = qrbill::singleLine(bill.billing);
        if (!message.isEmpty() || !billing.isEmpty())
            blocks << Block{text(L::AdditionalInformation), {{message, 4}, {billing, 2}}, {}};
        if (!bill.debtor.isEmpty())
            blocks << Block{text(L::PayableBy), addressItems(bill.debtor, true), {}};
        else
            blocks << Block{text(L::PayableByBlank), {}, QSizeF(65.0, 25.0)};
        return blocks;
    };
    // Überschriften 2 pt kleiner als die Werte, mindestens 6 pt (empfohlen 8/10 pt)
    const Sizes paymentSizes = setColumn(paymentBlocks, 1, Column{family, QrBillObject::kReceiptWidth + 56.0, 5.0, 90.0, 87.0},
                                         {{8.0, 10.0, 11.0}, {7.0, 9.0, 10.0}, {6.0, 8.0, 9.0}}, d);
    {
        const FontSpec hf{family, paymentSizes.heading, true}, vf{family, paymentSizes.value, false};
        const double headingBase = 68.0 + ascentOf(hf);
        const double valueBase = headingBase + (paymentSizes.value + 3.0) * kPt;
        addText(d.texts, text(L::Currency), hf, px, headingBase, false, kInk);
        addText(d.texts, text(L::Amount), hf, px + 15.0, headingBase, false, kInk);
        addText(d.texts, currency, vf, px, valueBase, false, kInk);
        if (!amount.isEmpty())
            addText(d.texts, amount, vf, px + 15.0, valueBase, false, kInk);
        else
            d.ink.addPath(cornerMarks(QRectF(px + 11.0, headingBase + 2.0, 40.0, 15.0)));
    }
    // Weitere Informationen: alternative Verfahren in 7 pt, der Name des Verfahrens fett
    {
        const FontSpec bold{family, 7.0, true}, plain{family, 7.0, false};
        double base = 90.5 + ascentOf(plain);
        const double right = QrBillObject::kWidth - 5.0;
        for (const QString& alternative : bill.alternatives.mid(0, 2)) {
            const QString line = qrbill::singleLine(alternative);
            qsizetype split = 0;
            while (split < line.size() && line.at(split).isLetterOrNumber())
                ++split;
            const QString name = line.left(split);
            const double nameWidth = addText(d.texts, name, bold, px, base, false, kInk);
            addText(d.texts, elide(line.mid(split), plain, right - px - nameWidth), plain, px + nameWidth, base, false, kInk);
            base += 8.0 * kPt;
        }
    }

    // Swiss QR Code, Muster bzw. Warnung
    if (problems.isEmpty() && matrix.size > 0) {
        d.qr = qrModules(matrix, d.qrRect, d.crossRect);
    } else if (sample) {
        // Ohne Benutzerdaten (Vorschaubild einer Vorlage): neutraler, grauer Platzhalter mit Schweizerkreuz, kein Rot
        const Color gray = QrBillObject::sampleColor();
        QPainterPath frame;
        frame.addRect(d.qrRect.adjusted(0.3, 0.3, -0.3, -0.3));
        QPainterPathStroker stroker;
        stroker.setWidth(0.6);
        stroker.setJoinStyle(Qt::MiterJoin);
        stroker.setDashPattern(QList<qreal>{4.0, 2.5});
        d.sample = stroker.createStroke(frame);
        d.sample.setFillRule(Qt::WindingFill);
        addSwissCross(d.sample, d.crossRect);
        const FontSpec head{family, 10.0, true}, small{family, 7.0, false};
        const double width = d.qrRect.width() - 6.0, center = d.qrRect.center().x();
        const QString title = QObject::tr("Muster");
        addText(d.texts, title, head, center - widthOf(title, head) / 2.0, d.qrRect.top() + 5.0 + ascentOf(head), false, gray);
        double base = d.crossRect.bottom() + 5.0 + ascentOf(small);
        for (const QString& line : wrap(QObject::tr("Konto und Adresse aus den Optionen"), small, width, 2)) {
            addText(d.texts, line, small, center - widthOf(line, small) / 2.0, base, false, gray);
            base += 8.5 * kPt;
        }
    } else {
        QPainterPath frame;
        frame.addRect(d.qrRect.adjusted(0.3, 0.3, -0.3, -0.3));
        QPainterPathStroker stroker;
        stroker.setWidth(0.6);
        stroker.setJoinStyle(Qt::MiterJoin);
        d.alert = stroker.createStroke(frame).simplified();
        const FontSpec head{family, 9.0, true}, small{family, 7.0, false};
        const double left = d.qrRect.left() + 2.5, width = d.qrRect.width() - 5.0, bottom = d.qrRect.bottom() - 2.0;
        double base = d.qrRect.top() + 3.0 + ascentOf(head);
        for (const QString& line : wrap(QObject::tr("QR-Rechnung ungültig"), head, width, 2)) {
            addText(d.texts, line, head, left, base, false, kAlert);
            base += 11.0 * kPt;
        }
        base += 1.0;
        const double step = 8.5 * kPt;
        QStringList lines;
        for (const qrbill::Problem& p : problems)
            lines << wrap(QStringLiteral("• ") + p.message, small, width, 0);
        if (problems.isEmpty())
            lines << wrap(QObject::tr("Der QR-Code liess sich nicht erzeugen."), small, width, 0);
        for (int i = 0; i < lines.size(); ++i) {
            if (base + step > bottom && i < lines.size() - 1) {
                addText(d.texts, QStringLiteral("…"), small, left, base, false, kAlert);
                break;
            }
            addText(d.texts, lines[i], small, left, base, false, kAlert);
            base += step;
        }
    }

    // Trennlinien (QR-Rechnung als PDF): oben über die ganze Breite und zwischen Empfangsschein und Zahlteil
    if (separator != QrBillObject::Separator::None) {
        const bool cut = separator == QrBillObject::Separator::Scissors;
        d.ink.addPath(dashedLine(QPointF(0.0, 0.0), QPointF(QrBillObject::kWidth, 0.0), cut ? 4.5 : 0.0, cut ? 11.5 : 0.0));
        d.ink.addPath(dashedLine(QPointF(QrBillObject::kReceiptWidth, 0.0), QPointF(QrBillObject::kReceiptWidth, QrBillObject::kHeight),
                                 cut ? 4.5 : 0.0, cut ? 11.5 : 0.0));
        if (cut) {
            d.ink.addPath(scissors(QPointF(8.0, 0.0), 0.0));
            d.ink.addPath(scissors(QPointF(QrBillObject::kReceiptWidth, 8.0), 90.0));
        } else {
            const FontSpec hint{family, 7.0, false};
            addText(d.texts, text(L::SeparateBeforePaying), hint, QrBillObject::kWidth / 2.0 + widthOf(text(L::SeparateBeforePaying), hint) / 2.0,
                    -1.2, true, kInk);
        }
    }

    d.all.setFillRule(Qt::WindingFill);
    d.all.addPath(d.qr);
    d.all.addPath(d.ink);
    for (const TextPiece& p : d.texts)
        d.all.addPath(p.path);
    d.all.addPath(d.alert);
    d.all.addPath(d.sample);
    return d;
}

} // namespace

std::shared_ptr<const QrBillObject::Cache> QrBillObject::cache() const
{
    Key key = currentKey();
    if (m_cache && m_cache->key == key)
        return m_cache;
    // Neuer Zwischenspeicher statt Ändern: Kopien des Objekts teilen den alten
    auto c = std::make_shared<Cache>();
    QStringList skip;
    for (const QString& e : std::as_const(key.extra)) {
        c->problems << qrbill::Problem{e.section(QLatin1Char('\t'), 0, 0), e.section(QLatin1Char('\t'), 1)};
        skip << e.section(QLatin1Char('\t'), 0, 0);
        if (skip.last() == missingCreditorField())
            skip << creditorFields();
    }
    for (const qrbill::Problem& p : qrbill::validate(key.bill))
        if (!skip.contains(p.field))
            c->problems << p;
    if (c->problems.isEmpty()) {
        const QString text = qrbill::payload(key.bill);
        QString error;
        c->matrix = qr::encode(text, 1, &error, false); // Fehlerkorrektur M, Byte-Modus, kleinste Version
        if (c->matrix.size > 0)
            c->payload = text;
        else
            c->problems << qrbill::Problem{QStringLiteral("message"), error};
    }
    c->drawing = buildDrawing(key.bill, c->problems, c->matrix, key.language, key.separator, key.font, key.background, key.sample);
    c->key = std::move(key);
    m_cache = c;
    return c;
}

QList<qrbill::Problem> QrBillObject::problems() const
{
    return cache()->problems;
}

QString QrBillObject::payload() const
{
    return cache()->payload;
}

const qr::Matrix& QrBillObject::matrix() const
{
    return cache()->matrix;
}

const QrBillObject::Drawing& QrBillObject::drawing() const
{
    return cache()->drawing;
}

Color QrBillObject::sampleColor()
{
    return Color(0x8C, 0x93, 0x9A);
}

bool QrBillObject::showsSample() const
{
    return cache()->key.sample;
}

// --- Geometrie ----------------------------------------------------------------------

QPainterPath QrBillObject::localPath() const
{
    return drawing().all;
}

QPainterPath QrBillObject::snapPath() const
{
    QPainterPath p;
    p.addRect(QRectF(0.0, 0.0, kWidth, kHeight));
    return transform().map(p);
}

QRectF QrBillObject::boundingRect() const
{
    return transform().mapRect(QRectF(0.0, 0.0, kWidth, kHeight));
}

bool QrBillObject::hitTest(const QPointF& point, double tolerance, bool /*treatAsFilled*/) const
{
    // Ganze Fläche trifft, auch zwischen Text und Modulen
    QPainterPath area;
    area.addRect(QRectF(0.0, 0.0, kWidth, kHeight));
    return transform().map(area).intersects(QRectF(point - QPointF(tolerance, tolerance), QSizeF(2 * tolerance, 2 * tolerance)));
}

// --- Eigenschaftsleiste -------------------------------------------------------------

QList<PropertyDescriptor> QrBillObject::propertyDescriptors() const
{
    using K = PropertyDescriptor::Kind;
    QList<PropertyDescriptor> list;
    PropertyDescriptor edit;
    edit.id = kEdit;
    edit.label = QObject::tr("QR-Rechnung bearbeiten …");
    edit.icon = QStringLiteral("qr-bill");
    edit.kind = K::Action;
    edit.separatorBefore = true;
    list << edit;

    PropertyDescriptor fromOptions;
    fromOptions.id = kFromOptions;
    fromOptions.label = QObject::tr("Zahlungsempfänger aus den Optionen");
    fromOptions.icon = QStringLiteral("qr-creditor");
    fromOptions.kind = K::Toggle;
    list << fromOptions;

    if (!m_links.contains(QStringLiteral("amount"))) {
        PropertyDescriptor amount;
        amount.id = kAmount;
        amount.label = QObject::tr("Betrag (leer: der Zahler trägt ihn ein)");
        amount.kind = K::Text;
        amount.textWidth = 90;
        list << amount;
    }

    PropertyDescriptor currency;
    currency.id = kCurrency;
    currency.label = QObject::tr("Währung");
    currency.kind = K::List;
    currency.choiceLabels = {QStringLiteral("CHF"), QStringLiteral("EUR")};
    list << currency;

    PropertyDescriptor language;
    language.id = kLanguage;
    language.label = QObject::tr("Sprache der Beschriftung");
    language.kind = K::List;
    language.choiceLabels = {QObject::tr("Sprache der Seite"), QObject::tr("Deutsch"), QObject::tr("Französisch"), QObject::tr("Italienisch"),
                             QObject::tr("Englisch"), QObject::tr("Rätoromanisch")};
    list << language;

    PropertyDescriptor separator;
    separator.id = kSeparator;
    separator.label = QObject::tr("Trennlinien");
    separator.kind = K::List;
    separator.choiceLabels = {QObject::tr("Ohne Trennlinien (perforiertes Papier)"), QObject::tr("Trennlinien mit Schere"),
                              QObject::tr("Trennlinien mit Hinweis")};
    list << separator;

    PropertyDescriptor font;
    font.id = kFont;
    font.label = QObject::tr("Schrift (erlaubt: Arial, Helvetica, Frutiger, Liberation Sans)");
    font.kind = K::List;
    font.choiceLabels = fontFamilies();
    list << font;

    PropertyDescriptor bg;
    bg.id = kBackground;
    bg.label = QObject::tr("Weisser Hintergrund");
    bg.icon = QStringLiteral("qr-background");
    bg.kind = K::Toggle;
    list << bg;
    return list;
}

QVariant QrBillObject::propertyValue(const QString& id) const
{
    if (id == kAmount)
        return m_values.value(QStringLiteral("amount"));
    if (id == kCurrency)
        return m_currency == QLatin1String("EUR") ? 1 : 0;
    if (id == kLanguage)
        return m_language.isEmpty() ? 0 : int(qrbill::languages().indexOf(qrbill::labelLanguage(m_language))) + 1;
    if (id == kSeparator)
        return static_cast<int>(m_separator);
    if (id == kFont)
        return std::max(0, int(fontFamilies().indexOf(m_font)));
    if (id == kBackground)
        return m_background;
    if (id == kFromOptions)
        return m_creditorFromOptions;
    return {};
}

bool QrBillObject::setPropertyValue(const QString& id, const QVariant& value)
{
    if (id == kAmount) {
        setValue(QStringLiteral("amount"), value.toString().trimmed());
        return true;
    }
    if (id == kCurrency) {
        m_currency = value.toInt() == 1 ? QStringLiteral("EUR") : QStringLiteral("CHF");
        return true;
    }
    if (id == kLanguage) {
        const int i = value.toInt();
        m_language = i <= 0 ? QString() : qrbill::languages().value(i - 1);
        return true;
    }
    if (id == kSeparator) {
        m_separator = static_cast<Separator>(std::clamp(value.toInt(), 0, 2));
        return true;
    }
    if (id == kFont) {
        m_font = fontFamilies().value(value.toInt(), QStringLiteral("Arial"));
        return true;
    }
    if (id == kBackground) {
        m_background = value.toBool();
        return true;
    }
    if (id == kFromOptions) {
        // Ausschalten: wieder die eigenen Felder; sind sie leer, bleiben die Angaben aus den Optionen als eigene stehen
        if (!value.toBool() && creditorSource() == CreditorSource::Options && ownCreditor().isEmpty())
            keepCreditor(creditor());
        setCreditorFromOptions(value.toBool());
        return true;
    }
    return false;
}

void QrBillObject::keepCreditor(const qrbill::Creditor& c)
{
    const QStringList values{c.account, c.address.name, c.address.street, c.address.building, c.address.postalCode, c.address.town, c.address.country};
    for (int i = 0; i < creditorFields().size(); ++i) {
        m_links.remove(creditorFields()[i]);
        setValue(creditorFields()[i], values[i]);
    }
}

// --- Datei --------------------------------------------------------------------------

namespace {

const char* const kSeparatorNames[] = {"none", "scissors", "hint"};

} // namespace

void QrBillObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    QJsonObject values;
    for (auto it = m_values.cbegin(); it != m_values.cend(); ++it)
        values[it.key()] = it.value();
    const bool copyFromOptions = creditorSource() == CreditorSource::Options;
    if (copyFromOptions) {
        // Kopie der Angaben aus den Optionen: ein anderer Rechner ohne eigene Angaben zeigt dieselbe Rechnung
        const qrbill::Creditor c = creditor();
        const QStringList copy{c.account, c.address.name, c.address.street, c.address.building, c.address.postalCode, c.address.town, c.address.country};
        for (int i = 0; i < creditorFields().size(); ++i) {
            if (copy[i].isEmpty())
                values.remove(creditorFields()[i]);
            else
                values[creditorFields()[i]] = copy[i];
        }
    }
    out[QStringLiteral("values")] = values;
    if (m_creditorFromOptions)
        out[QStringLiteral("creditorFromOptions")] = true;
    QJsonObject links;
    for (auto it = m_links.cbegin(); it != m_links.cend(); ++it)
        // Kopie aus den Optionen statt verknüpfter Zellen des Zahlungsempfängers
        if (!(copyFromOptions && isCreditorField(it.key())))
            // «linkTable» ist ein Verweis (serial::referenceKeys): Kopien zeigen auf die mitkopierte Tabelle
            links[it.key()] = QJsonObject{{QStringLiteral("linkTable"), QString::number(it->table)}, {QStringLiteral("cell"), it->address()}};
    if (!links.isEmpty())
        out[QStringLiteral("links")] = links;
    out[QStringLiteral("currency")] = m_currency;
    out[QStringLiteral("referenceType")] = qrbill::referenceCode(m_referenceType);
    if (!m_language.isEmpty())
        out[QStringLiteral("language")] = m_language;
    out[QStringLiteral("separator")] = QLatin1String(kSeparatorNames[static_cast<int>(m_separator)]);
    out[QStringLiteral("font")] = m_font;
    out[QStringLiteral("background")] = m_background;
}

void QrBillObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_values.clear();
    const QJsonObject values = in.value(QStringLiteral("values")).toObject();
    for (auto it = values.begin(); it != values.end(); ++it)
        if (!it.value().toString().isEmpty())
            m_values.insert(it.key(), it.value().toString());
    m_links.clear();
    const QJsonObject links = in.value(QStringLiteral("links")).toObject();
    for (auto it = links.begin(); it != links.end(); ++it) {
        const QJsonObject l = it.value().toObject();
        const std::optional<std::pair<int, int>> cell = parseCellAddress(l.value(QStringLiteral("cell")).toString());
        const NodeId table = l.value(QStringLiteral("linkTable")).toString().toULongLong();
        if (cell && table != InvalidNodeId)
            m_links.insert(it.key(), CellLink{table, cell->first, cell->second});
    }
    m_currency = in.value(QStringLiteral("currency")).toString(QStringLiteral("CHF")) == QLatin1String("EUR") ? QStringLiteral("EUR")
                                                                                                              : QStringLiteral("CHF");
    const QString type = in.value(QStringLiteral("referenceType")).toString();
    m_referenceType = type == QLatin1String("QRR")    ? qrbill::Reference::Qr
                      : type == QLatin1String("SCOR") ? qrbill::Reference::Creditor
                                                      : qrbill::Reference::None;
    m_language = in.value(QStringLiteral("language")).toString();
    m_separator = Separator::Scissors;
    const QString separator = in.value(QStringLiteral("separator")).toString(QStringLiteral("scissors"));
    for (int i = 0; i < 3; ++i)
        if (separator == QLatin1String(kSeparatorNames[i]))
            m_separator = static_cast<Separator>(i);
    m_font = in.value(QStringLiteral("font")).toString(QStringLiteral("Arial"));
    m_background = in.value(QStringLiteral("background")).toBool(true);
    // Ältere Dateien: eigene Felder
    m_creditorFromOptions = in.value(QStringLiteral("creditorFromOptions")).toBool(false);
}

} // namespace vek
