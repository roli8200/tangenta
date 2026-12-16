#pragma once

#include <QList>
#include <QSize>
#include <QSizeF>
#include <QString>

#include <optional>

namespace vek::pageformat {

// Seitenformate der Perspektive «Einfach» (ROKA 14.12.2026): Anzeige oben in der Leiste («A3 Hochformat · 297 × 420 mm»)
// und «Grösse ändern …». Papier in mm; Bildschirmformate (soziale Medien, Präsentation) in Pixel mit der Auflösung, in
// der TANGENTA Pixel misst (96 dpi, wie die Einheit Pixel der Lineale): so ergibt ein Bild-Export mit dieser Auflösung
// genau die Pixel des Formats.
struct Format {
    QString id;       // "a4", "instagram-post" …
    QString name;     // «A4», «Instagram-Beitrag» (übersetzt)
    QSizeF mm;        // Hochformat bzw. wie das Format üblich ist (Querformat bei Präsentationen)
    QSize px;         // nur Bildschirmformate; leer = Papier
    double dpi = 0.0; // Bildschirmformate: Auflösung des Exports, der genau px ergibt
    bool screen() const { return !px.isEmpty(); }
};

// Bildpunkte je Zoll der Einheit Pixel
inline constexpr double kScreenDpi = 96.0;

QList<Format> formats();
// Format mit dieser Seitengrösse (auch quer); nullopt = eigene Grösse
std::optional<Format> match(const QSizeF& mm);
// «A3 Hochformat · 297 × 420 mm», «Instagram-Beitrag · 1080 × 1350 px», «Eigene Grösse · 100 × 50 mm»
QString describe(const QSizeF& mm);
// Kurzer Name: «A3 Hochformat», «Instagram-Beitrag», sonst das Mass («100 × 50 mm»)
QString name(const QSizeF& mm);
// «Hochformat», «Querformat» oder «Quadratisch»
QString orientationName(const QSizeF& mm);
// Zahl ohne unnötige Nachkommastellen in der Sprache der Oberfläche (297, 215,9)
QString number(double value);
// Mass in mm bzw. px als Text («297 × 420 mm», «1080 × 1350 px»)
QString sizeText(const QSizeF& mm, bool pixels);
// Auflösung für einen Bild-Export dieser Seite: Bildschirmformat = seine Auflösung, sonst fallback
double exportDpi(const QSizeF& mm, double fallback);

} // namespace vek::pageformat
