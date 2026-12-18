#pragma once

#include <QDate>
#include <QPixmap>
#include <QRectF>

class QLabel;
class QPainter;
class QWidget;

namespace vek::season {

// Jahreszeitlicher Schmuck am Zeichen (ROKA 18.12.2026), wie VLC im Dezember: Weihnachtsmütze vom 1. Dezember bis
// 6. Januar (lokales Datum). VEK_SEASON=christmas|none erzwingt sie bzw. schaltet sie ab (Tests, Bildschirmfotos).
enum class Season { None, Christmas };
Season forDate(const QDate& date);
// VEK_SEASON, sonst das heutige Datum
Season current();

// Kleinste Kantenlänge (Punkte), auf der die Mütze noch sitzt; darunter (Fenstersymbol, kleine Knöpfe) bleibt das
// Zeichen schlicht
constexpr qreal kMinHatSize = 30;

// Mütze (resources/brand/santa-hat.svg) auf ein Zeichen setzen: head = das Quadrat, auf dem sie sitzt (im Startbild die
// Fläche der Linien, auf der Kachel die Kachel). Sie ragt oben und rechts über head hinaus. Nur in der Saison und ab
// kMinHatSize; gibt zurück, ob sie gezeichnet wurde.
bool overlayMark(QPainter& p, const QRectF& head);
// Fläche der Mütze auf head (gedreht, samt Schatten)
QRectF hatBounds(const QRectF& head);

// Zeichen in einem QLabel (Startseite): die Kachel :/brand/tangenta.svg in side x side Punkten wie bisher; in der Saison
// liegt die Mütze als eigenes, durchklickbares Bild (Objektname «seasonHat») über dem Label und ragt in den Rand von host
// hinein, ohne das Layout zu verschieben. Gibt das Bild der Mütze zurück (sonst nullptr).
QWidget* setBrandMark(QLabel* label, int side, QWidget* host);

} // namespace vek::season
