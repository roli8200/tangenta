#pragma once

#include <QList>
#include <QSize>
#include <QString>

namespace vek {

class Document;
class ImageObject;

// Bilder eines Dokuments auf Druckauflösung bringen (ROKA 16.12.2026, Vorlagen für Release 0.95: KI-Fotos mit
// 1024–3072 Pixeln lagen weit über dem, was der Druck braucht, und machten das Setup rund 1 GB gross).
//
// Massgebend ist die grösste Platzierung: über alle Bildobjekte mit demselben Bild im Pool die kleinste wirksame
// Auflösung (effectiveDpi). Liegt sie über tolerance × dpi, wird das Bild weich auf dpi heruntergerechnet. Deckende
// Fotos werden JPEG (der Pool und das Dateiformat speichern JPEG unverändert), Bilder mit Transparenz bleiben PNG,
// stark komprimiert. Unberührt bleiben kleine Bilder (Symbole), Bilder mit Verzerrung oder Bildeffekten und alle,
// die das Dokument noch anders verwendet (Muster, 3D, Tabellen, Klone, platzierte Seiten …).
namespace imageshrink {

// Wirksame Auflösung eines Bildobjekts in dpi (die kleinere Richtung), 0 = unbekannt. Auch die Druckprüfung
// («Bild unter 300 dpi») rechnet damit.
double effectiveDpi(const ImageObject& image);

struct Settings {
    double dpi = 300.0;      // Zielauflösung
    double tolerance = 1.2;  // erst darüber verkleinern
    int jpegQuality = 90;
    int minSide = 256;       // Bilder mit kürzerer längster Seite (Symbole) bleiben, wie sie sind
};

struct Entry {
    QString oldKey, newKey;      // newKey leer: unverändert
    QSize oldPixels, newPixels;
    double dpi = 0.0;            // kleinste wirksame Auflösung vorher
    double newDpi = 0.0;         // und nachher
    qint64 oldBytes = 0, newBytes = 0;
    QString oldFormat, newFormat; // "png", "jpg" …
    int uses = 0;                // Bildobjekte mit diesem Bild
    // "resampled" (verkleinert), "converted" (PNG-Foto als JPEG), "recompressed" (PNG stärker gepackt),
    // sonst unverändert: "fine", "small", "other-use", "distorted", "effects", "format", "no-gain"
    QString action;
};

// Ersetzt die Bilder in den Bildobjekten (ohne Rückgängig-Schritt) und gibt je Bild im Pool einen Eintrag zurück
QList<Entry> shrink(Document& doc, const Settings& settings = {});

} // namespace imageshrink

} // namespace vek
