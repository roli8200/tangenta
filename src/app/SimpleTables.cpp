// «Einfach» › Elemente › Tabellen (ROKA 15.12.2026): gestaltete Tabellen nach Zweck. Jede Vorlage ist eine echte Tabelle
// (TableObject) mit Tabellenstil (Titel, Kopf, Streifen, Summenzeile, Linien aus einer Akzentfarbe), Etiketten (Status,
// Kategorie), Bildzellen und Zahlenformaten; Summen als Formeln. Texte aus SimpleSidebar::tr(), damit Etappe C2 sie übersetzt.
#include "SimpleTables.h"

#include "Editor.h"
#include "GroupObject.h"
#include "SimpleSidebar.h"
#include "TableFormula.h"
#include "TextObject.h"

#include <QDate>
#include <QHash>
#include <QLocale>
#include <QPainter>
#include <QPixmap>

#include <algorithm>
#include <cmath>
#include <functional>

namespace vek::simple::tables {

namespace {

// Übersetzung eines vorgemerkten Textes (QT_TRANSLATE_NOOP im Zusammenhang vek::SimpleSidebar)
QString translated(const char* text)
{
    return SimpleSidebar::tr(text);
}

Color hex(quint32 v)
{
    return Color(std::uint8_t((v >> 16) & 0xff), std::uint8_t((v >> 8) & 0xff), std::uint8_t(v & 0xff));
}

Color mix(const Color& a, const Color& b, double t)
{
    auto m = [t](int x, int y) { return std::uint8_t(std::clamp(int(std::lround(x + (y - x) * t)), 0, 255)); };
    return Color(m(a.r, b.r), m(a.g, b.g), m(a.b, b.b));
}

// Akzentfarben der Vorlagen ohne CI (angenehm, kräftig genug für weisse Schrift im Kopf)
constexpr quint32 kPetrol = 0x138d90, kBlue = 0x2563c9, kIndigo = 0x4a42c8, kCoral = 0xe04e5a, kGreen = 0x2f9a5c,
                  kViolet = 0x7b4fcb, kOrange = 0xe0702a, kSlate = 0x3d4f66, kTeal = 0x0f97a3, kMagenta = 0xbf3a87, kLime = 0x6f9a1e;

// Etiketten: Farbe der Marke und der Schrift (unabhängig vom CI: Status hat feste Bedeutung)
struct Tone {
    quint32 fill, ink;
};
Tone tone(QChar key)
{
    switch (key.unicode()) {
    case 'g': return {0xdcf3e4, 0x17663a}; // grün: erledigt, bezahlt, anwesend
    case 'a': return {0xfdefc9, 0x7f4d00}; // bernstein: in Arbeit, offen
    case 'r': return {0xfde2e1, 0xa32020}; // rot: überfällig, fehlt
    case 'b': return {0xdde9fc, 0x1d4f9c}; // blau
    case 'v': return {0xebe4fb, 0x5a3a9e}; // violett
    case 't': return {0xd5f0ed, 0x0f625d}; // türkis
    case 'p': return {0xfbe1ee, 0x9b1d5b}; // rosa
    case 'o': return {0xfde6d6, 0x96400c}; // orange
    default: return {0xe8ebf0, 0x46505e};  // grau: nicht begonnen
    }
}

// Währung der Oberfläche (CHF, EUR, USD; sonst CHF)
QString currency()
{
    const QString iso = QLocale().currencySymbol(QLocale::CurrencyIsoCode);
    return iso == QLatin1String("EUR") || iso == QLatin1String("USD") ? iso : QStringLiteral("CHF");
}
QString money(int decimals = 2)
{
    return QStringLiteral("c:%1:%2").arg(decimals).arg(currency());
}

// Datum im kurzen Format der Oberfläche, mit vierstelligem Jahr
QString day(int y, int m, int d)
{
    QString format = QLocale().dateFormat(QLocale::ShortFormat);
    if (!format.contains(QLatin1String("yyyy")))
        format.replace(QLatin1String("yy"), QLatin1String("yyyy"));
    if (!format.contains(QLatin1String("dd")))
        format.replace(QLatin1Char('d'), QLatin1String("dd"));
    if (!format.contains(QLatin1String("MM")))
        format.replace(QLatin1Char('M'), QLatin1String("MM"));
    return QLocale().toString(QDate(y, m, d), format);
}

// Baukasten einer Tabelle. Zellen mit Kennung: «@g:Erledigt» = Etikett (Farbton g), «@img» = Bildzelle
class Sheet {
public:
    QString m_title;
    QStringList m_head;
    QList<QStringList> m_rows;
    QList<QStringList> m_totals;
    QList<double> m_widths;
    QHash<int, QString> m_formats;
    QHash<int, QString> m_totalFormats;
    QHash<int, int> m_aligns;
    TableObject::Look m_look;
    bool m_pictures = false;
    bool m_headBold = true; // ohne Stil: Kopf fett

    Sheet& title(const QString& t) { m_title = t; return *this; }
    Sheet& head(const QStringList& cells) { m_head = cells; return *this; }
    Sheet& row(const QStringList& cells) { m_rows << cells; return *this; }
    Sheet& total(const QStringList& cells) { m_totals << cells; return *this; }
    Sheet& widths(const QList<double>& w) { m_widths = w; return *this; }
    Sheet& format(int column, const QString& f) { m_formats.insert(column, f); return *this; }
    // Zahlenformat nur der Summenzeile (die Zeilen darüber enthalten anderes, z. B. Anzahl)
    Sheet& totalFormat(int column, const QString& f) { m_totalFormats.insert(column, f); return *this; }
    Sheet& align(int column, int a) { m_aligns.insert(column, a); return *this; }
    Sheet& bands(bool on = true) { m_look.bands = on; return *this; }
    Sheet& lines(TableObject::Lines l) { m_look.lines = l; return *this; }
    Sheet& rounded(bool on = true) { m_rounded = on; return *this; }
    Sheet& firstColumn(bool on = true) { m_look.firstColumn = on; return *this; }
    Sheet& pictures(bool on = true) { m_pictures = on; return *this; }
    Sheet& plain() { m_plain = true; return *this; }

    std::unique_ptr<TableObject> build(double width, const QString& font, const Color& accent, const Color& ink, const Color& paper) const
    {
        int cols = int(m_head.size());
        for (const QStringList& r : m_rows)
            cols = std::max(cols, int(r.size()));
        for (const QStringList& r : m_totals)
            cols = std::max(cols, int(r.size()));
        cols = std::max(1, cols);
        const int titleRows = m_title.isEmpty() ? 0 : 1;
        const int headRows = m_head.isEmpty() ? 0 : 1;
        const int rows = titleRows + headRows + int(m_rows.size()) + int(m_totals.size());
        // Masse: Schrift nach der Breite (9 pt bei 150 mm), Zeilen gut 2 Schriftgrade hoch
        const double pt = std::clamp(std::round(width * 0.06 * 2.0) / 2.0, 5.0, 60.0);
        const double em = pt * 25.4 / 72.0;
        const double rowH = em * 2.25, headH = em * 2.2, titleH = em * 2.75, pictureH = em * 3.6;
        QList<double> heights;
        for (int r = 0; r < rows; ++r) {
            const bool isTitle = r < titleRows, isHead = !isTitle && r < titleRows + headRows;
            const bool body = !isTitle && !isHead && r < titleRows + headRows + m_rows.size();
            heights << (isTitle ? titleH : isHead ? headH : body && m_pictures ? pictureH : rowH);
        }
        double total = 0.0;
        for (double h : heights)
            total += h;
        auto t = std::make_unique<TableObject>(QSizeF(width, total), rows, cols);
        Style st;
        st.fill = m_plain ? Fill::none() : Fill::solid(paper); // Zellen auf Papier: lesbar auch auf farbigem Hintergrund
        st.stroke = mix(ink, Color(255, 255, 255), 0.8);
        st.strokeWidth = std::max(0.1, em * 0.07);
        if (m_plain)
            st.stroke = mix(ink, Color(255, 255, 255), 0.55);
        t->setStyle(st);
        CharFormat f(font, pt);
        f.color = ink;
        t->setTextFormat(f);
        t->setCellMargin(em * 0.75);
        double weights = 0.0;
        for (int c = 0; c < cols; ++c)
            weights += m_widths.value(c, 1.0);
        for (int c = 0; c < cols; ++c)
            t->setColumnWidth(c, width * m_widths.value(c, 1.0) / weights);
        for (int r = 0; r < rows; ++r)
            t->setRowHeight(r, heights[r]);

        // Ausrichtung je Spalte ohne eigene Angabe: Daten links (wie der Kopf), Zahlen und Formeln rechts samt Kopf
        QHash<int, int> aligns = m_aligns;
        for (int c = 0; c < cols; ++c) {
            if (aligns.contains(c))
                continue;
            bool dates = false, numbers = false;
            for (const QList<QStringList>* list : {&m_rows, &m_totals})
                for (const QStringList& cells : *list) {
                    const QString v = cells.value(c);
                    if (v.isEmpty() || v.startsWith(u'@') || m_formats.value(c) == QLatin1String("x"))
                        continue;
                    if (tablecalc::parseDate(v))
                        dates = true;
                    else if (v.startsWith(u'=') || tablecalc::looksNumeric(v))
                        numbers = true;
                }
            if (dates)
                aligns.insert(c, 1);
            else if (numbers)
                aligns.insert(c, 3);
        }
        auto put = [&](int r, int c, const QString& raw, bool head, bool totalRow = false) {
            QString text = raw;
            const int align = aligns.value(c, 0);
            t->setCellFormat(r, c, head && m_plain && m_headBold, align, 1);
            if (text == QLatin1String("@img")) {
                t->setCellPicture(r, c, true);
                return;
            }
            if (text.startsWith(u'@') && text.size() > 3 && text.at(2) == u':') {
                const Tone k = tone(text.at(1));
                text = text.mid(3);
                t->setCellFill(r, c, hex(k.fill));
                t->setCellTextColor(r, c, hex(k.ink));
                t->setCellChip(r, c, true);
                t->setCellSize(r, c, pt * 0.92);
            }
            if (totalRow && m_totalFormats.contains(c))
                t->setCellNumberFormat(r, c, m_totalFormats.value(c));
            else if (!head && m_formats.contains(c))
                t->setCellNumberFormat(r, c, m_formats.value(c));
            t->setCellText(r, c, text);
        };
        int r = 0;
        if (titleRows) {
            put(r, 0, m_title, true);
            t->setCellSize(0, 0, pt * 1.3);
            t->setCellFormat(0, 0, m_plain, 1, 1);
            if (cols > 1)
                t->merge({0, 0, 0, cols - 1});
            ++r;
        }
        if (headRows) {
            for (int c = 0; c < m_head.size(); ++c)
                put(r, c, m_head[c], true);
            ++r;
        }
        for (const QStringList& cells : m_rows) {
            for (int c = 0; c < cells.size(); ++c)
                put(r, c, cells[c], false);
            ++r;
        }
        for (const QStringList& cells : m_totals) {
            for (int c = 0; c < cells.size(); ++c)
                put(r, c, cells[c], false, true);
            ++r;
        }
        if (!m_plain) {
            TableObject::Look look = m_look;
            look.accent = accent;
            look.titleRows = titleRows;
            look.headerRows = headRows;
            look.totalRows = int(m_totals.size());
            look.radius = m_rounded ? em * 0.9 : 0.0;
            t->setLook(look);
        }
        return t;
    }

private:
    bool m_rounded = false;
    bool m_plain = false;
};

struct Spec {
    const char* id;
    const char* group; // Kennung der Gruppe
    quint32 accent;
    std::function<Info()> info;
    std::function<Sheet()> sheet;
};

QString groupName(const char* key)
{
    const QString k = QString::fromLatin1(key);
    if (k == QLatin1String("start"))
        return SimpleSidebar::tr("Start");
    if (k == QLatin1String("track"))
        return SimpleSidebar::tr("Nachverfolgen");
    if (k == QLatin1String("calc"))
        return SimpleSidebar::tr("Berechnung");
    if (k == QLatin1String("tasks"))
        return SimpleSidebar::tr("Aufgaben");
    if (k == QLatin1String("plan"))
        return SimpleSidebar::tr("Planen");
    if (k == QLatin1String("edu"))
        return SimpleSidebar::tr("Bildung");
    return SimpleSidebar::tr("Preise");
}

using L = TableObject::Lines;

QStringList columns(int n)
{
    QStringList out;
    for (int i = 1; i <= n; ++i)
        out << SimpleSidebar::tr("Spalte %1").arg(i);
    return out;
}

QList<QStringList> empty(int rows, int cols)
{
    return QList<QStringList>(rows, QStringList(cols, QString()));
}

const QList<Spec>& specs()
{
    static const QList<Spec> list = [] {
        QList<Spec> s;
        auto info = [](const char* name, const char* english, const char* keywords) {
            return [=] { return Info{QString(), QString(), translated(name), QString::fromLatin1(english), QString::fromLatin1(keywords)}; };
        };
        auto start = [](std::function<void(Sheet&)> look) {
            return [look] {
                Sheet sh;
                sh.head(columns(4));
                for (const QStringList& r : empty(4, 4))
                    sh.row(r);
                look(sh);
                return sh;
            };
        };
        // --- Start: leere Tabellen in verschiedenen Stilen ---
        s << Spec{"table-start-lines", "start", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kopfzeile und Linien"), "header and lines", "leer empty blank simple einfach table"),
                  start([](Sheet& sh) { sh.lines(L::Rows); })};
        s << Spec{"table-start-bands", "start", kPetrol, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Streifen"), "banded rows", "leer empty blank zebra stripes"),
                  start([](Sheet& sh) { sh.bands().lines(L::None); })};
        s << Spec{"table-start-plain", "start", kSlate, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schlicht"), "plain table", "leer empty blank gitter raster grid"),
                  start([](Sheet& sh) { sh.plain(); })};
        s << Spec{"table-start-title", "start", kIndigo, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel und Kopfzeile"), "title and header", "leer empty blank ueberschrift"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Titel")).head(columns(4)).lines(L::Rows);
                      for (const QStringList& r : empty(3, 4))
                          sh.row(r);
                      return sh;
                  }};
        s << Spec{"table-start-rounded", "start", kCoral, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Abgerundet"), "rounded table", "leer empty blank rund corners"),
                  start([](Sheet& sh) { sh.bands().lines(L::None).rounded(); })};
        s << Spec{"table-start-frame", "start", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mit Rahmen"), "framed table", "leer empty blank rahmen umrandung border"),
                  start([](Sheet& sh) { sh.lines(L::FrameRows).rounded(); })};

        // --- Nachverfolgen ---
        s << Spec{"table-track-inventory", "track", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bestandsliste"), "inventory", "lager artikel produkte bild foto inventar stock tracker"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Bestandsliste")).head({SimpleSidebar::tr("Artikel"), SimpleSidebar::tr("Bild"), SimpleSidebar::tr("Kategorie"), SimpleSidebar::tr("Bestand")});
                      sh.row({SimpleSidebar::tr("Kabellose Maus"), QStringLiteral("@img"), QStringLiteral("@b:") + SimpleSidebar::tr("Elektronik"), QStringLiteral("24")});
                      sh.row({SimpleSidebar::tr("Notizbuch A5"), QStringLiteral("@img"), QStringLiteral("@o:") + SimpleSidebar::tr("Büro"), QStringLiteral("120")});
                      sh.row({SimpleSidebar::tr("Kugelschreiber"), QStringLiteral("@img"), QStringLiteral("@o:") + SimpleSidebar::tr("Büro"), QStringLiteral("350")});
                      sh.row({SimpleSidebar::tr("Kopfhörer"), QStringLiteral("@img"), QStringLiteral("@b:") + SimpleSidebar::tr("Elektronik"), QStringLiteral("8")});
                      sh.widths({1.6, 0.8, 1.25, 0.8}).format(3, QStringLiteral("n:0:1")).align(1, 2).align(3, 3).lines(L::Rows).pictures();
                      return sh;
                  }};
        s << Spec{"table-track-contacts", "track", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kontaktliste"), "contact list", "adressen telefon e-mail kunden address"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Kontaktliste")).head({SimpleSidebar::tr("Name"), SimpleSidebar::tr("Firma"), SimpleSidebar::tr("Telefon"), SimpleSidebar::tr("E-Mail")});
                      sh.row({SimpleSidebar::tr("Anna Meier"), SimpleSidebar::tr("Bäckerei Meier"), QStringLiteral("071 123 45 67"), QStringLiteral("anna@beispiel.ch")});
                      sh.row({SimpleSidebar::tr("Luca Rossi"), SimpleSidebar::tr("Rossi Bau AG"), QStringLiteral("052 234 56 78"), QStringLiteral("luca@beispiel.ch")});
                      sh.row({SimpleSidebar::tr("Sarah Keller"), SimpleSidebar::tr("Atelier Keller"), QStringLiteral("044 345 67 89"), QStringLiteral("sarah@beispiel.ch")});
                      sh.row({SimpleSidebar::tr("Marco Brunner"), SimpleSidebar::tr("Brunner Garten"), QStringLiteral("031 456 78 90"), QStringLiteral("marco@beispiel.ch")});
                      sh.widths({1.1, 1.2, 1.05, 1.35}).format(2, QStringLiteral("x")).align(2, 1).lines(L::Rows).bands();
                      return sh;
                  }};
        s << Spec{"table-track-leads", "track", kIndigo, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Interessenten"), "lead tracker", "verkauf kunden status akquise pipeline"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Interessenten")).head({SimpleSidebar::tr("Name"), SimpleSidebar::tr("Firma"), SimpleSidebar::tr("Status"), SimpleSidebar::tr("Nächster Schritt")});
                      sh.row({SimpleSidebar::tr("Ingrid Schwab"), SimpleSidebar::tr("Kreativwerk"), QStringLiteral("@b:") + SimpleSidebar::tr("Neu"), SimpleSidebar::tr("Anrufen")});
                      sh.row({SimpleSidebar::tr("Samuel Lee"), SimpleSidebar::tr("Impact GmbH"), QStringLiteral("@a:") + SimpleSidebar::tr("Angebot"), SimpleSidebar::tr("Offerte senden")});
                      sh.row({SimpleSidebar::tr("Ernst Kröger"), SimpleSidebar::tr("Vivid Studio"), QStringLiteral("@g:") + SimpleSidebar::tr("Gewonnen"), SimpleSidebar::tr("Rechnung stellen")});
                      sh.row({SimpleSidebar::tr("Nora Frei"), SimpleSidebar::tr("Frei & Partner"), QStringLiteral("@n:") + SimpleSidebar::tr("Kontaktiert"), SimpleSidebar::tr("Termin vereinbaren")});
                      sh.widths({1.1, 1.1, 1.0, 1.35}).lines(L::Rows);
                      return sh;
                  }};
        s << Spec{"table-track-orders", "track", kGreen, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bestellungen"), "orders", "auftraege rechnungen bezahlt offen kunden payments"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Bestellungen")).head({SimpleSidebar::tr("Nr."), SimpleSidebar::tr("Datum"), SimpleSidebar::tr("Kunde"), SimpleSidebar::tr("Betrag"), SimpleSidebar::tr("Status")});
                      sh.row({QStringLiteral("1001"), day(2027, 1, 7), SimpleSidebar::tr("Muster AG"), QStringLiteral("1250"), QStringLiteral("@g:") + SimpleSidebar::tr("Bezahlt")});
                      sh.row({QStringLiteral("1002"), day(2027, 1, 12), SimpleSidebar::tr("Beispiel GmbH"), QStringLiteral("480"), QStringLiteral("@a:") + SimpleSidebar::tr("Offen")});
                      sh.row({QStringLiteral("1003"), day(2027, 1, 19), SimpleSidebar::tr("Café Sonne"), QStringLiteral("86.5"), QStringLiteral("@r:") + SimpleSidebar::tr("Überfällig")});
                      sh.row({QStringLiteral("1004"), day(2027, 1, 23), SimpleSidebar::tr("Velo Huber"), QStringLiteral("2340"), QStringLiteral("@g:") + SimpleSidebar::tr("Bezahlt")});
                      sh.widths({0.55, 0.95, 1.3, 1.0, 1.0}).format(0, QStringLiteral("x")).align(0, 1).format(3, money()).align(3, 3).lines(L::Rows);
                      return sh;
                  }};
        s << Spec{"table-track-members", "track", kViolet, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mitgliederliste"), "member list", "verein mitglieder beitrag funktion club association"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Mitgliederliste")).head({SimpleSidebar::tr("Name"), SimpleSidebar::tr("Funktion"), SimpleSidebar::tr("Seit"), SimpleSidebar::tr("Beitrag")});
                      sh.row({SimpleSidebar::tr("Ruth Gerber"), SimpleSidebar::tr("Präsidentin"), QStringLiteral("2015"), QStringLiteral("@g:") + SimpleSidebar::tr("Bezahlt")});
                      sh.row({SimpleSidebar::tr("Peter Wyss"), SimpleSidebar::tr("Kassier"), QStringLiteral("2018"), QStringLiteral("@g:") + SimpleSidebar::tr("Bezahlt")});
                      sh.row({SimpleSidebar::tr("Lea Baumann"), SimpleSidebar::tr("Aktuarin"), QStringLiteral("2021"), QStringLiteral("@a:") + SimpleSidebar::tr("Offen")});
                      sh.row({SimpleSidebar::tr("Jonas Frei"), SimpleSidebar::tr("Mitglied"), QStringLiteral("2024"), QStringLiteral("@a:") + SimpleSidebar::tr("Offen")});
                      sh.widths({1.25, 1.15, 0.6, 0.9}).format(2, QStringLiteral("x")).align(2, 2).lines(L::Rows).bands();
                      return sh;
                  }};

        // --- Berechnung ---
        s << Spec{"table-calc-budget", "calc", kCoral, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Budget"), "budget", "haushalt einnahmen ausgaben geld summe finanzen household money"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Budget")).head({SimpleSidebar::tr("Posten"), SimpleSidebar::tr("Betrag")});
                      sh.row({SimpleSidebar::tr("Lohn"), QStringLiteral("5200")});
                      sh.row({SimpleSidebar::tr("Miete"), QStringLiteral("-1650")});
                      sh.row({SimpleSidebar::tr("Krankenkasse"), QStringLiteral("-420")});
                      sh.row({SimpleSidebar::tr("Lebensmittel"), QStringLiteral("-780")});
                      sh.row({SimpleSidebar::tr("Freizeit"), QStringLiteral("-350")});
                      sh.total({SimpleSidebar::tr("Übrig"), QStringLiteral("=SUMME(B3:B7)")});
                      sh.widths({1.5, 1.0}).format(1, money()).align(1, 3).bands().lines(L::None).rounded();
                      return sh;
                  }};
        s << Spec{"table-calc-costs", "calc", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kostentabelle"), "cost table", "kosten ausgaben summe kategorie expenses total"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Kostentabelle")).head({SimpleSidebar::tr("Datum"), SimpleSidebar::tr("Kategorie"), SimpleSidebar::tr("Beschreibung"), SimpleSidebar::tr("Betrag")});
                      sh.row({day(2027, 1, 7), QStringLiteral("@b:") + SimpleSidebar::tr("Reise"), SimpleSidebar::tr("Zugbillett Bern"), QStringLiteral("68.4")});
                      sh.row({day(2027, 1, 10), QStringLiteral("@o:") + SimpleSidebar::tr("Material"), SimpleSidebar::tr("Druckerpapier"), QStringLiteral("24.9")});
                      sh.row({day(2027, 1, 13), QStringLiteral("@p:") + SimpleSidebar::tr("Verpflegung"), SimpleSidebar::tr("Mittagessen Team"), QStringLiteral("142")});
                      sh.total({SimpleSidebar::tr("Total"), QString(), QString(), QStringLiteral("=SUMME(D3:D5)")});
                      sh.widths({0.95, 1.05, 1.5, 0.9}).format(3, money()).align(3, 3).lines(L::Rows);
                      return sh;
                  }};
        s << Spec{"table-calc-invoice", "calc", kSlate, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rechnungspositionen"), "invoice items", "rechnung offerte mwst positionen menge preis quote vat"),
                  [] {
                      Sheet sh;
                      sh.head({SimpleSidebar::tr("Pos."), SimpleSidebar::tr("Beschreibung"), SimpleSidebar::tr("Menge"), SimpleSidebar::tr("Preis"), SimpleSidebar::tr("Betrag")});
                      sh.row({QStringLiteral("1"), SimpleSidebar::tr("Beratung (Stunden)"), QStringLiteral("4"), QStringLiteral("120"), QStringLiteral("=C2*D2")});
                      sh.row({QStringLiteral("2"), SimpleSidebar::tr("Gestaltung Flyer"), QStringLiteral("1"), QStringLiteral("380"), QStringLiteral("=C3*D3")});
                      sh.row({QStringLiteral("3"), SimpleSidebar::tr("Druck A5 (Stück)"), QStringLiteral("500"), QStringLiteral("0.32"), QStringLiteral("=C4*D4")});
                      sh.row({QString(), SimpleSidebar::tr("MWST 8,1 %"), QString(), QString(), QStringLiteral("=SUMME(E2:E4)*0.081")});
                      sh.total({QString(), SimpleSidebar::tr("Total"), QString(), QString(), QStringLiteral("=SUMME(E2:E5)")});
                      sh.widths({0.45, 1.9, 0.65, 0.8, 0.95}).align(0, 2).format(3, QStringLiteral("n:2:1")).format(4, money()).align(4, 3).align(2, 3).align(3, 3).lines(L::Header);
                      return sh;
                  }};
        s << Spec{"table-calc-savings", "calc", kGreen, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sparplan"), "savings plan", "sparen sparziel monat stand goal"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Sparplan")).head({SimpleSidebar::tr("Monat"), SimpleSidebar::tr("Einzahlung"), SimpleSidebar::tr("Stand")});
                      sh.row({SimpleSidebar::tr("Januar"), QStringLiteral("200"), QStringLiteral("=B3")});
                      sh.row({SimpleSidebar::tr("Februar"), QStringLiteral("250"), QStringLiteral("=C3+B4")});
                      sh.row({SimpleSidebar::tr("März"), QStringLiteral("200"), QStringLiteral("=C4+B5")});
                      sh.row({SimpleSidebar::tr("April"), QStringLiteral("300"), QStringLiteral("=C5+B6")});
                      sh.widths({1.2, 1.0, 1.0}).format(1, money()).format(2, money()).align(1, 3).align(2, 3).bands().lines(L::None).rounded();
                      return sh;
                  }};
        s << Spec{"table-calc-expenses", "calc", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spesenabrechnung"), "expense report", "spesen kilometer fahrt abrechnung mileage"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Spesenabrechnung")).head({SimpleSidebar::tr("Datum"), SimpleSidebar::tr("Zweck"), SimpleSidebar::tr("km"), SimpleSidebar::tr("Betrag")});
                      sh.row({day(2027, 2, 3), SimpleSidebar::tr("Kundenbesuch Wil"), QStringLiteral("38"), QStringLiteral("=C3*0.7")});
                      sh.row({day(2027, 2, 9), SimpleSidebar::tr("Messe Zürich"), QStringLiteral("96"), QStringLiteral("=C4*0.7")});
                      sh.row({day(2027, 2, 16), SimpleSidebar::tr("Lieferung Frauenfeld"), QStringLiteral("24"), QStringLiteral("=C5*0.7")});
                      sh.total({SimpleSidebar::tr("Total"), QString(), QStringLiteral("=SUMME(C3:C5)"), QStringLiteral("=SUMME(D3:D5)")});
                      sh.widths({0.95, 1.7, 0.6, 0.95}).format(3, money()).align(2, 3).align(3, 3).lines(L::Rows);
                      return sh;
                  }};

        // --- Aufgaben ---
        s << Spec{"table-task-tracker", "tasks", kIndigo, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Aufgaben-Tracker"), "task tracker", "aufgaben zustaendig faellig status todo"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Aufgaben-Tracker")).head({SimpleSidebar::tr("Aufgabe"), SimpleSidebar::tr("Zuständig"), SimpleSidebar::tr("Fällig am"), SimpleSidebar::tr("Status")});
                      sh.row({SimpleSidebar::tr("Begrüssungsmail senden"), SimpleSidebar::tr("Anna"), day(2027, 4, 4), QStringLiteral("@g:") + SimpleSidebar::tr("Erledigt")});
                      sh.row({SimpleSidebar::tr("Einrichtung abschliessen"), SimpleSidebar::tr("Luca"), day(2027, 4, 11), QStringLiteral("@a:") + SimpleSidebar::tr("In Arbeit")});
                      sh.row({SimpleSidebar::tr("Anleitung schreiben"), SimpleSidebar::tr("Sarah"), day(2027, 4, 18), QStringLiteral("@n:") + SimpleSidebar::tr("Offen")});
                      sh.widths({1.75, 0.9, 0.95, 1.0}).lines(L::Rows);
                      return sh;
                  }};
        s << Spec{"table-task-checklist", "tasks", kLime, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Checkliste"), "checklist", "checkliste erledigt abhaken liste anlass done"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Checkliste")).head({SimpleSidebar::tr("Punkt", "Spalte der Checkliste"), SimpleSidebar::tr("Status")});
                      sh.row({SimpleSidebar::tr("Catering"), QStringLiteral("@g:") + SimpleSidebar::tr("Erledigt")});
                      sh.row({SimpleSidebar::tr("Musik und Technik"), QStringLiteral("@a:") + SimpleSidebar::tr("In Arbeit")});
                      sh.row({SimpleSidebar::tr("Tische und Stühle"), QStringLiteral("@n:") + SimpleSidebar::tr("Nicht begonnen")});
                      sh.row({SimpleSidebar::tr("Einladungen"), QStringLiteral("@g:") + SimpleSidebar::tr("Erledigt")});
                      sh.widths({1.5, 1.1}).lines(L::Rows);
                      return sh;
                  }};
        s << Spec{"table-task-project", "tasks", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Projektplan"), "project plan", "projekt phasen termine meilensteine schedule"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Projektplan")).head({SimpleSidebar::tr("Phase"), SimpleSidebar::tr("Start"), SimpleSidebar::tr("Ende"), SimpleSidebar::tr("Verantwortlich"), SimpleSidebar::tr("Status")});
                      sh.row({SimpleSidebar::tr("Konzept"), day(2027, 3, 1), day(2027, 3, 12), SimpleSidebar::tr("Anna"), QStringLiteral("@g:") + SimpleSidebar::tr("Erledigt")});
                      sh.row({SimpleSidebar::tr("Gestaltung"), day(2027, 3, 15), day(2027, 4, 2), SimpleSidebar::tr("Luca"), QStringLiteral("@a:") + SimpleSidebar::tr("In Arbeit")});
                      sh.row({SimpleSidebar::tr("Umsetzung"), day(2027, 4, 5), day(2027, 5, 7), SimpleSidebar::tr("Sarah"), QStringLiteral("@n:") + SimpleSidebar::tr("Geplant")});
                      sh.row({SimpleSidebar::tr("Abnahme"), day(2027, 5, 10), day(2027, 5, 14), SimpleSidebar::tr("Marco"), QStringLiteral("@n:") + SimpleSidebar::tr("Geplant")});
                      sh.widths({1.1, 0.95, 0.95, 1.1, 1.0}).lines(L::Rows).bands();
                      return sh;
                  }};
        s << Spec{"table-task-event", "tasks", kOrange, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Anlass planen"), "event planning", "fest anlass feier verein helfer party"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Anlass planen")).head({SimpleSidebar::tr("Was"), SimpleSidebar::tr("Wer"), SimpleSidebar::tr("Bis wann"), SimpleSidebar::tr("Erledigt")});
                      sh.row({SimpleSidebar::tr("Saal reservieren"), SimpleSidebar::tr("Ruth"), day(2027, 5, 2), QStringLiteral("@g:") + SimpleSidebar::tr("Ja")});
                      sh.row({SimpleSidebar::tr("Flyer drucken"), SimpleSidebar::tr("Peter"), day(2027, 5, 16), QStringLiteral("@r:") + SimpleSidebar::tr("Nein")});
                      sh.row({SimpleSidebar::tr("Helfer einteilen"), SimpleSidebar::tr("Lea"), day(2027, 5, 23), QStringLiteral("@r:") + SimpleSidebar::tr("Nein")});
                      sh.widths({1.5, 0.9, 0.95, 0.75}).align(3, 2).lines(L::Rows);
                      return sh;
                  }};

        // --- Planen ---
        s << Spec{"table-plan-week", "plan", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wochenplan"), "weekly plan", "woche planer wochenplaner termine schedule"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Wochenplan")).head({SimpleSidebar::tr("Zeit"), SimpleSidebar::tr("Montag"), SimpleSidebar::tr("Dienstag"), SimpleSidebar::tr("Mittwoch"), SimpleSidebar::tr("Donnerstag"), SimpleSidebar::tr("Freitag")});
                      sh.row({QStringLiteral("8:00"), QStringLiteral("@v:") + SimpleSidebar::tr("Planung"), QString(), QStringLiteral("@b:") + SimpleSidebar::tr("Kunde"), QString(), QStringLiteral("@v:") + SimpleSidebar::tr("Planung")});
                      sh.row({QStringLiteral("10:00"), QString(), QStringLiteral("@t:") + SimpleSidebar::tr("Team"), QString(), QStringLiteral("@t:") + SimpleSidebar::tr("Team"), QString()});
                      sh.row({QStringLiteral("13:30"), QStringLiteral("@b:") + SimpleSidebar::tr("Kunde"), QString(), QStringLiteral("@o:") + SimpleSidebar::tr("Büro"), QString(), QStringLiteral("@p:") + SimpleSidebar::tr("Sport")});
                      sh.row({QStringLiteral("16:00"), QString(), QStringLiteral("@o:") + SimpleSidebar::tr("Büro"), QString(), QStringLiteral("@b:") + SimpleSidebar::tr("Kunde"), QString()});
                      sh.widths({0.7, 1, 1, 1, 1, 1}).align(0, 2).lines(L::All);
                      for (int c = 1; c < 6; ++c)
                          sh.align(c, 2);
                      return sh;
                  }};
        s << Spec{"table-plan-day", "plan", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tagesplan"), "daily plan", "tag tagesablauf agenda programm"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Tagesplan")).head({SimpleSidebar::tr("Zeit"), SimpleSidebar::tr("Aktivität"), SimpleSidebar::tr("Notiz")});
                      sh.row({QStringLiteral("7:00"), SimpleSidebar::tr("Morgenroutine"), QString()});
                      sh.row({QStringLiteral("8:00"), SimpleSidebar::tr("Frühstück"), SimpleSidebar::tr("mit der Familie")});
                      sh.row({QStringLiteral("9:00"), SimpleSidebar::tr("Team-Besprechung"), SimpleSidebar::tr("Raum 2")});
                      sh.row({QStringLiteral("12:00"), SimpleSidebar::tr("Mittagessen"), QString()});
                      sh.row({QStringLiteral("13:30"), SimpleSidebar::tr("Kundentermin"), SimpleSidebar::tr("Unterlagen mitnehmen")});
                      sh.widths({0.6, 1.5, 1.5}).align(0, 1).lines(L::Rows).bands();
                      return sh;
                  }};
        s << Spec{"table-plan-timetable", "plan", kIndigo, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stundenplan"), "timetable", "schule stundenplan faecher lektionen school lessons"),
                  [] {
                      Sheet sh;
                      sh.head({SimpleSidebar::tr("Zeit"), SimpleSidebar::tr("Mo"), SimpleSidebar::tr("Di"), SimpleSidebar::tr("Mi"), SimpleSidebar::tr("Do"), SimpleSidebar::tr("Fr")});
                      const QString math = QStringLiteral("@b:") + SimpleSidebar::tr("Mathe"), german = QStringLiteral("@p:") + SimpleSidebar::tr("Deutsch"), english = QStringLiteral("@v:") + SimpleSidebar::tr("Englisch"),
                                    sport = QStringLiteral("@g:") + SimpleSidebar::tr("Sport"), nature = QStringLiteral("@t:") + SimpleSidebar::tr("NMG"), music = QStringLiteral("@a:") + SimpleSidebar::tr("Musik"),
                                    art = QStringLiteral("@o:") + SimpleSidebar::tr("Gestalten");
                      sh.row({QStringLiteral("8:00"), math, german, math, english, german});
                      sh.row({QStringLiteral("8:50"), german, math, english, math, nature});
                      sh.row({QStringLiteral("9:50"), nature, sport, art, german, math});
                      sh.row({QStringLiteral("10:40"), english, sport, art, music, sport});
                      sh.widths({0.75, 1, 1, 1, 1, 1}).align(0, 1).lines(L::All).rounded();
                      for (int c = 1; c < 6; ++c)
                          sh.align(c, 2);
                      return sh;
                  }};
        s << Spec{"table-plan-meals", "plan", kCoral, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Menüplan"), "meal plan", "essen kochen menue woche mittag abend menu"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Menüplan")).head({SimpleSidebar::tr("Tag"), SimpleSidebar::tr("Mittagessen"), SimpleSidebar::tr("Abendessen")});
                      sh.row({SimpleSidebar::tr("Montag"), SimpleSidebar::tr("Gemüsesuppe"), SimpleSidebar::tr("Älplermagronen")});
                      sh.row({SimpleSidebar::tr("Dienstag"), SimpleSidebar::tr("Risotto"), SimpleSidebar::tr("Salat mit Brot")});
                      sh.row({SimpleSidebar::tr("Mittwoch"), SimpleSidebar::tr("Fischstäbchen"), SimpleSidebar::tr("Rösti mit Spiegelei")});
                      sh.row({SimpleSidebar::tr("Donnerstag"), SimpleSidebar::tr("Pasta"), SimpleSidebar::tr("Gemüsecurry")});
                      sh.row({SimpleSidebar::tr("Freitag"), SimpleSidebar::tr("Wähe"), SimpleSidebar::tr("Pizza")});
                      sh.widths({0.9, 1.3, 1.3}).firstColumn().lines(L::Rows).bands();
                      return sh;
                  }};
        s << Spec{"table-plan-shifts", "plan", kSlate, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Dienstplan"), "shift roster", "schicht dienst einsatzplan frueh spaet rota"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Dienstplan")).head({SimpleSidebar::tr("Name"), SimpleSidebar::tr("Mo"), SimpleSidebar::tr("Di"), SimpleSidebar::tr("Mi"), SimpleSidebar::tr("Do"), SimpleSidebar::tr("Fr")});
                      const QString early = QStringLiteral("@a:") + SimpleSidebar::tr("Früh"), late = QStringLiteral("@v:") + SimpleSidebar::tr("Spät"), off = QStringLiteral("@n:") + SimpleSidebar::tr("Frei");
                      sh.row({SimpleSidebar::tr("Anna"), early, early, late, off, late});
                      sh.row({SimpleSidebar::tr("Luca"), late, off, early, early, early});
                      sh.row({SimpleSidebar::tr("Sarah"), off, late, late, late, off});
                      sh.widths({1.0, 0.8, 0.8, 0.8, 0.8, 0.8}).firstColumn().lines(L::Rows);
                      for (int c = 1; c < 6; ++c)
                          sh.align(c, 2);
                      return sh;
                  }};

        // --- Bildung ---
        s << Spec{"table-edu-attendance", "edu", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Anwesenheitsliste"), "attendance list", "schule klasse anwesend abwesend kurs praesenz register"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Anwesenheitsliste")).head({SimpleSidebar::tr("Nr."), SimpleSidebar::tr("Name"), day(2027, 3, 5), day(2027, 3, 12), day(2027, 3, 19)});
                      const QString here = QStringLiteral("@g:") + SimpleSidebar::tr("Da"), away = QStringLiteral("@r:") + SimpleSidebar::tr("Fehlt"), excused = QStringLiteral("@a:") + SimpleSidebar::tr("Entsch.");
                      sh.row({QStringLiteral("001"), SimpleSidebar::tr("Milena Frank"), here, here, excused});
                      sh.row({QStringLiteral("002"), SimpleSidebar::tr("Tim Reinert"), away, here, here});
                      sh.row({QStringLiteral("003"), SimpleSidebar::tr("Aylin Demir"), here, here, here});
                      sh.row({QStringLiteral("004"), SimpleSidebar::tr("Noah Steiner"), here, excused, here});
                      sh.widths({0.5, 1.35, 0.95, 0.95, 0.95}).format(0, QStringLiteral("x")).align(0, 1).lines(L::Rows);
                      for (int c = 2; c < 5; ++c)
                          sh.align(c, 2);
                      return sh;
                  }};
        s << Spec{"table-edu-grades", "edu", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Notenliste"), "grade list", "noten pruefung durchschnitt zeugnis schule marks"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Notenliste")).head({SimpleSidebar::tr("Name"), SimpleSidebar::tr("Prüfung 1"), SimpleSidebar::tr("Prüfung 2"), SimpleSidebar::tr("Prüfung 3"), SimpleSidebar::tr("Schnitt")});
                      sh.row({SimpleSidebar::tr("Milena Frank"), QStringLiteral("5.5"), QStringLiteral("5"), QStringLiteral("6"), QStringLiteral("=MITTELWERT(B3:D3)")});
                      sh.row({SimpleSidebar::tr("Tim Reinert"), QStringLiteral("4.5"), QStringLiteral("5"), QStringLiteral("4.5"), QStringLiteral("=MITTELWERT(B4:D4)")});
                      sh.row({SimpleSidebar::tr("Aylin Demir"), QStringLiteral("6"), QStringLiteral("5.5"), QStringLiteral("5.5"), QStringLiteral("=MITTELWERT(B5:D5)")});
                      sh.row({SimpleSidebar::tr("Noah Steiner"), QStringLiteral("4"), QStringLiteral("4.5"), QStringLiteral("5"), QStringLiteral("=MITTELWERT(B6:D6)")});
                      sh.widths({1.4, 0.85, 0.85, 0.85, 0.85}).lines(L::Rows).bands();
                      for (int c = 1; c < 5; ++c)
                          sh.format(c, QStringLiteral("n:1:0")).align(c, 2);
                      return sh;
                  }};
        s << Spec{"table-edu-homework", "edu", kViolet, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Hausaufgaben"), "homework", "schule aufgaben faecher erledigt assignments"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Hausaufgaben")).head({SimpleSidebar::tr("Fach"), SimpleSidebar::tr("Aufgabe"), SimpleSidebar::tr("Bis"), SimpleSidebar::tr("Erledigt")});
                      sh.row({QStringLiteral("@b:") + SimpleSidebar::tr("Mathe"), SimpleSidebar::tr("Seite 42, Nr. 1–5"), day(2027, 3, 9), QStringLiteral("@g:") + SimpleSidebar::tr("Ja")});
                      sh.row({QStringLiteral("@p:") + SimpleSidebar::tr("Deutsch"), SimpleSidebar::tr("Buchbericht"), day(2027, 3, 12), QStringLiteral("@r:") + SimpleSidebar::tr("Nein")});
                      sh.row({QStringLiteral("@t:") + SimpleSidebar::tr("NMG"), SimpleSidebar::tr("Plakat Wald"), day(2027, 3, 16), QStringLiteral("@r:") + SimpleSidebar::tr("Nein")});
                      sh.widths({0.95, 1.6, 0.95, 0.75}).align(3, 2).lines(L::Rows);
                      return sh;
                  }};

        // --- Preise ---
        s << Spec{"table-price-list", "price", kMagenta, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Preisliste"), "price list", "preise leistungen coiffeur angebot tarif services"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Preisliste")).head({SimpleSidebar::tr("Leistung"), SimpleSidebar::tr("Dauer"), SimpleSidebar::tr("Preis")});
                      sh.row({SimpleSidebar::tr("Haarschnitt Damen"), SimpleSidebar::tr("45 Min."), QStringLiteral("68")});
                      sh.row({SimpleSidebar::tr("Haarschnitt Herren"), SimpleSidebar::tr("30 Min."), QStringLiteral("42")});
                      sh.row({SimpleSidebar::tr("Färben"), SimpleSidebar::tr("90 Min."), QStringLiteral("120")});
                      sh.row({SimpleSidebar::tr("Föhnen"), SimpleSidebar::tr("20 Min."), QStringLiteral("30")});
                      sh.widths({1.7, 0.8, 0.9}).format(2, money()).align(1, 2).align(2, 3).lines(L::Rows).bands().rounded();
                      return sh;
                  }};
        s << Spec{"table-price-compare", "price", kViolet, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Angebote vergleichen"), "price comparison", "vergleich abo pakete tarife basis pro plans"),
                  [] {
                      Sheet sh;
                      sh.head({SimpleSidebar::tr("Merkmal"), SimpleSidebar::tr("Basis"), SimpleSidebar::tr("Plus", "Name eines Angebots"), SimpleSidebar::tr("Pro")});
                      sh.row({SimpleSidebar::tr("Speicher"), SimpleSidebar::tr("10 GB"), SimpleSidebar::tr("100 GB"), SimpleSidebar::tr("1 TB")});
                      sh.row({SimpleSidebar::tr("Benutzer"), QStringLiteral("1"), QStringLiteral("5"), SimpleSidebar::tr("unbegrenzt")});
                      sh.row({SimpleSidebar::tr("Sicherung"), QStringLiteral("@n:") + SimpleSidebar::tr("Nein"), QStringLiteral("@g:") + SimpleSidebar::tr("Ja"), QStringLiteral("@g:") + SimpleSidebar::tr("Ja")});
                      sh.row({SimpleSidebar::tr("Support"), SimpleSidebar::tr("E-Mail"), SimpleSidebar::tr("E-Mail"), SimpleSidebar::tr("Telefon")});
                      sh.total({SimpleSidebar::tr("Preis pro Monat"), QStringLiteral("5"), QStringLiteral("12"), QStringLiteral("29")});
                      sh.widths({1.35, 1, 1, 1}).firstColumn().lines(L::Rows).rounded();
                      for (int c = 1; c < 4; ++c)
                          sh.align(c, 2).totalFormat(c, money());
                      return sh;
                  }};
        s << Spec{"table-price-drinks", "price", kOrange, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Getränkekarte"), "drinks menu", "getraenke karte restaurant cafe beiz fest bar"),
                  [] {
                      Sheet sh;
                      sh.title(SimpleSidebar::tr("Getränkekarte")).head({SimpleSidebar::tr("Getränk"), SimpleSidebar::tr("3 dl"), SimpleSidebar::tr("5 dl")});
                      sh.row({SimpleSidebar::tr("Mineralwasser"), QStringLiteral("3.8"), QStringLiteral("5.5")});
                      sh.row({SimpleSidebar::tr("Apfelsaft"), QStringLiteral("4.2"), QStringLiteral("6.2")});
                      sh.row({SimpleSidebar::tr("Eistee"), QStringLiteral("4.2"), QStringLiteral("6.2")});
                      sh.row({SimpleSidebar::tr("Bier vom Fass"), QStringLiteral("4.9"), QStringLiteral("7.5")});
                      sh.widths({1.6, 0.8, 0.8}).format(1, QStringLiteral("n:2:1")).format(2, QStringLiteral("n:2:1")).align(1, 3).align(2, 3).lines(L::Rows).bands();
                      return sh;
                  }};
        s << Spec{"table-price-packages", "price", kPetrol, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pakete"), "packages", "angebot pakete leistungen preis offerte bundles"),
                  [] {
                      Sheet sh;
                      sh.head({SimpleSidebar::tr("Paket"), SimpleSidebar::tr("Leistungen"), SimpleSidebar::tr("Preis")});
                      sh.row({SimpleSidebar::tr("Start"), SimpleSidebar::tr("Logo und Visitenkarte"), QStringLiteral("490")});
                      sh.row({SimpleSidebar::tr("Wachstum"), SimpleSidebar::tr("Logo, Flyer und Webseite"), QStringLiteral("1490")});
                      sh.row({SimpleSidebar::tr("Komplett"), SimpleSidebar::tr("Alles mit Betreuung"), QStringLiteral("2900")});
                      sh.widths({0.9, 1.9, 0.85}).format(2, money(0)).align(2, 3).firstColumn().lines(L::FrameRows).rounded();
                      return sh;
                  }};
        return s;
    }();
    return list;
}

const Spec* spec(const QString& id)
{
    for (const Spec& s : specs())
        if (id == QLatin1String(s.id))
            return &s;
    return nullptr;
}

} // namespace

const QList<Info>& all()
{
    // Namen in der Sprache der Oberfläche (einmal je Programmlauf; die Sprache wechselt nur mit einem Neustart)
    static const QList<Info> list = [] {
        QList<Info> out;
        for (const Spec& s : specs()) {
            Info i = s.info();
            i.id = QString::fromLatin1(s.id);
            i.group = groupName(s.group);
            i.keywords += QStringLiteral(" table tabelle ") + QString::fromLatin1(s.group);
            out << i;
        }
        return out;
    }();
    return list;
}

const Info* find(const QString& id)
{
    for (const Info& i : all())
        if (i.id == id)
            return &i;
    return nullptr;
}

QStringList ids()
{
    QStringList out;
    for (const Info& i : all())
        out << i.id;
    return out;
}

QStringList groups()
{
    QStringList out;
    for (const Info& i : all())
        if (!out.contains(i.group))
            out << i.group;
    return out;
}

QStringList overviewIds()
{
    return {QStringLiteral("table-task-tracker"), QStringLiteral("table-plan-timetable")};
}

std::unique_ptr<TableObject> make(const QString& id, const Editor&, double width, const ElementColors& colors)
{
    const Spec* s = spec(id);
    if (!s)
        return {};
    const Color accent = colors.ci ? colors.primary : hex(s->accent);
    const double tableWidth = std::clamp(width * 2.2, 30.0, 2000.0);
    std::unique_ptr<TableObject> t = s->sheet().build(tableWidth, colors.font, accent, colors.dark, colors.light);
    if (const Info* i = find(id))
        t->setName(i->name);
    return t;
}

// --- Tabellenstile -----------------------------------------------------------------------------------------------------

QList<StylePreset> stylePresets()
{
    return {
        {QStringLiteral("rows"), SimpleSidebar::tr("Linien")},
        {QStringLiteral("bands"), SimpleSidebar::tr("Streifen")},
        {QStringLiteral("bands-rows"), SimpleSidebar::tr("Streifen und Linien")},
        {QStringLiteral("rounded"), SimpleSidebar::tr("Abgerundet")},
        {QStringLiteral("frame"), SimpleSidebar::tr("Rahmen")},
        {QStringLiteral("grid"), SimpleSidebar::tr("Gitter")},
        {QStringLiteral("header-line"), SimpleSidebar::tr("Nur Kopflinie")},
        {QStringLiteral("plain"), SimpleSidebar::tr("Schlicht (ohne Farbe)")},
    };
}

TableObject::Look applyStyle(const QString& id, TableObject::Look look, const Color& fallbackAccent, double fontSizePt)
{
    if (id == QLatin1String("plain")) {
        look.accent.reset();
        return look;
    }
    if (!look.accent)
        look.accent = fallbackAccent;
    if (look.titleRows <= 0 && look.headerRows <= 0)
        look.headerRows = 1; // bisher ohne Stil: die erste Zeile wird zum Kopf
    const double em = fontSizePt * 25.4 / 72.0;
    look.radius = 0.0;
    if (id == QLatin1String("rows")) {
        look.bands = false;
        look.lines = TableObject::Lines::Rows;
    } else if (id == QLatin1String("bands")) {
        look.bands = true;
        look.lines = TableObject::Lines::None;
    } else if (id == QLatin1String("bands-rows")) {
        look.bands = true;
        look.lines = TableObject::Lines::Rows;
    } else if (id == QLatin1String("rounded")) {
        look.bands = true;
        look.lines = TableObject::Lines::None;
        look.radius = em * 0.9;
    } else if (id == QLatin1String("frame")) {
        look.bands = false;
        look.lines = TableObject::Lines::FrameRows;
    } else if (id == QLatin1String("grid")) {
        look.bands = false;
        look.lines = TableObject::Lines::All;
    } else if (id == QLatin1String("header-line")) {
        look.bands = false;
        look.lines = TableObject::Lines::Header;
    }
    return look;
}

QString styleOf(const TableObject::Look& look)
{
    if (!look.active())
        return QStringLiteral("plain");
    using Ln = TableObject::Lines;
    if (look.radius > 0.0 && look.bands && look.lines == Ln::None)
        return QStringLiteral("rounded");
    if (look.radius > 0.0)
        return {};
    if (!look.bands && look.lines == Ln::Rows)
        return QStringLiteral("rows");
    if (look.bands && look.lines == Ln::None)
        return QStringLiteral("bands");
    if (look.bands && look.lines == Ln::Rows)
        return QStringLiteral("bands-rows");
    if (!look.bands && look.lines == Ln::FrameRows)
        return QStringLiteral("frame");
    if (!look.bands && look.lines == Ln::All)
        return QStringLiteral("grid");
    if (!look.bands && look.lines == Ln::Header)
        return QStringLiteral("header-line");
    return {};
}

QIcon styleIcon(const QString& id, const Color& accent, const QSize& size)
{
    // Kleine Tabelle: Kopf in der Akzentfarbe, vier Zeilen, Linien und Streifen wie der Stil
    const qreal dpr = 2.0;
    QPixmap pm(size * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    TableObject::Look look = applyStyle(id, TableObject::Look{}, accent, 9.0);
    const QRectF r = QRectF(QPointF(0, 0), QSizeF(size)).adjusted(1.5, 2.5, -1.5, -2.5);
    const double rowH = r.height() / 5.0;
    const double radius = look.radius > 0 ? rowH * 0.7 : (id == QLatin1String("frame") ? rowH * 0.3 : 1.0);
    QPainterPath outline;
    outline.addRoundedRect(r, radius, radius);
    p.setClipPath(outline);
    p.fillRect(r, Qt::white);
    const QColor a = accent.toQColor();
    for (int i = 0; i < 5; ++i) {
        const QRectF row(r.left(), r.top() + i * rowH, r.width(), rowH);
        if (i == 0 && look.active())
            p.fillRect(row, a);
        else if (look.bands && i % 2 == 0)
            p.fillRect(row, TableObject::tint(accent, 0.86).toQColor());
    }
    p.setClipping(false);
    const QColor line(0xb4, 0xbb, 0xc6);
    p.setPen(QPen(line, 1.0));
    using Ln = TableObject::Lines;
    const Ln lines = look.active() ? look.lines : Ln::All;
    if (lines == Ln::All || lines == Ln::Rows || lines == Ln::FrameRows)
        for (int i = 1; i < 5; ++i)
            p.drawLine(QPointF(r.left(), r.top() + i * rowH), QPointF(r.right(), r.top() + i * rowH));
    if (lines == Ln::Header) {
        p.setPen(QPen(line.darker(130), 1.2));
        p.drawLine(QPointF(r.left(), r.top() + rowH), QPointF(r.right(), r.top() + rowH));
    }
    if (lines == Ln::All)
        for (int i = 1; i < 3; ++i)
            p.drawLine(QPointF(r.left() + r.width() * i / 3.0, r.top()), QPointF(r.left() + r.width() * i / 3.0, r.bottom()));
    if (lines == Ln::All || lines == Ln::FrameRows || !look.active()) {
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(r, radius, radius);
    } else {
        // ohne Rahmen: zarte Kontur, damit die weisse Fläche im Menü zu sehen ist
        p.setPen(QPen(QColor(0, 0, 0, 40), 1.0));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(r, radius, radius);
    }
    p.end();
    return QIcon(pm);
}

// --- Bildzellen ---------------------------------------------------------------------------------------------------------

namespace {

void collectPictures(const DrawObject& o, bool emptyOnly, QList<PictureCell>& out)
{
    if (o.hidden())
        return;
    if (const auto* t = node_cast<TableObject>(&o)) {
        t->forEachShownCell([&](int r, int c, const QRectF&) {
            const TableObject::Cell cell = t->cell(r, c);
            if (!cell.picture || (emptyOnly && !cell.image.isEmpty()))
                return;
            QPainterPath shape;
            shape.addRect(t->pictureRect(r, c));
            out << PictureCell{t->id(), r, c, t->transform().map(shape)};
        });
        return;
    }
    if (node_cast<GroupObject>(&o))
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* child = node_cast<DrawObject>(o.child(i)))
                collectPictures(*child, emptyOnly, out);
}

} // namespace

QList<PictureCell> emptyPictureCells(const DrawObject& object)
{
    QList<PictureCell> out;
    collectPictures(object, true, out);
    return out;
}

std::optional<PictureCell> pictureCellAt(const QList<const DrawObject*>& objects, const QPointF& doc, double tolerance)
{
    for (auto it = objects.rbegin(); it != objects.rend(); ++it) {
        QList<PictureCell> cells;
        collectPictures(**it, false, cells);
        for (const PictureCell& cell : std::as_const(cells))
            if (cell.shape.boundingRect().adjusted(-tolerance, -tolerance, tolerance, tolerance).contains(doc)
                && (cell.shape.contains(doc) || cell.shape.boundingRect().contains(doc)))
                return cell;
        if ((*it)->hitTest(doc, tolerance, true))
            return std::nullopt; // ein anderes Objekt liegt darüber
    }
    return std::nullopt;
}

std::optional<PictureCell> firstEmptyPictureCell(const DrawObject& object)
{
    const QList<PictureCell> cells = emptyPictureCells(object);
    if (cells.isEmpty())
        return std::nullopt;
    return cells.first();
}

} // namespace vek::simple::tables
