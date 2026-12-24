#pragma once

#include "PdfSettings.h"

#include <QList>
#include <QString>
#include <QStringList>

namespace vek {

class Canvas;

namespace impose {
struct Result;
}

namespace pdfexport {

// Befund der Vorabkontrolle (Registerkarte "Keine Probleme" / "n Probleme")
struct Issue {
    enum class Severity { Info, Warning, Error };
    Severity severity = Severity::Warning;
    QString title;
    QString detail;
    // Art für Aufrufer, die einzelne Befunde selbst genauer prüfen (Prüfen vor dem Druck): «lowres», «overhang»,
    // «ghostscript», «rgb»; sonst leer
    QString id;
};

// Vorabkontrolle: Bitmaps mit zu wenig Auflösung, Haarlinien, Objekte über den
// Seitenrand ohne Anschnitt, Transparenz bei PDF/X-1a und PDF/A-1, fehlende oder gesperrte
// Schriften, RGB in CMYK-Ausgabe, Verschlüsselung bei PDF/X/A, fehlendes Ghostscript …
QList<Issue> preflight(const Canvas& canvas, const PdfSettings& settings);
int problemCount(const QList<Issue>& issues); // Warnungen und Fehler

// "Als PDF freigeben": Qt schreibt die Seiten (mit Anschnitt, Druckermarken und echter Schrift),
// Ghostscript übernimmt Farbumwandlung, PDF/X/A, Bildkomprimierung, Schriften, Verschlüsselung,
// Dokumentinfo, Lesezeichen, Startansicht, Endformat-/Anschnittrahmen und Skizzen.
// notes: was ohne Ghostscript nicht umgesetzt werden konnte
bool exportPdf(const Canvas& canvas, const QString& path, const PdfSettings& settings, QString* error = nullptr,
               QStringList* notes = nullptr);
// «Als PDF freigeben» für das Dokument: im Etikettendokument die Bögen wie «PDF für die Druckerei» (eine Seite ist dort
// ein Etikett; ROKA 24.12.2026, aus Short 95-4), sonst exportPdf
bool exportDocumentPdf(const Canvas& canvas, const QString& path, const PdfSettings& settings, QString* error = nullptr,
                       QStringList* notes = nullptr);

// Ausgeschossene Bogen (Ausschiessen › Als PDF speichern) mit denselben Einstellungen: Text als Schrift oder Kurven,
// Farben, PDF/X/A, Komprimierung, Kennwörter … Exportbereich, Anschnitt und Marken legt das Ausschiessen fest.
// sideNames: Lesezeichen je Bogenseite
bool exportImposedPdf(const Canvas& canvas, const QString& path, const impose::Result& result, const QList<int>& pages, const QString& title,
                      const QStringList& sideNames, const PdfSettings& settings, QString* error = nullptr, QStringList* notes = nullptr);

} // namespace pdfexport
} // namespace vek
