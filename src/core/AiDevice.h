#pragma once

#include <QList>
#include <QString>

#include <functional>

namespace vek::aidevice {

// Wo die lokalen KI-Modelle (ONNX Runtime) rechnen: Grafikkarte oder Prozessor (ROKA 14.12.2026: «Beste Qualität» beim
// Hochrechnen brauchte auf dem Prozessor eine halbe Stunde je Kalenderfoto).
//
// Rechenwege je System, der schnellste zuerst; jeder nur, wenn seine Bibliothek und der Treiber da sind:
//   Windows: DirectML (in ONNX Runtime eingebaut), dann WebGPU über Direct3D 12 (Erweiterung)
//   Linux:   WebGPU über Vulkan (Erweiterung), dann CUDA (Erweiterung, nur wenn CUDA und cuDNN installiert sind)
//   macOS:   noch keiner (später WebGPU über Metal oder CoreML)
// Der Prozessor geht immer und kommt immer zuletzt. Scheitert eine Karte an einem Modell (Speicher, Treiber, fehlende
// Rechenart), rechnet es auf dem Prozessor weiter; das wird je Modell und Karte gemerkt und einmal gemeldet.
enum class Provider { Cpu, DirectML, WebGpu, Cuda };
// Name für die Oberfläche: «DirectML», «WebGPU», «CUDA», «Prozessor»
QString providerName(Provider provider);
// Rechenwege dieses Systems ohne den Prozessor, der schnellste zuerst
QList<Provider> platformProviders();

// Eine Grafikkarte, wie ONNX Runtime sie meldet: ein Eintrag je Karte, auch wenn mehrere Rechenwege zu ihr führen
struct Adapter {
    QString name;               // «NVIDIA Quadro P620»
    quint32 vendorId = 0;       // PCI: 0x10de NVIDIA, 0x8086 Intel, 0x1002 AMD
    quint32 deviceId = 0;
    qint64 memoryMB = 0;        // eigener Grafikspeicher (0 = unbekannt)
    bool discrete = true;       // false = Grafik im Prozessor (teilt den Arbeitsspeicher)
    int index = 0;              // Nummer der Karte (Windows: DXGI; sonst Reihenfolge beim Rechenweg)
    QList<Provider> providers;  // Wege zu dieser Karte, der schnellste zuerst
    // Kennung für die Einstellung, z.B. «10de:1cb6:0»; bleibt beim Neustart gleich
    QString key() const;
    // «NVIDIA Quadro P620 (2 GB)»
    QString label() const;
};

// Was ein Modell von der Karte braucht (gemessen 14.12.2026 auf Quadro P620 mit 2 GB und UHD Graphics 630, Matting.cpp)
struct Needs {
    bool gpu = true;           // false: immer auf dem Prozessor (z.B. quantisierte Modelle: dort nicht schneller, andere Werte)
    qint64 minMemoryMB = 0;    // so viel eigener Grafikspeicher muss die Karte haben (0 = genügt jede)
    bool integrated = false;   // darf auf der Grafik im Prozessor laufen (dort lohnt sich nur Rechnen am Stück)
};

// Ein Versuch: Rechenweg und Karte (Index in der Kartenliste; -1 = Prozessor)
struct Attempt {
    Provider provider = Provider::Cpu;
    int adapter = -1;
    bool operator==(const Attempt& other) const = default;
};

// Einstellung «Grafikkarte für KI-Modelle» (Optionen > Global > KI, Schlüssel global/ai/gpu): «auto», «cpu» oder Adapter::key()
inline constexpr const char* kAuto = "auto";
inline constexpr const char* kCpu = "cpu";

// Karte für «Automatisch»: die eigenständige mit dem meisten Speicher, ohne eigenständige die im Prozessor; -1 = keine
int automaticAdapter(const QList<Adapter>& adapters);
// Reihenfolge der Versuche für ein Modell (rein, ohne ONNX Runtime). «auto» nimmt automaticAdapter(), eine genannte
// Karte sich selbst (fehlt sie, wie «auto»), «cpu» keine. Die Karte muss die Bedürfnisse des Modells erfüllen, sonst
// gleich der Prozessor. Je Karte ihre Rechenwege der Reihe nach, der Prozessor immer zuletzt. failed: Versuche, die
// schon gescheitert sind (werden übersprungen).
QList<Attempt> plan(const QList<Adapter>& adapters, const QString& setting, const Needs& needs,
                    const std::function<bool(const Attempt&)>& failed = {});
// Kennung eines Versuchs für das Gedächtnis der Rückfälle und die gemessenen Zeiten: «cpu» oder «<key>/<Rechenweg>»
QString attemptKey(const QList<Adapter>& adapters, const Attempt& attempt);
// Für die Oberfläche: «NVIDIA Quadro P620 (DirectML)» bzw. «Prozessor»
QString attemptLabel(const QList<Adapter>& adapters, const Attempt& attempt);

// --- Zustand (gilt für das ganze Programm, fadensicher) ---
// Einstellung; eine andere Wahl verwirft die geladenen Sitzungen (generation()) und vergisst die gemerkten Rückfälle,
// damit die Karte es noch einmal versuchen darf. VEK_AI_DEVICE (auto, cpu, Kennung) hat Vorrang (Tests, Messungen).
void setPreference(const QString& setting);
QString preference();
// Zählt bei jeder Änderung der Einstellung hoch
int generation();

// Rückfälle: je Modelldatei und Versuch (attemptKey), mit der Fassung von ONNX Runtime; über das Programmende hinaus
// (QSettings ai/gpuFailed/…), damit ein Modell, das die Karte nicht schafft, nicht bei jedem Start Zeit kostet
bool hasFailed(const QString& model, const QString& attempt, const QString& runtimeVersion);
void markFailed(const QString& model, const QString& attempt, const QString& runtimeVersion, const QString& error);
void forgetFailures();

// Meldung für die Statusleiste (einmal je Modell und Karte, aus beliebigem Faden). Ohne Empfänger (Tests,
// Kommandozeile) nur ins Protokoll.
void setNoticeHandler(std::function<void(const QString& message)> handler);
void notice(const QString& message);

} // namespace vek::aidevice
