#pragma once

#include "Node.h"

#include <QJsonObject>
#include <QJsonValue>
#include <QStringList>

#include <functional>
#include <memory>

namespace vek {

// Knoten <-> JSON. Ein Knoten wird zu {"type", "id", <Eigenschaften>, "children": [...]}.
// Dieselbe Darstellung dient dem Dateiformat und dem Undo-Journal.
namespace serial {

enum class Ids { Keep, Drop };

// Ganzer Teilbaum
QJsonObject toJson(const Node& node, Ids ids = Ids::Keep);
// Nur eigene Eigenschaften, ohne Kinder und ohne Typ
QJsonObject properties(const Node& node);

// Liefert nullptr bei unbekanntem Typ oder verletzter Strukturregel (error gesetzt).
// Mit Ids::Drop bekommen alle Knoten die Id 0 und erhalten beim Einfügen neue.
std::unique_ptr<Node> fromJson(const QJsonObject& json, Ids ids = Ids::Keep, QString* error = nullptr);

// Eigenschaften, die auf andere Knoten zeigen (Ids als Text): Textkette, Text an Pfad, Klon-Original,
// verknüpfter Effekt, Andockpunkt eines Verbinders
const QStringList& referenceKeys();
// Verweise in einem Eigenschaftswert umschreiben (auch verschachtelt, z.B. Enden eines Verbinders; ohne Kinder)
QJsonValue rewriteReferences(const QJsonValue& value, const std::function<QString(const QString& key, const QString& id)>& map);

// Laden: doppelte Ids in einem Dokumentbaum (Wurzel mit Seiten) eindeutig machen. Spätere Vorkommen bekommen
// Ids oberhalb der grössten vorhandenen (keine Kaskade); Verweise zeigen danach auf das Objekt derselben Seite.
struct IdRepair {
    int renumbered = 0; // umnummerierte Knoten
    int rewritten = 0;  // umgeschriebene Verweise
};
IdRepair repairDuplicateIds(QJsonObject& root);

using Factory = std::function<std::unique_ptr<Node>()>;
// Neue Objekttypen melden sich hier an; die eingebauten sind bereits registriert.
void registerType(const QString& typeName, Factory factory);

} // namespace serial

} // namespace vek
