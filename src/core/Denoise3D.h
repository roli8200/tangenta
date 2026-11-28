#pragma once

#include <QString>

namespace vek::d3 {

// Entrauscher für gerechnete 3D-Bilder: Intel Open Image Denoise (Apache 2.0), zur Laufzeit geladen
// (OpenImageDenoise.dll / libOpenImageDenoise.so.2 / .dylib neben dem Programm, im Unterordner oidn oder in
// VEK_OIDN_DIR). Fehlt die Bibliothek, bleibt das Bild unverändert.
//
// color: w × h × 3 linear (HDR); albedo und normal (je w × h × 3) dürfen fehlen. Ergebnis in color.
bool denoiseAvailable(QString* why = nullptr);
bool denoise(int w, int h, float* color, const float* albedo, const float* normal, bool hdr, QString* error = nullptr);
// Name des Geräts, auf dem entrauscht wird (CPU/CUDA …), leer ohne Bibliothek
QString denoiseDevice();

} // namespace vek::d3
