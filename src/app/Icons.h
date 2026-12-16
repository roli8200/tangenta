#pragma once

#include <QCursor>
#include <QIcon>
#include <QString>

namespace vek {

// Symbol aus :/icons/<name>.svg. Wird bei Bedarf in genau der benötigten Pixelgrösse aus
// dem SVG gerendert und bleibt so bei jeder Skalierung scharf. Rendert selbst über
// QSvgRenderer, damit kein SVG-Plugin zur Laufzeit nötig ist.
// Im dunklen Farbschema mit gespiegelter Helligkeit (dunkle Striche werden hell, farbige Akzente bleiben).
QIcon icon(const QString& name);
// Dasselbe Symbol immer in den Originalfarben: für Mauszeiger und alles, was über der Zeichnung liegt
QIcon originalIcon(const QString& name);

// Mauszeiger für Werkzeuge ohne Spitze im Symbol: Pfeil (Spitze = Klickpunkt) mit dem Symbol klein daneben
QCursor arrowCursor(const QString& iconName);

} // namespace vek
