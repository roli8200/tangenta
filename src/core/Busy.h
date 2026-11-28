#pragma once

#include <QString>

#include <functional>

namespace vek::busy {

// Fortschritt langer Vorgänge (Speichern, PDF, Drucken, Export) für die Statusleiste (ROKA 27.11.: unten rechts
// wie im Nachrichtenbereich von Zeichenprogrammen ein Balken mit «Datei wird gespeichert …»).
// Der Kern meldet nur Schritte; die Oberfläche zeigt sie an. Ohne Anzeige (Tests, Kommandozeile) geschieht nichts.
struct Handler {
    std::function<void(const QString& what)> begin;
    std::function<void(int done, int total)> step;
    std::function<void()> end;
};
void setHandler(Handler handler);

// Ein Vorgang: zeigt den Text, solange das Objekt lebt. Verschachtelte Vorgänge melden in den äusseren.
class Scope {
public:
    explicit Scope(const QString& what);
    ~Scope();
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
    void step(int done, int total);

private:
    bool m_outer = false;
};

// Schritt des laufenden Vorgangs (falls einer läuft)
void step(int done, int total);

} // namespace vek::busy
