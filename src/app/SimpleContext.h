#pragma once

#include "Align.h"
#include "Editor.h"

#include <QList>
#include <QString>

#include <functional>

namespace vek {

class Canvas;

// Gemeinsame Befehle der Kontextleiste und des Kontextmenüs von «Einfach» (ROKA 15.12.2026, Lücken zum
// Online-Gestaltungsprogramm, Teil A): «An Seite ausrichten», «Ebene», «Format übertragen»
namespace simple {

// «An Seite ausrichten»: links, zentriert, rechts, oben, Mitte, unten
struct PageAlignment {
    QString id;       // objectName des Knopfs bzw. Menüeintrags
    QString iconName;
    QString text;
    align::H h;
    align::V v;
};
QList<PageAlignment> pageAlignments();

// «Ebene»: ganz nach vorne, nach vorne, nach hinten, ganz nach hinten (innerhalb der Ebene der Seite)
struct ArrangeStep {
    QString id;
    QString iconName;
    QString text;
    Editor::Arrange how;
};
QList<ArrangeStep> arrangeSteps();

// «Format übertragen»: das Format des einen ausgewählten Objekts geht auf das Objekt, das als Nächstes angeklickt wird
// (Esc bricht ab); Editor::transferFormat, ein Rückgängig-Schritt. message meldet den Ablauf (Statusleiste).
// false = nicht genau ein Objekt ausgewählt
bool startFormatTransfer(Canvas& canvas, const std::function<void(const QString&)>& message);

} // namespace simple
} // namespace vek
