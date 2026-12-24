#include "LabelPurposes.h"

#include "Editor.h"
#include "EllipseObject.h"
#include "LabelFill.h"
#include "Options.h"
#include "QrBill.h"
#include "RectangleObject.h"
#include "SimpleStyles.h"
#include "TextObject.h"
#include "Transaction.h"

#include <QApplication>
#include <QCoreApplication>
#include <QFont>
#include <QPainter>
#include <QPainterPath>
#include <QSettings>

#include <algorithm>
#include <cmath>
#include <optional>

namespace vek {

namespace {

QString lp(const char* text) { return QCoreApplication::translate("vek::LabelPurposes", text); }

QList<LabelPurposeInfo> makePurposes()
{
    return {
        {LabelPurpose::Sender, QStringLiteral("sender"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Absender")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Ihre Adresse, auf dem ganzen Bogen")), {}},
        {LabelPurpose::Addresses, QStringLiteral("addresses"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Adressen")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Empfänger aus einer Liste")),
         {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Vorname")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Nachname")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Strasse")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "PLZ")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Ort"))}},
        {LabelPurpose::Captions, QStringLiteral("captions"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Beschriftungen")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Kästchen, Fächer, Ablage")), {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Text"))}},
        {LabelPurpose::Jars, QStringLiteral("jars"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Gläser und Geschenke")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Sorte und Datum")), {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Sorte")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Datum"))}},
        {LabelPurpose::Spines, QStringLiteral("spines"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Ordnerrücken")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Titel und Jahr")), {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Titel")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Jahr"))}},
        {LabelPurpose::Badges, QStringLiteral("badges"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Namensschilder")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Name und Funktion")), {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Name")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Funktion"))}},
        {LabelPurpose::Inventory, QStringLiteral("inventory"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Inventar")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Nummern, fortlaufend")), {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Nummer"))}},
        {LabelPurpose::Round, QStringLiteral("round"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Rund und CD/DVD")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Runde Gestaltung")), {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Text"))}},
        {LabelPurpose::Custom, QStringLiteral("custom"), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Eigene")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Leeres Etikett, frei gestalten")), {}},
    };
}

} // namespace

const QList<LabelPurposeInfo>& labelPurposes()
{
    static const QList<LabelPurposeInfo> list = makePurposes();
    return list;
}

const LabelPurposeInfo& labelPurposeInfo(LabelPurpose purpose)
{
    for (const LabelPurposeInfo& p : labelPurposes())
        if (p.id == purpose)
            return p;
    return labelPurposes().last();
}

LabelPurpose labelPurposeFromKey(const QString& key)
{
    for (const LabelPurposeInfo& p : labelPurposes())
        if (p.key == key)
            return p.id;
    return LabelPurpose::Custom;
}

// --- Kachelbild --------------------------------------------------------------------------------------------------------

QPixmap labelPurposeIcon(LabelPurpose purpose, const QSize& size, qreal dpr)
{
    QPixmap pm(size * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QColor main(0x2f, 0x6f, 0xb5), accent(0xe0, 0x8a, 0x1e), ink(0x33, 0x3b, 0x47), paper(0xff, 0xff, 0xff), line(0xb8, 0xc0, 0xcc);
    const double w = size.width(), h = size.height();
    // Etikett: Rechteck mit Schatten; Rund: Kreis
    const bool round = purpose == LabelPurpose::Round;
    const bool wide = purpose == LabelPurpose::Spines;
    QRectF body = round ? QRectF((w - h + 8) / 2, 4, h - 8, h - 8) : wide ? QRectF(3, h * 0.28, w - 6, h * 0.44) : QRectF(6, 5, w - 12, h - 10);
    if (purpose == LabelPurpose::Badges)
        body = QRectF(10, 4, w - 20, h - 8);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 28));
    if (round)
        p.drawEllipse(body.translated(1.5, 2));
    else
        p.drawRoundedRect(body.translated(1.5, 2), 4, 4);
    p.setBrush(paper);
    p.setPen(QPen(line, 1));
    if (round)
        p.drawEllipse(body);
    else
        p.drawRoundedRect(body, 4, 4);
    p.setPen(Qt::NoPen);
    auto bar = [&](double x, double y, double bw, double bh, const QColor& c) {
        p.setBrush(c);
        p.drawRoundedRect(QRectF(x, y, bw, bh), bh / 2, bh / 2);
    };
    const double x0 = body.left(), y0 = body.top(), bw = body.width(), bh = body.height();
    switch (purpose) {
    case LabelPurpose::Sender:
        p.setBrush(main);
        p.drawRect(QRectF(x0, y0 + 1, 3, bh - 2));
        bar(x0 + 9, y0 + bh * 0.2, bw * 0.45, 4, main);
        bar(x0 + 9, y0 + bh * 0.44, bw * 0.6, 3, ink);
        bar(x0 + 9, y0 + bh * 0.64, bw * 0.5, 3, ink);
        break;
    case LabelPurpose::Addresses:
        bar(x0 + 8, y0 + bh * 0.2, bw * 0.5, 4, ink);
        bar(x0 + 8, y0 + bh * 0.44, bw * 0.62, 3, ink);
        bar(x0 + 8, y0 + bh * 0.64, bw * 0.42, 3, ink);
        break;
    case LabelPurpose::Captions:
        bar(x0 + bw * 0.2, y0 + bh * 0.36, bw * 0.6, 6, ink);
        p.setBrush(main);
        p.drawRect(QRectF(x0 + 1, y0 + bh - 5, bw - 2, 4));
        break;
    case LabelPurpose::Jars:
        p.setBrush(main);
        p.drawRect(QRectF(x0 + 1, y0 + bh * 0.28, bw - 2, bh * 0.3));
        bar(x0 + bw * 0.22, y0 + bh * 0.38, bw * 0.56, 4, paper);
        bar(x0 + bw * 0.34, y0 + bh * 0.72, bw * 0.32, 3, ink);
        break;
    case LabelPurpose::Spines:
        p.setBrush(main);
        p.drawRect(QRectF(x0 + 1, y0 + 1, 9, bh - 2));
        bar(x0 + 16, y0 + bh * 0.4, bw * 0.5, 5, ink);
        bar(x0 + bw - 28, y0 + bh * 0.42, 20, 3, accent);
        break;
    case LabelPurpose::Badges:
        p.setBrush(main);
        p.drawRect(QRectF(x0 + 1, y0 + 1, bw - 2, bh * 0.4));
        bar(x0 + bw * 0.2, y0 + bh * 0.16, bw * 0.6, 5, paper);
        bar(x0 + bw * 0.3, y0 + bh * 0.64, bw * 0.4, 3, ink);
        break;
    case LabelPurpose::Inventory:
        p.setBrush(main);
        p.drawRect(QRectF(x0 + 1, y0 + 1, bw - 2, bh * 0.26));
        bar(x0 + bw * 0.18, y0 + bh * 0.52, bw * 0.64, 6, ink);
        break;
    case LabelPurpose::Round:
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(main, 2));
        p.drawEllipse(body.adjusted(4, 4, -4, -4));
        p.setPen(Qt::NoPen);
        bar(x0 + bw * 0.28, y0 + bh * 0.46, bw * 0.44, 5, ink);
        break;
    case LabelPurpose::Custom:
        p.setBrush(QColor(0xee, 0xf2, 0xf8)); // leeres Etikett leicht getönt: auf dunklem Grund keine grosse weisse Fläche
        p.drawRoundedRect(body.adjusted(1, 1, -1, -1), 4, 4);
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(line, 1.4, Qt::DashLine));
        p.drawRoundedRect(body.adjusted(6, 6, -6, -6), 3, 3);
        break;
    }
    return pm;
}

// --- Bögen nach Zweck --------------------------------------------------------------------------------------------------

namespace {

int makerRank(const QString& maker)
{
    static const QStringList order{QStringLiteral("Avery Zweckform"), QStringLiteral("Herma"), QStringLiteral("Avery"), QStringLiteral("Sigel"),
                                   QStringLiteral("Zweckform")};
    const int i = order.indexOf(maker);
    return i < 0 ? 100 : i;
}

// Beschreibungen (Teile, ohne Umlaute) und Form, die zum Zweck passen
bool fitsPurpose(const LabelStock& s, LabelPurpose purpose)
{
    auto has = [&s](std::initializer_list<const char*> parts) {
        for (const char* part : parts)
            if (s.description.contains(QString::fromUtf8(part), Qt::CaseInsensitive))
                return true;
        return false;
    };
    const bool rect = s.shape == LabelShape::Rectangle;
    switch (purpose) {
    case LabelPurpose::Sender:
        return rect && has({"Absender", "Mini-Adress"}) && s.label.height() < 30;
    case LabelPurpose::Addresses:
        return rect && has({"Adressetiketten", "Versandetiketten"}) && s.label.height() >= 25 && s.label.height() < 70;
    case LabelPurpose::Captions:
        return rect && has({"Ablageetiketten", "Ordnungsetiketten", "Universaletiketten", "Mini-Etiketten", "Registeretiketten", "Rechteckige"})
               && s.label.height() <= 60 && s.label.width() <= 110;
    case LabelPurpose::Jars:
        return has({"Flaschen- und Glas", "Runde Etiketten", "Ovale", "Siegel", "Quadratische"}) && s.label.width() <= 100;
    case LabelPurpose::Spines:
        return rect && has({"Ordnerr"}) && s.label.width() >= 100;
    case LabelPurpose::Badges:
        return rect && has({"Namensschilder", "Ausweis", "Tischkarten"});
    case LabelPurpose::Inventory:
        return rect && has({"Barcode", "Universaletiketten", "Mini-Etiketten", "Rechteckige"}) && s.label.height() <= 40;
    case LabelPurpose::Round:
        return (s.shape == LabelShape::Round || s.shape == LabelShape::Disc) && s.label.width() >= 25;
    case LabelPurpose::Custom:
        return rect && has({"Universaletiketten", "Adressetiketten", "Rechteckige"});
    }
    return false;
}

QString sizeKey(const LabelStock& s)
{
    return QStringLiteral("%1x%2/%3").arg(qRound(s.label.width() * 2)).arg(qRound(s.label.height() * 2)).arg(int(s.shape));
}

} // namespace

QList<LabelStock> labelStocksFor(LabelPurpose purpose)
{
    QList<LabelStock> candidates;
    for (const LabelStock& s : labelStocks())
        if (s.sheetText() == QLatin1String("A4") && s.perSheet() >= 1 && s.problem().isEmpty() && fitsPurpose(s, purpose))
            candidates << s;
    // Bekannte Hersteller zuerst, dann nach Zahl der Etiketten (häufige Grössen haben viele Bögen im Katalog)
    QHash<QString, int> popularity;
    for (const LabelStock& s : std::as_const(candidates))
        popularity[sizeKey(s)]++;
    std::stable_sort(candidates.begin(), candidates.end(), [&](const LabelStock& a, const LabelStock& b) {
        const int ra = makerRank(a.maker), rb = makerRank(b.maker);
        const bool ka = ra < 100, kb = rb < 100;
        if (ka != kb)
            return ka;
        const int pa = popularity.value(sizeKey(a)), pb = popularity.value(sizeKey(b));
        if (pa != pb)
            return pa > pb;
        return ra < rb;
    });
    QList<LabelStock> out;
    QSet<QString> seen;
    for (const LabelStock& s : std::as_const(candidates)) {
        if (seen.contains(sizeKey(s)))
            continue;
        seen.insert(sizeKey(s));
        out << s;
        if (out.size() >= 6)
            break;
    }
    // Spitzenreiter zuerst nach Zahl der Etiketten je Bogen (für Adressen die gewohnten 24 und 21)
    return out;
}

QList<LabelStock> recentLabelStocks()
{
    QList<LabelStock> out;
    for (const QString& name : QSettings().value(QStringLiteral("labels/recent")).toStringList())
        if (const auto s = findLabelStock(name))
            out << *s;
    return out;
}

void rememberLabelStock(const LabelStock& stock)
{
    QStringList names = QSettings().value(QStringLiteral("labels/recent")).toStringList();
    names.removeAll(stock.fullName());
    names.prepend(stock.fullName());
    while (names.size() > 4)
        names.removeLast();
    QSettings().setValue(QStringLiteral("labels/recent"), names);
}

// --- Meine Adresse -----------------------------------------------------------------------------------------------------

QStringList labelMyAddress()
{
    const Options& o = Options::instance();
    const QString name = o.text(QStringLiteral("global/me/name")).trimmed();
    const QString street = o.text(QStringLiteral("global/me/street")).trimmed();
    const QString zip = o.text(QStringLiteral("global/me/postalCode")).trimmed();
    const QString town = o.text(QStringLiteral("global/me/town")).trimmed();
    QStringList lines;
    auto place = [](const QString& z, const QString& t) { return (z + QLatin1Char(' ') + t).trimmed(); };
    if (!name.isEmpty() || !street.isEmpty() || !town.isEmpty()) {
        for (const QString& l : {name, street, place(zip, town)})
            if (!l.isEmpty())
                lines << l;
        return lines;
    }
    // Vorgabe: der Zahlungsempfänger der QR-Rechnung
    const qrbill::Creditor c = o.qrBillCreditor();
    const QString streetLine = (c.address.street + QLatin1Char(' ') + c.address.building).trimmed();
    for (const QString& l : {c.address.name, streetLine, place(c.address.postalCode, c.address.town)})
        if (!l.isEmpty())
            lines << l;
    return lines;
}

void saveLabelMyAddress(const QString& name, const QString& street, const QString& postalCode, const QString& town)
{
    Options::instance().apply({{QStringLiteral("global/me/name"), name.trimmed()},
                               {QStringLiteral("global/me/street"), street.trimmed()},
                               {QStringLiteral("global/me/postalCode"), postalCode.trimmed()},
                               {QStringLiteral("global/me/town"), town.trimmed()}});
}

// --- Gestaltung --------------------------------------------------------------------------------------------------------

namespace {

struct Maker {
    Editor& editor;
    QSizeF page;
    LabelStock stock;
    Color main, second, accent, text;
    QString head, body;
    bool circle = false;

    Maker(Editor& e, const LabelStock& s) : editor(e), page(e.currentPage().size()), stock(s)
    {
        const simple::docstyle::CurrentStyle style = simple::docstyle::currentStyle(e);
        main = style.palette.colors[std::size_t(simple::docstyle::Role::Main)];
        second = style.palette.colors[std::size_t(simple::docstyle::Role::Second)];
        accent = style.palette.colors[std::size_t(simple::docstyle::Role::Accent)];
        text = style.palette.colors[std::size_t(simple::docstyle::Role::Text)];
        head = style.fonts.heading.isEmpty() ? QApplication::font().family() : style.fonts.heading;
        body = style.fonts.body.isEmpty() ? QApplication::font().family() : style.fonts.body;
        circle = s.shape != LabelShape::Rectangle;
    }

    NodeId rect(double x, double y, double w, double h, const Color& color, const QString& name)
    {
        auto r = std::make_unique<RectangleObject>(QSizeF(w, h));
        Style st;
        st.fill = Fill::solid(color);
        st.stroke.reset();
        r->setStyle(st);
        r->setTransform(QTransform::fromTranslate(x, y));
        return editor.addObject(std::move(r), name);
    }

    NodeId ring(double inset, double width, const Color& color, const QString& name)
    {
        auto e = std::make_unique<EllipseObject>(QSizeF(page.width() - 2 * inset, page.height() - 2 * inset));
        Style st;
        st.fill = Fill::none();
        st.stroke = color;
        st.strokeWidth = width;
        e->setStyle(st);
        e->setTransform(QTransform::fromTranslate(inset, inset));
        return editor.addObject(std::move(e), name);
    }

    // Textrahmen mit Absätzen; pt in Punkt; die Höhe des Rahmens reicht bis unten (y + h)
    NodeId textBox(const QStringList& lines, double x, double y, double w, double h, double pt, bool bold, const Color& color,
                   TextParagraph::Align align, const QString& family, const QString& name, const std::optional<Color>& firstColor = std::nullopt)
    {
        auto t = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(std::max(4.0, w), std::max(4.0, h)));
        QList<TextParagraph> paras;
        for (const QString& line : lines) {
            TextParagraph p;
            p.align = align;
            // erste Zeile fett in eigener Farbe (Absender)
            const bool first = firstColor && paras.isEmpty();
            p.runs = {TextRun{line, CharFormat(family, pt, bold || first, false, false, first ? *firstColor : color)}};
            paras << p;
        }
        t->setParagraphs(paras);
        // wie neuer Text: gefüllt, ohne Kontur (die Farbe steckt in den Läufen)
        Style st;
        st.fill = Fill::solid(color);
        st.stroke.reset();
        t->setStyle(st);
        t->setTransform(QTransform::fromTranslate(x, y));
        return editor.addObject(std::move(t), name);
    }

    static double lineHeightMm(double pt) { return pt * 0.3528 * 1.3; }
};

QString ph(const QString& column) { return QStringLiteral("{%1}").arg(column); }

} // namespace

void buildLabelDesign(Editor& editor, LabelPurpose purpose, const LabelStock& stock, const QStringList& myAddress)
{
    Maker m(editor, stock);
    const double w = m.page.width(), h = m.page.height();
    const QStringList cols = labelPurposeInfo(purpose).columns;
    const std::size_t mark = editor.document().undoMark();
    const bool disc = stock.shape == LabelShape::Disc;
    switch (purpose) {
    case LabelPurpose::Sender: {
        QStringList lines = myAddress;
        if (lines.isEmpty())
            lines = {lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Name")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Strasse Nr.")), lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "PLZ Ort"))};
        const double margin = m.circle ? w * 0.18 : 5.0;
        const double pitch = (h - 2 * std::min(4.0, margin)) / std::max<qsizetype>(3, lines.size()) / 1.0;
        const double pt = std::clamp(pitch / 1.3 / 0.3528, 5.0, 11.0);
        if (!m.circle)
            m.rect(0, 0, 2.2, h, m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Randstreifen")));
        const double total = lines.size() * Maker::lineHeightMm(pt);
        const double y = std::max(2.0, (h - total) / 2);
        m.textBox(lines, margin, y, w - margin - 3, h - y - 1, pt, false, m.text, TextParagraph::Align::Left, m.body, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Absender")), m.main);
        break;
    }
    case LabelPurpose::Addresses: {
        labelfill::Table table = labelfill::Table::withColumns(cols);
        const double pt = std::clamp(h * 0.2 / 0.3528 / 1.3 * 0.9, 7.0, 12.0);
        const QList<TextParagraph> paras = labelfill::addressLayout(table, CharFormat(m.body, pt, false, false, false, m.text));
        QStringList lines;
        for (const TextParagraph& p : paras)
            lines << p.runs.value(0).text;
        const double total = lines.size() * Maker::lineHeightMm(pt);
        const double y = std::max(3.0, (h - total) / 2);
        m.rect(0, 0, 2.2, h, m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Randstreifen")));
        m.textBox(lines, 6, y, w - 9, h - y - 1, pt, false, m.text, TextParagraph::Align::Left, m.body, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Adresse")));
        break;
    }
    case LabelPurpose::Captions: {
        const double pt = std::clamp(h * 0.5 / 0.3528 / 1.3, 10.0, 40.0);
        const double lh = Maker::lineHeightMm(pt);
        const double y = std::max(1.0, (h - lh) / 2 - 1);
        m.rect(0, h - 2.2, w, 2.2, m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Randstreifen")));
        m.textBox({ph(cols.value(0))}, 3, y, w - 6, h - y - 3, pt, true, m.text, TextParagraph::Align::Center, m.head, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Beschriftung")));
        break;
    }
    case LabelPurpose::Jars: {
        const double bandY = h * 0.3, bandH = h * 0.3;
        const double pt = std::clamp(bandH * 0.62 / 0.3528 / 1.3 * 1.15, 8.0, 26.0);
        const double pt2 = std::clamp(pt * 0.55, 6.0, 14.0);
        m.rect(0, bandY, w, bandH, m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Band")));
        m.textBox({ph(cols.value(0))}, 2, bandY + (bandH - Maker::lineHeightMm(pt)) / 2, w - 4, Maker::lineHeightMm(pt) + 1, pt, true,
                  Color(255, 255, 255), TextParagraph::Align::Center, m.head, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Sorte")));
        m.textBox({ph(cols.value(1))}, 2, bandY + bandH + h * 0.06, w - 4, Maker::lineHeightMm(pt2) + 1, pt2, false, m.text,
                  TextParagraph::Align::Center, m.body, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Datum")));
        break;
    }
    case LabelPurpose::Spines: {
        const double bar = std::clamp(h * 0.14, 5.0, 9.0);
        const double pt = std::clamp(h * 0.5 / 0.3528 / 1.3, 14.0, 48.0);
        const double lh = Maker::lineHeightMm(pt);
        const double y = std::max(1.0, (h - lh) / 2);
        const double yearW = std::min(34.0, w * 0.2);
        m.rect(0, 0, bar, h, m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Randstreifen")));
        m.textBox({ph(cols.value(0))}, bar + 5, y, w - bar - 5 - yearW - 8, h - y - 1, pt, true, m.text, TextParagraph::Align::Left, m.head,
                  lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Titel")));
        m.textBox({ph(cols.value(1))}, w - yearW - 5, y, yearW, h - y - 1, pt * 0.8, false, m.accent, TextParagraph::Align::Right, m.body,
                  lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Jahr")));
        break;
    }
    case LabelPurpose::Badges: {
        const double band = h * 0.46;
        const double pt = std::clamp(band * 0.46 / 0.3528 / 1.3 * 1.3, 10.0, 30.0);
        const double pt2 = std::clamp(pt * 0.55, 7.0, 16.0);
        m.rect(0, 0, w, band, m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Band")));
        m.rect(w * 0.32, band - 0.6, w * 0.36, 1.2, m.accent, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Linie")));
        m.textBox({ph(cols.value(0))}, 3, (band - Maker::lineHeightMm(pt)) / 2, w - 6, Maker::lineHeightMm(pt) + 1, pt, true,
                  Color(255, 255, 255), TextParagraph::Align::Center, m.head, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Name")));
        m.textBox({ph(cols.value(1))}, 3, band + (h - band - Maker::lineHeightMm(pt2)) / 2, w - 6, Maker::lineHeightMm(pt2) + 1, pt2, false,
                  m.text, TextParagraph::Align::Center, m.body, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Funktion")));
        break;
    }
    case LabelPurpose::Inventory: {
        const double band = std::clamp(h * 0.28, 5.0, 12.0);
        const double pt = std::clamp((h - band) * 0.5 / 0.3528 / 1.3, 9.0, 32.0);
        const double pt2 = std::clamp(band * 0.55 / 0.3528 / 1.3, 5.0, 11.0);
        m.rect(0, 0, w, band, m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Band")));
        m.textBox({lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "INVENTAR"))}, 3, (band - Maker::lineHeightMm(pt2)) / 2, w - 6, Maker::lineHeightMm(pt2) + 1, pt2, true, Color(255, 255, 255),
                  TextParagraph::Align::Center, m.head, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Titel")));
        m.textBox({ph(cols.value(0))}, 3, band + (h - band - Maker::lineHeightMm(pt)) / 2, w - 6, Maker::lineHeightMm(pt) + 1, pt, true, m.text,
                  TextParagraph::Align::Center, m.head, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Nummer")));
        break;
    }
    case LabelPurpose::Round: {
        const double d = std::min(w, h);
        m.ring(d * 0.05, std::clamp(d * 0.025, 0.5, 1.4), m.main, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Ring")));
        const double pt = std::clamp(d * 0.2 / 0.3528 / 1.3, 8.0, 30.0);
        const double lh = Maker::lineHeightMm(pt);
        // CD/DVD: das Mittelloch freihalten, der Text steht im unteren Teil
        const double y = disc ? h * 0.74 : (h - lh) / 2;
        m.textBox({ph(cols.value(0))}, d * 0.12, y, w - d * 0.24, h - y - d * 0.08, pt, true, m.text, TextParagraph::Align::Center, m.head,
                  lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Beschriftung")));
        break;
    }
    case LabelPurpose::Custom:
        break;
    }
    editor.document().mergeUndo(mark, lp(QT_TRANSLATE_NOOP("vek::LabelPurposes", "Etikett gestalten")));
}

} // namespace vek
