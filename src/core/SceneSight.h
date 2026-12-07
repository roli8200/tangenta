#pragma once

#include <QImage>

namespace vek::sight {

// Wie ein Maler ein Foto ansieht, bevor er zeichnet (ROKA 01.12.: «der Algorithmus soll das Bild sehen können»):
// Was liegt vorne, was weit weg? Was ist das Motiv? Wo passiert etwas? Daraus folgt, was ausgeführt und was nur
// angedeutet wird – wie Monet die Kräne im Nebel von Le Havre nur andeutet, die Boote vorne aber setzt.
//
//  - Nähe: Tiefenmodell «Depth Anything V2» (falls geladen), sonst geschätzt (oben/dunstig/unscharf = fern)
//  - Motiv: Freistellmodell BiRefNet (falls geladen und erwünscht), sonst leer
//  - Wichtigkeit: Nähe, Motiv und wo im Bild etwas geschieht (Kontrast, Kanten) zusammen, 0..1
//
// Alles als Graustufenbild (Format_Grayscale8) in einer Rechengrösse (lange Seite höchstens 768), 255 = nah bzw.
// wichtig. Das Ergebnis wird je Bildinhalt gemerkt: Vorschau und volles Bild, jede Reglerstellung, rechnen es nur einmal.
struct View {
    QImage nearness;   // 255 = ganz nah
    QImage subject;    // 255 = Motiv; leer ohne Freistellmodell
    QImage importance; // 255 = ausführen, 0 = nur andeuten
    bool depthFromModel = false;
    bool subjectFromModel = false;
};

View look(const QImage& image, bool withSubject = true);
// Merkspeicher leeren (Tests)
void forget();

} // namespace vek::sight
