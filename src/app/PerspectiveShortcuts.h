#pragma once

#include "Perspective.h"

#include <QKeySequence>
#include <QList>
#include <QString>

class QAction;
class QMainWindow;

namespace vek::perspective {

// Tastenkürzel der Perspektiven für Umsteiger (ROKA 15.12.2026): die vorbelegten Windows-Kürzel von Adobe® Illustrator®
// und Adobe® InDesign® nach der öffentlichen Übersicht von Adobe (helpx.adobe.com, «Default keyboard shortcuts»), gelegt
// auf TANGENTA-Befehle, die dasselbe tun. Die ganze Zuordnung steht in dieser einen Tabelle; Kürzel ohne Gegenstück in
// TANGENTA fehlen. Belegt eine Zeile eine Taste, die TANGENTA schon für etwas anderes braucht, gilt in dieser
// Perspektive die Zeile (der andere Befehl ruht). Die Tabellen der Hilfe (15-tastenkuerzel.md, #keys-illustrator und
// #keys-indesign) entstehen aus helpTable; der Test perspectiveSwitcherHelpTables hält beides gleich.
// Strg+H bleibt frei: es gehört «Link …» (ROKA 15.12.2026), auch in diesen Perspektiven.
struct ShortcutEntry {
    Perspective perspective;
    const char* keys;    // QKeySequence::PortableText, z. B. "Ctrl+Shift+O"
    const char* command; // objectName des TANGENTA-Befehls (QAction des Hauptfensters; Werkzeuge "tool:<name>")
    const char* adobe;   // Befehl im Vorbild (deutsche Oberfläche), für die Hilfe
};
const QList<ShortcutEntry>& shortcutTable();
QList<ShortcutEntry> shortcutTable(Perspective p);
QKeySequence entryKey(const ShortcutEntry& entry);

// Taste in der Schreibweise der Hilfe: "Strg+Umschalt+O", "Bild↑"
QString helpKeyText(const QKeySequence& key);
// Befehl in der Schreibweise der Hilfe: "**Anordnen > Gruppieren**", "Werkzeug **Rechteck**" oder der Hilfetext der
// Aktion (Eigenschaft "helpCommand", Befehle ohne Menüeintrag)
QString helpCommandText(const QMainWindow* window, const QAction* action);
// Die Tabelle der Hilfe für eine Perspektive (Markdown, Zeilen der Tabelle mit Kopf)
QString helpTable(const QMainWindow* window, Perspective p);

} // namespace vek::perspective
