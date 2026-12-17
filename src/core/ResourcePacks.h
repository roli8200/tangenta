#pragma once
// Daten ausserhalb der exe (ROKA 17.12.2026): Qt-Binärressourcen (.rcc) neben dem Programm, erst bei Bedarf
// angemeldet. Die Pfade «:/…» bleiben dieselben wie eingebettet; das Anmelden bildet die Datei nur in den Speicher ab.
//   lang/<sprache>.rcc   Oberflächenübersetzung :/i18n/tangenta_<sprache>.qm und Hilfe :/help/<sprache>/ (de: nur Hilfe)
//   lang/help-images.rcc Bilder der Hilfe :/help/img/
//   data/elements.rcc    «Einfach» › Elemente: Tabler-Symbole und Stichwörter :/elements/
//   data/styles.rcc      Stilvorlagen der Bildeffekte :/styles/
//   data/rt.rcc          Rechenkerne des Raytracers für die Grafikkarte :/rt/
//   data/elements-<abschnitt>.rcc  «Einfach»: Formen, Linien, Striche, Sticker, Rahmen, Hintergründe, «Mehr», Textdesigns,
//                        Layouts, Paletten :/elements/<abschnitt>/ (src/app/ElementData.h)
//   data/hyphenation.rcc Trennmuster :/hyphenation/
//   data/fonts.rcc       Schriftlisten :/fonts/googlefonts.tsv, :/fonts/fonts-recommended.json
//   data/export-templates.rcc  Vorlagen des CDR- und DXF-Exports :/cdr/, :/dxf/
// In der exe bleibt nur, was das erste Fenster braucht (Symbole, Programmzeichen).
#include <QString>
#include <QStringList>

namespace vek::resourcepacks {

// Ordner mit lang/ und data/: neben der exe, im Mac-Paket unter Resources, unter Linux share/tangenta
QString directory();
// Datei relativ zu directory() einmal anmelden; false, wenn sie fehlt oder unlesbar ist
bool ensure(const QString& relativePath);
// Sprachpaket der Oberfläche (beim Start nur die aktive Sprache)
bool ensureLanguage(const QString& code);
// Hilfe in allen Sprachen samt Bildern (beim Öffnen der Hilfe, Befehlssuche über Hilfetexte)
void ensureHelp();
// Sprachen mit eigenem Paket (Kürzel aus lang/*.rcc)
QStringList languages();

} // namespace vek::resourcepacks
