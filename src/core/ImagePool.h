#pragma once

#include <QByteArray>
#include <QImage>
#include <QRect>
#include <QSize>
#include <QString>
#include <QStringList>

namespace vek::imagepool {

// Bilddaten aller Dokumente dieser Sitzung, Schlüssel = SHA-1 der Datei.
//
// Bildobjekte speichern nur den Schlüssel. Dadurch bleiben Undo-Schritte und Kopien klein,
// und ein bearbeitetes Bild (Bildanpassung) ist einfach ein neuer Eintrag: Rückgängig
// schaltet nur den Schlüssel zurück. Einträge werden während der Sitzung nie gelöscht.
//
// Speicher (ROKA 27.11.: über 2 GB mit einer Seite und einem Foto, jeder Bildeffekt +400 MB):
// Dauerhaft gehalten wird nur die Datei. Dekodierte Bilder sind ein begrenzter Zwischenspeicher,
// länger nicht gebrauchte werden verworfen und bei Bedarf neu gelesen; Dateien länger nicht
// gebrauchter Einträge (alte Rückgängig-Stände) wandern in einen Ordner der Sitzung auf der
// Platte. Deckende 8-Bit-Bilder liegen nur einmal im Speicher (Bild und Anzeige teilen sich ihn).
// Am Bildschirm genügt die Auflösung, in der das Bild zu sehen ist (ROKA 27.11.): die Anzeige gibt es
// in Halbierungsstufen; das volle Bild wird nur gehalten, solange es gebraucht wird (Effekte, nahes Zoomen).
// Grosse Stufen gibt es in Kacheln wie bei Online-Karten: nur die sichtbaren werden geladen. Stufen und
// Kacheln liegen zusätzlich in einem Zwischenspeicher auf der Platte (nach Inhalt benannt, gilt über
// Sitzungen hinweg), so kommt eine Seite beim Zurückblättern ohne neues Dekodieren.

// Datei unverändert aufnehmen (JPEG bleibt JPEG, NEF bleibt NEF); leer, wenn sie kein
// lesbares Bild ist. Kamera-Rohdaten werden mit LibRaw in 16 Bit entwickelt.
// decodeNow = false (Dokument öffnen): bei JPEG, PNG & Co. nur Grösse und Format lesen, dekodiert
// wird erst beim ersten Gebrauch (ROKA 27.11.: Kalender mit 52 Seiten und je einem grossen Foto).
QString add(const QByteArray& encoded, bool decodeNow = true);
// Endungen, die sich importieren lassen (Qt-Bildformate und Kamera-Rohdaten)
QStringList importSuffixes();
// Bearbeitetes Bild aufnehmen (als PNG). Hat das Bild mehr als 8 Bit je Kanal und erlaubt
// maxBits das, als 16-Bit-PNG; sonst 8 Bit (ein Effekt auf einem JPEG bleibt so 8 Bit wie die
// Quelle: maxBits = sourceBits der Quelle).
QString addImage(const QImage& image, int maxBits = 16);
bool contains(const QString& key);
// Dekodiertes Bild in voller Genauigkeit: 16 Bit je Kanal (RGBA64, nicht vormultipliziert),
// auch wenn die Datei nur 8 Bit hat; null bei unbekanntem Schlüssel. Bei 8-Bit-Quellen eine
// Kopie nur für den Aufrufer (für Effekte und Dialoge, nicht fürs Zeichnen).
QImage image(const QString& key);
// Pixelgrösse und Auflösung, ohne das Bild zu dekodieren
QSize size(const QString& key);
int dotsPerMeterX(const QString& key);
// Fürs Zeichnen am Bildschirm: 8 Bit vormultipliziert, zwischengespeichert.
// Feinere Abstufungen werden gerastert (geordnetes Dithering), damit Verläufe aus 12- und
// 14-Bit-Fotos auf 8-Bit-Bildschirmen keine Stufen zeigen; 8-Bit-Quellen bleiben exakt.
QImage displayImage(const QString& key);
// Dasselbe, aber nur so gross wie nötig: die kleinste Halbierungsstufe, die in beiden Richtungen
// mindestens needed Bildpunkte hat (needed = Grösse am Bildschirm in Gerätepixeln)
QImage displayImage(const QString& key, const QSize& needed);
// Halbierungsstufe für die gezeigte Grösse (0 = volles Bild) und die Grösse dieser Stufe
int levelFor(const QString& key, const QSize& needed);
QSize levelSize(const QString& key, int level);
// Stufen mit einer Seite über kTiledSide zeichnet die Zeichenfläche in Kacheln zu kTileSide
constexpr int kTiledSide = 2048;
constexpr int kTileSide = 512;
// Kachel (column, row) einer Stufe: area = ihre Bildpunkte in der Stufe; image enthält ringsum einen
// Bildpunkt mehr (Nachbarn, damit beim weichen Vergrössern keine Nähte entstehen), source = area in image
struct Tile {
    QImage image;
    QRect area;
    QRect source;
};
Tile tile(const QString& key, int level, int column, int row);
// 16 Bit je Kanal -> 8 Bit mit geordnetem Dithering (siehe displayImage)
QImage ditherTo8Bit(const QImage& image);
// Bits je Kanal der Quelle (8, 16, …)
int sourceBits(const QString& key);
QByteArray encoded(const QString& key);
// Dateiendung passend zum Inhalt ("png", "jpg", …)
QString suffix(const QString& key);

// Für Tests: Grenzen des Zwischenspeichers (Bytes dekodiert, Bytes Dateien im Speicher,
// Schonfrist seit dem letzten Gebrauch in ms, ungebrauchtes volles Bild verwerfen nach ms);
// negative Werte = Vorgabe; decodedBytes 0 leert auch die Kacheln im Speicher
void setLimits(qint64 decodedBytes, qint64 encodedBytes, int graceMs, int fullIdleMs = -1);
struct Stats {
    qint64 decodedBytes = 0; // dekodierte Bilder im Speicher
    qint64 encodedBytes = 0; // Dateien im Speicher
    int entries = 0;
    int spilled = 0;         // Dateien auf der Platte
    qint64 tileBytes = 0;    // Kacheln im Speicher
    int decodes = 0;         // so oft wurde ein Bild dekodiert (seit Start)
    int diskHits = 0;        // so oft kam eine Stufe oder Kachel aus dem Zwischenspeicher auf der Platte
};
Stats stats();

} // namespace vek::imagepool
