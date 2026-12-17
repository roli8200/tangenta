#pragma once
// Startzeiten messen (tangenta --startup-trace DATEI, ROKA 17.12.2026): jede Phase des Starts mit Beginn und Dauer
// seit Programmstart, verschachtelt; ohne die Option kostet eine Messstelle nur eine Abfrage
#include <QString>

#include <optional>

namespace vek::startuptrace {

// Messung einschalten (ganz am Anfang von main); Zeitnullpunkt ist der Aufruf
void begin(const QString& file);
bool active();
// Zeitpunkt ohne Dauer (z. B. «Fenster sichtbar»)
void mark(const char* phase);
// Millisekunden seit begin() (0 ohne Messung)
double elapsedMs();
// Messung abschliessen und die Datei schreiben; false, wenn sie sich nicht schreiben lässt
bool finish(const QString& summary = {});

// Dauer eines Abschnitts (Konstruktor bis Destruktor), Einrückung nach Verschachtelung
class Scope
{
public:
    explicit Scope(const char* phase);
    ~Scope();
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;

private:
    const char* m_phase = nullptr;
    qint64 m_start = -1;
    int m_index = -1;
};

// Aufeinanderfolgende Abschnitte: next() schliesst den vorigen und beginnt den nächsten
class Steps
{
public:
    void next(const char* phase)
    {
        m_current.reset();
        if (active())
            m_current.emplace(phase);
    }
    void done() { m_current.reset(); }

private:
    std::optional<Scope> m_current;
};

} // namespace vek::startuptrace
