#include "Options.h"

#include "CiSupport.h"
#include "Language.h"
#include "Perspective.h"
#include "TemplateLibrary.h"

#include "Editor.h"
#include "Transaction.h"
#include "Page.h"

#include <QHash>
#include <QJsonObject>
#include <QJsonValue>
#include <QSettings>

namespace vek {

namespace {

// Vorgaben (aus dem Optionen-Dialog, siehe docs/options.md).
// Auswahllisten und Optionsfelder speichern den Index.
const QHash<QString, QVariant>& defaults()
{
    static const QHash<QString, QVariant> table = {
        // --- Arbeitsbereich > Allgemein
        {QStringLiteral("ws/general/startup"), 2},
        {QStringLiteral("ws/general/newDocDialog"), false},
        {QStringLiteral("ws/general/undo"), 150},
        {QStringLiteral("ws/general/undoBitmap"), 2},
        {QStringLiteral("ws/general/centerDialogs"), true},
        {QStringLiteral("ws/general/dockerTitles"), true},
        {QStringLiteral("ws/general/autoPopup"), false},
        {QStringLiteral("ws/general/sounds"), true},
        // Farbschema: 0 Wie System, 1 Hell, 2 Dunkel (theme::Scheme)
        {QStringLiteral("ws/general/colorScheme"), 1},
        // Perspektive beim Start: 0 Einfach, 1 Fortgeschritten, 2 Zuletzt verwendet; beim Anlegen und Öffnen fragen
        // (Vorgabe des Rechners: AskPerspective, siehe Perspective.h)
        {QStringLiteral("ws/general/startPerspective"), 2},
        {QStringLiteral("ws/general/askPerspective"), true},
        // --- Anzeige
        {QStringLiteral("ws/display/proof"), false},
        {QStringLiteral("ws/display/interruptRedraw"), true},
        {QStringLiteral("ws/display/manualRefresh"), false},
        {QStringLiteral("ws/display/offscreen"), true},
        {QStringLiteral("ws/display/autopan"), true},
        {QStringLiteral("ws/display/tooltips"), true},
        {QStringLiteral("ws/display/nodeTracking"), false},
        {QStringLiteral("ws/display/postscript"), true},
        {QStringLiteral("ws/display/antialiasBitmaps"), true},
        {QStringLiteral("ws/display/hideCurveBox"), false},
        // Sicherheitsabstand (ROKA 15.12.2026, «Einfach»): Linie innen auf der Seite; dieselbe Strecke prüft «Vor dem Druck prüfen»
        {QStringLiteral("ws/display/safetyMargin"), false},
        {QStringLiteral("ws/display/safetyDistance"), 4.0},
        {QStringLiteral("ws/display/highlightOutline"), false},
        {QStringLiteral("ws/display/fullPreview"), 1},
        {QStringLiteral("ws/display/gradientSteps"), 256},
        {QStringLiteral("ws/display/wheel"), 0},
        // --- Bearbeiten
        {QStringLiteral("ws/edit/angleStep"), 15.0},
        {QStringLiteral("ws/edit/precision"), 3},
        {QStringLiteral("ws/edit/extrudeFacet"), 1.0},
        {QStringLiteral("ws/edit/nodeSize"), 0},
        {QStringLiteral("ws/edit/saveFacet"), false},
        {QStringLiteral("ws/edit/dblClickBitmap"), true},
        {QStringLiteral("ws/edit/curveDirection"), true},
        {QStringLiteral("ws/edit/superclipCenter"), 0},
        // --- An Objekten ausrichten
        {QStringLiteral("ws/snap/enabled"), true},
        {QStringLiteral("ws/snap/radius"), 10},
        {QStringLiteral("ws/snap/markers"), true},
        {QStringLiteral("ws/snap/screentip"), true},
        {QStringLiteral("ws/snap/page"), false},
        {QStringLiteral("ws/snap/modes"), QStringLiteral("node,intersection,midpoint,quadrant,tangent,perpendicular,edge,center,baseline")},
        // --- Dynamische Hilfslinien
        {QStringLiteral("ws/dynguides/enabled"), false},
        {QStringLiteral("ws/dynguides/snapToMarks"), true},
        {QStringLiteral("ws/dynguides/angleTip"), true},
        {QStringLiteral("ws/dynguides/distance"), 2.5},
        {QStringLiteral("ws/dynguides/distanceTip"), true},
        {QStringLiteral("ws/dynguides/angles"), QStringLiteral("0,45,90,135")},
        {QStringLiteral("ws/dynguides/angleList"), QStringLiteral("0,30,45,60,90,120,135,150")},
        {QStringLiteral("ws/dynguides/extendSegment"), true},
        // --- Ausrichtungshilfslinien
        {QStringLiteral("ws/alignguides/enabled"), false},
        {QStringLiteral("ws/alignguides/color"), QStringLiteral("#ff00ff")},
        {QStringLiteral("ws/alignguides/scope"), 0},
        {QStringLiteral("ws/alignguides/centerEdges"), true},
        {QStringLiteral("ws/alignguides/useMargins"), false},
        {QStringLiteral("ws/alignguides/margin"), 5.0},
        {QStringLiteral("ws/alignguides/marginScope"), 1},
        {QStringLiteral("ws/alignguides/equalSpacing"), true}, // gleiche Abstände und Seitenmitte (B3)
        // --- Warnungen (ausgeschaltete, durch Komma getrennt)
        {QStringLiteral("ws/warnings/off"), QString()},
        // --- VBA
        {QStringLiteral("ws/scripts/folder"), QString()},
        {QStringLiteral("ws/edit/joinTolerance"), 0.5},
        {QStringLiteral("ws/scripts/timeout"), 30},
        // --- Speichern
        {QStringLiteral("ws/save/autosave"), true},
        {QStringLiteral("ws/save/autosaveMinutes"), 20},
        {QStringLiteral("ws/save/folderMode"), 0},
        {QStringLiteral("ws/save/folder"), QString()},
        {QStringLiteral("ws/save/textMode"), 0},
        {QStringLiteral("ws/save/askBeforeSave"), true},
        {QStringLiteral("ws/save/backupOnSave"), true},
        // --- SuperTrace
        {QStringLiteral("ws/trace/quick"), 0},
        {QStringLiteral("ws/trace/performance"), 50},
        {QStringLiteral("ws/trace/mergeMode"), 0},
        {QStringLiteral("ws/trace/lastPreset"), 1}, // zuletzt im Dialog benutzter Bildtyp (Logo)
        // --- Plugins
        {QStringLiteral("ws/plugins/folders"), QString()},
        // --- Text
        {QStringLiteral("ws/text/frames/showLinks"), true},
        {QStringLiteral("ws/text/frames/showFrames"), true},
        {QStringLiteral("ws/text/frames/autoFit"), false},
        {QStringLiteral("ws/text/frames/formatScope"), 2},
        {QStringLiteral("ws/text/frames/webCompatible"), false},
        {QStringLiteral("ws/text/fonts/truetype"), true},
        {QStringLiteral("ws/text/fonts/ttSymbols"), true},
        {QStringLiteral("ws/text/fonts/type1"), true},
        {QStringLiteral("ws/text/fonts/t1Symbols"), true},
        {QStringLiteral("ws/text/fonts/docFonts"), false},
        {QStringLiteral("ws/text/fonts/sampleFlyout"), false},
        {QStringLiteral("ws/text/fonts/styleFlyout"), true},
        {QStringLiteral("ws/text/fonts/previewName"), true},
        {QStringLiteral("ws/text/fonts/recent"), 5},
        {QStringLiteral("ws/text/fonts/matching"), 1},
        {QStringLiteral("ws/text/spell/auto"), true},
        {QStringLiteral("ws/text/spell/visibility"), 1},
        {QStringLiteral("ws/text/spell/suggestions"), 10},
        {QStringLiteral("ws/text/spell/addToAutocorrect"), false},
        {QStringLiteral("ws/text/spell/showIgnored"), true},
        {QStringLiteral("ws/text/autocorrect/capSentence"), false},
        {QStringLiteral("ws/text/autocorrect/twoCaps"), true},
        {QStringLiteral("ws/text/autocorrect/dayNames"), true},
        {QStringLiteral("ws/text/autocorrect/hyperlink"), true},
        {QStringLiteral("ws/text/autocorrect/language"), 0},
        {QStringLiteral("ws/text/autocorrect/typoQuotes"), true},
        {QStringLiteral("ws/text/autocorrect/numbersStraight"), true},
        {QStringLiteral("ws/text/autocorrect/singleOpen"), QStringLiteral("‹")},
        {QStringLiteral("ws/text/autocorrect/singleClose"), QStringLiteral("›")},
        {QStringLiteral("ws/text/autocorrect/doubleOpen"), QStringLiteral("«")},
        {QStringLiteral("ws/text/autocorrect/doubleClose"), QStringLiteral("»")},
        {QStringLiteral("ws/text/autocorrect/replace"), true},
        {QStringLiteral("ws/text/autocorrect/replacements"), QString()},
        // --- Hilfsmittelpalette
        {QStringLiteral("ws/tools/dimension/style"), 0},
        {QStringLiteral("ws/tools/dimension/precision"), 2},
        {QStringLiteral("ws/tools/dimension/units"), 0},
        {QStringLiteral("ws/tools/dimension/prefix"), QString()},
        {QStringLiteral("ws/tools/dimension/suffix"), QString()},
        {QStringLiteral("ws/tools/shapeRecognition/delay"), 1.0},
        {QStringLiteral("ws/tools/freehand/smoothing"), 50},
        {QStringLiteral("ws/tools/freehand/corner"), 5},
        {QStringLiteral("ws/tools/freehand/straight"), 5},
        {QStringLiteral("ws/tools/freehand/autoJoin"), 5},
        {QStringLiteral("ws/tools/pick/crosshair"), false},
        {QStringLiteral("ws/tools/pick/treatFilled"), true},
        {QStringLiteral("ws/tools/pick/redrawComplex"), true},
        {QStringLiteral("ws/tools/pick/delay"), 0.5},
        {QStringLiteral("ws/tools/pick/modifiers"), 0},
        {QStringLiteral("ws/tools/ellipse/kind"), 0},
        {QStringLiteral("ws/tools/ellipse/start"), 0.0},
        {QStringLiteral("ws/tools/ellipse/end"), 270.0},
        {QStringLiteral("ws/tools/ellipse/clockwise"), false},
        {QStringLiteral("ws/tools/eraser/width"), 1.0},
        {QStringLiteral("ws/tools/eraser/reduceNodes"), true},
        {QStringLiteral("ws/tools/rect/cornerType"), 0},
        {QStringLiteral("ws/tools/rect/radius"), 0.0},
        {QStringLiteral("ws/tools/rect/scaleCorners"), true},
        {QStringLiteral("ws/tools/table/rows"), 3},
        {QStringLiteral("ws/tools/table/cols"), 4},
        {QStringLiteral("ws/tools/table/tabMode"), 1},
        {QStringLiteral("ws/tools/table/tabOrder"), 0},
        {QStringLiteral("ws/tools/connector/anchors"), true},
        {QStringLiteral("ws/tools/connector/distance"), 8.0},
        {QStringLiteral("ws/tools/mesh/cols"), 2},
        {QStringLiteral("ws/tools/mesh/rows"), 2},
        {QStringLiteral("ws/tools/attrPipette/properties"), true},
        {QStringLiteral("ws/tools/blend/steps"), 20},
        {QStringLiteral("ws/tools/contour/steps"), 4},
        {QStringLiteral("ws/tools/distort/mode"), 0},
        {QStringLiteral("ws/tools/envelope/mode"), 3},
        {QStringLiteral("ws/tools/envelope/mapping"), 0},
        {QStringLiteral("ws/tools/blockShadow/color"), QStringLiteral("#000000")},
        {QStringLiteral("ws/tools/photoMosaic/folder"), QString()},
        {QStringLiteral("ws/tools/photoMosaic/columns"), 24},
        {QStringLiteral("ws/tools/photoMosaic/tint"), 30.0},
        {QStringLiteral("ws/tools/photoMosaic/maxRepeats"), 0},
        {QStringLiteral("ws/tools/photoMosaic/output"), 0},
        {QStringLiteral("ws/tools/photoMosaic/tilePixels"), 64},
        {QStringLiteral("ws/tools/pointillize/shape"), 0},
        {QStringLiteral("ws/tools/pointillize/mode"), 0},
        {QStringLiteral("ws/tools/pointillize/cell"), 3.0},
        {QStringLiteral("ws/tools/pointillize/scale"), 90.0},
        {QStringLiteral("ws/tools/pointillize/angle"), 0.0},
        {QStringLiteral("ws/tools/pointillize/rotation"), 0.0},
        {QStringLiteral("ws/tools/pointillize/jitter"), 0.0},
        {QStringLiteral("ws/tools/pointillize/colors"), 0},
        {QStringLiteral("ws/tools/pointillize/grouping"), 1},
        {QStringLiteral("ws/tools/shaping/radius"), 10.0},
        {QStringLiteral("ws/text/keepLines"), 2}, // neue Mengentexte: Hurenkinder/Schusterjungen vermeiden
        {QStringLiteral("ws/tools/shaping/marginOn"), 0},  // Abstand bei Zuschneiden/Schnittmenge
        {QStringLiteral("ws/tools/shaping/margin"), 2.0},  // mm
        {QStringLiteral("ws/tools/smartFill/fill"), QStringLiteral("#FFD24D")},
        {QStringLiteral("ws/tools/smartFill/fillMode"), 1},
        {QStringLiteral("ws/tools/smartFill/outlineMode"), 0},
        {QStringLiteral("ws/tools/smartFill/outlineWidth"), 0.2},
        {QStringLiteral("ws/tools/smartFill/outlineColor"), QStringLiteral("#000000")},
        {QStringLiteral("ws/tools/smartFill/gap"), 0.25},
        {QStringLiteral("ws/tools/smartFill/insideStrokes"), false},
        {QStringLiteral("ws/shaping/thickLines"), true},
        {QStringLiteral("ws/tools/shaping/strength"), 50.0},
        {QStringLiteral("ws/tools/freeTransform/mode"), 0},
        {QStringLiteral("ws/tools/distort/frequency"), 10},
        {QStringLiteral("ws/tools/distort/smooth"), false},
        {QStringLiteral("ws/tools/distort/random"), false},
        {QStringLiteral("ws/tools/distort/local"), false},
        {QStringLiteral("ws/tools/attrPipette/transform"), false},
        {QStringLiteral("ws/tools/attrPipette/effects"), false},
        {QStringLiteral("ws/tools/knife/keepOne"), false},
        {QStringLiteral("ws/tools/knife/autoClose"), true},
        {QStringLiteral("ws/tools/graph/cols"), 4},
        {QStringLiteral("ws/tools/graph/rows"), 3},
        {QStringLiteral("ws/tools/spiral/type"), 0},
        {QStringLiteral("ws/tools/spiral/revolutions"), 4},
        {QStringLiteral("ws/tools/spiral/expansion"), 100},
        {QStringLiteral("ws/tools/angle/precision"), 2},
        {QStringLiteral("ws/tools/angle/units"), 0},
        {QStringLiteral("ws/tools/angle/prefix"), QString()},
        {QStringLiteral("ws/tools/angle/suffix"), QString()},
        {QStringLiteral("ws/tools/zoom/rightZoom"), 0},
        {QStringLiteral("ws/tools/zoom/rightPan"), 0},
        {QStringLiteral("ws/tools/zoom/relative"), true},
        {QStringLiteral("ws/tools/zoom/wheelCenter"), false},
        {QStringLiteral("ws/tools/zoom/calibration"), 1.0},
        // --- Anpassung
        {QStringLiteral("ws/custom/bar/menu"), true},
        {QStringLiteral("ws/custom/bar/status"), true},
        {QStringLiteral("ws/custom/bar/standard"), true},
        {QStringLiteral("ws/custom/bar/property"), true},
        {QStringLiteral("ws/custom/bar/toolbox"), true},
        {QStringLiteral("ws/custom/bar/rulers"), true},
        {QStringLiteral("ws/custom/buttonSize"), 0},
        {QStringLiteral("ws/custom/buttonLimit"), 2},
        {QStringLiteral("ws/custom/buttonFormat"), 0},
        {QStringLiteral("ws/custom/barTitles"), true},
        {QStringLiteral("ws/custom/lockBars"), true},
        {QStringLiteral("ws/custom/menuMode"), 0},
        {QStringLiteral("ws/custom/shortcuts"), QString()},
        {QStringLiteral("ws/custom/palette/autoUpdate"), true},
        {QStringLiteral("ws/custom/palette/rows"), 1},
        {QStringLiteral("ws/custom/palette/wideBorders"), false},
        {QStringLiteral("ws/custom/palette/largeSwatches"), false},
        {QStringLiteral("ws/custom/palette/noColor"), true},
        {QStringLiteral("ws/custom/palette/rightClick"), 1},
        {QStringLiteral("ws/custom/app/transparent"), false},
        {QStringLiteral("ws/custom/app/bars"), false},
        {QStringLiteral("ws/custom/app/dockers"), false},
        {QStringLiteral("ws/custom/app/colorUi"), false},
        {QStringLiteral("ws/custom/app/degree"), 0},

        // --- Dokument > Allgemein (Duplikatabstand und Verschiebungsabstand stehen schon auf der Masterseite)
        {QStringLiteral("doc/general/fillOpenCurves"), false},
        {QStringLiteral("doc/general/autoConvertBitmaps"), true},
        {QStringLiteral("doc/general/viewMode"), 1},
        {QStringLiteral("doc/general/colorMode"), 0},
        // --- Seitengrösse, Layout, Etikett
        {QStringLiteral("doc/page/showBorder"), true},
        {QStringLiteral("doc/page/resolution"), 300},
        {QStringLiteral("doc/page/bleed"), 0.0},
        {QStringLiteral("doc/page/showBleed"), false},
        {QStringLiteral("doc/layout/type"), 0},
        {QStringLiteral("doc/layout/facing"), false},
        {QStringLiteral("doc/layout/startOn"), 1},
        // Mehrseitenansicht: alle Seiten nebeneinander (Anordnung 0 Raster, 1 waagrecht, 2 senkrecht)
        {QStringLiteral("doc/layout/multiPage"), false},
        // Buchansicht: Doppelseiten wie ein Büchlein auf dem Tisch (Titelseite rechts)
        {QStringLiteral("doc/layout/book"), false},
        // Doppelseiten-Dokument (Buch): Objekte über den Bund auf beiden Seiten, in jeder Ansicht und in der Ausgabe
        {QStringLiteral("doc/layout/spreads"), false},
        {QStringLiteral("doc/layout/multiArrangement"), 0},
        {QStringLiteral("doc/layout/multiColumns"), 4},
        {QStringLiteral("doc/layout/multiSpacing"), 40.0},
        // Druckdialog (Datei > Drucken): was zuletzt für dieses Dokument eingestellt wurde
        {QStringLiteral("doc/print/saved"), false},
        {QStringLiteral("doc/print/range"), 0},
        {QStringLiteral("doc/print/pages"), QString()},
        {QStringLiteral("doc/print/parity"), 0},
        {QStringLiteral("doc/print/copies"), 1},
        {QStringLiteral("doc/print/collate"), true},
        {QStringLiteral("doc/print/paper"), QString()},
        {QStringLiteral("doc/print/orientation"), 0},
        {QStringLiteral("doc/print/scale"), 0},
        {QStringLiteral("doc/print/percent"), 100},
        {QStringLiteral("doc/print/duplex"), 0},
        {QStringLiteral("doc/print/color"), 0},
        {QStringLiteral("doc/print/bitmap"), false},
        {QStringLiteral("doc/print/dpi"), 300},
        {QStringLiteral("doc/label/labels"), 0},
        {QStringLiteral("doc/label/type"), QString()},
        {QStringLiteral("doc/label/name"), QString()},
        {QStringLiteral("doc/label/w"), 0.0},
        {QStringLiteral("doc/label/h"), 0.0},
        {QStringLiteral("doc/label/cols"), 1},
        {QStringLiteral("doc/label/rows"), 1},
        {QStringLiteral("doc/label/left"), 0.0},
        {QStringLiteral("doc/label/top"), 0.0},
        {QStringLiteral("doc/label/hgap"), 0.0},
        {QStringLiteral("doc/label/vgap"), 0.0},
        // Bogengrösse (0 = alte Dokumente: über den Namen), Form (0 Rechteck, 1 rund, 2 oval, 3 CD/DVD), Eckenradius,
        // Aussenradius und Lochradius, weitere Etiketten ausserhalb des Rasters («x,y;x,y»)
        {QStringLiteral("doc/label/sheetW"), 0.0},
        {QStringLiteral("doc/label/sheetH"), 0.0},
        {QStringLiteral("doc/label/shape"), 0},
        {QStringLiteral("doc/label/corner"), 0.0},
        {QStringLiteral("doc/label/outer"), 0.0},
        {QStringLiteral("doc/label/hole"), 0.0},
        {QStringLiteral("doc/label/extra"), QString()},
        // Beim Drucken: erster Platz (1-basiert), 0 jede Seite ein Etikett / 1 füllt den Bogen / 2 n-mal, n, Ränder mitdrucken
        {QStringLiteral("doc/label/start"), 1},
        {QStringLiteral("doc/label/fill"), 0},
        {QStringLiteral("doc/label/repeat"), 2},
        {QStringLiteral("doc/label/marks"), false},
        // Etiketten aus einer Tabelle füllen: Tabelle und Einstellungen als JSON (LabelFill.h), leer = ohne Tabelle
        {QStringLiteral("doc/label/table"), QString()},
        // Etikett für Etikett (LabelModel.h): Gestaltung als JSON, Etikett im Editor (0-basiert), 0 Alle / 1 Nur dieses, 2 = eigene Werte
        {QStringLiteral("doc/label/design"), QString()},
        {QStringLiteral("doc/label/designs"), QString()},
        {QStringLiteral("doc/label/cur"), 0},
        {QStringLiteral("doc/label/scope"), 0},
        {QStringLiteral("doc/label/v"), 0},
        {QStringLiteral("doc/label/names"), 0}, // 1 = Etikett zeigt Platzhalter {Name} statt Daten
        // «Einfach»: Zweck des Etiketts (LabelPurposes.h) und schon benutzte Plätze des ersten Bogens (1-basiert, durch Komma)
        {QStringLiteral("doc/label/purpose"), QString()},
        {QStringLiteral("doc/label/used"), QString()},
        // --- Hintergrund
        {QStringLiteral("doc/background/type"), 0},
        {QStringLiteral("doc/background/color"), QStringLiteral("#ffffff")},
        {QStringLiteral("doc/background/bitmap"), QString()},
        {QStringLiteral("doc/background/linked"), 1},
        {QStringLiteral("doc/background/customSize"), false},
        {QStringLiteral("doc/background/width"), 0.0},
        {QStringLiteral("doc/background/height"), 0.0},
        {QStringLiteral("doc/background/keepRatio"), true},
        {QStringLiteral("doc/background/printExport"), true},
        // --- Hilfslinien
        {QStringLiteral("doc/guides/show"), true},
        {QStringLiteral("doc/guides/snap"), false},
        {QStringLiteral("doc/guides/color"), QStringLiteral("#0000ff")},
        {QStringLiteral("doc/guides/presetColor"), QStringLiteral("#008000")},
        {QStringLiteral("doc/guides/presetMode"), 0},
        {QStringLiteral("doc/guides/presets"), QString()},
        // --- Gitter
        {QStringLiteral("doc/grid/mode"), 0}, // 0 = Linien pro mm, 1 = Abstand in mm
        {QStringLiteral("doc/grid/h"), 0.2},
        {QStringLiteral("doc/grid/v"), 0.2},
        {QStringLiteral("doc/grid/snap"), false},
        {QStringLiteral("doc/grid/show"), false},
        {QStringLiteral("doc/grid/dots"), 0},
        // Grundlinienraster (BaselineGrid): oberste Linie, Abstand, unterste Linie (von unten), mm;
        // verschobene Linien als "Index=Versatz;…". spacing (pt) nur noch zum Lesen älterer Dateien
        {QStringLiteral("doc/grid/baseline/spacing"), 14.0},
        {QStringLiteral("doc/grid/baseline/step"), 5.0},
        {QStringLiteral("doc/grid/baseline/bottom"), 15.0},
        {QStringLiteral("doc/grid/baseline/moved"), QString()},
        {QStringLiteral("doc/grid/baseline/color"), QStringLiteral("#a8bff0")},
        {QStringLiteral("doc/grid/baseline/top"), 15.0},
        {QStringLiteral("doc/grid/baseline/snap"), false},
        {QStringLiteral("doc/grid/baseline/show"), false},
        {QStringLiteral("doc/grid/baseline/text"), true},
        {QStringLiteral("doc/grid/pixel/opacity"), 60.0},
        {QStringLiteral("doc/grid/pixel/color"), QStringLiteral("#e6e6ff")},
        {QStringLiteral("doc/grid/pixel/show"), true},
        {QStringLiteral("doc/grid/pixel/snap"), true},
        // --- Lineale (Schrittweite = Verschiebungsabstand der Masterseite)
        {QStringLiteral("doc/rulers/super"), 2},
        {QStringLiteral("doc/rulers/micro"), 2},
        {QStringLiteral("doc/rulers/sameUnits"), true},
        {QStringLiteral("doc/rulers/units"), 0},
        {QStringLiteral("doc/rulers/unitsV"), 0},
        {QStringLiteral("doc/rulers/scale"), 1.0},
        {QStringLiteral("doc/guides/custom/margin"), 12.7},
        {QStringLiteral("doc/guides/custom/columns"), 3},
        {QStringLiteral("doc/guides/custom/gutter"), 5.0},
        {QStringLiteral("doc/guides/custom/gridH"), 25.4},
        {QStringLiteral("doc/guides/custom/gridV"), 25.4},
        {QStringLiteral("doc/rulers/sameHV"), true},
        {QStringLiteral("doc/rulers/originX"), 0.0},
        {QStringLiteral("doc/rulers/originY"), 0.0},
        {QStringLiteral("doc/rulers/ticks"), 10},
        {QStringLiteral("doc/rulers/moreTicks"), true},
        // --- Speichern, HTML
        {QStringLiteral("doc/save/cmx"), false},
        {QStringLiteral("doc/save/bitmapCompression"), true},
        {QStringLiteral("doc/save/graphicCompression"), true},
        {QStringLiteral("doc/save/patterns"), 0},
        {QStringLiteral("doc/save/blends"), 1},
        {QStringLiteral("doc/html/tolerance"), 0},
        {QStringLiteral("doc/html/whitespace"), 100},
        {QStringLiteral("doc/html/whitespacePos"), 4},
        {QStringLiteral("doc/html/client"), true},
        {QStringLiteral("doc/html/server"), false},
        {QStringLiteral("doc/html/serverType"), 0},

        // --- Global
        // Bildersuche: API-Schlüssel je Archiv (leer = Quelle nicht benutzt)
        {QStringLiteral("global/imageSearch/key/magnific"), QString()},
        {QStringLiteral("global/imageSearch/key/icons8"), QString()},
        {QStringLiteral("global/imageSearch/key/pixabay"), QString()},
        {QStringLiteral("global/imageSearch/key/unsplash"), QString()},
        {QStringLiteral("global/imageSearch/key/pexels"), QString()},
        {QStringLiteral("global/imageSearch/key/adobe"), QString()},
        {QStringLiteral("global/imageSearch/key/getty"), QString()},
        {QStringLiteral("global/imageSearch/key/istock"), QString()},
        {QStringLiteral("global/imageSearch/onlyFree"), true},
        {QStringLiteral("global/imageSearch/kind"), 0},
        // KI (Optionen > Global > KI): Zugänge als JSON, lokal je Benutzer
        {QStringLiteral("global/ai/accounts"), QStringLiteral("[]")},
        {QStringLiteral("global/ai/account"), QString()},
        {QStringLiteral("global/ai/mayWrite"), true},
        // Grafikkarte für die lokalen KI-Modelle: «auto», «cpu» oder Kennung der Karte (aidevice::Adapter::key)
        {QStringLiteral("global/ai/gpu"), QStringLiteral("auto")},
        {QStringLiteral("global/mcp/enabled"), false},
        {QStringLiteral("global/3d/backend"), 0},
        {QStringLiteral("global/mcp/port"), 47811},
        {QStringLiteral("global/mcp/token"), QString()},
        {QStringLiteral("global/mcp/write"), true},
        // Nach neuen Versionen suchen: nur mit Zustimmung (ROKA 16.12.2026, SignPath). Vorgabe ist die Wahl beim
        // Installieren (UpdateCheck des Rechners); ohne sie aus, bis die einmalige Frage beantwortet ist (UpdateCheck.h)
        {QStringLiteral("ws/general/updateCheck"), false},
        {QStringLiteral("global/ai/claudePath"), QString()},
        // Websuche der KI: 0 = SearXNG, 1 = Brave Search
        {QStringLiteral("global/web/provider"), 0},
        {QStringLiteral("global/web/searxng"), QStringLiteral("http://127.0.0.1:8888")},
        {QStringLiteral("global/web/searxngKey"), QString()},
        {QStringLiteral("global/web/braveKey"), QString()},
        {QStringLiteral("global/print/style"), 0},
        {QStringLiteral("global/print/currentOnly"), false},
        {QStringLiteral("global/print/printer"), QString()}, // zuletzt benutzter Drucker
        {QStringLiteral("global/print/driver"), QString()},
        {QStringLiteral("global/print/textAsGraphics"), false},
        {QStringLiteral("global/print/softwareClip"), false},
        {QStringLiteral("global/print/bitmapChunks"), false},
        {QStringLiteral("global/print/beziers"), false},
        {QStringLiteral("global/print/bands"), false},
        {QStringLiteral("global/print/pageSize"), false},
        // Papier beim Drucken: 0 = nach der Seite drehen (je Bogen), 1 = Hochformat, 2 = Querformat
        {QStringLiteral("global/print/orientation"), 0},
        {QStringLiteral("global/bitmapfx/preview"), 3},
        {QStringLiteral("global/bitmapfx/lastValues"), false},
        {QStringLiteral("global/filters/inactive"), QString()},
        {QStringLiteral("global/filters/associate"), QStringLiteral("vek")},
        {QStringLiteral("global/templates/global"), QString()},
        {QStringLiteral("global/templates/local"), QString()},
        {QStringLiteral("global/ci/folder"), QString()}, // globaler CI-Ordner (CiSupport.h), leer = Vorgabe
        {QStringLiteral("global/color/spotPalette"), 0},
        {QStringLiteral("global/color/pantone"), 0},
        {QStringLiteral("global/color/paletteDialog"), true},
        // QR-Rechnung (Optionen > Global > QR-Rechnung): Zahlungsempfänger für alle QR-Rechnungen mit «Zahlungsempfänger
        // aus den Optionen»; Währung (0 CHF, 1 EUR) und Sprache (0 Sprache der Seite, 1–5 de fr it en rm) neuer QR-Rechnungen
        // «Meine Adresse» (Absenderetiketten in «Einfach»); leer = Zahlungsempfänger der QR-Rechnung
        {QStringLiteral("global/me/name"), QString()},
        {QStringLiteral("global/me/street"), QString()},
        {QStringLiteral("global/me/postalCode"), QString()},
        {QStringLiteral("global/me/town"), QString()},
        {QStringLiteral("global/qrbill/account"), QString()},
        {QStringLiteral("global/qrbill/name"), QString()},
        {QStringLiteral("global/qrbill/street"), QString()},
        {QStringLiteral("global/qrbill/building"), QString()},
        {QStringLiteral("global/qrbill/postalCode"), QString()},
        {QStringLiteral("global/qrbill/town"), QString()},
        {QStringLiteral("global/qrbill/country"), QStringLiteral("CH")},
        {QStringLiteral("global/qrbill/currency"), 0},
        {QStringLiteral("global/qrbill/language"), 0},
    };
    return table;
}

QString settingsKey(const QString& key)
{
    return QStringLiteral("options/") + key;
}

} // namespace

Options& Options::instance()
{
    static Options options;
    return options;
}

Options::Options() = default;

void Options::attach(Editor* editor)
{
    if (m_editor)
        m_editor->disconnect(this);
    m_editor = editor;
    if (m_editor) {
        connect(m_editor, &Editor::documentChanged, this, &Options::changed);
        connect(m_editor, &Editor::documentReplaced, this, &Options::changed);
        connect(m_editor, &QObject::destroyed, this, [this] { m_editor = nullptr; });
    }
    emit changed();
}

bool Options::known(const QString& key) const
{
    return defaults().contains(key);
}

QVariant Options::defaultValue(const QString& key) const
{
    // Schulen und Vereine geben die Frage nach der Perspektive für den ganzen Rechner vor (AskPerspective)
    if (key == QLatin1String("ws/general/askPerspective"))
        if (const std::optional<bool> ask = perspective::machinePolicy().ask)
            return *ask;
    // Wahl beim Installieren «Automatisch nach neuen Versionen suchen» (Setup, MSI UPDATECHECK)
    if (key == QLatin1String("ws/general/updateCheck"))
        if (const std::optional<bool> update = perspective::machinePolicy().updateCheck)
            return *update;
    return defaults().value(key);
}

QVariant Options::value(const QString& key) const
{
    const QVariant fallback = defaultValue(key);
    if (isDocument(key)) {
        if (!m_editor)
            return fallback;
        const QJsonObject& doc = m_editor->document().masterPage().options();
        QJsonValue v = doc.value(key);
        // Ältere Dateien: Abstand des Grundlinienrasters in pt
        if (v.isUndefined() && key == QLatin1String("doc/grid/baseline/step")
            && doc.contains(QLatin1String("doc/grid/baseline/spacing")))
            v = doc.value(QLatin1String("doc/grid/baseline/spacing")).toDouble() * 25.4 / 72.0;
        if (v.isUndefined() && key == QLatin1String("doc/grid/baseline/text"))
            return doc.value(QLatin1String("doc/grid/baseline/show")).toBool(false);
        if (v.isUndefined())
            return fallback;
        QVariant result = v.toVariant();
        if (fallback.isValid())
            result.convert(fallback.metaType());
        return result;
    }
    QVariant result = QSettings().value(settingsKey(key), fallback);
    if (fallback.isValid() && result.metaType() != fallback.metaType())
        result.convert(fallback.metaType());
    return result;
}

void Options::apply(const QVariantMap& values, const QString& label)
{
    // Globaler Vorlagenordner: Wahl des Benutzers auch unter HKCU\Software\TANGENTA (Gruppenrichtlinien, ROKA 03.12.)
    if (values.contains(QStringLiteral("global/templates/global")))
        templates::storeUserGlobalFolder(values.value(QStringLiteral("global/templates/global")).toString());
    if (values.contains(QStringLiteral("global/ci/folder")))
        cisupport::storeUserGlobalFolder(values.value(QStringLiteral("global/ci/folder")).toString());
    if (values.contains(QStringLiteral("global/templates/local")))
        templates::storeUserLocalFolder(values.value(QStringLiteral("global/templates/local")).toString());
    bool any = false;
    QJsonObject docOptions;
    bool docChanged = false;
    if (m_editor)
        docOptions = m_editor->document().masterPage().options();
    QSettings settings;
    for (auto it = values.cbegin(); it != values.cend(); ++it) {
        if (value(it.key()) == it.value())
            continue;
        if (isDocument(it.key())) {
            if (!m_editor)
                continue;
            // Nur Abweichungen von der Vorgabe speichern (Mengentext am Raster immer ausdrücklich)
            if (it.value() == defaultValue(it.key()) && it.key() != QLatin1String("doc/grid/baseline/text")
                && !(it.key() == QLatin1String("doc/grid/baseline/step")
                     && docOptions.contains(QLatin1String("doc/grid/baseline/spacing"))))
                docOptions.remove(it.key());
            else
                docOptions.insert(it.key(), QJsonValue::fromVariant(it.value()));
            docChanged = true;
            // Raster zum ersten Mal eingeblendet: Mengentext richtet sich ab jetzt danach, auch wenn
            // das Raster später wieder ausgeblendet wird
            if (it.key() == QLatin1String("doc/grid/baseline/show") && it.value().toBool()
                && !docOptions.contains(QLatin1String("doc/grid/baseline/text"))
                && !values.contains(QLatin1String("doc/grid/baseline/text")))
                docOptions.insert(QLatin1String("doc/grid/baseline/text"), true);
        } else {
            settings.setValue(settingsKey(it.key()), it.value());
            any = true;
        }
    }
    // QR-Rechnung: Zahlungsempfänger sofort an die QR-Rechnungen weitergeben (vor changed(): Zeichenfläche neu)
    for (auto it = values.cbegin(); it != values.cend(); ++it)
        if (it.key().startsWith(QLatin1String("global/qrbill/"))) {
            qrbill::setOptionsCreditor(qrBillCreditor());
            break;
        }
    if (docChanged) {
        // Löst über documentChanged auch changed() aus
        Transaction tx(m_editor->document(), label.isEmpty() ? tr("Optionen") : label);
        tx.modify<Page>(m_editor->document().masterPage().id(), [&docOptions](Page& p) { p.setOptions(docOptions); });
        tx.commit();
    } else if (any) {
        emit changed();
    }
}

QStringList Options::unitNames()
{
    return {tr("Millimeter"), tr("Zentimeter"), tr("Meter"), tr("Zoll"), tr("Punkt"), tr("Pixel"), tr("Pica"),
            tr("Kilometer"), tr("Fuss")};
}

QString Options::unitSymbol(int unit)
{
    static const char* symbols[] = {"mm", "cm", "m", "in", "pt", "px", "pc", "km", "ft"};
    return QLatin1String(symbols[std::clamp(unit, 0, 8)]);
}

double Options::unitInMm(int unit)
{
    static const double mm[] = {1.0, 10.0, 1000.0, 25.4, 25.4 / 72.0, 25.4 / 96.0, 25.4 / 6.0, 1000000.0, 304.8};
    return mm[std::clamp(unit, 0, 8)];
}

int Options::rulerUnit(bool horizontal) const
{
    if (horizontal || flag(QStringLiteral("doc/rulers/sameHV")))
        return integer(QStringLiteral("doc/rulers/units"));
    return integer(QStringLiteral("doc/rulers/unitsV"));
}

double Options::rulerValue(double mm, bool horizontal) const
{
    const double origin = number(horizontal ? QStringLiteral("doc/rulers/originX") : QStringLiteral("doc/rulers/originY"));
    const double scale = std::max(1e-9, number(QStringLiteral("doc/rulers/scale")));
    return (mm - origin) * scale / unitInMm(rulerUnit(horizontal));
}

QString Options::positionText(const QPointF& mm) const
{
    const int decimals = std::clamp(integer(QStringLiteral("ws/edit/precision")), 0, 6);
    // Sprache der Oberfläche: Deutsch mit Komma (12,500 ; 7,250), Englisch mit Punkt
    const QLocale locale = uiLocale();
    const QString x = locale.toString(rulerValue(mm.x(), true), 'f', decimals);
    const QString y = locale.toString(rulerValue(mm.y(), false), 'f', decimals);
    return QStringLiteral("( %1 ; %2 ) %3").arg(x, y, unitSymbol(rulerUnit(true)));
}

autocorrect::Settings Options::autocorrectSettings() const
{
    autocorrect::Settings s;
    s.capitalizeSentences = flag(QStringLiteral("ws/text/autocorrect/capSentence"));
    s.fixTwoCaps = flag(QStringLiteral("ws/text/autocorrect/twoCaps"));
    s.capitalizeDays = flag(QStringLiteral("ws/text/autocorrect/dayNames"));
    s.language = autocorrect::Settings::Language(std::clamp(integer(QStringLiteral("ws/text/autocorrect/language")), 0, 3));
    s.typographicQuotes = flag(QStringLiteral("ws/text/autocorrect/typoQuotes"));
    s.straightAfterNumbers = flag(QStringLiteral("ws/text/autocorrect/numbersStraight"));
    auto quote = [this](const QString& key, const QString& fallback) {
        const QString v = value(key).toString();
        return v.isEmpty() ? fallback : v;
    };
    s.singleOpen = quote(QStringLiteral("ws/text/autocorrect/singleOpen"), s.singleOpen);
    s.singleClose = quote(QStringLiteral("ws/text/autocorrect/singleClose"), s.singleClose);
    s.doubleOpen = quote(QStringLiteral("ws/text/autocorrect/doubleOpen"), s.doubleOpen);
    s.doubleClose = quote(QStringLiteral("ws/text/autocorrect/doubleClose"), s.doubleClose);
    s.replaceText = flag(QStringLiteral("ws/text/autocorrect/replace"));
    s.replacements = autocorrect::Settings::parseReplacements(value(QStringLiteral("ws/text/autocorrect/replacements")).toString());
    return s;
}

QList<Guide> Options::presetGuides(const QSizeF& page, const QVariantMap& pending) const
{
    auto val = [&](const QString& key) { return pending.contains(key) ? pending.value(key) : value(key); };
    QList<Guide> g;
    auto box = [&](double inset) {
        g << Guide::vertical(inset, 0, true) << Guide::vertical(page.width() - inset, 0, true)
          << Guide::horizontal(inset, 0, true) << Guide::horizontal(page.height() - inset, 0, true);
    };
    if (val(QStringLiteral("doc/guides/presetMode")).toInt() == 1) {
        // Benutzerdefiniert: Ränder, Spalten mit Abstand, Hilfslinienraster
        const double margin = val(QStringLiteral("doc/guides/custom/margin")).toDouble();
        if (margin > 0)
            box(margin);
        const int columns = val(QStringLiteral("doc/guides/custom/columns")).toInt();
        const double gutter = val(QStringLiteral("doc/guides/custom/gutter")).toDouble();
        if (columns > 1) {
            const double inner = page.width() - 2 * margin;
            const double col = (inner - (columns - 1) * gutter) / columns;
            for (int i = 1; i < columns; ++i) {
                const double x = margin + i * col + (i - 1) * gutter;
                g << Guide::vertical(x, 0, true) << Guide::vertical(x + gutter, 0, true);
            }
        }
        const double gh = val(QStringLiteral("doc/guides/custom/gridH")).toDouble();
        const double gv = val(QStringLiteral("doc/guides/custom/gridV")).toDouble();
        if (gh > 0 && gv > 0 && val(QStringLiteral("doc/guides/presets")).toString().contains(QLatin1String("grid"))) {
            for (double x = gh; x < page.width(); x += gh)
                g << Guide::vertical(x, 0, true);
            for (double y = gv; y < page.height(); y += gv)
                g << Guide::horizontal(y, 0, true);
        }
        return g;
    }
    const QStringList on = val(QStringLiteral("doc/guides/presets")).toString().split(QLatin1Char(','), Qt::SkipEmptyParts);
    if (on.contains(QLatin1String("cm")))
        box(10.0);
    if (on.contains(QLatin1String("bleed"))) {
        const double bleed = val(QStringLiteral("doc/page/bleed")).toDouble();
        box(-(bleed > 0 ? bleed : 3.175));
    }
    if (on.contains(QLatin1String("page")))
        box(0.0);
    if (on.contains(QLatin1String("printable")))
        box(4.233); // übliche Druckerränder (1/6 Zoll)
    if (on.contains(QLatin1String("columns"))) {
        // Dreispaltiges Rundschreiben: halber Zoll Rand, 3 Spalten, 1/4 Zoll Abstand
        const double margin = 12.7, gutter = 6.35;
        box(margin);
        const double col = (page.width() - 2 * margin - 2 * gutter) / 3.0;
        for (int i = 1; i < 3; ++i) {
            const double x = margin + i * col + (i - 1) * gutter;
            g << Guide::vertical(x, 0, true) << Guide::vertical(x + gutter, 0, true);
        }
    }
    if (on.contains(QLatin1String("grid"))) {
        for (double x = 25.4; x < page.width(); x += 25.4)
            g << Guide::vertical(x, 0, true);
        for (double y = 25.4; y < page.height(); y += 25.4)
            g << Guide::horizontal(y, 0, true);
    }
    if (on.contains(QLatin1String("origin")))
        g << Guide::vertical(0, 0, true) << Guide::horizontal(0, 0, true);
    return g;
}

void Options::resetWorkspace()
{
    QSettings().remove(QStringLiteral("options"));
    qrbill::setOptionsCreditor(qrBillCreditor());
    emit changed();
}

qrbill::Creditor Options::qrBillCreditor() const
{
    qrbill::Creditor c;
    c.account = text(QStringLiteral("global/qrbill/account")).trimmed();
    c.address.name = text(QStringLiteral("global/qrbill/name")).trimmed();
    c.address.street = text(QStringLiteral("global/qrbill/street")).trimmed();
    c.address.building = text(QStringLiteral("global/qrbill/building")).trimmed();
    c.address.postalCode = text(QStringLiteral("global/qrbill/postalCode")).trimmed();
    c.address.town = text(QStringLiteral("global/qrbill/town")).trimmed();
    c.address.country = text(QStringLiteral("global/qrbill/country")).trimmed().toUpper();
    return c;
}

QVariantMap Options::qrBillCreditorValues(const qrbill::Creditor& c)
{
    return {{QStringLiteral("global/qrbill/account"), c.account.trimmed()},
            {QStringLiteral("global/qrbill/name"), c.address.name.trimmed()},
            {QStringLiteral("global/qrbill/street"), c.address.street.trimmed()},
            {QStringLiteral("global/qrbill/building"), c.address.building.trimmed()},
            {QStringLiteral("global/qrbill/postalCode"), c.address.postalCode.trimmed()},
            {QStringLiteral("global/qrbill/town"), c.address.town.trimmed()},
            {QStringLiteral("global/qrbill/country"), c.address.country.trimmed().isEmpty() ? QStringLiteral("CH") : c.address.country.trimmed().toUpper()}};
}

void Options::setQrBillCreditor(const qrbill::Creditor& creditor)
{
    apply(qrBillCreditorValues(creditor));
}

void Options::publishQrBillCreditor()
{
    qrbill::setOptionsCreditor(qrBillCreditor());
    qrbill::setOptionsAvailable(true);
}

} // namespace vek
