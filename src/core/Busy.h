#pragma once

#include <QString>

#include <atomic>
#include <functional>
#include <memory>

namespace vek::busy {

// Fortschritt langer Vorgänge (Speichern, PDF, Drucken, Export) für die Statusleiste (ROKA 27.11.: unten rechts
// wie im Nachrichtenbereich von Zeichenprogrammen ein Balken mit «Datei wird gespeichert …»).
// Der Kern meldet nur Schritte; die Oberfläche zeigt sie an. Ohne Anzeige (Tests, Kommandozeile) geschieht nichts.
// Blocking: das Fenster wartet (Sanduhr). Background: es rechnet im Hintergrund weiter, das Fenster bleibt bedienbar
// (Pfeil mit Sanduhr); beide Arten zählen getrennt, ein Speichern während Hintergrundeffekten zeigt also trotzdem an.
enum class Kind { Blocking, Background };
struct Handler {
    std::function<void(const QString& what, Kind kind)> begin;
    std::function<void(int done, int total)> step;
    std::function<void(Kind kind)> end;
};
void setHandler(Handler handler);

// Ein Vorgang: zeigt den Text, solange das Objekt lebt. Verschachtelte Vorgänge derselben Art melden in den äusseren.
class Scope {
public:
    explicit Scope(const QString& what, Kind kind = Kind::Blocking);
    ~Scope();
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
    void step(int done, int total);

private:
    Kind m_kind = Kind::Blocking;
    bool m_counted = false;
    bool m_outer = false;
};

// Schritt des laufenden blockierenden Vorgangs (falls einer läuft)
void step(int done, int total);

// Fortschritt einer Rechnung in einem Hintergrundfaden (Bildeffekte): wer rechnen lässt, hängt einen Zähler (Promille)
// an den Faden, die Rechnung meldet mit report() ihren Anteil. Ohne Zähler geschieht nichts.
class ThreadProgress {
public:
    explicit ThreadProgress(std::shared_ptr<std::atomic<int>> permille);
    ~ThreadProgress();
    ThreadProgress(const ThreadProgress&) = delete;
    ThreadProgress& operator=(const ThreadProgress&) = delete;

private:
    std::shared_ptr<std::atomic<int>> m_target;
    std::atomic<int>* m_previous = nullptr;
};
// Anteil 0..1 der laufenden Rechnung in diesem Faden
void report(double fraction);

} // namespace vek::busy
