#pragma once

#include "Scene3D.h"

#include <QImage>
#include <QList>
#include <QRectF>
#include <QSize>
#include <QString>

#include <atomic>
#include <functional>

namespace vek::d3 {

// Rechenweg des Raytracers. Auto: CUDA (NVIDIA), sonst die GPU über Qt RHI (Vulkan, Direct3D,
// Metal, OpenGL), sonst CPU. Alle rechnen denselben Kern (src/core/rt/RtKernel.inc).
enum class Backend { Auto, Cuda, Vulkan, D3D12, D3D11, OpenGL, Metal, Cpu };

QString backendName(Backend b);
// Wege, die auf diesem Rechner grundsätzlich in Frage kommen (Plattform)
QList<Backend> candidateBackends();
// Lässt sich der Weg starten? Ergebnis wird je Faden gemerkt; error = Grund
bool backendAvailable(Backend b, QString* error = nullptr);
// Name der Grafikkarte (leer bei CPU oder wenn unbekannt)
QString backendDevice(Backend b);

struct RenderRequest {
    Scene scene;
    QRectF area;            // Ausschnitt der Szenenebene (mm)
    QSize size;             // Bildpunkte
    QImage backdrop;        // was auf der Seite darunter liegt (für Glas und Spiegel), darf leer sein
    QRectF backdropRect;    // Lage des Hintergrunds in der Szenenebene
    Color pageColor{255, 255, 255};
    int samples = 0;        // Abtastwerte je Bildpunkt, 0 = nach Qualität
    Backend backend = Backend::Auto;
    bool denoise = true;    // Entrauschen (Open Image Denoise, wenn vorhanden)
    const std::atomic<bool>* cancel = nullptr;
    // Zwischenstände (fortschreitend feiner); done/total Abtastwerte
    std::function<void(const QImage& image, int done, int total)> progress;
};

struct RenderResult {
    QImage image;           // ARGB32 vormultipliziert, sRGB
    Backend backend = Backend::Cpu;
    int samples = 0;
    double milliseconds = 0.0;
    bool cancelled = false;
    QString error;          // Rückfall auf einen anderen Weg (Hinweis), oder Fehler
};

// GPU-Zugänge des aufrufenden Fadens schliessen (vor dem Beenden der Anwendung)
void releaseDevices();

int defaultSamples(Quality q);
RenderResult render(const RenderRequest& request);

// Zellweite des 2D-Distanzfelds für eine Auflösung (Bildpunkte je mm) und Ausdehnung (mm)
double sdfCellSize(double pxPerMm, double extent);

} // namespace vek::d3
