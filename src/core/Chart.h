#pragma once

#include "Color.h"

#include <QList>
#include <QLocale>
#include <QPainterPath>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QStringList>

#include <cmath>
#include <limits>
#include <optional>
#include <utility>

namespace vek::chart {

// Diagramme (ROKA 15.12.2026): Arten, Daten und die reinen Rechenschritte (Achsenteilung, Stapel, Zahlen, Kreiswinkel,
// Tabellen lesen). Ohne Oberfläche; ChartObject zeichnet damit.

enum class Kind { Column, Bar, Line, Area, Pie, Donut, Progress };
constexpr int kKindCount = 7;
QString kindId(Kind kind); // «column», «bar», «line», «area», «pie», «donut», «progress»
Kind kindFromId(const QString& id);
QString kindLabel(Kind kind); // übersetzt: «Säulen», «Balken» …
// Kartesisch: Werte- und Kategorienachse (Säulen, Balken, Linie, Fläche)
bool isCartesian(Kind kind);
// «Gestapelt» möglich (Säulen, Balken, Fläche)
bool canStack(Kind kind);

// Grenzen der Datentabelle
constexpr int kMaxCategories = 100;
constexpr int kMaxSeries = 12;

inline double empty() { return std::numeric_limits<double>::quiet_NaN(); }
inline bool isEmpty(double v) { return std::isnan(v); }

struct Series {
    QString name;
    QList<double> values; // je Kategorie, NaN = leer
    friend bool operator==(const Series& a, const Series& b);
};

struct Data {
    QStringList categories;
    QList<Series> series;
    int categoryCount() const { return int(categories.size()); }
    int seriesCount() const { return int(series.size()); }
    double value(int series, int category) const;
    // Gleich viele Werte je Reihe wie Kategorien, höchstens kMaxCategories × kMaxSeries
    void normalize();
    bool hasValues() const;
    friend bool operator==(const Data& a, const Data& b);
};

// --- Achsenteilung ---------------------------------------------------------------------------------------------------

// «Schöne» Zahl in der Nähe von x (1, 2, 2,5, 5, 10 × 10^n); round: runden statt aufrunden
double niceNumber(double x, bool round);

struct Ticks {
    double min = 0.0;
    double max = 1.0;
    double step = 0.2;
    QList<double> values; // min, min + step, …, max
    int decimals = 0;     // Nachkommastellen, die die Schrittweite braucht
};
// Achse über [lo, hi] mit etwa target Teilstrichen; includeZero: die Null liegt immer auf der Achse
Ticks niceTicks(double lo, double hi, int target = 5, bool includeZero = true);

// --- Stapel ----------------------------------------------------------------------------------------------------------

// Summe der positiven bzw. negativen Werte je Kategorie (leere Zellen zählen nicht)
QList<double> stackTotals(const Data& data, bool positive);
// Untergrenze und Obergrenze jedes Stapelteils: [Reihe][Kategorie] = (von, bis); positive Werte wachsen von 0 nach oben,
// negative nach unten
QList<QList<std::pair<double, double>>> stackRanges(const Data& data);
// Wertebereich der Achse: gestapelt über die Summen, sonst über alle Werte
std::pair<double, double> valueRange(const Data& data, bool stacked);
// 100 % gestapelt (ROKA 15.12.2026): je Kategorie die Anteile in Prozent (Summe der Beträge = 100, Vorzeichen bleibt);
// leere Zellen bleiben leer, eine Kategorie ohne Werte bleibt 0
Data percentData(const Data& data);

// --- Zahlen ----------------------------------------------------------------------------------------------------------

// Einheit vor der Zahl (CHF, Fr., USD, $, £) bzw. dahinter (%, €, kg …)
bool unitBefore(const QString& unit);
// Zahl im Format der Sprache (Deutsch: Komma), decimals < 0 = so viele wie nötig (höchstens 2); Tausender erst ab
// 10 000 getrennt; mit Einheit
QString formatNumber(double value, const QLocale& locale, int decimals = -1, const QString& unit = QString());
// Kurz für grosse Achsenwerte: «12 Tsd.», «1,5 Mio.» (ab 10 000)
QString formatCompact(double value, const QLocale& locale, const QString& unit = QString());
// Zahl aus einem Zelltext: Komma oder Punkt als Dezimalzeichen (das letzte von beiden), Tausendertrenner (Punkt, Komma,
// Apostroph, Leerzeichen), Einheiten und Prozentzeichen werden übergangen; leer bzw. keine Zahl = nullopt
std::optional<double> parseNumber(const QString& text, const QLocale& locale);

// --- Kreis -----------------------------------------------------------------------------------------------------------

// Je Wert (start, sweep) in Grad im Uhrzeigersinn ab 12 Uhr plus startAngle; negative und leere Werte zählen 0
QList<std::pair<double, double>> pieAngles(const QList<double>& values, double startAngle = 0.0);
// Anteile in Prozent (Summe der positiven Werte = 100)
QList<double> pieShares(const QList<double>& values);
// Teilkreis (Halbring, Tacho): Winkel wie pieAngles, aber über sweep Grad statt 360
QList<std::pair<double, double>> pieAngles(const QList<double>& values, double startAngle, double sweep);
// Rechteck um einen Kreisbogen auf dem Einheitskreis (Mitte 0,0; y nach unten) von start über sweep Grad im Uhrzeigersinn
// ab 12 Uhr; inner = Innenradius (0: samt Mittelpunkt, wie beim Kreisstück)
QRectF arcBounds(double start, double sweep, double inner);

// --- Linien ----------------------------------------------------------------------------------------------------------

// Glatte Kurve durch die Punkte (monoton kubisch nach Fritsch–Carlson: kein Überschwingen zwischen den Punkten);
// x muss steigen
QPainterPath smoothPath(const QList<QPointF>& points);

// --- Tabellen --------------------------------------------------------------------------------------------------------

// Aus Tabellenzeilen (Zwischenablage, CSV, Excel): erste Zeile = Reihennamen, erste Spalte = Kategorien, sofern sie
// keine Zahlen enthalten; fehlt eine Kopfzeile, heissen die Reihen «Reihe 1» …, fehlt die Kopfspalte, die Kategorien
// «1», «2» …
Data fromRows(const QList<QStringList>& rows, const QLocale& locale);
// Für das Datengitter und die Zwischenablage: Kopfzeile ("", Reihennamen), dann je Kategorie Name und Werte
QList<QStringList> toRows(const Data& data, const QLocale& locale);

// Beispieldaten je Art (übersetzbar): Quartale «Q1» … «Q4» mit zwei Reihen «2025», «2026»; Kreis und Ring Anteile,
// Fortschritt ein Wert von 100
Data sampleData(Kind kind);

// --- Farben ----------------------------------------------------------------------------------------------------------

struct Scheme {
    QString id;
    QString label; // übersetzt
    QList<Color> colors;
};
// Mitgelieferte Farbreihen; die erste («Standard») ist auf Farbfehlsichtigkeit geprüft
QList<Scheme> schemes();
QList<Color> defaultColors();
// Mischung a → b (t = 0: a, 1: b)
Color mix(const Color& a, const Color& b, double t);
// Relative Helligkeit (WCAG, 0 … 1)
double luminance(const Color& c);
// Reihenfarben aus vorhandenen Farben (CI, Dokumentpalette): fast Weisse und Graue fallen weg, solange genug farbige da
// sind; fehlen Farben, folgen hellere Stufen derselben (foreign = false) bzw. die Standardfarben
QList<Color> seriesColorsFrom(const QList<Color>& source, bool foreign, int wanted = 6);

} // namespace vek::chart
