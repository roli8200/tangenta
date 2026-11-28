#pragma once

#include "Render3D.h"
#include "RtParams.h"

#include <QByteArray>
#include <QString>

#include <cstdint>
#include <memory>
#include <vector>

namespace vek::rt {

// Aufbereitete Szene: die Puffer des Kerns (Layout in RtLayout.h)
struct Packed {
    std::vector<float> f, g;
    std::vector<std::uint32_t> u, t, bd;
    QByteArray bigKey; // Inhalt von G und T (gleich = nicht neu hochladen)
};

// Ein Rechenweg. Ein Gerät gehört dem Faden, der es angelegt hat.
class Device {
public:
    virtual ~Device() = default;
    virtual d3::Backend backend() const = 0;
    virtual QString deviceName() const { return {}; }
    virtual bool upload(const Packed& packed, QString* error) = 0;
    // Summe der Abtastwerte sampleStart .. sampleStart+sampleCount-1 je Bildpunkt der Kachel
    // (RT_ACC_STRIDE vec4 je Punkt, zeilenweise) nach acc
    virtual bool dispatch(const RtParams& params, float* acc, QString* error) = 0;
    // Grafikkarte: Aufrufe kurz halten (Windows bricht GPU-Aufrufe nach 2 s ab)
    virtual bool isGpu() const { return true; }
    // Grafikkarte nur nachgebildet (llvmpipe, lavapipe, WARP): langsamer als der eigene CPU-Weg
    virtual bool isSoftware() const { return false; }
};

std::unique_ptr<Device> createCpuDevice();
std::unique_ptr<Device> createRhiDevice(d3::Backend backend, QString* error);
std::unique_ptr<Device> createCudaDevice(QString* error);

} // namespace vek::rt
