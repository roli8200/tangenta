#pragma once

#include <QByteArray>
#include <QColor>
#include <QImage>
#include <QJsonObject>
#include <QList>
#include <QPointF>
#include <QPolygonF>
#include <QSize>
#include <QString>

namespace vek::mockup {

// Mockups (ROKA 15.12.2026): ein Foto mit einer oder mehreren markierten Flächen (Flyer in Händen, Plakat an der Wand,
// Bildschirm eines Laptops, Etikett eines Bechers …). Das Design wird perspektivisch in jede Fläche gelegt und mit dem
// Licht des Fotos verrechnet (Schattierung multipliziert, Lichter bleiben), Finger und Klebestreifen vor der Fläche
// bleiben davor (Maske).
//
// Die Fotos (mit der Bild-KI erzeugt, siehe tools/mockups) liegen nicht im Programm, sondern in der Datei mockups.tgm
// neben dem Programm (Windows), unter share/tangenta/mockups (Linux) bzw. Resources/mockups (macOS); geladen wird nur,
// was gebraucht wird. Fehlt die Datei, zeigt das Register einen Hinweis, eingefügte Mockups bleiben gültig (Foto und
// Maske stehen im Dokument).

// Eine Fläche im Foto (Bildpunkte des vollen Fotos)
struct Surface {
    enum class Kind {
        Flat,     // Papier, Stoff, Karton: Design × Licht des Fotos
        Screen,   // Bildschirm: leuchtet selbst, das Licht des Fotos wirkt nur schwach
        Cylinder, // Becher, Flasche, Dose: senkrechte Streifen auf dem Zylinder, Bogen oben und unten
    };
    Kind kind = Kind::Flat;
    QPolygonF quad;      // oben links, oben rechts, unten rechts, unten links (oben = oben im Design)
    QPointF topMid;      // Zylinder: Mitte der oberen bzw. unteren Kante (Bogen)
    QPointF bottomMid;
    double arc = 0.75;   // Zylinder: sichtbarer Teil des halben Umfangs (1 = von Rand zu Rand)
    double aspect = 1.0; // Seitenverhältnis (Breite/Höhe) der echten Fläche
    QColor tint = QColor(255, 255, 255); // Farbe des Lichts (leichter Farbstich der Szene)

    QJsonObject toJson() const;
    static Surface fromJson(const QJsonObject& json);
    bool operator==(const Surface& other) const;
};

// Ein Foto der Bibliothek
struct Entry {
    QString id;      // Kennung ohne «mockup-» («print-flyer-hands»)
    QString section; // print, devices, apparel, packaging, wall
    QSize size;      // Bildpunkte des Fotos
    QList<Surface> surfaces;
    qint64 photoOffset = 0, photoLength = 0; // JPEG in der Datei
    qint64 maskOffset = 0, maskLength = 0;   // PNG (Graustufen, gleiche Grösse)
};

// --- Bibliothek (Datei mockups.tgm) ---------------------------------------------------------------------------------
// Pfad der gefundenen Datei, leer = keine. Gesucht: TANGENTA_MOCKUPS (Datei), <Programm>/mockups,
// <Programm>/../share/tangenta/mockups, <Programm>/../Resources/mockups, der Quellbaum (Entwicklung)
QString packPath();
// Für Tests: andere Datei bzw. "" = keine (nullptr-artig: setPackPath(QString()) setzt die Suche zurück)
void setPackPath(const QString& path, bool searchWhenEmpty = true);
bool available();
const QList<Entry>& entries();
const Entry* find(const QString& id);
QStringList sections(); // print, devices, apparel, packaging, wall
// Dateiinhalt von Foto und Maske (leer = fehlt)
QByteArray photoData(const QString& id);
QByteArray maskData(const QString& id);
// Dekodiert; maxSide > 0: verkleinert (JPEG dekodiert dann gleich kleiner)
QImage photo(const QString& id, int maxSide = 0);
QImage mask(const QString& id, int maxSide = 0);

// Datei schreiben (Werkzeug und Tests): Einträge mit Foto- und Maskendaten
struct PackItem {
    QString id;
    QString section;
    QSize size;
    QList<Surface> surfaces;
    QByteArray photo;
    QByteArray mask;
};
bool writePack(const QString& path, const QList<PackItem>& items, QString* error = nullptr);

// --- Zusammensetzen ------------------------------------------------------------------------------------------------
// Foto mit den Designs in den Flächen. photo und mask haben dieselbe Grösse (beliebig verkleinert, scale = Breite /
// Breite des vollen Fotos), designs[i] gehört zu surfaces[i] (deckend; fehlt eines, bleibt die Fläche leer: weisses
// Papier im Licht des Fotos). Ergebnis: ARGB32 vormultipliziert, deckend.
QImage compose(const QImage& photo, const QImage& mask, const QList<Surface>& surfaces, const QList<QImage>& designs, double scale);
// Breite und Höhe (Bildpunkte), in der ein Design für die Fläche gerechnet werden sollte, damit es im Foto der Grösse
// scale scharf ist (höchstens maxSide)
QSize designSize(const Surface& surface, double scale, int maxSide = 2400);
// Zylinder: Stelle u (0..1 über die Abwicklung) zur sichtbaren Stelle s (0..1 über die Breite im Bild)
double cylinderU(double s, double arc);

} // namespace vek::mockup
