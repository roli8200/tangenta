#pragma once

#include "Node.h"
#include "Scene3D.h"
#include "Tool.h"

namespace vek {

class Object3D;

// Hilfsmittel "3D drehen": 3D-Objekte mit der Maus im Raum drehen und ausleuchten.
//  - Ziehen im Kreis dreht die ganze Szene wie eine Kugel (Trackball)
//  - Ziehen am Rand des Kreises dreht in der Bildebene
//  - Strg: nur den Körper unter dem Zeiger drehen; Alt: Körper verschieben (Umschalt+Alt: in der Tiefe)
//  - Umschalt: Kamera um die Szene führen
//  - Die Sonnen auf dem Kreis sind die Lichter: Mitte = von vorn, Rand = streifend
// Während des Ziehens rechnet die Arbeitsfläche gröber (Canvas::set3DPreview); beim Loslassen
// kommt die neue Szene als ein Rückgängig-Schritt ins Dokument.
class Rotate3DTool final : public Tool {
public:
    explicit Rotate3DTool(Canvas& canvas) : Tool(canvas) {}

    void activate() override;
    void deactivate() override;
    void mousePress(QMouseEvent* event, const QPointF& doc) override;
    void mouseMove(QMouseEvent* event, const QPointF& doc) override;
    void mouseRelease(QMouseEvent* event, const QPointF& doc) override;
    bool keyPress(QKeyEvent* event) override;
    bool nudge(const QPointF& delta) override;
    void paintOverlay(QPainter& p) override;

    NodeId target() const { return m_target; }
    // Kreis um das Objekt (Bildschirm) und Lage eines Lichts darauf; für Tests und das Overlay
    bool ring(QPointF* center, double* radius) const;
    QPointF lightHandle(int index) const;

    // Szene nach einem Zug berechnen (ohne Maus, für Tests): Bildschirm-Verschiebung in Pixeln
    enum class Mode { Scene, SceneZ, Body, BodyMove, BodyDepth, Camera, Light };
    static d3::Scene dragged(const d3::Scene& start, Mode mode, const QPointF& screenDelta, const QTransform& localToScreen,
                             int body = -1, double angle = 0.0);
    // Abstand eines Lichts nach einem Zug mit Umschalt: nach aussen weiter weg (Faktor 2 je 60 Pixel), ganz
    // hinaus (über 50 m) = unendlich (0); von unendlich nach innen beginnt es bei 3 m
    static double draggedDistance(double start, double outwardPixels);

private:
    const Object3D* object() const;
    void retarget();

    NodeId m_target = 0;
    bool m_dragging = false;
    Mode m_mode = Mode::Scene;
    int m_body = -1;
    int m_light = -1;
    bool m_lightDistance = false; // Umschalt beim Ziehen eines Lichts: Abstand statt Richtung
    double m_startRadius = 0.0;   // Abstand des Zeigers zur Mitte beim Beginn (Bildschirm)
    QPointF m_start;      // Bildschirm
    double m_startAngle = 0.0;
    d3::Scene m_startScene;
    d3::Scene m_scene;
};

} // namespace vek
