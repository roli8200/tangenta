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

// Werkzeug für die Feinarbeit nach dem Aufbau (verbundene Zellen, eigene Farben): Zeilen zählen absolut ab 0
// (Titel, Kopfzeilen, Inhalt, Summen)
struct Ctx {
    TableObject& t;
    Color accent, ink, paper;
    double pt = 9.0;
    double em = 3.0;

    Color tint(double towardsWhite) const { return TableObject::tint(accent, towardsWhite); }
    // Zellen verbinden (Text oben links), Inhalt mittig in der Höhe
    void span(int r0, int c0, int r1, int c1) { t.merge({r0, c0, r1, c1}); }
    void fill(int r, int c, const Color& f) { t.setCellFill(r, c, f); t.setCellTextColor(r, c, textOn(f)); }
    // Weiss auf dunklem Grund, sonst die Schriftfarbe der Tabelle
    Color textOn(const Color& f) const { const Color on = TableObject::inkOn(f); return on.r == 255 && on.g == 255 && on.b == 255 ? on : ink; }
    // Fläche mit eigener Schriftfarbe
    void paint(int r, int c, const Color& f, const Color& text) { t.setCellFill(r, c, f); t.setCellTextColor(r, c, text); }
    void bold(int r, int c, int align = 0) { t.setCellFormat(r, c, true, align, 1); }
    void align(int r, int c, int a, bool b = false) { t.setCellFormat(r, c, b, a, 1); }
    void size(int r, int c, double factor) { t.setCellSize(r, c, pt * factor); }
    void format(int r, int c, const QString& f) { t.setCellNumberFormat(r, c, f); }
    // Ganze Zeile in der Akzentfarbe mit heller fetter Schrift (Summe hervorgehoben)
    void invert(int r) {
        for (int c = 0; c < t.columns(); ++c) {
            t.setCellFill(r, c, accent);
            t.setCellTextColor(r, c, textOn(accent));
            t.setCellFormat(r, c, true, t.cell(r, c).align, 1);
        }
    }
    // Zeile als Gruppenzeile über die ganze Breite verbinden und leicht tönen
    void band(int r, double towardsWhite = 0.82) {
        span(r, 0, r, t.columns() - 1);
        t.setCellFill(r, 0, tint(towardsWhite));
        t.setCellTextColor(r, 0, ink);
        t.setCellFormat(r, 0, true, 1, 1);
    }
    void height(int r, double factor) { t.setRowHeight(r, t.rowHeights().value(r) * factor); }
};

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
    QList<QStringList> m_headExtra; // weitere Kopfzeilen (zweite Ebene)
    std::function<void(Ctx&)> m_after;

    Sheet& title(const QString& t) { m_title = t; return *this; }
    Sheet& head(const QStringList& cells) { m_head = cells; return *this; }
    // Zweite Kopfzeile unter der ersten (Kopf in zwei Ebenen)
    Sheet& head2(const QStringList& cells) { m_headExtra << cells; return *this; }
    // Feinarbeit nach dem Aufbau
    Sheet& after(const std::function<void(Ctx&)>& f) { m_after = f; return *this; }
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
        for (const QStringList& r : m_headExtra)
            cols = std::max(cols, int(r.size()));
        for (const QStringList& r : m_rows)
            cols = std::max(cols, int(r.size()));
        for (const QStringList& r : m_totals)
            cols = std::max(cols, int(r.size()));
        cols = std::max(1, cols);
        const int titleRows = m_title.isEmpty() ? 0 : 1;
        const int headRows = (m_head.isEmpty() ? 0 : 1) + int(m_headExtra.size());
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
            QList<QStringList> heads;
            if (!m_head.isEmpty())
                heads << m_head;
            heads << m_headExtra;
            for (const QStringList& cells : heads) {
                for (int c = 0; c < cells.size(); ++c)
                    put(r, c, cells[c], true);
                ++r;
            }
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
        if (m_after) {
            Ctx ctx{*t, accent, ink, paper, pt, em};
            m_after(ctx);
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
    if (k == QLatin1String("design"))
        return SimpleSidebar::tr("Gestaltet");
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

// Bedingte Formatierung: Schriftfarbe/Füllung, wenn die Formel (für die Zelle oben links) wahr ist
TableObject::Rule condRule(int col, int row, int w, int h, const QString& formula, const std::optional<Color>& color, const std::optional<Color>& fill = {}, bool bold = true)
{
    TableObject::Rule r;
    r.range = QRect(col, row, w, h);
    r.formula = formula;
    r.color = color;
    r.fill = fill;
    r.bold = bold;
    return r;
}

// --- Ergänzende Tabellen (ROKA 19.12.2026): verbundene Zellen, Kopf in zwei Ebenen, Rechnungen, Gruppenzeilen ---
void addMore(QList<Spec>& s)
{
    auto info = [](const char* name, const char* english, const char* keywords) {
        return [=] { return Info{QString(), QString(), translated(name), QString::fromLatin1(english), QString::fromLatin1(keywords)}; };
    };

    // ===== Berechnung =====
    s << Spec{"table-calc-quote", "calc", kPetrol, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Offerte mit Rabatt"), "quote with discount", "offerte rabatt mwst zwischensumme total angebot rechnung quote vat subtotal"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Offerte")).head({SimpleSidebar::tr("Pos."), SimpleSidebar::tr("Beschreibung"), SimpleSidebar::tr("Menge"), SimpleSidebar::tr("Preis"), SimpleSidebar::tr("Betrag")});
                  sh.row({QStringLiteral("1"), SimpleSidebar::tr("Konzept und Beratung (Std.)"), QStringLiteral("6"), QStringLiteral("140"), QStringLiteral("=C3*D3")});
                  sh.row({QStringLiteral("2"), SimpleSidebar::tr("Gestaltung Broschüre"), QStringLiteral("1"), QStringLiteral("1450"), QStringLiteral("=C4*D4")});
                  sh.row({QStringLiteral("3"), SimpleSidebar::tr("Druck (Stück)"), QStringLiteral("500"), QStringLiteral("2.4"), QStringLiteral("=C5*D5")});
                  sh.row({SimpleSidebar::tr("Zwischensumme"), QString(), QString(), QString(), QStringLiteral("=SUMME(E3:E5)")});
                  sh.row({SimpleSidebar::tr("Rabatt 5 %"), QString(), QString(), QString(), QStringLiteral("=-E6*0.05")});
                  sh.row({SimpleSidebar::tr("MWST 8,1 %"), QString(), QString(), QString(), QStringLiteral("=(E6+E7)*0.081")});
                  sh.total({SimpleSidebar::tr("Total"), QString(), QString(), QString(), QStringLiteral("=E6+E7+E8")});
                  sh.widths({0.45, 2.1, 0.7, 0.8, 1.05}).align(0, 2).format(2, QStringLiteral("n:0:1")).format(3, QStringLiteral("n:2:1")).format(4, money()).lines(L::Header);
                  sh.after([](Ctx& c) {
                      for (int r = 5; r <= 7; ++r) {
                          c.span(r, 0, r, 3);
                          c.align(r, 0, 3, r == 5);
                      }
                      c.span(8, 0, 8, 3);
                      c.align(8, 0, 3, true);
                      c.invert(8);
                      c.size(8, 0, 1.15);
                      c.size(8, 4, 1.15);
                  });
                  return sh;
              }};
    s << Spec{"table-calc-quarters", "calc", kIndigo, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Quartalsbericht"), "quarterly report", "quartal umsatz jahr region summe bericht kopf zwei ebenen quarter sales"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Umsatz nach Region")).head({SimpleSidebar::tr("Region"), SimpleSidebar::tr("Umsatz 2026 (in 1000 CHF)"), QString(), QString(), QString(), SimpleSidebar::tr("Total")});
                  sh.head2({QString(), QStringLiteral("Q1"), QStringLiteral("Q2"), QStringLiteral("Q3"), QStringLiteral("Q4"), QString()});
                  sh.row({SimpleSidebar::tr("Ostschweiz"), QStringLiteral("182"), QStringLiteral("205"), QStringLiteral("231"), QStringLiteral("264"), QStringLiteral("=SUMME(B4:E4)")});
                  sh.row({SimpleSidebar::tr("Zürich"), QStringLiteral("310"), QStringLiteral("295"), QStringLiteral("342"), QStringLiteral("388"), QStringLiteral("=SUMME(B5:E5)")});
                  sh.row({SimpleSidebar::tr("Bern"), QStringLiteral("148"), QStringLiteral("162"), QStringLiteral("155"), QStringLiteral("190"), QStringLiteral("=SUMME(B6:E6)")});
                  sh.row({SimpleSidebar::tr("Tessin"), QStringLiteral("76"), QStringLiteral("88"), QStringLiteral("94"), QStringLiteral("101"), QStringLiteral("=SUMME(B7:E7)")});
                  sh.total({SimpleSidebar::tr("Total"), QStringLiteral("=SUMME(B4:B7)"), QStringLiteral("=SUMME(C4:C7)"), QStringLiteral("=SUMME(D4:D7)"), QStringLiteral("=SUMME(E4:E7)"), QStringLiteral("=SUMME(F4:F7)")});
                  sh.widths({1.3, 0.8, 0.8, 0.8, 0.8, 0.95}).lines(L::Rows);
                  for (int c = 1; c < 6; ++c)
                      sh.format(c, QStringLiteral("n:0:1")).align(c, 3);
                  sh.after([](Ctx& c) {
                      c.span(1, 0, 2, 0);
                      c.span(1, 1, 1, 4);
                      c.span(1, 5, 2, 5);
                      c.align(1, 1, 2, true);
                      c.align(1, 5, 3, true);
                      for (int col = 1; col <= 4; ++col)
                          c.align(2, col, 3, true);
                      for (int r = 3; r <= 6; ++r) {
                          c.t.setCellFill(r, 5, c.tint(0.88));
                          c.bold(r, 5, 3);
                      }
                  });
                  return sh;
              }};
    s << Spec{"table-calc-yearbudget", "calc", kGreen, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Jahresbudget"), "annual budget", "jahr monate quartale einnahmen ausgaben saldo budget haushalt year months quarters"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Jahresbudget 2027")).head({SimpleSidebar::tr("Quartal"), SimpleSidebar::tr("Monat"), SimpleSidebar::tr("Einnahmen"), SimpleSidebar::tr("Ausgaben"), SimpleSidebar::tr("Saldo")});
                  const QStringList months = {SimpleSidebar::tr("Januar"), SimpleSidebar::tr("Februar"), SimpleSidebar::tr("März"), SimpleSidebar::tr("April"), SimpleSidebar::tr("Mai"), SimpleSidebar::tr("Juni"), SimpleSidebar::tr("Juli"), SimpleSidebar::tr("August"), SimpleSidebar::tr("September"), SimpleSidebar::tr("Oktober"), SimpleSidebar::tr("November"), SimpleSidebar::tr("Dezember")};
                  const int income[12] = {8500, 8500, 8500, 8500, 8500, 8500, 8500, 8500, 8500, 8500, 8500, 12800};
                  const int spend[12] = {7650, 7210, 7480, 8120, 7390, 7900, 8650, 7300, 7540, 7620, 7850, 9980};
                  for (int m = 0; m < 12; ++m)
                      sh.row({m % 3 == 0 ? QStringLiteral("Q%1").arg(m / 3 + 1) : QString(), months[m], QString::number(income[m]), QString::number(spend[m]), QStringLiteral("=C%1-D%1").arg(m + 3)});
                  sh.total({QString(), SimpleSidebar::tr("Jahr"), QStringLiteral("=SUMME(C3:C14)"), QStringLiteral("=SUMME(D3:D14)"), QStringLiteral("=SUMME(E3:E14)")});
                  sh.widths({0.7, 1.2, 1.0, 1.0, 1.0}).align(0, 2).lines(L::Rows);
                  for (int c = 2; c < 5; ++c)
                      sh.format(c, money(0)).align(c, 3);
                  sh.after([](Ctx& c) {
                      for (int q = 0; q < 4; ++q) {
                          c.span(2 + q * 3, 0, 4 + q * 3, 0);
                          c.paint(2 + q * 3, 0, c.tint(q % 2 ? 0.8 : 0.62), c.ink);
                          c.bold(2 + q * 3, 0, 2);
                      }
                      c.t.setRules({condRule(4, 2, 1, 12, QStringLiteral("E3<0"), hex(0xa32020))});
                  });
                  return sh;
              }};
    s << Spec{"table-calc-fund", "calc", kViolet, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vereinskasse"), "club accounts", "verein kasse einnahmen ausgaben saldo kassabuch buchhaltung income expenses balance"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Vereinskasse 2026")).head({SimpleSidebar::tr("Datum"), SimpleSidebar::tr("Posten"), SimpleSidebar::tr("Betrag")});
                  sh.row({SimpleSidebar::tr("Einnahmen"), QString(), QString()});
                  sh.row({day(2026, 2, 14), SimpleSidebar::tr("Mitgliederbeiträge"), QStringLiteral("3450")});
                  sh.row({day(2026, 5, 9), SimpleSidebar::tr("Spende Gemeinde"), QStringLiteral("1200")});
                  sh.row({day(2026, 8, 1), SimpleSidebar::tr("Festwirtschaft"), QStringLiteral("2865.5")});
                  sh.row({SimpleSidebar::tr("Total Einnahmen"), QString(), QStringLiteral("=SUMME(C4:C6)")});
                  sh.row({SimpleSidebar::tr("Ausgaben"), QString(), QString()});
                  sh.row({day(2026, 3, 6), SimpleSidebar::tr("Saalmiete"), QStringLiteral("1200")});
                  sh.row({day(2026, 6, 20), SimpleSidebar::tr("Material und Druck"), QStringLiteral("742.3")});
                  sh.row({day(2026, 9, 12), SimpleSidebar::tr("Vereinsreise"), QStringLiteral("1680")});
                  sh.row({SimpleSidebar::tr("Total Ausgaben"), QString(), QStringLiteral("=SUMME(C9:C11)")});
                  sh.total({SimpleSidebar::tr("Saldo"), QString(), QStringLiteral("=C7-C12")});
                  sh.widths({1.0, 1.7, 1.1}).format(2, money()).align(2, 3).lines(L::Rows);
                  sh.after([](Ctx& c) {
                      c.band(2);
                      c.band(7);
                      for (int r : {6, 11}) {
                          c.span(r, 0, r, 1);
                          c.align(r, 0, 3, true);
                          c.bold(r, 2, 3);
                      }
                      c.span(12, 0, 12, 1);
                      c.invert(12);
                      c.size(12, 0, 1.15);
                      c.size(12, 2, 1.15);
                  });
                  return sh;
              }};
    s << Spec{"table-calc-stock", "calc", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Inventar mit Wert"), "inventory value", "lager bestand artikel menge preis wert werkstatt stock value"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Inventar Werkstatt")).head({SimpleSidebar::tr("Artikel"), SimpleSidebar::tr("Menge"), SimpleSidebar::tr("Einzelpreis"), SimpleSidebar::tr("Wert")});
                  sh.row({SimpleSidebar::tr("Schrauben M6 (100er)"), QStringLiteral("48"), QStringLiteral("4.9"), QStringLiteral("=B3*C3")});
                  sh.row({SimpleSidebar::tr("Dübel 8 mm"), QStringLiteral("120"), QStringLiteral("3.2"), QStringLiteral("=B4*C4")});
                  sh.row({SimpleSidebar::tr("Akkuschrauber"), QStringLiteral("6"), QStringLiteral("129"), QStringLiteral("=B5*C5")});
                  sh.row({SimpleSidebar::tr("Schutzbrille"), QStringLiteral("25"), QStringLiteral("7.5"), QStringLiteral("=B6*C6")});
                  sh.row({SimpleSidebar::tr("Arbeitshandschuhe"), QStringLiteral("40"), QStringLiteral("9.9"), QStringLiteral("=B7*C7")});
                  sh.total({SimpleSidebar::tr("Total"), QStringLiteral("=SUMME(B3:B7)"), QString(), QStringLiteral("=SUMME(D3:D7)")});
                  sh.widths({1.8, 0.7, 1.0, 1.1}).format(1, QStringLiteral("n:0:1")).format(2, money()).format(3, money()).align(1, 3).firstColumn().lines(L::FrameRows).rounded();
                  sh.after([](Ctx& c) {
                      // dunkler Kopf, Wertspalte in der Akzentfarbe getönt
                      const Color dark = mix(c.accent, Color(0, 0, 0), 0.55);
                      for (int col = 0; col < 4; ++col)
                          c.paint(1, col, dark, Color(255, 255, 255));
                      for (int r = 2; r <= 6; ++r) {
                          c.t.setCellFill(r, 3, c.tint(0.88));
                          c.bold(r, 3, 3);
                      }
                  });
                  return sh;
              }};
    s << Spec{"table-calc-kpi", "calc", kCoral, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kennzahlen mit Vorjahr"), "key figures year on year", "kennzahlen vorjahr veraenderung prozent kpi umsatz gewinn growth change percent"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Kennzahlen")).head({SimpleSidebar::tr("Kennzahl"), QStringLiteral("2026"), QStringLiteral("2025"), SimpleSidebar::tr("Veränderung")});
                  sh.row({SimpleSidebar::tr("Umsatz (CHF)"), QStringLiteral("1284000"), QStringLiteral("1196000"), QStringLiteral("=B3/C3-1")});
                  sh.row({SimpleSidebar::tr("Betriebsgewinn (CHF)"), QStringLiteral("142500"), QStringLiteral("156800"), QStringLiteral("=B4/C4-1")});
                  sh.row({SimpleSidebar::tr("Neukunden"), QStringLiteral("214"), QStringLiteral("187"), QStringLiteral("=B5/C5-1")});
                  sh.row({SimpleSidebar::tr("Mitarbeitende"), QStringLiteral("15"), QStringLiteral("13"), QStringLiteral("=B6/C6-1")});
                  sh.row({SimpleSidebar::tr("Offene Posten (CHF)"), QStringLiteral("38400"), QStringLiteral("45200"), QStringLiteral("=B7/C7-1")});
                  sh.widths({1.7, 1.0, 1.0, 1.0}).format(1, QStringLiteral("n:0:1")).format(2, QStringLiteral("n:0:1")).format(3, QStringLiteral("p:1")).align(3, 3).bands().lines(L::None).rounded();
                  sh.after([](Ctx& c) {
                      c.t.setRules({condRule(3, 2, 1, 5, QStringLiteral("D3<0"), hex(0xa32020)), condRule(3, 2, 1, 5, QStringLiteral("D3>0"), hex(0x17663a))});
                  });
                  return sh;
              }};
    s << Spec{"table-calc-mileage", "calc", kOrange, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fahrtenbuch"), "mileage log", "fahrten kilometer auto spesen entschaedigung strecke log travel km"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Fahrtenbuch")).head({SimpleSidebar::tr("Datum"), SimpleSidebar::tr("Strecke"), SimpleSidebar::tr("Zweck"), SimpleSidebar::tr("km")});
                  sh.row({day(2027, 2, 2), SimpleSidebar::tr("Frauenfeld – Zürich"), SimpleSidebar::tr("Kundenbesuch"), QStringLiteral("52")});
                  sh.row({day(2027, 2, 5), SimpleSidebar::tr("Frauenfeld – St. Gallen"), SimpleSidebar::tr("Messe"), QStringLiteral("58")});
                  sh.row({day(2027, 2, 9), SimpleSidebar::tr("Frauenfeld – Bern"), SimpleSidebar::tr("Workshop"), QStringLiteral("164")});
                  sh.row({day(2027, 2, 16), SimpleSidebar::tr("Frauenfeld – Basel"), SimpleSidebar::tr("Lieferant"), QStringLiteral("128")});
                  sh.row({day(2027, 2, 23), SimpleSidebar::tr("Frauenfeld – Zürich"), SimpleSidebar::tr("Kundenbesuch"), QStringLiteral("52")});
                  sh.total({SimpleSidebar::tr("Total Kilometer"), QString(), QString(), QStringLiteral("=SUMME(D3:D7)")});
                  sh.total({SimpleSidebar::tr("Entschädigung à 0.70 pro km"), QString(), QString(), QStringLiteral("=D8*0.7")});
                  sh.widths({0.95, 1.5, 1.1, 0.8}).format(3, QStringLiteral("n:0:1")).align(3, 3).lines(L::Rows).bands();
                  sh.after([](Ctx& c) {
                      c.span(7, 0, 7, 2);
                      c.span(8, 0, 8, 2);
                      c.align(7, 0, 3, true);
                      c.align(8, 0, 3, true);
                      c.format(7, 3, QStringLiteral("n:0:1"));
                      c.format(8, 3, money());
                      c.invert(8);
                      c.t.setCellFormat(8, 0, true, 3, 1);
                  });
                  return sh;
              }};
    s << Spec{"table-calc-fees", "calc", kLime, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mitgliederbeiträge"), "membership fees", "verein beitrag bezahlt offen summe mitglieder mahnung dues paid open"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Mitgliederbeiträge 2027")).head({SimpleSidebar::tr("Mitglied"), SimpleSidebar::tr("Beitrag"), SimpleSidebar::tr("Bezahlt"), SimpleSidebar::tr("Offen")});
                  sh.row({SimpleSidebar::tr("Ruth Gerber"), QStringLiteral("60"), QStringLiteral("60"), QStringLiteral("=B3-C3")});
                  sh.row({SimpleSidebar::tr("Peter Wyss"), QStringLiteral("60"), QStringLiteral("60"), QStringLiteral("=B4-C4")});
                  sh.row({SimpleSidebar::tr("Lea Baumann"), QStringLiteral("60"), QStringLiteral("0"), QStringLiteral("=B5-C5")});
                  sh.row({SimpleSidebar::tr("Familie Keller"), QStringLiteral("90"), QStringLiteral("90"), QStringLiteral("=B6-C6")});
                  sh.row({SimpleSidebar::tr("Jonas Frei"), QStringLiteral("30"), QStringLiteral("0"), QStringLiteral("=B7-C7")});
                  sh.total({SimpleSidebar::tr("Total"), QStringLiteral("=SUMME(B3:B7)"), QStringLiteral("=SUMME(C3:C7)"), QStringLiteral("=SUMME(D3:D7)")});
                  sh.widths({1.5, 0.9, 0.9, 0.9}).format(1, money(0)).format(2, money(0)).format(3, money(0)).lines(L::FrameRows).rounded().bands();
                  sh.after([](Ctx& c) {
                      c.t.setRules({condRule(3, 2, 1, 5, QStringLiteral("D3>0"), hex(0xa32020))});
                  });
                  return sh;
              }};
    s << Spec{"table-calc-hours", "calc", kViolet, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zeiterfassung"), "time tracking", "stunden projekt anteil prozent zeit arbeitszeit hours share percent"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Zeiterfassung")).head({SimpleSidebar::tr("Projekt"), SimpleSidebar::tr("Stunden"), SimpleSidebar::tr("Anteil")});
                  sh.row({SimpleSidebar::tr("Website-Relaunch"), QStringLiteral("46"), QStringLiteral("=B3/$B$7")});
                  sh.row({SimpleSidebar::tr("Beratung"), QStringLiteral("18.5"), QStringLiteral("=B4/$B$7")});
                  sh.row({SimpleSidebar::tr("Administration"), QStringLiteral("12"), QStringLiteral("=B5/$B$7")});
                  sh.row({SimpleSidebar::tr("Weiterbildung"), QStringLiteral("8.5"), QStringLiteral("=B6/$B$7")});
                  sh.total({SimpleSidebar::tr("Total"), QStringLiteral("=SUMME(B3:B6)"), QStringLiteral("=SUMME(C3:C6)")});
                  sh.widths({1.7, 0.9, 0.9}).format(1, QStringLiteral("n:1:1")).format(2, QStringLiteral("p:1")).align(1, 3).align(2, 3).lines(L::Header).rounded();
                  sh.after([](Ctx& c) {
                      // Anteil als Wärmefarbe: je grösser, desto kräftiger
                      const double share[4] = {46 / 85.0, 18.5 / 85.0, 12 / 85.0, 8.5 / 85.0};
                      for (int i = 0; i < 4; ++i)
                          c.fill(2 + i, 2, mix(Color(255, 255, 255), c.accent, 0.12 + share[i] * 0.85));
                  });
                  return sh;
              }};
    s << Spec{"table-calc-timesheet", "calc", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stundenzettel"), "timesheet", "arbeitszeit stunden woche von bis tagessumme wochentotal zeit week hours"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Stundenzettel")).head({SimpleSidebar::tr("Tag"), SimpleSidebar::tr("Vormittag"), QString(), SimpleSidebar::tr("Nachmittag"), QString(), SimpleSidebar::tr("Stunden")});
                  sh.head2({QString(), SimpleSidebar::tr("Von"), SimpleSidebar::tr("Bis"), SimpleSidebar::tr("Von"), SimpleSidebar::tr("Bis"), QString()});
                  struct Day { const char* name; const char* a; const char* b; const char* c; const char* d; };
                  const Day days[5] = {{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Montag"), "7:30", "12:00", "13:00", "17:00"}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Dienstag"), "7:45", "12:15", "13:15", "17:30"},
                                       {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mittwoch"), "8:00", "12:00", "13:00", "16:30"}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Donnerstag"), "7:30", "12:00", "13:30", "18:00"},
                                       {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Freitag"), "7:30", "11:30", "12:30", "15:30"}};
                  for (int i = 0; i < 5; ++i)
                      sh.row({translated(days[i].name), QString::fromLatin1(days[i].a), QString::fromLatin1(days[i].b), QString::fromLatin1(days[i].c), QString::fromLatin1(days[i].d),
                              QStringLiteral("=((C%1-B%1)+(E%1-D%1))*24").arg(i + 4)});
                  sh.total({SimpleSidebar::tr("Wochentotal"), QString(), QString(), QString(), QString(), QStringLiteral("=SUMME(F4:F8)")});
                  sh.widths({1.3, 0.8, 0.8, 0.8, 0.8, 0.95}).format(5, QStringLiteral("n:2:1")).align(5, 3).lines(L::Rows);
                  for (int c = 1; c < 5; ++c)
                      sh.format(c, QStringLiteral("t:hm")).align(c, 2);
                  sh.after([](Ctx& c) {
                      c.span(1, 0, 2, 0);
                      c.span(1, 1, 1, 2);
                      c.span(1, 3, 1, 4);
                      c.span(1, 5, 2, 5);
                      for (int col : {1, 3, 5})
                          c.align(1, col, 2, true);
                      for (int col = 1; col <= 4; ++col)
                          c.align(2, col, 2, true);
                      c.span(8, 0, 8, 4);
                      c.align(8, 0, 3, true);
                      for (int r = 3; r <= 7; ++r)
                          c.bold(r, 5, 3);
                  });
                  return sh;
              }};
    s << Spec{"table-calc-payslip", "calc", kSlate, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lohnabrechnung"), "pay slip", "lohn netto brutto abzuege ahv alv pensionskasse salär payroll salary deductions"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Lohnabrechnung")).head({SimpleSidebar::tr("Position"), SimpleSidebar::tr("Betrag")});
                  sh.row({SimpleSidebar::tr("Grundlohn"), QStringLiteral("6500")});
                  sh.row({SimpleSidebar::tr("Kinderzulage"), QStringLiteral("200")});
                  sh.row({SimpleSidebar::tr("Abzüge"), QString()});
                  sh.row({SimpleSidebar::tr("AHV/IV/EO 5,3 %"), QStringLiteral("=-RUNDEN((B3+B4)*0.053;2)")});
                  sh.row({SimpleSidebar::tr("ALV 1,1 %"), QStringLiteral("=-RUNDEN((B3+B4)*0.011;2)")});
                  sh.row({SimpleSidebar::tr("Pensionskasse"), QStringLiteral("-420")});
                  sh.row({SimpleSidebar::tr("Nichtberufsunfall 0,7 %"), QStringLiteral("=-RUNDEN((B3+B4)*0.007;2)")});
                  sh.total({SimpleSidebar::tr("Nettolohn"), QStringLiteral("=SUMME(B3:B4)+SUMME(B6:B9)")});
                  sh.widths({1.7, 1.0}).format(1, money()).align(1, 3).lines(L::Rows);
                  sh.after([](Ctx& c) {
                      c.band(4);
                      c.invert(9);
                      c.size(9, 0, 1.15);
                      c.size(9, 1, 1.15);
                  });
                  return sh;
              }};
    s << Spec{"table-calc-variance", "calc", kMagenta, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Soll-Ist-Vergleich"), "target vs actual", "soll ist abweichung prozent umsatz abteilung vergleich variance budget actual"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Umsatz Soll und Ist")).head({SimpleSidebar::tr("Abteilung"), SimpleSidebar::tr("Umsatz"), QString(), SimpleSidebar::tr("Abweichung"), QString()});
                  sh.head2({QString(), SimpleSidebar::tr("Soll"), SimpleSidebar::tr("Ist"), QStringLiteral("CHF"), QStringLiteral("%")});
                  sh.row({SimpleSidebar::tr("Verkauf"), QStringLiteral("420000"), QStringLiteral("448500"), QStringLiteral("=C4-B4"), QStringLiteral("=D4/B4")});
                  sh.row({SimpleSidebar::tr("Service"), QStringLiteral("185000"), QStringLiteral("172300"), QStringLiteral("=C5-B5"), QStringLiteral("=D5/B5")});
                  sh.row({SimpleSidebar::tr("Online"), QStringLiteral("96000"), QStringLiteral("131400"), QStringLiteral("=C6-B6"), QStringLiteral("=D6/B6")});
                  sh.total({SimpleSidebar::tr("Total"), QStringLiteral("=SUMME(B4:B6)"), QStringLiteral("=SUMME(C4:C6)"), QStringLiteral("=SUMME(D4:D6)"), QStringLiteral("=D7/B7")});
                  sh.widths({1.2, 1.0, 1.0, 1.0, 0.8}).lines(L::Rows);
                  for (int c = 1; c < 4; ++c)
                      sh.format(c, QStringLiteral("n:0:1")).align(c, 3);
                  sh.format(4, QStringLiteral("p:1")).align(4, 3);
                  sh.after([](Ctx& c) {
                      c.span(1, 0, 2, 0);
                      c.span(1, 1, 1, 2);
                      c.span(1, 3, 1, 4);
                      c.align(1, 1, 2, true);
                      c.align(1, 3, 2, true);
                      for (int col = 1; col <= 4; ++col)
                          c.align(2, col, 3, true);
                      c.t.setRules({condRule(3, 3, 2, 3, QStringLiteral("D4<0"), hex(0xa32020)), condRule(3, 3, 2, 3, QStringLiteral("D4>0"), hex(0x17663a))});
                  });
                  return sh;
              }};

    // ===== Planen =====
    s << Spec{"table-plan-calendar", "plan", kCoral, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Monatskalender"), "month calendar", "kalender monat wochen kalenderwoche tage januar termine calendar month"),
              [] {
                  Sheet sh;
                  sh.title(QLocale().toString(QDate(2027, 1, 1), QStringLiteral("MMMM yyyy")))
                      .head({SimpleSidebar::tr("KW"), SimpleSidebar::tr("Mo"), SimpleSidebar::tr("Di"), SimpleSidebar::tr("Mi"), SimpleSidebar::tr("Do"), SimpleSidebar::tr("Fr"), SimpleSidebar::tr("Sa"), SimpleSidebar::tr("So")});
                  const char* weeks[5][8] = {{"53", "28", "29", "30", "31", "1", "2", "3"}, {"1", "4", "5", "6", "7", "8", "9", "10"}, {"2", "11", "12", "13", "14", "15", "16", "17"},
                                             {"3", "18", "19", "20", "21", "22", "23", "24"}, {"4", "25", "26", "27", "28", "29", "30", "31"}};
                  for (const auto& w : weeks) {
                      QStringList cells;
                      for (const char* d : w)
                          cells << QString::fromLatin1(d);
                      sh.row(cells);
                  }
                  sh.row({SimpleSidebar::tr("Notiz"), QString(), QString(), QString(), QString(), QString(), QString(), QString()});
                  sh.widths({0.85, 1, 1, 1, 1, 1, 1, 1}).lines(L::All);
                  for (int c = 0; c < 8; ++c)
                      sh.format(c, QStringLiteral("x")).align(c, 2);
                  sh.after([](Ctx& c) {
                      const Color muted = mix(c.ink, Color(255, 255, 255), 0.6);
                      for (int r = 2; r <= 6; ++r) {
                          c.height(r, 1.7);
                          c.t.setCellTextColor(r, 0, muted);
                          for (int col : {6, 7})
                              c.t.setCellFill(r, col, c.tint(0.9));
                      }
                      for (int col = 1; col <= 4; ++col)
                          c.t.setCellTextColor(2, col, muted);
                      // Feiertage: Neujahr und Berchtoldstag
                      c.paint(2, 5, hex(tone(QLatin1Char('r')).fill), hex(tone(QLatin1Char('r')).ink));
                      c.paint(2, 6, hex(tone(QLatin1Char('a')).fill), hex(tone(QLatin1Char('a')).ink));
                      c.bold(2, 5, 2);
                      c.bold(2, 6, 2);
                      c.span(7, 1, 7, 7);
                      c.height(7, 2.0);
                      c.align(7, 0, 2, true);
                  });
                  return sh;
              }};
    s << Spec{"table-plan-roster", "plan", kSlate, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einsatzplan mit Blöcken"), "shift blocks", "schicht dienst einsatz frueh spaet nacht frei ferien rota roster blocks shifts"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Einsatzplan")).head({SimpleSidebar::tr("Name"), SimpleSidebar::tr("Mo"), SimpleSidebar::tr("Di"), SimpleSidebar::tr("Mi"), SimpleSidebar::tr("Do"), SimpleSidebar::tr("Fr"), SimpleSidebar::tr("Sa"), SimpleSidebar::tr("So")});
                  const QStringList names = {SimpleSidebar::tr("Milena Frank"), SimpleSidebar::tr("Tim Reinert"), SimpleSidebar::tr("Aylin Demir"), SimpleSidebar::tr("Noah Steiner"), SimpleSidebar::tr("Lara Moser")};
                  for (const QString& n : names)
                      sh.row({n, QString(), QString(), QString(), QString(), QString(), QString(), QString()});
                  sh.row({SimpleSidebar::tr("Legende"), QString(), QString(), QString(), QString(), QString(), QString(), QString()});
                  sh.widths({1.5, 1, 1, 1, 1, 1, 1, 1}).firstColumn().lines(L::All);
                  for (int c = 1; c < 8; ++c)
                      sh.align(c, 2);
                  sh.after([](Ctx& c) {
                      struct Block { int row, from, to; char tone; const char* text; };
                      const Block blocks[] = {
                          {0, 1, 3, 'b', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Früh 06–14")}, {0, 4, 5, 'o', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spät 14–22")}, {0, 6, 7, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")},
                          {1, 1, 2, 'o', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spät 14–22")}, {1, 3, 3, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")}, {1, 4, 6, 'v', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Nacht 22–06")}, {1, 7, 7, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")},
                          {2, 1, 5, 'g', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ferien")}, {2, 6, 6, 'b', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Früh")}, {2, 7, 7, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")},
                          {3, 1, 1, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")}, {3, 2, 4, 'b', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Früh 06–14")}, {3, 5, 6, 'o', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spät 14–22")}, {3, 7, 7, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")},
                          {4, 1, 3, 'v', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Nacht 22–06")}, {4, 4, 5, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")}, {4, 6, 7, 'b', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Früh 06–14")},
                          {5, 1, 2, 'b', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Früh 06–14")}, {5, 3, 4, 'o', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spät 14–22")}, {5, 5, 6, 'v', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Nacht 22–06")}, {5, 7, 7, 'n', QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frei")}};
                      for (const Block& b : blocks) {
                          const int row = b.row + 2;
                          if (b.to > b.from)
                              c.span(row, b.from, row, b.to);
                          const Tone k = tone(QLatin1Char(b.tone));
                          c.paint(row, b.from, hex(k.fill), hex(k.ink));
                          c.t.setCellText(row, b.from, translated(b.text));
                          c.align(row, b.from, 2, true);
                      }
                      c.height(7, 1.15);
                  });
                  return sh;
              }};
    s << Spec{"table-plan-gantt", "plan", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Terminplan mit Balken"), "schedule with bars", "gantt balken wochen projekt phasen zeitplan terminplan bars timeline"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Terminplan")).head({SimpleSidebar::tr("Phase"), SimpleSidebar::tr("Woche"), QString(), QString(), QString(), QString(), QString(), QString(), QString()});
                  sh.head2({QString(), QStringLiteral("1"), QStringLiteral("2"), QStringLiteral("3"), QStringLiteral("4"), QStringLiteral("5"), QStringLiteral("6"), QStringLiteral("7"), QStringLiteral("8")});
                  for (const QString& p : {SimpleSidebar::tr("Analyse"), SimpleSidebar::tr("Konzept"), SimpleSidebar::tr("Umsetzung"), SimpleSidebar::tr("Test"), SimpleSidebar::tr("Abnahme")})
                      sh.row({p, QString(), QString(), QString(), QString(), QString(), QString(), QString(), QString()});
                  sh.widths({1.6, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5}).lines(L::All);
                  sh.after([](Ctx& c) {
                      c.span(1, 0, 2, 0);
                      c.span(1, 1, 1, 8);
                      c.align(1, 1, 2, true);
                      for (int col = 1; col <= 8; ++col)
                          c.align(2, col, 2, true);
                      struct Bar { int from, to; const char* who; };
                      const Bar bars[5] = {{1, 2, "LB"}, {2, 4, "MK"}, {4, 7, "LB"}, {6, 8, "TR"}, {8, 8, "MK"}};
                      for (int i = 0; i < 5; ++i) {
                          const int row = 3 + i;
                          if (bars[i].to > bars[i].from)
                              c.span(row, bars[i].from, row, bars[i].to);
                          c.fill(row, bars[i].from, mix(c.accent, Color(0, 0, 0), i % 2 ? 0.0 : 0.25));
                          c.t.setCellText(row, bars[i].from, QString::fromLatin1(bars[i].who));
                          c.align(row, bars[i].from, 2, true);
                      }
                  });
                  return sh;
              }};
    s << Spec{"table-plan-agenda", "plan", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tagungsprogramm"), "event programme", "programm tagung kongress zeiten pause mittagessen referat agenda conference break"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Tagungsprogramm")).head({SimpleSidebar::tr("Zeit"), SimpleSidebar::tr("Programm"), SimpleSidebar::tr("Wer")});
                  sh.row({QStringLiteral("8:30–9:00"), SimpleSidebar::tr("Empfang und Kaffee"), QString()});
                  sh.row({QStringLiteral("9:00–9:20"), SimpleSidebar::tr("Begrüssung"), SimpleSidebar::tr("Ruth Gerber")});
                  sh.row({QStringLiteral("9:20–10:15"), SimpleSidebar::tr("Keynote: Digitale Region"), SimpleSidebar::tr("Dr. Marco Brunner")});
                  sh.row({QStringLiteral("10:15–10:45"), SimpleSidebar::tr("Kaffeepause"), QString()});
                  sh.row({QStringLiteral("10:45–12:00"), SimpleSidebar::tr("Workshops A bis C"), SimpleSidebar::tr("Fachteams")});
                  sh.row({QStringLiteral("12:00–13:30"), SimpleSidebar::tr("Mittagessen"), QString()});
                  sh.row({QStringLiteral("13:30–15:00"), SimpleSidebar::tr("Podiumsgespräch"), SimpleSidebar::tr("Nora Frei")});
                  sh.widths({1.0, 1.9, 1.3}).format(0, QStringLiteral("x")).firstColumn().lines(L::Rows);
                  sh.after([](Ctx& c) {
                      for (int r : {2, 5, 7}) {
                          c.span(r, 1, r, 2);
                          c.paint(r, 0, c.tint(0.8), c.ink);
                          c.paint(r, 1, c.tint(0.8), c.ink);
                          c.bold(r, 1, 2);
                      }
                  });
                  return sh;
              }};
    s << Spec{"table-plan-timetable-double", "plan", kIndigo, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stundenplan mit Doppellektionen"), "timetable with double lessons", "schule stundenplan doppellektion pause lektionen faecher school lessons double"),
              [] {
                  Sheet sh;
                  sh.head({SimpleSidebar::tr("Zeit"), SimpleSidebar::tr("Mo"), SimpleSidebar::tr("Di"), SimpleSidebar::tr("Mi"), SimpleSidebar::tr("Do"), SimpleSidebar::tr("Fr")});
                  const QString none;
                  sh.row({QStringLiteral("8:00"), none, none, none, none, none});
                  sh.row({QStringLiteral("8:50"), none, none, none, none, none});
                  sh.row({QStringLiteral("9:40"), none, none, none, none, none});
                  sh.row({QStringLiteral("10:00"), none, none, none, none, none});
                  sh.row({QStringLiteral("10:50"), none, none, none, none, none});
                  sh.widths({0.75, 1, 1, 1, 1, 1}).format(0, QStringLiteral("x")).align(0, 2).lines(L::All);
                  for (int c = 1; c < 6; ++c)
                      sh.align(c, 2);
                  sh.after([](Ctx& c) {
                      // Fach je Spalte: Doppellektion = zwei Zeilen verbunden; Zeilen 1-2 vor der Pause, 4-5 danach
                      struct Slot { const char* subject; char tone; };
                      const Slot a[5] = {{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mathe"), 'b'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Deutsch"), 'p'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Englisch"), 'v'},
                                         {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mathe"), 'b'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Deutsch"), 'p'}};
                      const Slot b[5] = {{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mathe"), 'b'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "NMG"), 't'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Englisch"), 'v'},
                                         {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Deutsch"), 'p'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Deutsch"), 'p'}};
                      const Slot d[5] = {{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sport"), 'g'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gestalten"), 'o'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "NMG"), 't'},
                                         {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Musik"), 'a'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mathe"), 'b'}};
                      const Slot e[5] = {{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sport"), 'g'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gestalten"), 'o'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Deutsch"), 'p'},
                                         {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Englisch"), 'v'}, {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mathe"), 'b'}};
                      auto put = [&](int row, int col, const Slot& sl, int rowSpan) {
                          if (rowSpan > 1)
                              c.span(row, col, row + rowSpan - 1, col);
                          const Tone k = tone(QLatin1Char(sl.tone));
                          c.paint(row, col, hex(k.fill), hex(k.ink));
                          c.t.setCellText(row, col, translated(sl.subject));
                          c.align(row, col, 2, true);
                      };
                      c.span(3, 1, 3, 5);
                      c.paint(3, 1, c.tint(0.88), c.ink);
                      c.t.setCellText(3, 1, SimpleSidebar::tr("Pause"));
                      c.align(3, 1, 2);
                      // Spalten 1..5; Doppellektion, wenn Fach in beiden Zeilen gleich
                      for (int col = 0; col < 5; ++col) {
                          if (!qstrcmp(a[col].subject, b[col].subject))
                              put(1, col + 1, a[col], 2);
                          else {
                              put(1, col + 1, a[col], 1);
                              put(2, col + 1, b[col], 1);
                          }
                          if (!qstrcmp(d[col].subject, e[col].subject))
                              put(4, col + 1, d[col], 2);
                          else {
                              put(4, col + 1, d[col], 1);
                              put(5, col + 1, e[col], 1);
                          }
                      }
                  });
                  return sh;
              }};

    // ===== Bildung =====
    s << Spec{"table-edu-report", "edu", kBlue, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zeugnis mit Durchschnitt"), "report card", "zeugnis noten fach durchschnitt schule pruefung gesamtschnitt marks average"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Zeugnis")).head({SimpleSidebar::tr("Bereich"), SimpleSidebar::tr("Fach"), SimpleSidebar::tr("Prüfung 1"), SimpleSidebar::tr("Prüfung 2"), SimpleSidebar::tr("Prüfung 3"), QStringLiteral("Ø")});
                  sh.row({SimpleSidebar::tr("Sprachen"), SimpleSidebar::tr("Deutsch"), QStringLiteral("5"), QStringLiteral("4.5"), QStringLiteral("5.5"), QStringLiteral("=MITTELWERT(C3:E3)")});
                  sh.row({QString(), SimpleSidebar::tr("Französisch"), QStringLiteral("4"), QStringLiteral("4.5"), QStringLiteral("4"), QStringLiteral("=MITTELWERT(C4:E4)")});
                  sh.row({QString(), SimpleSidebar::tr("Englisch"), QStringLiteral("5.5"), QStringLiteral("5"), QStringLiteral("5.5"), QStringLiteral("=MITTELWERT(C5:E5)")});
                  sh.row({SimpleSidebar::tr("MINT"), SimpleSidebar::tr("Mathematik"), QStringLiteral("4.5"), QStringLiteral("5"), QStringLiteral("4"), QStringLiteral("=MITTELWERT(C6:E6)")});
                  sh.row({QString(), SimpleSidebar::tr("Physik"), QStringLiteral("4"), QStringLiteral("3.5"), QStringLiteral("4.5"), QStringLiteral("=MITTELWERT(C7:E7)")});
                  sh.row({QString(), SimpleSidebar::tr("Biologie"), QStringLiteral("5"), QStringLiteral("5.5"), QStringLiteral("5"), QStringLiteral("=MITTELWERT(C8:E8)")});
                  sh.total({SimpleSidebar::tr("Gesamtdurchschnitt"), QString(), QString(), QString(), QString(), QStringLiteral("=MITTELWERT(F3:F8)")});
                  sh.widths({1.0, 1.3, 0.8, 0.8, 0.8, 0.7}).lines(L::Rows);
                  for (int c = 2; c < 5; ++c)
                      sh.format(c, QStringLiteral("n:1:0")).align(c, 2);
                  sh.format(5, QStringLiteral("n:2:0")).align(5, 2);
                  sh.after([](Ctx& c) {
                      c.span(2, 0, 4, 0);
                      c.span(5, 0, 7, 0);
                      c.paint(2, 0, c.tint(0.62), c.ink);
                      c.paint(5, 0, c.tint(0.82), c.ink);
                      c.bold(2, 0, 2);
                      c.bold(5, 0, 2);
                      for (int r = 2; r <= 7; ++r)
                          c.bold(r, 5, 2);
                      c.span(8, 0, 8, 4);
                      c.align(8, 0, 3, true);
                      c.invert(8);
                      c.size(8, 0, 1.1);
                      c.size(8, 5, 1.1);
                  });
                  return sh;
              }};

    // ===== Preise =====
    s << Spec{"table-price-groups", "price", kOrange, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Preisliste mit Gruppen"), "price list with groups", "preise velo werkstatt service reparatur zubehoer gruppen gruppenzeile tarif bike repair"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Velowerkstatt")).head({SimpleSidebar::tr("Leistung"), SimpleSidebar::tr("Dauer"), SimpleSidebar::tr("Preis")});
                  sh.row({SimpleSidebar::tr("Service"), QString(), QString()});
                  sh.row({SimpleSidebar::tr("Kleiner Service"), SimpleSidebar::tr("45 Min."), QStringLiteral("89")});
                  sh.row({SimpleSidebar::tr("Grosser Service"), SimpleSidebar::tr("90 Min."), QStringLiteral("169")});
                  sh.row({SimpleSidebar::tr("E-Bike-Service"), SimpleSidebar::tr("90 Min."), QStringLiteral("199")});
                  sh.row({SimpleSidebar::tr("Reparaturen"), QString(), QString()});
                  sh.row({SimpleSidebar::tr("Platten flicken"), SimpleSidebar::tr("20 Min."), QStringLiteral("25")});
                  sh.row({SimpleSidebar::tr("Bremsbeläge wechseln"), SimpleSidebar::tr("30 Min."), QStringLiteral("45")});
                  sh.row({SimpleSidebar::tr("Schaltung einstellen"), SimpleSidebar::tr("30 Min."), QStringLiteral("38")});
                  sh.row({SimpleSidebar::tr("Montage"), QString(), QString()});
                  sh.row({SimpleSidebar::tr("Beleuchtung"), SimpleSidebar::tr("15 Min."), QStringLiteral("15")});
                  sh.row({SimpleSidebar::tr("Kindersitz"), SimpleSidebar::tr("20 Min."), QStringLiteral("20")});
                  sh.widths({1.8, 0.9, 0.8}).format(2, money(0)).align(1, 2).align(2, 3).lines(L::Rows);
                  sh.after([](Ctx& c) {
                      for (int r : {2, 6, 10})
                          c.band(r, 0.78);
                  });
                  return sh;
              }};
    s << Spec{"table-price-features", "price", kPetrol, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vergleich mit Häkchen"), "feature comparison", "vergleich pakete haekchen funktionen basic plus pro merkmale features check plans"),
              [] {
                  Sheet sh;
                  const QString yes = QStringLiteral("✓"), no = QStringLiteral("–");
                  sh.head({SimpleSidebar::tr("Merkmal"), QStringLiteral("Basic"), QStringLiteral("Plus"), QStringLiteral("Pro")});
                  sh.row({SimpleSidebar::tr("Leistung"), QString(), QString(), QString()});
                  sh.row({SimpleSidebar::tr("Speicherplatz"), QStringLiteral("10 GB"), QStringLiteral("100 GB"), QStringLiteral("1 TB")});
                  sh.row({SimpleSidebar::tr("Benutzer"), QStringLiteral("1"), QStringLiteral("5"), SimpleSidebar::tr("unbegrenzt")});
                  sh.row({SimpleSidebar::tr("Funktionen"), QString(), QString(), QString()});
                  sh.row({SimpleSidebar::tr("Gemeinsame Ordner"), yes, yes, yes});
                  sh.row({SimpleSidebar::tr("Passwortschutz"), no, yes, yes});
                  sh.row({SimpleSidebar::tr("Versionsverlauf"), no, no, yes});
                  sh.row({SimpleSidebar::tr("Support"), QString(), QString(), QString()});
                  sh.row({SimpleSidebar::tr("E-Mail"), yes, yes, yes});
                  sh.row({SimpleSidebar::tr("Telefon"), no, no, yes});
                  sh.total({SimpleSidebar::tr("Preis pro Monat"), QStringLiteral("0"), QStringLiteral("9"), QStringLiteral("29")});
                  sh.widths({1.7, 0.8, 0.8, 0.9}).totalFormat(1, money(0)).totalFormat(2, money(0)).totalFormat(3, money(0)).lines(L::Rows);
                  for (int c = 1; c < 4; ++c)
                      sh.align(c, 2).format(c, QStringLiteral("x"));
                  sh.after([](Ctx& c) {
                      for (int r : {1, 4, 8})
                          c.band(r, 0.78);
                      const QString yes = QStringLiteral("✓");
                      for (int r = 1; r <= 10; ++r) {
                          for (int col = 1; col <= 3; ++col) {
                              if (c.t.cell(r, col).text == yes)
                                  c.t.setCellTextColor(r, col, hex(0x17663a));
                              else if (c.t.cell(r, col).text == QStringLiteral("–"))
                                  c.t.setCellTextColor(r, col, mix(c.ink, Color(255, 255, 255), 0.55));
                          }
                      }
                      // Pro-Spalte hervorgehoben
                      for (int r = 2; r <= 10; ++r)
                          if (r != 4 && r != 8)
                              c.t.setCellFill(r, 3, c.tint(0.9));
                      c.invert(11);
                      c.size(11, 0, 1.1);
                  });
                  return sh;
              }};

    // ===== Gestaltet =====
    s << Spec{"table-design-ranking", "design", kGreen, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rangliste"), "league table", "rangliste turnier tabelle punkte fussball meisterschaft sport ranking standings points"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Rangliste Gruppe A")).head({SimpleSidebar::tr("Rang"), SimpleSidebar::tr("Mannschaft"), SimpleSidebar::tr("Sp."), QStringLiteral("S"), QStringLiteral("U"), QStringLiteral("N"), SimpleSidebar::tr("Tore"), SimpleSidebar::tr("Pkt.")});
                  struct Team { const char* name; int w, d, l; const char* goals; };
                  const Team teams[6] = {{"FC Seeblick", 4, 1, 0, "12:3"}, {"SC Rebberg", 3, 1, 1, "9:5"}, {"FC Hörnli", 2, 2, 1, "8:6"}, {"TV Sonnenberg", 1, 1, 3, "5:9"}, {"SV Murgtal", 1, 0, 4, "4:10"}, {"FC Bodanrück", 0, 1, 4, "3:8"}};
                  for (int i = 0; i < 6; ++i)
                      sh.row({QString::number(i + 1), QString::fromUtf8(teams[i].name), QStringLiteral("=D%1+E%1+F%1").arg(i + 3), QString::number(teams[i].w), QString::number(teams[i].d), QString::number(teams[i].l),
                              QString::fromLatin1(teams[i].goals), QStringLiteral("=D%1*3+E%1").arg(i + 3)});
                  sh.widths({0.55, 1.9, 0.55, 0.5, 0.5, 0.5, 0.75, 0.65}).format(6, QStringLiteral("x")).lines(L::Rows);
                  for (int c : {0, 2, 3, 4, 5, 6, 7})
                      sh.align(c, 2);
                  sh.after([](Ctx& c) {
                      const Color dark = mix(c.accent, Color(0, 0, 0), 0.5);
                      for (int col = 0; col < 8; ++col)
                          c.paint(1, col, dark, Color(255, 255, 255));
                      const quint32 medals[3] = {0xf2c94c, 0xc9ced6, 0xd9a066};
                      for (int i = 0; i < 3; ++i) {
                          c.paint(2 + i, 0, hex(medals[i]), Color(0x1f, 0x29, 0x37));
                          c.bold(2 + i, 0, 2);
                      }
                      for (int r = 2; r <= 7; ++r) {
                          c.t.setCellFill(r, 7, c.tint(0.85));
                          c.bold(r, 7, 2);
                      }
                      for (int col = 0; col <= 6; ++col) // letzter Platz leicht rot
                          c.t.setCellFill(7, col, hex(0xfde2e1));
                  });
                  return sh;
              }};
    s << Spec{"table-design-nutrition", "design", kLime, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Nährwerte"), "nutrition facts", "naehrwerte naehrwerttabelle lebensmittel etikett kalorien brennwert fett zucker salz nutrition label"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Nährwerte")).head({QString(), SimpleSidebar::tr("pro 100 g"), SimpleSidebar::tr("pro Portion (30 g)")});
                  const QString sub = QStringLiteral(" ");
                  sh.row({SimpleSidebar::tr("Brennwert (kJ)"), QStringLiteral("1860"), QStringLiteral("=B3*0.3")});
                  sh.row({SimpleSidebar::tr("Brennwert (kcal)"), QStringLiteral("445"), QStringLiteral("=B4*0.3")});
                  sh.row({SimpleSidebar::tr("Fett (g)"), QStringLiteral("18.5"), QStringLiteral("=B5*0.3")});
                  sh.row({sub + SimpleSidebar::tr("davon gesättigte Fettsäuren (g)"), QStringLiteral("3.2"), QStringLiteral("=B6*0.3")});
                  sh.row({SimpleSidebar::tr("Kohlenhydrate (g)"), QStringLiteral("58"), QStringLiteral("=B7*0.3")});
                  sh.row({sub + SimpleSidebar::tr("davon Zucker (g)"), QStringLiteral("24"), QStringLiteral("=B8*0.3")});
                  sh.row({SimpleSidebar::tr("Eiweiss (g)"), QStringLiteral("8.5"), QStringLiteral("=B9*0.3")});
                  sh.row({SimpleSidebar::tr("Salz (g)"), QStringLiteral("0.45"), QStringLiteral("=B10*0.3")});
                  sh.widths({2.2, 0.9, 1.2}).format(1, QStringLiteral("n:1:0")).format(2, QStringLiteral("n:1:0")).align(1, 3).align(2, 3).lines(L::FrameRows);
                  sh.after([](Ctx& c) {
                      c.format(2, 1, QStringLiteral("n:0:1"));
                      c.format(2, 2, QStringLiteral("n:0:1"));
                      c.format(3, 1, QStringLiteral("n:0:1"));
                      c.format(3, 2, QStringLiteral("n:0:1"));
                      const Color muted = mix(c.ink, Color(255, 255, 255), 0.35);
                      for (int r : {5, 7})
                          for (int col = 0; col < 3; ++col)
                              c.t.setCellTextColor(r, col, muted);
                      for (int r : {2, 4, 6, 8, 9})
                          c.t.setCellFormat(r, 0, true, 1, 1);
                  });
                  return sh;
              }};
    s << Spec{"table-design-project", "design", kSlate, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Projektkosten nach Phasen"), "project costs by phase", "projekt kosten phasen stunden satz aufwand budget project phases hours rate"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Projektkosten")).head({SimpleSidebar::tr("Phase"), SimpleSidebar::tr("Posten"), SimpleSidebar::tr("Stunden"), SimpleSidebar::tr("Satz"), SimpleSidebar::tr("Kosten")});
                  sh.row({SimpleSidebar::tr("Konzept"), SimpleSidebar::tr("Analyse"), QStringLiteral("12"), QStringLiteral("140"), QStringLiteral("=C3*D3")});
                  sh.row({QString(), SimpleSidebar::tr("Workshop"), QStringLiteral("8"), QStringLiteral("140"), QStringLiteral("=C4*D4")});
                  sh.row({SimpleSidebar::tr("Umsetzung"), SimpleSidebar::tr("Entwicklung"), QStringLiteral("64"), QStringLiteral("130"), QStringLiteral("=C5*D5")});
                  sh.row({QString(), SimpleSidebar::tr("Gestaltung"), QStringLiteral("24"), QStringLiteral("120"), QStringLiteral("=C6*D6")});
                  sh.row({QString(), SimpleSidebar::tr("Test"), QStringLiteral("16"), QStringLiteral("110"), QStringLiteral("=C7*D7")});
                  sh.row({SimpleSidebar::tr("Einführung"), SimpleSidebar::tr("Schulung"), QStringLiteral("10"), QStringLiteral("140"), QStringLiteral("=C8*D8")});
                  sh.row({QString(), SimpleSidebar::tr("Betreuung"), QStringLiteral("6"), QStringLiteral("90"), QStringLiteral("=C9*D9")});
                  sh.total({SimpleSidebar::tr("Total"), QString(), QStringLiteral("=SUMME(C3:C9)"), QString(), QStringLiteral("=SUMME(E3:E9)")});
                  sh.widths({1.0, 1.2, 0.75, 0.75, 1.0}).format(2, QStringLiteral("n:0:1")).format(3, money(0)).format(4, money(0)).align(2, 3).align(3, 3).align(4, 3).lines(L::Rows);
                  sh.after([](Ctx& c) {
                      struct Phase { int from, to; double tint; };
                      const Phase phases[3] = {{2, 3, 0.55}, {4, 6, 0.72}, {7, 8, 0.85}};
                      for (const Phase& p : phases) {
                          c.span(p.from, 0, p.to, 0);
                          c.paint(p.from, 0, c.tint(p.tint), c.ink);
                          c.bold(p.from, 0, 1);
                      }
                      c.span(9, 0, 9, 1);
                      c.invert(9);
                      c.size(9, 0, 1.1);
                      c.size(9, 4, 1.1);
                  });
                  return sh;
              }};
    s << Spec{"table-design-cards", "design", kCoral, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kennzahl-Karten"), "figure cards", "kennzahlen karten kacheln dashboard umsatz kunden trend tiles cards kpi"),
              [] {
                  Sheet sh;
                  sh.row({SimpleSidebar::tr("Umsatz"), QString(), SimpleSidebar::tr("Kunden"), QString(), SimpleSidebar::tr("Bewertung")});
                  sh.row({QStringLiteral("128400"), QString(), QStringLiteral("1860"), QString(), QStringLiteral("4.7")});
                  sh.row({SimpleSidebar::tr("+8,3 % zum Vorjahr"), QString(), SimpleSidebar::tr("+13,3 % zum Vorjahr"), QString(), SimpleSidebar::tr("+0,2 Punkte")});
                  sh.widths({1.0, 0.08, 1.0, 0.08, 1.0}).lines(L::None);
                  sh.after([](Ctx& c) {
                      c.format(1, 0, money(0));
                      c.format(1, 2, QStringLiteral("n:0:1"));
                      c.format(1, 4, QStringLiteral("n:1:0"));
                      const Color tileInk = mix(c.accent, c.ink, 0.3);
                      for (int col : {0, 2, 4}) {
                          for (int r = 0; r < 3; ++r) {
                              c.t.setCellFill(r, col, c.tint(0.86));
                              c.t.setCellFormat(r, col, r == 1, 2, 1);
                          }
                          c.t.setCellTextColor(0, col, mix(c.ink, Color(255, 255, 255), 0.25));
                          c.t.setCellTextColor(1, col, tileInk);
                          c.t.setCellTextColor(2, col, hex(0x17663a));
                          c.t.setCellSize(1, col, c.pt * 2.0);
                          c.t.setCellSize(2, col, c.pt * 0.85);
                      }
                      c.height(0, 1.0);
                      c.height(1, 1.9);
                  });
                  return sh;
              }};
    s << Spec{"table-design-heatmap", "design", kTeal, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Auslastung"), "utilisation heatmap", "auslastung heatmap farbskala wochentag zeit raum belegung kapazitaet occupancy heat"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Auslastung Kursraum")).head({SimpleSidebar::tr("Zeit"), SimpleSidebar::tr("Mo"), SimpleSidebar::tr("Di"), SimpleSidebar::tr("Mi"), SimpleSidebar::tr("Do"), SimpleSidebar::tr("Fr"), QStringLiteral("Ø")});
                  const QStringList times = {QStringLiteral("8–10"), QStringLiteral("10–12"), QStringLiteral("14–16"), QStringLiteral("16–18")};
                  const double v[4][5] = {{0.45, 0.62, 0.38, 0.71, 0.30}, {0.80, 0.88, 0.75, 0.92, 0.55}, {0.66, 0.73, 0.90, 0.81, 0.40}, {0.35, 0.50, 0.60, 0.48, 0.20}};
                  for (int r = 0; r < 4; ++r) {
                      QStringList cells{times[r]};
                      for (int c = 0; c < 5; ++c)
                          cells << QString::number(v[r][c]);
                      cells << QStringLiteral("=MITTELWERT(B%1:F%1)").arg(r + 3);
                      sh.row(cells);
                  }
                  sh.total({QStringLiteral("Ø"), QStringLiteral("=MITTELWERT(B3:B6)"), QStringLiteral("=MITTELWERT(C3:C6)"), QStringLiteral("=MITTELWERT(D3:D6)"), QStringLiteral("=MITTELWERT(E3:E6)"), QStringLiteral("=MITTELWERT(F3:F6)"), QStringLiteral("=MITTELWERT(G3:G6)")});
                  sh.widths({0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8}).format(0, QStringLiteral("x")).align(0, 2).lines(L::None);
                  for (int c = 1; c < 7; ++c)
                      sh.format(c, QStringLiteral("p:0")).align(c, 2);
                  sh.after([](Ctx& c) {
                      const double v[4][5] = {{0.45, 0.62, 0.38, 0.71, 0.30}, {0.80, 0.88, 0.75, 0.92, 0.55}, {0.66, 0.73, 0.90, 0.81, 0.40}, {0.35, 0.50, 0.60, 0.48, 0.20}};
                      for (int r = 0; r < 4; ++r)
                          for (int col = 0; col < 5; ++col)
                              c.fill(2 + r, 1 + col, mix(Color(255, 255, 255), c.accent, 0.08 + v[r][col] * 0.92));
                      for (int r = 2; r <= 5; ++r)
                          c.bold(r, 6, 2);
                  });
                  return sh;
              }};
    s << Spec{"table-design-scores", "design", kViolet, info(QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spielabend"), "score sheet", "spielabend jass punkte runden gewinner spiel rangliste score game night winner"),
              [] {
                  Sheet sh;
                  sh.title(SimpleSidebar::tr("Spielabend")).head({SimpleSidebar::tr("Runde"), SimpleSidebar::tr("Anna"), SimpleSidebar::tr("Beat"), SimpleSidebar::tr("Corinne"), SimpleSidebar::tr("Dario")});
                  const int pts[5][4] = {{42, 35, 51, 28}, {38, 47, 33, 40}, {55, 29, 44, 36}, {31, 52, 40, 45}, {47, 41, 36, 52}};
                  for (int r = 0; r < 5; ++r)
                      sh.row({QString::number(r + 1), QString::number(pts[r][0]), QString::number(pts[r][1]), QString::number(pts[r][2]), QString::number(pts[r][3])});
                  sh.total({SimpleSidebar::tr("Summe"), QStringLiteral("=SUMME(B3:B7)"), QStringLiteral("=SUMME(C3:C7)"), QStringLiteral("=SUMME(D3:D7)"), QStringLiteral("=SUMME(E3:E7)")});
                  sh.total({QStringLiteral("Ø"), QStringLiteral("=MITTELWERT(B3:B7)"), QStringLiteral("=MITTELWERT(C3:C7)"), QStringLiteral("=MITTELWERT(D3:D7)"), QStringLiteral("=MITTELWERT(E3:E7)")});
                  sh.widths({0.8, 1, 1, 1, 1}).format(0, QStringLiteral("x")).lines(L::Rows).bands();
                  for (int c = 0; c < 5; ++c)
                      sh.align(c, 2);
                  for (int c = 1; c < 5; ++c)
                      sh.format(c, QStringLiteral("n:0:1"));
                  sh.after([](Ctx& c) {
                      for (int col = 1; col <= 4; ++col)
                          c.format(8, col, QStringLiteral("n:1:0"));
                      // die höchste Summe leuchtet in der Akzentfarbe
                      c.t.setRules({condRule(1, 7, 4, 1, QStringLiteral("B8=MAX($B$8:$E$8)"), TableObject::inkOn(c.accent), c.accent)});
                  });
                  return sh;
              }};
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
        addMore(s);
        // Gruppen zusammenhalten (die Ergänzungen kommen am Ende der jeweiligen Gruppe)
        const QStringList order = {QStringLiteral("start"), QStringLiteral("track"), QStringLiteral("calc"), QStringLiteral("tasks"), QStringLiteral("plan"), QStringLiteral("edu"), QStringLiteral("price"), QStringLiteral("design")};
        std::stable_sort(s.begin(), s.end(), [&](const Spec& a, const Spec& b) { return order.indexOf(QString::fromLatin1(a.group)) < order.indexOf(QString::fromLatin1(b.group)); });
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
