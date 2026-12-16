#pragma once

#include "Node.h"

#include <QColor>
#include <QList>
#include <QString>
#include <QTransform>

namespace vek {

class Canvas;
class Editor;

// Prüfen vor «PDF für die Druckerei» (ROKA 15.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil C): eine
// verständliche Liste je Objekt mit «Gehe zu» und, wo es geht, «Beheben» (ein Rückgängig-Schritt). Geprüft werden
// Text und wichtige Objekte im Sicherheitsabstand oder im Anschnitt, randabfallende Objekte ohne vollen Anschnitt,
// Bilder unter 300 dpi (Abhilfe «Auflösung mit KI erhöhen»), liegen gebliebene Platzhalter (leere Fotorahmen und
// Bildzellen, Mustertext), sehr kleine Schrift und schwacher Kontrast. Dazu kommen die Verstösse gegen das CI
// (ci::check) und die übrigen Befunde der PDF-Vorabkontrolle (pdfexport::preflight: Schriften, QR-Rechnung, Haarlinien,
// RGB …). Ohne Oberfläche; die Liste zeigt PrintCheckDialog.
namespace printcheck {

enum class Kind {
    CutOff,           // Text oder wichtiges Objekt ragt über den Schnitt
    SafetyMargin,     // zu nah am Schnitt (innerhalb des Sicherheitsabstands)
    MissingBleed,     // reicht an den Rand, aber nicht ganz in den Anschnitt (oder endet knapp davor)
    LowResolution,    // Bild unter 300 dpi
    EmptyFrame,       // leerer Fotorahmen («Foto hierher ziehen»)
    EmptyPictureCell, // leere Bildzellen einer Tabelle
    SampleText,       // Mustertext aus Layout, Textregister oder Vorlage
    SmallText,        // Schrift unter 6 pt
    WeakContrast,     // Schrift hebt sich kaum vom Hintergrund ab
    Ci,               // Farbe oder Schrift gehört nicht zum verknüpften CI
    General,          // übrige Befunde der PDF-Vorabkontrolle
};

enum class Severity { Info, Warning, Error };

// Was «Beheben» tut
enum class Fix {
    None,
    MoveInside,    // um transform nach innen rücken (in den sicheren Bereich)
    ExtendToBleed, // mit transform bis an den Rand des Anschnitts ziehen
    Upscale,       // «Auflösung mit KI erhöhen …» (Dialog; das macht der Aufrufer)
    Remove,        // leeren Rahmen bzw. Mustertext entfernen
    EnlargeText,   // kleine Stellen auf value pt vergrössern
    TextColor,     // Schrift in color (Schwarz oder Weiss, was mehr Kontrast gibt)
};

struct Finding {
    Kind kind = Kind::General;
    Severity severity = Severity::Warning;
    QString title;
    QString detail;
    int page = -1;                  // 0-basiert, -1 = ganzes Dokument
    NodeId object = InvalidNodeId;  // «Gehe zu»
    Fix fix = Fix::None;
    QString fixText;                // was «Beheben» tut (Kurzinfo)
    QTransform transform;           // MoveInside, ExtendToBleed
    double value = 0.0;             // EnlargeText: Mindestgrösse in pt; WeakContrast: Kontrast
    QColor color;                   // TextColor
};

struct Settings {
    QList<int> pages;         // 0-basiert, leer = alle
    double bleed = 3.0;       // Anschnitt in mm
    double safety = 4.0;      // Sicherheitsabstand in mm
    double printDpi = 300.0;  // darunter: Hinweis
    double blurryDpi = 150.0; // darunter: «unscharf»
    double minTextPt = 6.0;
    double minContrast = 3.0; // WCAG für grosse Schrift
    bool ci = true;
    bool preflight = true;
};

// Vorgaben für «PDF für die Druckerei»: Anschnitt wie beim Herunterladen, Sicherheitsabstand aus der Option
Settings settingsFor(const QList<int>& pages);
// Sicherheitsabstand (Optionen ws/display/safetyDistance, Vorgabe 4 mm); die Linie zeigt ws/display/safetyMargin
double safetyDistance();

QList<Finding> run(const Canvas& canvas, const Settings& settings);
// Warnungen und Fehler (Hinweise zählen nicht)
int problemCount(const QList<Finding>& findings);
// Beheben im Dokument (ein Rückgängig-Schritt); Upscale und None: false (der Aufrufer öffnet den Dialog)
bool apply(Editor& editor, const Finding& finding);

// Mustertext? Die Texte der Layouts, des Registers «Text» (in der Sprache der Oberfläche und auf Deutsch) und
// «Lorem ipsum». Texte der Schriftkombinationen tragen ihren Mustertext als Marke (TextObject::sampleText) und zählen,
// solange sie unverändert sind (TextObject::isUnchangedSample), unabhängig von der Sprache
bool isSampleText(const QString& plainText);

} // namespace printcheck
} // namespace vek
