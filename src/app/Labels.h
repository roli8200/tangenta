#pragma once

#include <algorithm>
#include <functional>
#include <optional>

#include <QList>
#include <QPainterPath>
#include <QPointF>
#include <QRectF>
#include <QSet>
#include <QSizeF>
#include <QString>
#include <QVariantMap>

namespace vek {

class Options;

// Form eines Etiketts
enum class LabelShape { Rectangle = 0, Round = 1, Ellipse = 2, Disc = 3 };

// Etikettenbogen (Dokument > Etikett): Im Etikettenmodus ist eine Seite ein
// Etikett; beim Drucken werden die Seiten auf die Bögen verteilt. Masse in mm.
struct LabelStock {
    QString maker;
    QString name;           // «3474 (70 × 37)»; der Dokumentname ist maker + ' ' + name
    QString description;    // «Adressetiketten»
    QString categories;     // Kurzcodes der Kategorien, durch Leerzeichen getrennt (siehe categoryNames)
    QSizeF sheet{210, 297};
    QSizeF label;           // Rechteck um das Etikett (bei Rund: Durchmesser)
    int columns = 1;
    int rows = 1;
    double left = 0.0;      // Rand links
    double top = 0.0;       // Rand oben
    double hGap = 0.0;      // Abstand zwischen den Spalten
    double vGap = 0.0;      // Abstand zwischen den Zeilen
    LabelShape shape = LabelShape::Rectangle;
    double corner = 0.0;    // Eckenradius (Rechteck)
    double outer = 0.0;     // Aussenradius (CD/DVD; kleiner als das Rechteck = seitlich beschnitten)
    double hole = 0.0;      // Radius des Lochs (CD/DVD)
    QList<QPointF> extra;   // weitere Etiketten ausserhalb des Rasters (Ecken), nach dem Raster nummeriert
    bool custom = false;    // eigenes Etikett des Benutzers

    QString fullName() const { return maker.isEmpty() ? name : maker + QLatin1Char(' ') + name; }
    int gridCount() const { return columns * rows; }
    int perSheet() const { return gridCount() + int(extra.size()); }

    // Lage eines Etiketts (0-basiert, zeilenweise) auf dem Bogen; Zahlen über das Ende hinaus laufen im nächsten Bogen weiter
    QPointF labelOrigin(int index) const
    {
        const int n = std::max(1, perSheet());
        index = ((index % n) + n) % n;
        if (index >= gridCount())
            return extra.value(index - gridCount());
        const int c = index % columns;
        const int r = (index / columns) % rows;
        return {left + c * (label.width() + hGap), top + r * (label.height() + vGap)};
    }
    QRectF labelRect(int index) const { return QRectF(labelOrigin(index), label); }

    // Umriss eines Etiketts, bezogen auf seine linke obere Ecke (mm)
    QPainterPath outline() const;
    // Kurzer Name der Bogengrösse («A4», «Letter», «210 × 297 mm»)
    QString sheetText() const;
    // «63,5 × 38,1 mm · 3 × 7 = 21 je Bogen · A4»
    QString summary() const;
    // Eintrag im Baum: «L7160 – 63,5 × 38,1 mm, 21 je Bogen»
    QString treeText() const;
    // Etiketten über den Bogenrand oder übereinander: leer = in Ordnung, sonst deutscher Hinweis
    QString problem() const;
    // Gleiche Geometrie (für den Vergleich mit gespeicherten Optionen)
    bool sameGeometry(const LabelStock& o) const;
};

// Katalog der Bögen: die gLabels-Vorlagen (resources/labels/labels.json, MIT-Lizenz) mit den 15 früheren Bögen
// als Rückfall; einmal geladen und zwischengespeichert
const QList<LabelStock>& labelStocks();
// Bogen eines gespeicherten Dokumentnamens («Avery Zweckform 3474 (70 × 37)»), auch eigene; Rückfall: frühere Namen
std::optional<LabelStock> findLabelStock(const QString& fullName);
// Hersteller-Anzeige für eigene Etiketten
QString customLabelMaker();

// Eigene Etiketten: global in den Einstellungen
QList<LabelStock> customLabelStocks();
void saveCustomLabelStock(const LabelStock& stock);   // gleicher Name wird ersetzt
void removeCustomLabelStock(const QString& name);

// Suche in Hersteller, Nummer, Beschreibung, Form und Grösse («L7160», «70 x 37», «rund», «CD»); leer = alles
bool labelMatchesQuery(const LabelStock& stock, const QString& query);

// Bogen aus den Dokument-Optionen (doc/label/*) lesen und schreiben; Bogengrösse alter Dokumente über den Namen, sonst A4
LabelStock labelStockFromOptions(const Options& options);
// Dasselbe aus beliebigen Werten (z. B. den noch nicht übernommenen Eingaben des Optionsfensters)
LabelStock labelStockFromValues(const std::function<QVariant(const QString&)>& value);
// Alle Etikett-Optionen (ohne doc/label/labels und «Beim Drucken») für Options::apply; der Name ist der Dokumentname
QVariantMap labelStockToOptions(const LabelStock& stock);
// Beim Drucken: «Beginnen bei Etikett Nr.», Füllen, «n-mal», Ränder
struct LabelPrintSettings {
    int start = 1;       // erster benutzter Platz (1-basiert)
    int fill = 0;        // 0 jede Seite ein Etikett, 1 jede Seite füllt den Bogen, 2 jede Seite n-mal
    int repeat = 1;      // n für fill == 2
    bool marks = false;  // Etikettenränder mitdrucken
    QSet<int> used;      // schon benutzte Plätze des ersten Bogens (0-basiert; «Einfach»: Klick im Bogen)
};
LabelPrintSettings labelPrintSettingsFromOptions(const Options& options);
// Schon benutzte Plätze (doc/label/used, 1-basiert im Text) als 0-basierte Menge und zurück
QSet<int> labelUsedSlots(const Options& options);
QString labelUsedSlotsText(const QSet<int>& used);
// Eine Zahl wie im Namen: «63,5», «70»
QString labelNumber(double value, int decimals = 2);

} // namespace vek
