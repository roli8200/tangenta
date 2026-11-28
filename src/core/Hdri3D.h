#pragma once

#include <QByteArray>
#include <QString>

#include <cstdint>
#include <memory>
#include <vector>

namespace vek::d3 {

// HDRI-Umgebung (Radiance .hdr, RGBE): Länge/Breite-Abbildung, lineare Fliesskommawerte
struct HdrImage {
    int width = 0;
    int height = 0;
    std::vector<float> rgb; // 3 je Bildpunkt, zeilenweise von oben

    bool isNull() const { return width <= 0 || height <= 0; }
    // Verkleinert (Mittelwert über Blöcke), höchstens maxWidth breit
    HdrImage scaled(int maxWidth) const;
    // Gepackt als RGBE (für den Raytracer)
    std::vector<std::uint32_t> packedRgbe() const;
    // Diffuse Einstrahlung (Kosinus-gewichtet) für w × h Normalen-Richtungen, 3 Werte je Punkt
    std::vector<float> irradiance(int w, int h) const;
};

// Radiance-Datei lesen (mit und ohne Lauflängenkodierung); leer bei Fehler
HdrImage parseHdr(const QByteArray& data, QString* error = nullptr);
// Kleine Radiance-Datei schreiben (ohne Lauflängenkodierung; für Tests und Vorgaben)
QByteArray writeHdr(const HdrImage& image);

namespace hdrpool {
// HDRI aufnehmen; Schlüssel = SHA-1 der Datei
QString add(const QByteArray& hdrFile);
std::shared_ptr<const HdrImage> image(const QString& key);
QByteArray encoded(const QString& key);
bool contains(const QString& key);
} // namespace hdrpool

} // namespace vek::d3
