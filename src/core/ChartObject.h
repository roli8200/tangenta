#pragma once

#include "Chart.h"
#include "DrawObject.h"
#include "TextFlow.h"

#include <QLocale>
#include <QSizeF>

#include <memory>
#include <optional>

class QPainter;

namespace vek {

class ChartObject;
namespace chart {
// Zeichnet ein Diagramm mit toDevice (lokal → Maler); glyphs: Beschriftung als echte Schrift (PDF), sonst als Pfad
void paint(QPainter& p, const ChartObject& chart, const QTransform& toDevice, bool glyphs);
} // namespace chart

// Diagramm als Objekt (ROKA 15.12.2026): Säulen, Balken, Linie, Fläche, Kreis, Ring, Fortschritt aus einer kleinen
// Datentabelle (Kategorien × Reihen). Lokal von (0,0) bis size; Skalieren ändert die Grösse, nicht die Schrift (wie
// eine Tabelle). Alles wird als Vektor gezeichnet: Flächen und Linien als Pfade, Beschriftung als Text (im PDF echte
// Schrift). «In Kurven umwandeln» macht daraus eine Gruppe aus Formen und Texten.
class ChartObject final : public DrawObject {
public:
    enum class Legend { None, Top, Right, Bottom };
    enum class ProgressStyle { Bar, Ring };
    // Körper der Säulen und Balken in 3D
    enum class BodyShape { Box, Cylinder, Cone, Pyramid };

    // Ein Teil der Zeichnung (lokal, mm): Fläche und/oder Linie
    struct Shape {
        QPainterPath path;
        std::optional<Color> fill;
        std::optional<Color> stroke;
        double width = 0.0; // Linienstärke in mm
        bool round = true;  // runde Enden und Ecken der Linie
    };
    // Ein Text der Zeichnung (für «In Kurven umwandeln»: wird zu einem Grafiktext)
    struct Label {
        QString text;
        QPointF origin; // links oben der Textzeile (mm, lokal)
        double sizePt = 10.0;
        bool bold = false;
        Color color;
    };
    struct Drawing {
        QList<Shape> shapes;    // in Zeichenreihenfolge
        QList<TextPiece> texts; // Glyphen (Pfad und Glyphenläufe), Reihenfolge wie labels
        QList<Label> labels;
        QPainterPath all;       // Umriss von allem (localPath)
        QRectF plot;            // Zeichenfläche ohne Titel, Legende und Achsenbeschriftung
        // Für Prüfungen: je Reihe bzw. Kategorie (Kreis) die Marken (Säulen, Stücke, Punkte), lokal
        QList<QList<QPainterPath>> marks;
    };

    ChartObject();

    QString typeName() const override { return QStringLiteral("chart"); }
    QPainterPath localPath() const override;
    QPainterPath snapPath() const override;
    QRectF boundingRect() const override;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;
    void applyTransform(const QTransform& m) override;

    QSizeF size() const { return m_size; }
    void setSize(const QSizeF& size);

    chart::Kind kind() const { return m_kind; }
    void setKind(chart::Kind kind);
    const chart::Data& data() const { return m_data; }
    void setData(const chart::Data& data);

    // Aussehen
    QString title() const { return m_title; }
    void setTitle(const QString& title);
    Legend legend() const { return m_legend; }
    void setLegend(Legend legend);
    bool stacked() const { return m_stacked; } // Säulen, Balken, Fläche
    void setStacked(bool on);
    // 100 % gestapelt (nur mit stacked): jede Kategorie füllt die Achse, Werte als Anteile in Prozent
    bool percent() const { return m_percent; }
    void setPercent(bool on);
    // Kreis, Ring und Fortschritt als Ring über sweep Grad (360 = ganz, 180 = Halbring bzw. Tacho; ab startAngle)
    double sweep() const { return m_sweep; }
    void setSweep(double degrees);
    bool valueLabels() const { return m_valueLabels; }
    void setValueLabels(bool on);
    bool grid() const { return m_grid; }
    void setGrid(bool on);
    bool smooth() const { return m_smooth; } // Linie, Fläche
    void setSmooth(bool on);
    bool markers() const { return m_markers; } // Linie
    void setMarkers(bool on);
    QString unit() const { return m_unit; }
    void setUnit(const QString& unit);
    int decimals() const { return m_decimals; } // -1 = so viele wie nötig
    void setDecimals(int decimals);
    double cornerRadius() const { return m_cornerRadius; } // mm, nur am Ende der Säulen und Balken
    void setCornerRadius(double mm);
    double lineWidth() const { return m_lineWidth; } // mm
    void setLineWidth(double mm);
    double startAngle() const { return m_startAngle; } // Grad im Uhrzeigersinn ab 12 Uhr (Kreis, Ring)
    void setStartAngle(double degrees);
    double holeSize() const { return m_holeSize; } // Prozent des Radius (Ring, Fortschritt als Ring)
    void setHoleSize(double percent);
    double maximum() const { return m_maximum; } // Fortschritt: Wert von maximum
    void setMaximum(double maximum);
    ProgressStyle progressStyle() const { return m_progressStyle; }
    void setProgressStyle(ProgressStyle style);

    // 3D (ROKA 19.12.2026): Säulen und Balken als Körper vor Boden- und Rückwand, Linien und Flächen als Bänder
    // hintereinander, Kreis und Ring geneigt mit Seitenwand; Beschriftungen bleiben flach. Fortschritt bleibt flach.
    bool threeD() const { return m_threeD; }
    void setThreeD(bool on);
    // Zeichnet die Art in 3D (alles ausser Fortschritt)
    bool drawsThreeD() const { return m_threeD && m_kind != chart::Kind::Progress; }
    double depth() const { return m_depth; } // Prozent: 50 = Säulen so tief wie breit, Kreis ein Viertel des Radius dick
    void setDepth(double percent);
    double tilt() const { return m_tilt; } // Grad: wie stark man von oben sieht (10 … 80)
    void setTilt(double degrees);
    BodyShape bodyShape() const { return m_bodyShape; }
    void setBodyShape(BodyShape shape);
    // Kreis und Ring: Stücke um explode Prozent des Radius herausziehen (auch flach); explodeSlice -1 = alle, sonst nur
    // dieses Stück (Kategorie)
    double explode() const { return m_explode; }
    void setExplode(double percent);
    int explodeSlice() const { return m_explodeSlice; }
    void setExplodeSlice(int index);

    // Farben: Reihe i (Kreis, Ring: Kategorie i) bekommt colors[i % n]; eine Reihe umfärben ändert nur ihren Platz
    QList<Color> colors() const { return m_colors; }
    void setColors(const QList<Color>& colors);
    // Kennung der Farbreihe, aus der die Farben stammen («standard», «ci», «document» …), leer = eigene
    QString colorScheme() const { return m_colorScheme; }
    void setColorScheme(const QString& id) { m_colorScheme = id; }
    Color color(int index) const;
    void setColor(int index, const Color& color);
    // Farbplätze, die die Art braucht (Reihen bzw. beim Kreis die Kategorien) und ihre Namen
    int colorSlots() const;
    QString colorSlotName(int index) const;

    Color textColor() const { return m_textColor; }
    void setTextColor(const Color& c);
    std::optional<Color> background() const { return m_background; }
    void setBackground(const std::optional<Color>& c);
    QString fontFamily() const { return m_font; }
    void setFontFamily(const QString& family);
    double fontSize() const { return m_fontSize; } // pt, Grundgrösse (Titel grösser)
    void setFontSize(double pt);
    // Sprache der Zahlen («de»: Komma), leer = Deutsch
    QString numberLocaleName() const { return m_locale; }
    void setNumberLocaleName(const QString& name);
    QLocale numberLocale() const;
    // Übliche Schriftgrösse für eine Breite (mm): 9 pt bei 130 mm
    static double fontSizeFor(double widthMm);

    const Drawing& drawing() const;
    // Daten und Aussehen von other übernehmen (Grösse, Lage und Effekte bleiben)
    void copyChartFrom(const ChartObject& other);

    QList<PropertyDescriptor> propertyDescriptors() const override;
    QVariant propertyValue(const QString& id) const override;
    bool setPropertyValue(const QString& id, const QVariant& value) override;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

    // Kennungen der Eigenschaftsleiste
    static const QString EditAction; // «chartEdit»: Diagrammdaten bearbeiten …

private:
    void invalidate() { m_cache.reset(); }

    QSizeF m_size{120.0, 80.0};
    chart::Kind m_kind = chart::Kind::Column;
    chart::Data m_data;
    QString m_title;
    Legend m_legend = Legend::Top;
    bool m_stacked = false;
    bool m_percent = false;
    double m_sweep = 360.0;
    bool m_valueLabels = false;
    bool m_grid = true;
    bool m_smooth = false;
    bool m_markers = true;
    QString m_unit;
    int m_decimals = -1;
    double m_cornerRadius = 0.8;
    double m_lineWidth = 0.6;
    double m_startAngle = 0.0;
    double m_holeSize = 58.0;
    double m_maximum = 100.0;
    ProgressStyle m_progressStyle = ProgressStyle::Ring;
    bool m_threeD = false;
    double m_depth = 50.0;
    double m_tilt = 30.0;
    BodyShape m_bodyShape = BodyShape::Box;
    double m_explode = 0.0;
    int m_explodeSlice = -1;
    QList<Color> m_colors;
    QString m_colorScheme = QStringLiteral("standard");
    Color m_textColor{0x26, 0x26, 0x26};
    std::optional<Color> m_background;
    QString m_font;
    double m_fontSize = 9.0;
    QString m_locale = QStringLiteral("de");

    mutable std::shared_ptr<const Drawing> m_cache;
};

} // namespace vek
