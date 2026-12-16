#pragma once

#include <QColor>
#include <QList>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>
#include <optional>

namespace vek::tablecalc {

// Zahlen in Tabellen folgen der Region des Systems (QLocale(): Windows-Regionseinstellungen, ROKA 16.12.2026), wie die
// Währung: Dezimal- und Tausendertrennzeichen, Abstand vor %, Stelle des Währungszeichens. de-CH bleibt «1’234.50»
// (typografischer Apostroph statt Qts geradem). Gespeichert wird der eingegebene Text; angezeigt wird jedes Mal neu.

// Tabelle als kleine Tabellenkalkulation (ROKA 28.11.): Zellen mit «=» am Anfang sind Formeln.
//  - Zahlen (12.5, 12,5, 1'234.50, 15%), Zellbezüge (A1, $B$2), Bereiche (A1:C3); in der Formel ist der Punkt immer
//    Dezimalzeichen, das Komma nur ausserhalb von Funktionsargumenten oder wenn «;» die Argumente trennt (unabhängig
//    von der Region)
//  - + - * / ^, Klammern, Vorzeichen
//  - SUMME/SUM, MITTELWERT/AVERAGE, MIN, MAX, ANZAHL/COUNT, ANZAHL2/COUNTA, PRODUKT/PRODUCT,
//    RUNDEN/ROUND, ABS, WURZEL/SQRT, GANZZAHL/INT; Trennzeichen ; oder ,
//  - Fehler wie in Excel: #DIV/0!, #BEZUG!, #WERT!, #NAME?, #ZIRKEL!, #FEHLER!

// Spaltenname: 0 -> A, 25 -> Z, 26 -> AA
QString columnName(int column);
// A1-Schreibweise einer Zelle bzw. eines Bereichs (eine Zelle: nur «A1»)
QString cellName(int row, int column);
QString rangeName(int row0, int col0, int row1, int col1);
// «B12» / «$B$12» -> Zeile 11, Spalte 1
bool parseCellName(const QString& name, int* row, int* column);

// Zahl aus einem Zelltext (Eingabe, Einfügen aus Excel/Calc, Kriterien); leer = keine Zahl. Regel:
//  - Apostroph (’ ') und Leerräume trennen nur Tausender und fallen weg, «%» am Ende teilt durch 100;
//  - zuerst die Schreibweise der Region: de-DE «1.234,5» und «2,5», en-US «1,234.5»; Tausendertrennzeichen nur in
//    gültigen Dreiergruppen und nicht nach einer führenden Null («0.125» ist auch in Deutschland 0.125);
//  - sonst Punkt oder Komma als Dezimalzeichen (C-Format, Dezimalkomma): stehen beide, ist das hintere das
//    Dezimalzeichen; mehrere Kommas trennen Tausender. So bleibt «2.5» in Deutschland 2.5 und «12,5» in den USA 12.5.
//  Mehrdeutig ist nur «1.234» bzw. «1,234»: dort gilt die Region (de-DE 1234, de-CH 1.234; en-US 1234, de-DE 1.234).
std::optional<double> parseNumber(const QString& text);
// Ergebnis für die Anzeige (ohne unnötige Nullen, ohne Tausendertrennung) in der Schreibweise der Region
QString formatNumber(double value);
// Zahl als Zelltext, den parseNumber in dieser Region genau so zurückliest (Import aus Excel/Calc): C-Format, nur wo
// die Region es als Tausender läse («1.234» in Deutschland) mit einer Null mehr («1.2340»)
QString numberText(double value);
// Zeit «8:45», «-2:09», «299:55», «7:35:20» -> Tage (wie Excel: 1 = 24 Stunden); leer = keine Zeit
std::optional<double> parseTime(const QString& text);
// Tage -> «h:mm» (Stunden auch über 24, Minus bei negativen Zeiten)
QString formatTime(double days);
// Zahl oder Zeit (für die automatische Ausrichtung: rechtsbündig)
bool looksNumeric(const QString& text);

// Datum «28.11.2026», «28.11.26», «2026-11-28» -> Tage seit 30.12.1899 (wie Excel); leer = kein Datum
std::optional<double> parseDate(const QString& text);

// Wert einer Zelle nach dem Auswerten
struct Value {
    enum class Kind { Empty, Number, Text, Error } kind = Kind::Empty;
    double number = 0;
    bool time = false; // Zeit (Tage), Anzeige h:mm
    bool date = false; // Datum (Tage seit 30.12.1899)
    QString text;      // Text oder Fehler
};
Value evaluate(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column);

// Zahlenformat wie in Excel (Code in der Zelle gespeichert):
//  ""            Standard
//  "n:D:T"       Zahl mit D Nachkommastellen, T = 1 mit Tausendertrennzeichen
//  "p:D"         Prozent (Abstand vor % nach der Sprache der Region: Deutsch «15 %», Englisch «15%»)
//  "c:D:SYM"     Währung (CHF, EUR, USD); die Währung der Region steht, wo Windows sie hinsetzt («2.000,00 €»,
//                «$2,000.00»), eine fremde wie bisher: «CHF 1’234.50», «1’234.50 €», «$1’234.50»
//  "t:hm"/"t:hms" Uhrzeit
//  "d:dmy"/"d:dmyy"/"d:long"/"d:wd" Datum (28.11.2026 / 28.11.26 / 28. November 2026 / Samstag, 28.11.2026)
//  "x"           Text (Eingabe bleibt, wie sie ist)
//  "xl:CODE"     Excel-Zahlenformat aus einer importierten Datei (Abschnitte, Farben, [h]:mm, Datumsmuster …)
QString formatValue(const Value& value, const QString& format);
// Farbe, die das Zahlenformat für diesen Wert vorgibt ([RED], [BLUE] …), sonst leer
std::optional<QColor> formatColor(const Value& value, const QString& format);
QString formatExcel(const Value& value, const QString& code, std::optional<QColor>* color = nullptr);

// Gespeichertes Ergebnis einer Formel aus Excel/Calc (Rückfall, wenn TANGENTA die Formel nicht rechnen kann)
using CachedFn = std::function<std::optional<QString>(int, int)>;
Value evaluate(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column, const CachedFn& cached);
QString display(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column, const CachedFn& cached);
// Formel (ohne «=») im Zusammenhang der Tabelle auswerten (bedingte Formate)
Value evaluateFormula(const std::function<QString(int, int)>& raw, int rows, int columns, const QString& formula, const CachedFn& cached = {});
// Relative Bezüge (ohne $) um Zeilen/Spalten verschieben (bedingte Formate gelten für einen Bereich)
QString shiftFormula(const QString& formula, int rows, int columns);

// Rechnet viele Zellen derselben Tabelle mit gemeinsamen Zwischenergebnissen (eine Tabelle aufbauen: jede
// Formel nur einmal statt je Zelle neu); gilt, solange sich die Tabelle nicht ändert
class Calculator {
public:
    Calculator(std::function<QString(int, int)> raw, int rows, int columns, CachedFn cached = {});
    ~Calculator();
    Calculator(const Calculator&) = delete;
    Calculator& operator=(const Calculator&) = delete;
    Value value(int row, int column);
    QString display(int row, int column);  // wie display()
    Value formula(const QString& formula); // Formel ohne Zelle (bedingte Formate)

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

// Anzeige der Zelle (row, column): Formel ausgewertet, sonst der Text. raw liefert den Zelltext.
QString display(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column);

} // namespace vek::tablecalc
