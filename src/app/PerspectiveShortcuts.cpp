#include "PerspectiveShortcuts.h"

#include <QAction>
#include <QHash>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QStringList>
#include <QVariant>

#include <functional>

namespace vek::perspective {

namespace {

constexpr Perspective AI = Perspective::Illustrator;
constexpr Perspective ID = Perspective::InDesign;

} // namespace

const QList<ShortcutEntry>& shortcutTable()
{
    // Reihenfolge = Reihenfolge der Tabellen in der Hilfe: Werkzeuge, Datei, Bearbeiten, (Layout,) Objekt, Ansicht,
    // Fenster. Werkzeuge heissen "tool:<Name des Symbols ohne tool->", übrige Befehle nach ihrem objectName.
    static const QList<ShortcutEntry> table{
        // --- Adobe® Illustrator®: Werkzeuge ---------------------------------------------------------------------
        {AI, "V", "tool:pick", "Auswahl-Werkzeug"},
        {AI, "A", "tool:shape", "Direktauswahl-Werkzeug"},
        {AI, "P", "tool:pen", "Zeichenstift-Werkzeug"},
        {AI, "T", "tool:text", "Text-Werkzeug"},
        {AI, "\\", "tool:line", "Liniensegment-Werkzeug"},
        {AI, "M", "tool:rectangle", "Rechteck-Werkzeug"},
        {AI, "L", "tool:ellipse", "Ellipse-Werkzeug"},
        {AI, "B", "tool:media", "Pinsel-Werkzeug"},
        {AI, "N", "tool:freehand", "Buntstift-Werkzeug"},
        {AI, "Shift+E", "tool:eraser", "Radiergummi-Werkzeug"},
        {AI, "C", "tool:knife", "Schere-Werkzeug"},
        {AI, "E", "tool:free-transform", "Frei-transformieren-Werkzeug"},
        {AI, "K", "tool:smart-fill", "Interaktiv-malen-Werkzeug"},
        {AI, "U", "tool:mesh", "Gitter-Werkzeug"},
        {AI, "G", "tool:interactive-fill", "Verlauf-Werkzeug"},
        {AI, "I", "tool:attr-pipette", "Pipette-Werkzeug"},
        {AI, "W", "tool:blend", "Angleichen-Werkzeug"},
        {AI, "H", "tool:pan", "Hand-Werkzeug"},
        {AI, "Z", "tool:zoom", "Zoom-Werkzeug"},
        // Datei
        {AI, "Ctrl+N", "fileNew", "Datei > Neu"},
        {AI, "Ctrl+Shift+N", "fileNewFromTemplate", "Datei > Neu aus Vorlage"},
        {AI, "Ctrl+O", "fileOpen", "Datei > Öffnen"},
        {AI, "Ctrl+W", "fileClose", "Datei > Schliessen"},
        {AI, "Ctrl+Alt+W", "fileCloseAll", "Datei > Alle schliessen"},
        {AI, "Ctrl+S", "fileSave", "Datei > Speichern"},
        {AI, "Ctrl+Shift+S", "fileSaveAs", "Datei > Speichern unter"},
        {AI, "Ctrl+Shift+P", "fileImport", "Datei > Platzieren"},
        {AI, "Ctrl+Shift+Alt+P", "fileCollect", "Datei > Verpacken"},
        {AI, "Ctrl+P", "filePrint", "Datei > Drucken"},
        {AI, "Ctrl+Q", "fileQuit", "Datei > Beenden"},
        // Bearbeiten und Auswahl
        {AI, "Ctrl+Z", "editUndo", "Bearbeiten > Rückgängig"},
        {AI, "Ctrl+Shift+Z", "editRedo", "Bearbeiten > Wiederholen"},
        {AI, "Ctrl+X", "editCut", "Bearbeiten > Ausschneiden"},
        {AI, "Ctrl+C", "editCopy", "Bearbeiten > Kopieren"},
        {AI, "Ctrl+V", "editPaste", "Bearbeiten > Einfügen"},
        {AI, "Ctrl+A", "editSelectAll", "Auswahl > Alles auswählen"},
        {AI, "Ctrl+Shift+A", "editDeselect", "Auswahl > Auswahl aufheben"},
        {AI, "Ctrl+I", "textSpelling", "Bearbeiten > Rechtschreibprüfung"},
        {AI, "Ctrl+K", "toolsOptions", "Bearbeiten > Voreinstellungen > Allgemein"},
        {AI, "F1", "helpContents", "Hilfe > Illustrator-Hilfe"},
        // Objekt und Schrift
        {AI, "Ctrl+D", "editRepeat", "Objekt > Transformieren > Erneut transformieren"},
        {AI, "Ctrl+Shift+M", "arrangePosition", "Objekt > Transformieren > Verschieben"},
        {AI, "Ctrl+G", "arrangeGroup", "Objekt > Gruppieren"},
        {AI, "Ctrl+Shift+G", "arrangeUngroup", "Objekt > Gruppierung aufheben"},
        {AI, "Ctrl+Shift+]", "arrangeToLayerFront", "Objekt > Anordnen > In den Vordergrund"},
        {AI, "Ctrl+]", "arrangeForward", "Objekt > Anordnen > Schrittweise nach vorne"},
        {AI, "Ctrl+[", "arrangeBackward", "Objekt > Anordnen > Schrittweise nach hinten"},
        {AI, "Ctrl+Shift+[", "arrangeToLayerBack", "Objekt > Anordnen > In den Hintergrund"},
        {AI, "Ctrl+2", "arrangeLock", "Objekt > Sperren > Auswahl"},
        {AI, "Ctrl+Alt+2", "arrangeUnlockAll", "Objekt > Alle entsperren"},
        {AI, "Ctrl+7", "superclipPlaceInside", "Objekt > Schnittmaske > Erstellen"},
        {AI, "Ctrl+Alt+7", "superclipExtract", "Objekt > Schnittmaske > Zurückwandeln"},
        {AI, "Ctrl+8", "arrangeCombine", "Objekt > Zusammengesetzter Pfad > Erstellen"},
        {AI, "Ctrl+Shift+Alt+8", "arrangeBreakApart", "Objekt > Zusammengesetzter Pfad > Zurückwandeln"},
        {AI, "Ctrl+J", "arrangeJoinCurves", "Objekt > Pfad > Zusammenfügen"},
        {AI, "Ctrl+Shift+O", "arrangeToCurves", "Schrift > In Pfade umwandeln"},
        {AI, "F8", "symbolNew", "Neues Symbol"},
        // Ansicht
        {AI, "Ctrl+Y", "viewOutlineToggle", "Ansicht > Pfadansicht / Vorschau"},
        {AI, "Ctrl+=", "viewZoomIn", "Ansicht > Einzoomen"},
        {AI, "Ctrl+-", "viewZoomOut", "Ansicht > Auszoomen"},
        {AI, "Ctrl+0", "viewFitPage", "Ansicht > Zeichenfläche in Fenster einpassen"},
        {AI, "Ctrl+Alt+0", "viewFitAllPages", "Ansicht > Alle in Fenster einpassen"},
        {AI, "Ctrl+1", "viewActualSize", "Ansicht > Originalgrösse"},
        {AI, "Ctrl+R", "viewRulers", "Ansicht > Lineale > Lineale einblenden"},
        {AI, "Ctrl+;", "viewGuides", "Ansicht > Hilfslinien > Hilfslinien ausblenden"},
        {AI, "Ctrl+'", "viewGrid", "Ansicht > Raster einblenden"},
        {AI, "Ctrl+Shift+'", "viewSnapGrid", "Ansicht > Am Raster ausrichten"},
        {AI, "Ctrl+U", "viewAlignGuides", "Ansicht > Intelligente Hilfslinien"},
        // Fenster (Bedienfelder)
        {AI, "F7", "dock:objectManager", "Fenster > Ebenen"},
        {AI, "Shift+F7", "arrangeAlignDialog", "Fenster > Ausrichten"},
        {AI, "Ctrl+F10", "outlinePen", "Fenster > Kontur"},
        {AI, "Ctrl+Shift+F9", "arrangeShapingDocker", "Fenster > Pathfinder"},
        {AI, "Shift+F8", "arrangePosition", "Fenster > Transformieren"},
        {AI, "Ctrl+F9", "fillFountain", "Fenster > Verlauf"},
        {AI, "F6", "fillUniform", "Fenster > Farbe"},
        {AI, "F5", "dock:artisticMedia", "Fenster > Pinsel"},
        {AI, "Ctrl+Shift+F11", "symbolManager", "Fenster > Symbole"},
        {AI, "Ctrl+T", "dock:textProperties", "Fenster > Schrift > Zeichen"},
        {AI, "Ctrl+Alt+T", "dock:textProperties", "Fenster > Schrift > Absatz"},
        {AI, "Shift+F6", "editObjectProperties", "Fenster > Aussehen"},
        {AI, "Shift+F5", "dock:styles", "Fenster > Grafikstile"},

        // --- Adobe® InDesign®: Werkzeuge ------------------------------------------------------------------------
        {ID, "V", "tool:pick", "Auswahl-Werkzeug"},
        {ID, "A", "tool:shape", "Direktauswahl-Werkzeug"},
        {ID, "P", "tool:pen", "Zeichenstift-Werkzeug"},
        {ID, "T", "tool:text", "Text-Werkzeug"},
        {ID, "\\", "tool:line", "Linienzeichner-Werkzeug"},
        {ID, "M", "tool:rectangle", "Rechteck-Werkzeug"},
        {ID, "L", "tool:ellipse", "Ellipse-Werkzeug"},
        {ID, "N", "tool:freehand", "Buntstift-Werkzeug"},
        {ID, "C", "tool:knife", "Schere-Werkzeug"},
        {ID, "E", "tool:free-transform", "Frei-transformieren-Werkzeug"},
        {ID, "G", "tool:interactive-fill", "Verlaufsfarbfeld-Werkzeug"},
        {ID, "I", "tool:attr-pipette", "Pipette-Werkzeug"},
        {ID, "H", "tool:pan", "Hand-Werkzeug"},
        {ID, "Z", "tool:zoom", "Zoom-Werkzeug"},
        // Datei
        {ID, "Ctrl+N", "fileNew", "Datei > Neu > Dokument"},
        {ID, "Ctrl+O", "fileOpen", "Datei > Öffnen"},
        {ID, "Ctrl+W", "fileClose", "Datei > Schliessen"},
        {ID, "Ctrl+S", "fileSave", "Datei > Speichern"},
        {ID, "Ctrl+Shift+S", "fileSaveAs", "Datei > Speichern unter"},
        {ID, "Ctrl+D", "fileImport", "Datei > Platzieren"},
        {ID, "Ctrl+E", "fileExport", "Datei > Exportieren"},
        {ID, "Ctrl+Shift+Alt+P", "fileCollect", "Datei > Verpacken"},
        {ID, "Ctrl+P", "filePrint", "Datei > Drucken"},
        {ID, "Ctrl+Q", "fileQuit", "Datei > Beenden"},
        // Bearbeiten
        {ID, "Ctrl+Z", "editUndo", "Bearbeiten > Rückgängig"},
        {ID, "Ctrl+Shift+Z", "editRedo", "Bearbeiten > Wiederholen"},
        {ID, "Ctrl+X", "editCut", "Bearbeiten > Ausschneiden"},
        {ID, "Ctrl+C", "editCopy", "Bearbeiten > Kopieren"},
        {ID, "Ctrl+V", "editPaste", "Bearbeiten > Einfügen"},
        {ID, "Ctrl+Shift+Alt+D", "editDuplicate", "Bearbeiten > Duplizieren"},
        {ID, "Ctrl+Alt+U", "editMultiDuplicate", "Bearbeiten > Duplizieren und versetzt einfügen"},
        {ID, "Ctrl+A", "editSelectAll", "Bearbeiten > Alles auswählen"},
        {ID, "Ctrl+Shift+A", "editDeselect", "Bearbeiten > Auswahl aufheben"},
        {ID, "Ctrl+F", "editReplaceText", "Bearbeiten > Suchen/Ersetzen"},
        {ID, "Ctrl+I", "textSpelling", "Bearbeiten > Rechtschreibprüfung"},
        {ID, "Ctrl+K", "toolsOptions", "Bearbeiten > Voreinstellungen > Allgemein"},
        {ID, "F1", "helpContents", "Hilfe > InDesign-Hilfe"},
        // Layout
        {ID, "Ctrl+Shift+P", "layoutInsertPage", "Layout > Seiten > Seite hinzufügen"},
        {ID, "Shift+PgUp", "layoutPreviousPage", "Layout > Vorherige Seite"},
        {ID, "Shift+PgDown", "layoutNextPage", "Layout > Nächste Seite"},
        // Objekt und Schrift
        {ID, "Ctrl+G", "arrangeGroup", "Objekt > Gruppieren"},
        {ID, "Ctrl+Shift+G", "arrangeUngroup", "Objekt > Gruppierung aufheben"},
        {ID, "Ctrl+L", "arrangeLock", "Objekt > Sperren"},
        {ID, "Ctrl+Alt+L", "arrangeUnlockAll", "Objekt > Alles auf Druckbogen entsperren"},
        {ID, "Ctrl+Shift+]", "arrangeToLayerFront", "Objekt > Anordnen > In den Vordergrund"},
        {ID, "Ctrl+]", "arrangeForward", "Objekt > Anordnen > Schrittweise nach vorne"},
        {ID, "Ctrl+[", "arrangeBackward", "Objekt > Anordnen > Schrittweise nach hinten"},
        {ID, "Ctrl+Shift+[", "arrangeToLayerBack", "Objekt > Anordnen > In den Hintergrund"},
        {ID, "Ctrl+8", "arrangeCombine", "Objekt > Pfade > Zusammengesetzten Pfad erstellen"},
        {ID, "Ctrl+Shift+Alt+8", "arrangeBreakApart", "Objekt > Pfade > Zusammengesetzten Pfad lösen"},
        {ID, "Ctrl+Shift+M", "arrangePosition", "Objekt > Transformieren > Verschieben"},
        {ID, "Ctrl+Alt+4", "editRepeat", "Objekt > Erneut transformieren > Transformationsfolge erneut"},
        {ID, "Ctrl+Shift+O", "arrangeToCurves", "Schrift > In Pfade umwandeln"},
        // Ansicht
        {ID, "Ctrl+=", "viewZoomIn", "Ansicht > Einzoomen"},
        {ID, "Ctrl+-", "viewZoomOut", "Ansicht > Auszoomen"},
        {ID, "Ctrl+0", "viewFitPage", "Ansicht > Seite in Fenster einpassen"},
        {ID, "Ctrl+1", "viewActualSize", "Ansicht > Originalgrösse"},
        {ID, "Ctrl+Alt+=", "viewZoomSelection", "Ansicht > Auswahl in Fenster einpassen"},
        {ID, "Ctrl+R", "viewRulers", "Ansicht > Lineale einblenden"},
        {ID, "Ctrl+;", "viewGuides", "Ansicht > Raster und Hilfslinien > Hilfslinien ausblenden"},
        {ID, "Ctrl+Shift+;", "viewSnapGuides", "Ansicht > Raster und Hilfslinien > An Hilfslinien ausrichten"},
        {ID, "Ctrl+'", "viewGrid", "Ansicht > Raster und Hilfslinien > Dokumentraster einblenden"},
        {ID, "Ctrl+Shift+'", "viewSnapGrid", "Ansicht > Raster und Hilfslinien > Am Dokumentraster ausrichten"},
        {ID, "Ctrl+Alt+'", "viewBaselineGrid", "Ansicht > Raster und Hilfslinien > Grundlinienraster einblenden"},
        {ID, "Ctrl+U", "viewAlignGuides", "Ansicht > Raster und Hilfslinien > Intelligente Hilfslinien"},
        // Fenster (Bedienfelder)
        {ID, "F12", "dock:pages", "Fenster > Seiten"},
        {ID, "F7", "dock:objectManager", "Fenster > Ebenen"},
        {ID, "F10", "outlinePen", "Fenster > Kontur"},
        {ID, "F6", "fillUniform", "Fenster > Farbe > Farbe"},
        {ID, "F11", "dock:styles", "Fenster > Formate > Absatzformate"},
        {ID, "Shift+F11", "dock:styles", "Fenster > Formate > Zeichenformate"},
        {ID, "Ctrl+F7", "dock:styles", "Fenster > Formate > Objektformate"},
        {ID, "Shift+F7", "arrangeAlignDialog", "Fenster > Objekt und Layout > Ausrichten"},
        {ID, "Ctrl+T", "dock:textProperties", "Fenster > Schrift und Tabellen > Zeichen"},
        {ID, "Ctrl+Alt+T", "dock:textProperties", "Fenster > Schrift und Tabellen > Absatz"},
        {ID, "Ctrl+Alt+W", "dock:textProperties", "Fenster > Textumfluss"},
    };
    return table;
}

QList<ShortcutEntry> shortcutTable(Perspective p)
{
    QList<ShortcutEntry> out;
    for (const ShortcutEntry& e : shortcutTable())
        if (e.perspective == p)
            out << e;
    return out;
}

QKeySequence entryKey(const ShortcutEntry& entry)
{
    return QKeySequence(QString::fromLatin1(entry.keys), QKeySequence::PortableText);
}

QString helpKeyText(const QKeySequence& sequence)
{
    if (sequence.isEmpty())
        return QString();
    const QKeyCombination c = sequence[0];
    QStringList parts;
    if (c.keyboardModifiers() & Qt::ControlModifier)
        parts << QStringLiteral("Strg");
    if (c.keyboardModifiers() & Qt::ShiftModifier)
        parts << QStringLiteral("Umschalt");
    if (c.keyboardModifiers() & Qt::AltModifier)
        parts << QStringLiteral("Alt");
    static const QHash<int, QString> names{
        {Qt::Key_PageUp, QStringLiteral("Bild↑")},  {Qt::Key_PageDown, QStringLiteral("Bild↓")}, {Qt::Key_Home, QStringLiteral("Pos1")},
        {Qt::Key_End, QStringLiteral("Ende")},      {Qt::Key_Delete, QStringLiteral("Entf")},     {Qt::Key_Return, QStringLiteral("Eingabe")},
        {Qt::Key_Space, QStringLiteral("Leertaste")}, {Qt::Key_Tab, QStringLiteral("Tab")}};
    const int key = c.key();
    parts << names.value(key, QKeySequence(key).toString(QKeySequence::PortableText));
    return parts.join(QLatin1Char('+'));
}

namespace {

QString plain(const QString& text)
{
    const QString t = text.section(QLatin1Char('\t'), 0, 0);
    QString out;
    for (int i = 0; i < t.size(); ++i) {
        if (t.at(i) == QLatin1Char('&')) {
            if (i + 1 < t.size() && t.at(i + 1) == QLatin1Char('&')) {
                out += QLatin1Char('&');
                ++i;
            }
            continue;
        }
        out += t.at(i);
    }
    return out;
}

// Weg im Menü zu action (Titel ohne &), leer = in keinem Menü
QStringList menuPath(const QMainWindow* window, const QAction* action)
{
    std::function<bool(QMenu*, QStringList&)> find = [&](QMenu* menu, QStringList& path) {
        for (QAction* a : menu->actions()) {
            if (a == action) {
                path << plain(a->text());
                return true;
            }
            if (a->menu()) {
                path << plain(a->menu()->title());
                if (find(a->menu(), path))
                    return true;
                path.removeLast();
            }
        }
        return false;
    };
    for (QAction* top : commandMenus(window)) {
        if (!top->menu())
            continue;
        QStringList path{plain(top->menu()->title())};
        if (find(top->menu(), path))
            return path;
    }
    return {};
}

} // namespace

QString helpCommandText(const QMainWindow* window, const QAction* action)
{
    if (!action)
        return QString();
    if (const QString help = action->property("helpCommand").toString(); !help.isEmpty())
        return help;
    if (auto* other = qobject_cast<QAction*>(action->property("helpAction").value<QObject*>()))
        return helpCommandText(window, other);
    if (const QString tool = action->property("toolName").toString(); !tool.isEmpty())
        return QStringLiteral("Werkzeug **%1**").arg(tool);
    QStringList path = menuPath(window, action);
    if (path.isEmpty())
        return plain(action->text());
    // Rückgängig: …, Wiederholen: … (Text nach dem letzten Befehl) ohne den Zusatz
    path.last() = path.last().section(QStringLiteral(": "), 0, 0);
    return QStringLiteral("**%1**").arg(path.join(QStringLiteral(" > ")));
}

QString helpTable(const QMainWindow* window, Perspective p)
{
    const QString model = p == Perspective::InDesign ? QStringLiteral("InDesign") : QStringLiteral("Illustrator");
    QStringList lines{QStringLiteral("| Kürzel | Befehl in %1 | Befehl in TANGENTA |").arg(model), QStringLiteral("|---|---|---|")};
    for (const ShortcutEntry& e : shortcutTable(p)) {
        const QAction* target = window ? window->findChild<QAction*>(QString::fromLatin1(e.command)) : nullptr;
        lines << QStringLiteral("| `%1` | %2 | %3 |")
                     .arg(helpKeyText(entryKey(e)), QString::fromUtf8(e.adobe), target ? helpCommandText(window, target) : QStringLiteral("?"));
    }
    return lines.join(QLatin1Char('\n'));
}

} // namespace vek::perspective
