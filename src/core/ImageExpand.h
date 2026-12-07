#pragma once

#include <QImage>
#include <QMargins>
#include <QMarginsF>
#include <QRectF>
#include <QSizeF>
#include <QString>
#include <QTransform>

namespace vek {

class ImageObject;

// Bild mit KI erweitern (ROKA 30.11., wie «Generatives Erweitern» in Layoutprogrammen): Ein Bild reicht nicht bis an
// den Rahmen, den Seitenrand samt Anschnitt oder in ein anderes Seitenverhältnis – die KI malt den fehlenden Rand
// passend dazu. Das Original bleibt Pixel für Pixel erhalten; nur an den erweiterten Kanten geht es in einem
// schmalen Band weich in den neuen Rand über.
//
// Ränder (QMarginsF) sind lokale mm des Bildes (ImageObject: 0,0 bis size), nie negativ.
namespace expand {

// Ränder, damit das Bild das Rechteck docRect (Dokument-mm) ganz bedeckt; transform = Bild lokal -> Dokument
QMarginsF toCover(const QSizeF& size, const QTransform& transform, const QRectF& docRect);
// Ränder bis zum eigenen Rahmen (Formwerkzeug: Rahmen grösser als das Bild); leer, wenn der Rahmen im Bild liegt
QMarginsF toFrame(const ImageObject& image);
// Ränder bis an den Seitenrand plus Anschnitt: nur an den Seiten, an denen das Bild höchstens reach mm vom Seitenrand
// entfernt ist (oder schon darüber hinaus reicht)
QMarginsF toPageEdge(const QSizeF& size, const QTransform& transform, const QSizeF& page, double bleed, double reach = 20.0);
// Gleichmässig auf beiden Seiten, bis das Bild das Seitenverhältnis aspect (Breite/Höhe) hat
QMarginsF toAspect(const QSizeF& size, double aspect);
// Lokale mm <-> mm, wie sie im Dokument erscheinen (Skalierung der Transformation je Achse)
QMarginsF toDocument(const QMarginsF& local, const QTransform& transform);
QMarginsF fromDocument(const QMarginsF& doc, const QTransform& transform);

// Ränder in Pixeln für ein Bild mit pixels Pixeln auf size mm (gerundet)
QMargins pixelMargins(const QSize& pixels, const QSizeF& size, const QMarginsF& margins);
// Die zu den gerundeten Pixeln passenden mm (damit Bild und Geometrie genau übereinstimmen)
QMarginsF exactMargins(const QSize& pixels, const QSizeF& size, const QMargins& pixelMargins);

// Anfrage an das Bildmodell: das Bild auf der grösseren Fläche, neue Bereiche durchsichtig; dazu die Maske (durchsichtig
// = hier malen). Die Fläche wird auf ein Format des Modells gebracht (cloud, z.B. 1536 x 1024): was dafür noch fehlt, wird
// ebenfalls gemalt; content = Lage der erweiterten Fläche im gesendeten Bild
struct Request {
    QImage image;  // ARGB32, Grösse cloud
    QImage mask;   // ARGB32, gleiche Grösse; Alpha 0 = neu malen
    QRect content; // die erweiterte Fläche (Original + Ränder) im gesendeten Bild
    QRect original;// das Original im gesendeten Bild
};
Request prepare(const QImage& original, const QMargins& pixelMargins, const QSize& cloud);
// Für Modelle ohne Maske (Gemini): neue Bereiche in neutralem Grau statt durchsichtig
QImage withGreyBorder(const Request& request);
// Auftrag an das Bildmodell (englisch); wish = was im neuen Bereich zu sehen sein soll (leer = passend fortsetzen)
QString prompt(const QString& wish, bool greyBorder = false);

// Ergebnis zusammensetzen: result (Antwort des Modells, beliebige Grösse im Seitenverhältnis von request.image) auf
// die erweiterte Fläche; das Original genau darüber, an den erweiterten Kanten mit weichem Übergang (feather Pixel,
// 0 = automatisch). Format wie das Original (16 Bit bleibt 16 Bit).
QImage compose(const QImage& original, const QMargins& pixelMargins, const QImage& result, const Request& request, int feather = 0);
int autoFeather(const QSize& original);
// Bildmodelle malen das ganze Bild neu und verrücken es dabei um einige Pixel, auch die Farben weichen leicht ab:
// Verschiebung der Antwort gegenüber dem Gesendeten (im Bereich des Originals) und die ausgerichtete, farblich
// angeglichene Antwort (Grösse wie request.image)
QPoint answerOffset(const QImage& answer, const Request& request);
// Lage der Antwort mit Massstab je Achse (manche Modelle vergrössern das Bild leicht): Antwort-Pixel = (sx*x + tx, sy*y + ty)
struct Placement {
    double sx = 1.0, sy = 1.0, tx = 0.0, ty = 0.0;
};
Placement answerPlacement(const QImage& answer, const Request& request);
QImage alignAnswer(const QImage& answer, const Request& request);

// Ränder einzeln (ROKA 01.12., Restnaht Video 58): Bei schmalen Rändern sieht das Modell im ganzen Bild nur einen
// dünnen Streifen und erfindet dort Neues (Lärchen statt Nebelwald). Darum wird jeder Rand einzeln angefragt, mit
// einem Ausschnitt nahe seiner Kante in voller Modellauflösung; nacheinander (rechts, links, unten, oben), so dass die
// Ecken beim zweiten Rand mit entstehen.
enum class Side { Left, Top, Right, Bottom };
struct Strip {
    Side side = Side::Right;
    int pixels = 0;
};
bool preferStrips(const QSize& original, const QMargins& pixelMargins);
QList<Strip> strips(const QMargins& pixelMargins);
// Ausschnitt des bisherigen Bildes an dieser Seite (der Kontext, den das Modell sieht) und seine Ränder
QRect stripCrop(const QSize& current, const Strip& strip);
QMargins stripMargins(const Strip& strip);
// Antwort einsetzen: das Bild wächst um den Streifen
QImage applyStrip(const QImage& current, const Strip& strip, const QImage& answer, const Request& request);

// Kurzbeschreibung für den Dialog: "Neu 312 x 210 mm · 4200 x 2800 -> 4600 x 2800 Pixel · Rand 9 % der Fläche"
QString describe(const QSizeF& docSize, const QMarginsF& docMargins, const QSize& pixels, const QMargins& pixelMargins);

} // namespace expand

} // namespace vek
