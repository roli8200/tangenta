#pragma once

#include "DrawObject.h"
#include "Scene3D.h"

#include <QJsonArray>

#include <memory>

namespace vek {

// 3D-Objekt: eine Szene aus Körpern mit Material, Licht und Kamera (d3::Scene), gerechnet vom
// Raytracer (d3::render). Lokale Koordinaten = Szenenebene in mm; die Transformation verschiebt,
// skaliert und dreht das gerechnete Bild auf der Seite wie bei einem Bild. Der Umriss ist die
// konvexe Hülle der projizierten Körper. Die Ausgangsobjekte bleiben gespeichert ("3D aufheben").
class Object3D final : public DrawObject {
public:
    Object3D() = default;
    explicit Object3D(d3::Scene scene) : m_scene(std::move(scene)) {}

    QString typeName() const override { return QStringLiteral("object3d"); }
    QPainterPath localPath() const override;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;

    const d3::Scene& scene() const { return m_scene; }
    void setScene(const d3::Scene& scene)
    {
        m_scene = scene;
        m_cache = {};
    }
    // Bereich, den das Bild braucht (lokal, samt Schatten auf der Seite)
    QRectF renderBounds() const;
    // Dasselbe für eine beliebige Szene (Vorschau beim Drehen)
    static QRectF boundsOf(const d3::Scene& scene);
    // Körper unter einem Punkt (lokal), der vorderste; -1 = keiner
    int bodyAt(const QPointF& local) const;
    static int bodyAt(const d3::Scene& scene, const QPointF& local);
    // Ausgangsobjekte (JSON wie im Dokument, Seitenkoordinaten zur Zeit des Umwandelns)
    const QJsonArray& sources() const { return m_sources; }
    void setSources(const QJsonArray& sources) { m_sources = sources; }

    // Palettenfarbe: Füllung färbt alle Teile ein
    void setStyle(const Style& s) override;

    QList<PropertyDescriptor> propertyDescriptors() const override;
    QVariant propertyValue(const QString& id) const override;
    bool setPropertyValue(const QString& id, const QVariant& value) override;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

    // Objekte umwandeln (Seitenkoordinaten). Eine Gruppe wird ein Körper (ein Teil je Farbe);
    // shared = alle in einer Szene, sonst liefert der Aufrufer je Objekt einen Aufruf.
    static std::unique_ptr<Object3D> fromObjects(const QList<const DrawObject*>& objects, double depth = 10.0);
    // Grundkörper bzw. Netz an einer Stelle der Seite
    static std::unique_ptr<Object3D> primitive(d3::Primitive type, const QPointF& center, double size);

private:
    struct Cache {
        bool valid = false;
        QPainterPath outline;
        QRectF bounds;
    };
    void update() const;

    d3::Scene m_scene;
    QJsonArray m_sources;
    mutable Cache m_cache;
};

} // namespace vek
