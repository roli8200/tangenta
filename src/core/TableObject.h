#pragma once

#include "DrawObject.h"
#include "TextObject.h"
#include "SpreadsheetImport.h"
#include "TableFormula.h"

#include <QHash>
#include <QPainterPath>
#include <array>
#include <QList>
#include <QRect>
#include <QSizeF>
#include <QString>

#include <functional>
#include <memory>
#include <optional>
#include <vector>

namespace vek {

// Tabelle (Hilfsmittel 'Tabelle'): Zeilen und Spalten mit eigenen Breiten
// und Höhen, je Zelle Text und auf Wunsch eine eigene Hintergrundfarbe. Füllung des Objekts =
// Zellhintergrund, Kontur = Rahmen und Gitterlinien. Lokal im Rechteck (0,0)–size; Skalieren
// verteilt sich auf Spalten und Zeilen. Zellen lassen sich verbinden: die Zelle oben links
// eines Bereichs trägt rowSpan/colSpan, die übrigen sind verdeckt.
class TableObject final : public DrawObject {
public:
    struct Cell {
        QString text;
        std::optional<Color> fill;
        std::optional<Color> textColor; // leer = Füllfarbe der Schrift wie die übrige Tabelle
        bool bold = false;
        int align = 0;  // 0 automatisch (Zahlen und Zeiten rechts, Text links), 1 links, 2 mittig, 3 rechts
        int valign = 0; // 0 oben, 1 Mitte, 2 unten
        int rotate = 0; // 0 waagrecht, 90 senkrecht (von unten nach oben lesen, wie «Code» in Excel)
        QString numberFormat; // Zahlenformat (TableFormula.h formatValue), leer = Standard
        // Ergebnis der Formel, wie Excel/Calc es gespeichert hat (Rückfall für Funktionen, die TANGENTA nicht kennt)
        QString cached;
        bool hasCached = false;
        double sizePt = 0;  // eigene Schriftgrösse, 0 = Schrift der Tabelle
        bool wrap = true;   // umbrechen; sonst (Excel) einzeilig, Text ragt in leere Nachbarzellen
        // Rahmen je Seite (oben, rechts, unten, links): 0 Gitter wie die Tabelle, 1 keine Linie, 2 dünn, 3 mittel, 4 kräftig,
        // 5 Haarlinie; dazu auf Wunsch eine Farbe (borderCode/borderColor, aus Excel)
        std::array<int, 4> borders{0, 0, 0, 0};
        int rowSpan = 1;
        int colSpan = 1;
        // Etikett (ROKA 15.12.2026): die Füllfarbe liegt als runde Marke hinter dem Text statt über der ganzen Zelle
        // (Status «Erledigt», Kategorie «Büro» …)
        bool chip = false;
        // Bildzelle: zeigt ein Bild (Schlüssel im Bildvorrat, füllt die Zelle bis auf den Innenabstand); leer = Platzhalter
        // (nur am Bildschirm), ein abgelegtes Foto füllt sie
        bool picture = false;
        QString image;
        friend bool operator==(const Cell&, const Cell&) = default;
    };
    // Tabellenstil (ROKA 15.12.2026, «Einfach» › Elemente › Tabellen, auch «Fortgeschritten»): Titel, Kopf, Streifen,
    // Summenzeile und Linien aus einer Akzentfarbe für die ganze Tabelle; neue Zeilen folgen ihm. Eigene Farben der Zellen
    // und bedingte Formate gehen vor. Ohne Akzentfarbe: kein Stil (wie bisher).
    enum class Lines {
        All,       // Gitter (wie bisher)
        Rows,      // nur waagrechte Linien zwischen den Zeilen
        FrameRows, // Rahmen aussen und waagrechte Linien
        Header,    // nur unter dem Kopf und über der Summenzeile
        None,      // keine Linien
    };
    struct Look {
        std::optional<Color> accent;
        int titleRows = 0;        // oberste Zeilen: Titel (Akzentfarbe, helle fette Schrift)
        int headerRows = 0;       // danach: Spaltenköpfe (ohne Titel kräftig, sonst hell getönt; fett)
        bool bands = false;       // jede zweite Zeile des Inhalts leicht getönt
        int totalRows = 0;        // letzte Zeilen: Summe (fett, getönt, Linie darüber)
        bool firstColumn = false; // erste Spalte fett
        Lines lines = Lines::All;
        double radius = 0.0; // äussere Ecken gerundet (mm)
        bool active() const { return accent.has_value(); }
        friend bool operator==(const Look&, const Look&) = default;
    };
    // Rolle einer Zeile im Tabellenstil
    enum class RowRole { Body, Band, Title, Header, Total };
    // Zellbereich (einschliesslich)
    struct Range {
        int row0 = 0, col0 = 0, row1 = 0, col1 = 0;
        bool contains(int r, int c) const { return r >= row0 && r <= row1 && c >= col0 && c <= col1; }
        friend bool operator==(const Range&, const Range&) = default;
    };

    TableObject() = default;
    TableObject(const QSizeF& size, int rows, int columns);

    QString typeName() const override { return QStringLiteral("table"); }
    QPainterPath localPath() const override;
    void applyTransform(const QTransform& m) override;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;

    QSizeF size() const;
    int rows() const { return int(m_rowHeights.size()); }
    int columns() const { return int(m_colWidths.size()); }
    // Zeilen/Spalten am Ende hinzufügen oder entfernen; die Tabelle behält ihre Grösse
    void setRows(int rows);
    void setColumns(int columns);
    const QList<double>& columnWidths() const { return m_colWidths; }
    const QList<double>& rowHeights() const { return m_rowHeights; }

    // Tabelle-Menü: einfügen (Höhe/Breite wie die Nachbarzeile, die Tabelle wächst), löschen
    void insertRow(int at);
    void insertColumn(int at);
    void removeRow(int at);
    void removeColumn(int at);
    // Zeilen bzw. Spalten im Bereich gleich hoch/breit verteilen
    void distributeRows(int from, int to);
    void distributeColumns(int from, int to);
    // Zellen verbinden; Text der verdeckten Zellen hängt an
    void merge(const Range& range);
    // Verbundene Zelle wieder in Einzelzellen teilen
    void unmerge(int row, int column);
    // Zelle in n Zeilen bzw. Spalten aufteilen ("In Zeilen aufteilen")
    void splitIntoRows(int row, int column, int n);
    void splitIntoColumns(int row, int column, int n);

    Cell cell(int row, int column) const;
    void setCellText(int row, int column, const QString& text);
    // Werte ab (row, column) einsetzen, Formatierung bleibt; fehlende Zeilen/Spalten kommen dazu (Format wie die letzte
    // Zeile/Spalte); verdeckte Zellen verbundener Bereiche werden übersprungen. Anzahl gesetzter Zellen
    int pasteValues(const QList<QStringList>& rows, int row, int column);
    // Angezeigter Text: Formeln («=SUMME(A1:A3)») ausgewertet, sonst der Zelltext (TableFormula.h)
    QString displayText(int row, int column) const;
    // Wert einer Zelle mit ausgerechneter Formel (Zahl, Text, leer oder Fehler), z. B. für die QR-Rechnung
    tablecalc::Value value(int row, int column) const;
    // Während der Bearbeitung zeigt diese Zelle ihre Formel statt des Ergebnisses (-1 = keine); nicht gespeichert
    void setRawCell(int row, int column);
    void setCellFill(int row, int column, std::optional<Color> fill);
    void setCellTextColor(int row, int column, std::optional<Color> color);
    // Fett und Ausrichtung einer Zelle
    void setCellFormat(int row, int column, bool bold, int align, int valign);
    void setCellRotation(int row, int column, int degrees);
    void setCellNumberFormat(int row, int column, const QString& format);
    // Wert der Zelle ist eine Zahl (Zahl, Zeit, Datum, auch aus einer Formel): automatisch rechtsbündig
    bool isNumericCell(int row, int column) const;
    // Rahmen einer Seite (0 oben, 1 rechts, 2 unten, 3 links); code wie Cell::borders
    void setCellBorder(int row, int column, int side, int code);
    // Linien der Tabelle: je Linienstärke (Code wie Cell::borders, 0 = Gitter mit der Kontur des Objekts)
    // die Strecken, lokal. Zwischen zwei Zellen gilt die kräftigere Angabe.
    QHash<int, QPainterPath> borderPaths() const;
    // Linienstärke eines Codes in mm (0: Kontur des Objekts)
    static double borderWidth(int code);
    static int borderStyle(int code) { return code & 0xF; }
    static std::optional<Color> borderColor(int code);
    static int borderCode(int style, const std::optional<Color>& color);
    // Gültiger Code: Stil 0–5 samt Farbe (Kennbit 0x10), sonst 0. Früher wurde auf 0–4 geklemmt – das zerstörte
    // Farbe und Haarlinie aus Excel beim Speichern und Öffnen (Video 61)
    static int validBorder(int code);
    // Stärke zum Vergleich zweier Nachbarn (die kräftigere Linie gewinnt): keine < Haar < dünn < mittel < kräftig
    static int borderRank(int code);
    // Spaltenbreite/Zeilenhöhe von Hand (wie in Excel): die Tabelle wird breiter bzw. höher
    void setColumnWidth(int column, double width);
    void setRowHeight(int row, double height);
    // Ausschnitt: nur count Zeilen ab first zeigen (count 0 = alle); die ersten headerRows Zeilen bleiben stehen
    // (wie «Fenster fixieren» in Excel); ebenso für Spalten
    int viewFirst() const { return m_viewFirst; }
    int viewCount() const { return m_viewCount; }
    int headerRows() const { return m_headRows; }
    bool viewHeader() const { return m_headRows > 0; }
    void setViewport(int first, int count, bool header); // header: Kopfzeilen behalten (mind. eine) bzw. keine
    void setRowView(int first, int count, int headerRows);
    bool rowVisible(int row) const;
    int viewFirstColumn() const { return m_viewFirstCol; }
    int viewColumnCount() const { return m_viewColCount; }
    int headerColumns() const { return m_headCols; }
    void setColumnView(int first, int count, int headerColumns);
    bool columnVisible(int column) const;
    // Breite/Höhe der Kopfzeilen bzw. -spalten, die beim Blättern stehen bleiben
    double headerHeight() const;
    double headerWidth() const;
    // Ausschnitt in einem Stück (Import, Dialog «Ausschnitt festlegen»)
    struct Window {
        int firstRow = 0, rowCount = 0, headRows = 1; // rowCount 0 = alle Zeilen
        int firstCol = 0, colCount = 0, headCols = 0; // colCount 0 = alle Spalten
        friend bool operator==(const Window&, const Window&) = default;
    };
    Window window() const;
    void setWindow(const Window& w);
    // wie setWindow die Regeln anwendet (Fenster hinter den Köpfen, ganz = 0), ohne Tabelle
    static Window normalized(Window w, int rows, int columns);
    // Angezeigter Text mit einem Rechner für viele Zellen (Vorschau, Aufbau)
    std::unique_ptr<tablecalc::Calculator> calculator() const;
    QString displayText(tablecalc::Calculator& calc, int row, int column) const { return displayWith(calc, row, column); }
    // Bedingte Formatierung (aus Excel): für die Zellen in range gilt style, wenn formula (für die Zelle oben links
    // geschrieben, Bezüge ohne $ wandern mit) wahr ist
    struct Rule {
        QRect range; // x = Spalte, y = Zeile
        QString formula;
        std::optional<Color> fill;
        std::optional<Color> color;
        bool bold = false;
        friend bool operator==(const Rule&, const Rule&) = default;
    };
    const QList<Rule>& rules() const { return m_rules; }
    void setRules(const QList<Rule>& rules);
    // Tabellendaten mit Formaten, Massen, verbundenen Zellen und Regeln übernehmen (Import, Verknüpfung);
    // scale verkleinert Masse und Schrift (Tabelle breiter als die Seite)
    void applySheet(const sheet::Data& data, double scale = 1.0);
    // Darstellung einer Zelle nach bedingter Formatierung und Zahlenformat
    std::optional<Color> shownFill(int row, int column) const;
    // Inhalt (Zellen, Masse, Schrift, Ausschnitt, Verknüpfung) von einer anderen Tabelle übernehmen bzw. vergleichen
    void copyContentFrom(const TableObject& other);
    // Was edited gegenüber base geändert hat (Zellen, Spaltenbreiten, Zeilenhöhen, Ausschnitt), hier übernehmen,
    // soweit es Platz hat; verbundene Zellen bleiben, wie sie hier sind (Tabellenwerkzeug, wenn sich die Tabelle
    // während der Bearbeitung von aussen ändert)
    void mergeEditsFrom(const TableObject& base, const TableObject& edited);
    bool sameContent(const TableObject& other) const;
    // Verknüpfte Tabellendatei (CSV, Excel, Calc): Änderungen der Datei erscheinen in der Tabelle; leer = keine
    QString link() const { return m_link; }
    // Tabellenblatt der verknüpften Datei (leer = erstes)
    QString linkSheet() const { return m_linkSheet; }
    void setLink(const QString& path, const QString& sheet = {})
    {
        m_link = path;
        m_linkSheet = sheet;
    }
    // Zellen aus Daten übernehmen (Zeilen/Spalten wachsen oder schrumpfen am Ende mit)
    void setData(const QList<QStringList>& rows);
    // Zelle, die (row, column) abdeckt (bei verbundenen Zellen die oben links)
    std::pair<int, int> anchorOf(int row, int column) const;
    bool isCovered(int row, int column) const;
    // Zellrechteck lokal (verbundene Zellen über ihre ganze Fläche); Zelle an einer lokalen
    // Stelle (-1 = keine), immer die Ankerzelle
    QRectF cellRect(int row, int column) const;
    // alle sichtbaren Zellen (verbundene einmal, mit ihrer ganzen Fläche) samt Rechteck, schnell auch bei
    // grossen Tabellen (Positionen fortlaufend statt je Zelle neu gerechnet)
    void forEachShownCell(const std::function<void(int row, int column, const QRectF& rect)>& fn) const;
    std::pair<int, int> cellAt(const QPointF& local) const;

    // Gitterlinien (lokal) und Text je Zelle (lokal, gefärbt)
    QPainterPath gridPath() const;
    QList<TextObject::Piece> textPieces() const;
    // Sichtbare Zellen, deren Text nicht ganz in die Zelle passt (der Rest bleibt verborgen): Zeile, Spalte.
    // Prüfung der Vorlagen-Übersetzungen (ROKA 07.12.2026)
    QList<std::pair<int, int>> overflowingCells() const;
    CharFormat textFormat() const { return m_format; }
    void setTextFormat(const CharFormat& f);

    // --- Tabellenstil, Etiketten und Bildzellen (ROKA 15.12.2026) ---------------------------------------------------
    const Look& look() const { return m_look; }
    void setLook(const Look& look);
    RowRole rowRole(int row) const;
    // Farben des Stils (abgeleitet aus der Akzentfarbe); leer = keine
    std::optional<Color> lookFill(int row, int column) const;
    std::optional<Color> lookTextColor(int row, int column) const;
    bool lookBold(int row, int column) const;
    // Mischfarbe aus dem Akzent: kräftig (Titel), Kopf getönt, Streifen, Summe
    static Color tint(const Color& accent, double towardsWhite);
    // Weiss oder dunkle Schrift auf einer Füllung
    static Color inkOn(const Color& fill);
    // Eigene Schriftgrösse einer Zelle (0 = Schrift der Tabelle)
    void setCellSize(int row, int column, double pt);
    void setCellChip(int row, int column, bool chip);
    // Runde Marken der Etiketten (lokal) mit ihrer Farbe, nur sichtbare Zellen mit Text
    QList<std::pair<QPainterPath, Color>> chipShapes() const;
    void setCellPicture(int row, int column, bool picture);
    void setCellImage(int row, int column, const QString& key);
    // Fläche des Bildes in einer Bildzelle (lokal, ohne Innenabstand)
    QRectF pictureRect(int row, int column) const;
    // Umriss der Tabelle mit den gerundeten Ecken des Stils (lokal)
    QPainterPath outline() const;
    // Bildschlüssel aller Bildzellen (Speichern)
    QStringList imageKeys() const;

    static constexpr double kCellMargin = 1.0; // mm Innenabstand (Vorgabe)
    double cellMargin() const { return m_margin; }
    void setCellMargin(double mm);

    QList<PropertyDescriptor> propertyDescriptors() const override;
    QVariant propertyValue(const QString& id) const override;
    bool setPropertyValue(const QString& id, const QVariant& value) override;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    int index(int row, int column) const { return row * columns() + column; }
    void invalidate() { m_cache.reset(); }
    // Zeilen, Spalten oder verbundene Zellen geändert: Verzeichnis der verbundenen Zellen neu (nicht bei Text)
    void spansChanged()
    {
        m_anchorsDirty = true;
        invalidate();
    }
    // je Zelle der Index der verbundenen Zelle, die sie überdeckt (-1 = keine); nach Änderungen neu
    mutable std::vector<int> m_anchors;
    mutable bool m_anchorsDirty = true;
    void rebuildAnchors() const;
    QRectF spanRect(int row, int column, int rowSpan, int colSpan) const;

    QList<double> m_colWidths;  // mm
    QList<double> m_rowHeights; // mm
    QList<Cell> m_cells;        // zeilenweise
    CharFormat m_format{QStringLiteral("Arial"), 10.0};
    int m_rawRow = -1, m_rawCol = -1;
    QString m_link;
    QString m_linkSheet;
    QList<Rule> m_rules;
    double m_margin = kCellMargin;
    Look m_look;
    // je Zelle beim Aufbau der Textstücke bestimmt: Hintergrund, Schriftfarbe, fett (bedingte Formatierung)
    struct Shown {
        std::optional<Color> fill;
        std::optional<Color> color;
        bool bold = false;
        std::optional<Color> chip; // Etikett: Farbe der Marke (die Zelle selbst hat dann fill)
    };
    Shown baseShown(int row, int column) const;
    mutable QList<std::pair<QPainterPath, Color>> m_chips;
    mutable std::vector<Shown> m_shown;
    Shown computeShown(int row, int column, const tablecalc::Value& value, tablecalc::Calculator& calc) const;
    QString displayWith(tablecalc::Calculator& calc, int row, int column) const;
    tablecalc::Value cellValue(int row, int column) const;
    tablecalc::CachedFn cachedFn() const;
    std::function<QString(int, int)> rawFn() const;
    mutable bool m_hasSpill = true; // irgendwo SORTIEREN (beim Zeichnen bestimmt)
    int m_viewFirst = 0, m_viewCount = 0;
    int m_headRows = 1;
    int m_viewFirstCol = 0, m_viewColCount = 0;
    int m_headCols = 0;
    double shownHeight(int row) const { return rowVisible(row) ? m_rowHeights.value(row) : 0.0; }
    double shownWidth(int column) const { return columnVisible(column) ? m_colWidths.value(column) : 0.0; }
    mutable std::shared_ptr<const QList<TextObject::Piece>> m_cache;
    // gesetzter Text je Zelle: beim nächsten Aufbau wiederverwendet, wenn Text, Format und Rahmen gleich sind
    // (Tippen in einer grossen Tabelle setzt nur die geänderten Zellen neu)
    struct CellLayout {
        bool valid = false;
        QString text;
        CharFormat format;
        QRectF frame;
        int align = 0, valign = 0;
        bool vertical = false;
        double margin = 0;
        QList<TextObject::Piece> pieces;
        bool overflow = false; // Text passt nicht in den Rahmen
        QRectF chip;           // Etikett: Marke relativ zum Textrahmen (leer = keine)
        bool chipped = false;  // als Etikett gesetzt (Text eingerückt)
    };
    mutable QHash<int, CellLayout> m_layouts; // nur gesetzte (sichtbare) Zellen; Stücke relativ zum Textrahmen
};

} // namespace vek
