#pragma once

#include "Node.h"

#include <QList>
#include <QPolygonF>
#include <QString>

#include <optional>

namespace vek {

class Document;
class DrawObject;

// Links und Alternativtext (ROKA 15.12.2026, «PDF zum Verschicken»): Objekte und Textstellen tragen eine Adresse
// (DrawObject::hyperlink, CharFormat::hyperlink), Bilder und Grafiken eine kurze Beschreibung (DrawObject::altText).
// Hier stehen die Regeln für die Adressen und die Flächen, die die Ausgabe (PDF, SVG, HTML) anklickbar macht.
namespace hyperlink {

enum class Kind { Web, Mail, Phone, Page, Invalid };

// Art einer gespeicherten Adresse: https:// bzw. http:// (Web), mailto: (Mail), tel: (Telefon), #seite-N (Seite)
Kind kind(const QString& url);

// Eingabe in eine gespeicherte Adresse: «www.tangenta.ch» -> «https://www.tangenta.ch», «info@tangenta.ch» ->
// «mailto:info@tangenta.ch», «+41 71 000 00 00» -> «tel:+41710000000», «3» bei Kind::Page -> «#seite-3».
// as = gewünschte Art (aus dem Dialog), Invalid = selbst erkennen. Leer: keine gültige Adresse; andere Schemata als
// http, https, mailto und tel (javascript:, file: …) werden nie angenommen.
QString normalized(const QString& input, Kind as = Kind::Invalid);
bool isValid(const QString& url);

// Anzeige ohne Schema: Mailadresse, Telefonnummer, «Seite 3», Webadressen ganz
QString displayText(const QString& url);

// Seite im Dokument (#seite-N): 0-basierter Index, sonst leer
std::optional<int> pageIndex(const QString& url);
QString pageUrl(int index); // #seite-<index + 1>

// Blitzkorrektur «Automatisch Hyperlink setzen»: Webadresse (http://, https://, www.) oder Mailadresse am Ende von
// textBefore (der Text links der Schreibmarke, bevor ein Leerzeichen oder Absatzende folgt). Satzzeichen am Ende
// zählen nicht mit. Leer, wenn dort keine Adresse steht.
struct Found {
    int start = 0;
    int length = 0;
    QString url;
};
std::optional<Found> trailingAddress(const QString& textBefore);

// Anklickbare Fläche in Seitenkoordinaten (mm): Viereck (bei gedrehten oder geneigten Objekten schräg), Ecken im
// Uhrzeigersinn ab oben links des Objekts
struct Area {
    NodeId object = InvalidNodeId;
    QString url;   // Linkflächen: Adresse; Alternativtext-Flächen: leer oder der Link des Objekts
    QString alt;   // Alternativtext des Objekts (auch bei Linkflächen, als Beschreibung des Links)
    QPolygonF quad;
};

// Fläche eines Objekts: Text = sein Rahmen, gedrehte Grundformen und Bilder = ihre schräge Ausdehnung, sonst das
// Begrenzungsrechteck
QPolygonF objectQuad(const DrawObject& object);

// Alle Links einer Seite (mit Masterseite, ohne ausgeblendete Objekte und nicht druckbare Ebenen): Objektlinks über
// dem ganzen Objekt, verlinkte Textstellen je Zeile. only: nur diese obersten Objekte (Auswahl) samt Inhalt.
// Spätere Flächen liegen oben (Reihenfolge der Ausgabe); Textstellen nach ihrem Objekt.
QList<Area> linkAreas(const Document& doc, int page, const QList<NodeId>& only = {});
// Objekte mit Alternativtext auf einer Seite (gleiche Regeln)
QList<Area> altTextAreas(const Document& doc, int page, const QList<NodeId>& only = {});

// Bilder (und Bildrahmen mit Bild) ohne Alternativtext einer Seite, für die Vorabkontrolle
QList<NodeId> imagesWithoutAltText(const Document& doc, int page);

} // namespace hyperlink

} // namespace vek
