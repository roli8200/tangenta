#pragma once

class QWidget;

namespace vek::directml {

// DirectML im Programm nachladen (ROKA 16.12.2026): fehlt DirectML.dll (Offline-Setup, MSI ohne Netz, tragbare Fassung)
// und ist «Grafikkarte für KI-Modelle» nicht «Prozessor», bietet TANGENTA beim ersten Rechnen mit einer Grafikkarte
// einmal an, DirectML von nuget.org zu laden (sagt vorher was, woher, wie gross, welche Lizenz). Geladen wird nach
// matting::directMlDirectory() (ohne Administratorrechte), mit derselben Quelle und Prüfung wie Setup und MSI.

// Die Frage (objectName «directMlOffer») und das Laden mit Fortschritt; einmal je Benutzer (QSettings
// ai/directMlOffered). true = geladen und eingerichtet.
bool offer(QWidget* parent);
// Beim Programmstart (nicht in Tests): Matting meldet fehlendes DirectML, die Frage erscheint dann im Hauptfenster
void installOffer(QWidget* window);

} // namespace vek::directml
