#pragma once

#include "Node.h"

#include <QImage>
#include <QList>
#include <QPointF>
#include <QString>

#include <memory>
#include <optional>

class QDialog;
class QWidget;

namespace vek {

class Canvas;
class Editor;
class MockupObject;

// Mockups im Register «Elemente» (Abschnitt «Mockups») und im Menü Bearbeiten › Mockup … (ROKA 15.12.2026):
// Kennungen «mockup-<Eintrag>» (Eintrag der Bibliothek mockups.tgm, MockupLibrary.h). Namen und Suchwörter stehen hier
// (übersetzbar), Fotos und Flächen in der Bibliothek.
namespace simple::mockups {

QString prefix(); // "mockup-"

struct Info {
    QString id;      // «mockup-print-flyer-hands»
    QString section; // print, devices, apparel, packaging, wall
    QString name;    // in der Sprache der Oberfläche
    QString english;
    QString keywords; // deutsch und englisch (und der Abschnitt)
};
// Einträge der Bibliothek (nur die, deren Foto da ist), Abschnitte der Reihe nach; leer = Bibliothek fehlt
QList<Info> catalog();
QString sectionName(const QString& section);
QString name(const QString& id);

// Vorschaubild: Foto mit dem Musterdesign, auf die Kachel (px Bildpunkte) zugeschnitten um die Flächen
QImage thumbnail(const QString& id, const QSize& px);
// Musterdesign (deckend): Farbflächen, Sonne, Hügel und Textbalken; variant färbt anders (zweite Fläche)
QImage sampleDesign(const QSize& px, int variant = 0);

// Neues Mockup aus der Bibliothek (Foto und Maske in den Bildpool), width = Breite in mm; nullptr = fehlt
std::unique_ptr<MockupObject> make(const QString& id, double width);

// Was das Mockup zeigt: Objekte (beim Einfügen gewählt) oder ab einer Seite (Fläche i zeigt Seite page + i, solange es
// sie gibt, sonst die Seite page)
struct Source {
    QList<NodeId> objects;
    int page = 0;
};
// Vorgabe: die gewählten Objekte (ohne Mockups), sonst die aktuelle Seite; liegt dort schon ein Mockup, dessen Quelle
Source defaultSource(const Editor& editor);
// Einfügen (ein Rückgängig-Schritt, gewählt). newPage: auf eine neue Seite nach der aktuellen in der Grösse des Fotos,
// sonst auf die aktuelle Seite (mittig bzw. an at). Ist genau ein Mockup gewählt und kein at gegeben, wechselt nur
// dessen Foto. message: Hinweis für die Statusleiste
NodeId insert(Editor& editor, const QString& id, const Source& source, bool newPage, std::optional<QPointF> at, QString* message = nullptr);
// «Einfach»: Kachel geklickt (at leer: neue Seite) bzw. auf die Seite gezogen (at)
NodeId insertFromRegister(Editor& editor, const QString& id, std::optional<QPointF> at, QString* message = nullptr);
// Foto eines Mockups wechseln, Quelle und Breite bleiben
bool replacePhoto(Editor& editor, NodeId mockup, const QString& id);
// «In Bild umwandeln»: das Mockup wird ein Bild (volle Auflösung, JPEG), gleiche Lage; Id des Bildes
NodeId freeze(Editor& editor, const Canvas& canvas, NodeId mockup);
// Quelle eines Mockups ändern: Fläche surface zeigt die Seite page (Index), bzw. alle Flächen die Seite (surface -1)
void setSourcePage(Editor& editor, NodeId mockup, int surface, int page);

// Dialog «Mockup einfügen» (Fortgeschritten, Bearbeiten › Mockup …) bzw. «Foto wechseln» (replace = Mockup)
void showDialog(QWidget* parent, Editor& editor, NodeId replace = InvalidNodeId);
// Für Tests: Dialog anlegen (nicht zeigen) und mit der gewählten Kachel ausführen (flush: alle Vorschaubilder rechnen)
QDialog* createDialog(QWidget* parent, Editor& editor, NodeId replace = InvalidNodeId);
NodeId applyDialog(QDialog* dialog, bool flushThumbnails = false);

} // namespace simple::mockups
} // namespace vek
