#pragma once

#include <QColor>
#include <QHash>
#include <QList>
#include <QRect>
#include <QString>
#include <QStringList>

#include <array>
#include <optional>

namespace vek::sheet {

// Tabellendaten aus CSV/TSV/TXT, Excel (.xlsx) und LibreOffice/OpenOffice Calc (.ods) lesen (ROKA 28.11.):
// je Zeile die Zelltexte; Formeln als «=…» in der Schreibweise der TANGENTA-Tabelle (SUM(A1:A3) bzw. SUMME),
// sonst der Wert. Leere Zeilen und Spalten am Ende fallen weg. Nur das erste Blatt.
// Aussehen einer Zelle aus Excel (Calc: nur verbundene Zellen und Werte)
struct CellStyle {
    bool bold = false;
    std::optional<QColor> color;
    std::optional<QColor> fill;
    int align = 0, valign = 0, rotate = 0; // wie TableObject::Cell
    std::array<int, 4> borders{0, 0, 0, 0};
    QString numberFormat; // «xl:…»
    double size = 0;      // pt
    bool wrap = false;    // Excel: Zeilenumbruch eingeschaltet
};

// Bedingte Formatierung (Excel: Regel mit Formel für einen Bereich, Formel gilt für die Zelle oben links)
struct ConditionalRule {
    QRect range; // x = Spalte, y = Zeile
    QString formula;
    CellStyle style; // nur fill, color, bold
};

struct Data {
    QList<QStringList> rows;
    QHash<quint64, QString> cached;  // gespeichertes Ergebnis zu Formeln, Schlüssel key(row, col)
    QHash<quint64, CellStyle> styles;
    QList<double> columnWidths;      // mm, leer = nicht bekannt
    QList<double> rowHeights;        // mm
    QList<QRect> merges;             // x = Spalte, y = Zeile
    QList<ConditionalRule> rules;
    QString fontFamily;
    double fontSize = 0;             // pt
    int frozenRows = 0, frozenCols = 0; // Excel «Fenster fixieren»
    QString error; // gesetzt: nicht lesbar
    QString delimiter; // nur CSV: erkanntes Trennzeichen («;», «,» oder Tabulator «	»)
    QString encoding;  // nur CSV: erkannter Zeichensatz («UTF-8» oder «Windows-1252»)
    int columns() const;
    static quint64 key(int row, int col) { return (quint64(quint32(row)) << 32) | quint32(col); }
};

QStringList suffixes(); // csv, tsv, txt, xlsx, ods
bool isSpreadsheet(const QString& path);
// Namen der Tabellenblätter (Excel, Calc; CSV: keine)
QStringList sheetNames(const QString& path);
QStringList xlsxSheetNames(const QByteArray& bytes);
QStringList odsSheetNames(const QByteArray& bytes);
// sheet leer = erstes Blatt
Data read(const QString& path, const QString& sheet = {});
Data readCsv(const QByteArray& bytes);
// Fehlende Masse (CSV, Zwischenablage): Spaltenbreite nach dem längsten Text (10 pt: rund 2 mm je Zeichen), Zeilen 7 mm
void completeMeasures(Data& d);
// Text aus der Zwischenablage (Excel, Calc): immer Tabulator als Trennzeichen
Data readTsv(const QString& text);
// Zellen mit Trennzeichen sep (Anführungszeichen wie in CSV) an d.rows anhängen
void parseDelimited(const QString& text, QChar sep, Data& d);
Data readXlsx(const QByteArray& bytes, const QString& sheet = {});
Data readOds(const QByteArray& bytes, const QString& sheet = {});

} // namespace vek::sheet
