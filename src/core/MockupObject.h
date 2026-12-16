#pragma once

#include "DrawObject.h"
#include "MockupLibrary.h"

#include <QSize>
#include <QSizeF>

namespace vek {

// Mockup (ROKA 15.12.2026): ein Foto, in dessen Flächen das Design liegt – eine Seite dieses Dokuments oder einzelne
// Objekte –, perspektivisch und mit dem Licht des Fotos. Lebt mit: ändert sich die Seite, ändert sich das Mockup.
//
// Lokal liegt das Foto von (0,0) bis size (mm), Skalieren, Drehen und Neigen stehen in der Transformation (wie bei
// einem Bild). Foto und Maske sind Einträge im Bildpool (werden mit dem Dokument gespeichert), die Flächen stehen im
// Objekt: das Dokument braucht die Bibliothek (mockups.tgm) nicht mehr. Gezeichnet wird von der Zeichenfläche
// (CanvasMockup.cpp), also auch in PDF, Druck und Bildexport.
class MockupObject final : public DrawObject {
public:
    MockupObject();

    QString typeName() const override { return QStringLiteral("mockup"); }
    QPainterPath localPath() const override;
    // Wie ein Bild: überall im Foto zu treffen
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;

    // Eintrag der Bibliothek, aus dem das Foto stammt («print-flyer-hands»)
    QString libraryId() const { return m_libraryId; }
    void setLibraryId(const QString& id) { m_libraryId = id; }
    // Foto (JPEG) und Maske (Graustufen: wo das Design zu sehen ist) im Bildpool
    QString photoKey() const { return m_photoKey; }
    QString maskKey() const { return m_maskKey; }
    void setImages(const QString& photo, const QString& mask) { m_photoKey = photo; m_maskKey = mask; }
    // Bildpunkte des Fotos (Koordinaten der Flächen)
    QSize pixelSize() const { return m_pixels; }
    void setPixelSize(const QSize& size) { m_pixels = size; }
    QSizeF size() const { return m_size; }
    void setSize(const QSizeF& size) { m_size = size; }
    const QList<mockup::Surface>& surfaces() const { return m_surfaces; }
    void setSurfaces(const QList<mockup::Surface>& surfaces) { m_surfaces = surfaces; }

    // Was die Flächen zeigen: je Fläche eine Seite (Id der Originalseite, 0 = keine) oder – wenn objects nicht leer ist –
    // in allen Flächen diese Objekte (Auswahl beim Einfügen)
    QList<NodeId> pages() const { return m_pages; }
    void setPages(const QList<NodeId>& pages) { m_pages = pages; }
    NodeId page(int surface) const { return m_pages.value(surface, m_pages.value(0, InvalidNodeId)); }
    QList<NodeId> objects() const { return m_objects; }
    void setObjects(const QList<NodeId>& ids) { m_objects = ids; }
    bool showsObjects() const { return !m_objects.isEmpty(); }
    // Einpassen: Füllen (Fläche ganz bedeckt, überstehendes abgeschnitten) oder ganz zeigen (Rand in Papierweiss)
    enum class Fit { Cover, Contain };
    Fit fit() const { return m_fit; }
    void setFit(Fit fit) { m_fit = fit; }

    // Ausschnitt der Quelle (mm, Koordinaten der Quelle) für eine Fläche: bounds = Seite bzw. Objekte, auf das
    // Seitenverhältnis der Fläche gebracht
    static QRectF sourceArea(const QRectF& bounds, double aspect, Fit fit);

    QList<PropertyDescriptor> propertyDescriptors() const override;
    QVariant propertyValue(const QString& id) const override;
    bool setPropertyValue(const QString& id, const QVariant& value) override;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    QString m_libraryId;
    QString m_photoKey;
    QString m_maskKey;
    QSize m_pixels;
    QSizeF m_size{100.0, 66.67};
    QList<mockup::Surface> m_surfaces;
    QList<NodeId> m_pages;
    QList<NodeId> m_objects;
    Fit m_fit = Fit::Cover;
};

} // namespace vek
