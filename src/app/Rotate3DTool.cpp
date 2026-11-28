#include "Rotate3DTool.h"

#include "Canvas.h"
#include "Object3D.h"

#include <QKeyEvent>
#include <QMouseEvent>
#include <QLocale>
#include <QPainter>
#include <QtMath>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

constexpr double kDegPerPixel = 0.5;
constexpr double kHandleRadius = 8.0;
constexpr double kRimWidth = 22.0;

double angleOf(const QPointF& v)
{
    return qRadiansToDegrees(std::atan2(v.y(), v.x()));
}

} // namespace

const Object3D* Rotate3DTool::object() const
{
    return m_target ? m_canvas.editor().document().findAs<Object3D>(m_target) : nullptr;
}

void Rotate3DTool::retarget()
{
    m_target = 0;
    for (const DrawObject* o : m_canvas.editor().selectedObjects())
        if (const auto* o3 = node_cast<Object3D>(o)) {
            m_target = o3->id();
            break;
        }
}

void Rotate3DTool::activate()
{
    m_dragging = false;
    retarget();
    m_canvas.setCursor(Qt::SizeAllCursor);
    m_canvas.update();
}

void Rotate3DTool::deactivate()
{
    if (m_dragging && m_target)
        m_canvas.set3DPreview(m_target, std::nullopt);
    m_dragging = false;
    m_canvas.unsetCursor();
}

bool Rotate3DTool::ring(QPointF* center, double* radius) const
{
    const Object3D* o = object();
    if (!o)
        return false;
    const QRectF r = (o->transform() * m_canvas.viewTransform()).map(o->localPath()).boundingRect();
    if (r.isEmpty())
        return false;
    if (center)
        *center = r.center();
    if (radius)
        *radius = std::max(40.0, std::max(r.width(), r.height()) * 0.5 * 1.05 + 10.0);
    return true;
}

QPointF Rotate3DTool::lightHandle(int index) const
{
    QPointF c;
    double radius = 0.0;
    const Object3D* o = object();
    if (!o || !ring(&c, &radius))
        return {};
    const d3::Scene& scene = (m_dragging ? m_scene : o->scene());
    if (index < 0 || index >= scene.lights.size())
        return {};
    const d3::Light& l = scene.lights[index];
    const double rr = radius * std::cos(qDegreesToRadians(std::clamp(l.elevation, 0.0, 90.0)));
    const double az = qDegreesToRadians(l.azimuth);
    return c + QPointF(rr * std::cos(az), -rr * std::sin(az));
}

d3::Scene Rotate3DTool::dragged(const d3::Scene& start, Mode mode, const QPointF& screenDelta, const QTransform& localToScreen,
                                int body, double angle)
{
    d3::Scene s = start;
    // Bildschirm -> Szenenebene (nur der lineare Teil der Abbildung)
    const QTransform linear(localToScreen.m11(), localToScreen.m12(), localToScreen.m21(), localToScreen.m22(), 0.0, 0.0);
    bool ok = false;
    const QTransform inverse = linear.inverted(&ok);
    const QPointF local = ok ? inverse.map(screenDelta) : screenDelta;
    const d3::Layout l = d3::layout(start);
    const d3::Mat3 S = d3::Mat3::rotation(start.rotation);
    const double pixels = std::hypot(screenDelta.x(), screenDelta.y());
    const bool validBody = body >= 0 && body < s.bodies.size();
    switch (mode) {
    case Mode::Scene:
    case Mode::Body: {
        const double len = std::hypot(local.x(), local.y());
        if (pixels < 1e-9 || len < 1e-12)
            return s;
        // Die Vorderseite folgt dem Zeiger: Achse senkrecht zur Zugrichtung in der Bildebene
        const d3::Vec3 d = l.right * (local.x() / len) + l.down * (local.y() / len);
        const d3::Mat3 R = d3::Mat3::axisAngle(l.back.cross(d), pixels * kDegPerPixel);
        if (mode == Mode::Scene) {
            s.rotation = (R * S).eulerDegrees();
        } else if (validBody) {
            const d3::Mat3 Rb = d3::Mat3::rotation(start.bodies[body].rotation);
            s.bodies[body].rotation = (S.transposed() * R * S * Rb).eulerDegrees();
        }
        break;
    }
    case Mode::SceneZ: {
        const d3::Mat3 R = d3::Mat3::axisAngle(l.back, angle);
        s.rotation = (R * S).eulerDegrees();
        break;
    }
    case Mode::BodyMove:
        if (validBody)
            s.bodies[body].offset = start.bodies[body].offset + S.transposed() * (l.right * local.x() + l.down * local.y());
        break;
    case Mode::BodyDepth:
        // Nach oben ziehen = zur Kamera hin
        if (validBody)
            s.bodies[body].offset = start.bodies[body].offset + S.transposed() * (l.back * -local.y());
        break;
    case Mode::Camera:
        s.camera.yaw = start.camera.yaw - screenDelta.x() * 0.3;
        s.camera.pitch = std::clamp(start.camera.pitch + screenDelta.y() * 0.3, -85.0, 85.0);
        break;
    case Mode::Light:
        break;
    }
    return s;
}

double Rotate3DTool::draggedDistance(double start, double outwardPixels)
{
    double d = start > 0.0 ? start : (outwardPixels < 0.0 ? 3000.0 : 0.0);
    if (d <= 0.0)
        return 0.0;
    d *= std::pow(2.0, outwardPixels / 60.0);
    if (d > 50000.0)
        return 0.0;
    return std::max(d, 20.0);
}

void Rotate3DTool::mousePress(QMouseEvent* event, const QPointF& doc)
{
    if (event->button() != Qt::LeftButton)
        return;
    Editor& ed = m_canvas.editor();
    const QPointF screen = m_canvas.toScreen(doc);
    // Lichter zuerst (liegen über dem Objekt)
    if (const Object3D* o = object()) {
        for (int i = 0; i < o->scene().lights.size(); ++i) {
            const QPointF h = lightHandle(i);
            if (QLineF(h, screen).length() <= kHandleRadius + 3.0) {
                m_mode = Mode::Light;
                m_light = i;
                m_lightDistance = event->modifiers().testFlag(Qt::ShiftModifier);
                m_startScene = m_scene = o->scene();
                m_start = screen;
                QPointF c;
                double radius = 0.0;
                ring(&c, &radius);
                m_startRadius = QLineF(c, screen).length();
                m_dragging = true;
                return;
            }
        }
    }
    // Anderes 3D-Objekt angeklickt: auswählen
    const double tolerance = 3.0 / std::max(1e-6, m_canvas.zoom());
    if (const DrawObject* hit = ed.objectAt(doc, tolerance)) {
        if (const auto* o3 = node_cast<Object3D>(hit); o3 && o3->id() != m_target) {
            ed.setSelection({o3->id()});
            m_target = o3->id();
        }
    }
    const Object3D* o = object();
    QPointF c;
    double radius = 0.0;
    if (!o || !ring(&c, &radius)) {
        retarget();
        m_canvas.update();
        return;
    }
    const double dist = QLineF(c, screen).length();
    if (dist > radius + kRimWidth)
        return;
    m_startScene = m_scene = o->scene();
    m_start = screen;
    m_startAngle = angleOf(screen - c);
    m_body = -1;
    const Qt::KeyboardModifiers mods = event->modifiers();
    if (dist > radius) {
        m_mode = Mode::SceneZ;
    } else if (mods & (Qt::ControlModifier | Qt::AltModifier)) {
        bool ok = false;
        const QPointF local = o->transform().inverted(&ok).map(doc);
        m_body = ok ? o->bodyAt(local) : -1;
        if (m_body < 0 && o->scene().bodies.size() == 1)
            m_body = 0;
        if (m_body < 0)
            return;
        if (mods & Qt::ControlModifier)
            m_mode = Mode::Body;
        else
            m_mode = (mods & Qt::ShiftModifier) ? Mode::BodyDepth : Mode::BodyMove;
    } else if (mods & Qt::ShiftModifier) {
        m_mode = Mode::Camera;
    } else {
        m_mode = Mode::Scene;
    }
    m_dragging = true;
}

void Rotate3DTool::mouseMove(QMouseEvent* event, const QPointF& doc)
{
    const QPointF screen = m_canvas.toScreen(doc);
    if (!m_dragging) {
        // Zeiger zeigt, was ein Zug bewirken würde
        QPointF c;
        double radius = 0.0;
        Qt::CursorShape shape = Qt::ArrowCursor;
        if (ring(&c, &radius)) {
            const double dist = QLineF(c, screen).length();
            shape = dist <= radius ? Qt::SizeAllCursor : (dist <= radius + kRimWidth ? Qt::CrossCursor : Qt::ArrowCursor);
            if (const Object3D* o = object())
                for (int i = 0; i < o->scene().lights.size(); ++i)
                    if (QLineF(lightHandle(i), screen).length() <= kHandleRadius + 3.0)
                        shape = Qt::PointingHandCursor;
        }
        m_canvas.setCursor(shape);
        return;
    }
    const Object3D* o = object();
    if (!o)
        return;
    QPointF c;
    double radius = 0.0;
    ring(&c, &radius);
    if (m_mode == Mode::Light) {
        if (m_light < 0 || m_light >= m_scene.lights.size())
            return;
        d3::Light& l = m_scene.lights[m_light];
        if (m_lightDistance) {
            const double start = m_startScene.lights[m_light].distance;
            l.distance = draggedDistance(start, QLineF(c, screen).length() - m_startRadius);
            if (l.distance <= 0.0 && l.kind != d3::LightKind::Point)
                l.distance = 50000.0;
            m_canvas.set3DPreview(m_target, m_scene, true);
            return;
        }
        const QPointF v = (screen - c) / std::max(1.0, radius);
        const double len = std::min(1.0, std::hypot(v.x(), v.y()));
        l.elevation = qRadiansToDegrees(std::acos(len));
        double az = qRadiansToDegrees(std::atan2(-v.y(), v.x()));
        if (az < 0)
            az += 360.0;
        l.azimuth = az;
    } else {
        double angle = 0.0;
        if (m_mode == Mode::SceneZ) {
            angle = angleOf(screen - c) - m_startAngle;
            if (event->modifiers() & Qt::ShiftModifier)
                angle = std::round(angle / 15.0) * 15.0;
        }
        m_scene = dragged(m_startScene, m_mode, screen - m_start, o->transform() * m_canvas.viewTransform(), m_body, angle);
    }
    m_canvas.set3DPreview(m_target, m_scene, true);
}

void Rotate3DTool::mouseRelease(QMouseEvent*, const QPointF&)
{
    if (!m_dragging)
        return;
    m_dragging = false;
    m_canvas.set3DPreview(m_target, std::nullopt);
    if (m_scene == m_startScene)
        return;
    QString label;
    switch (m_mode) {
    case Mode::Light: label = m_lightDistance ? QObject::tr("Abstand des Lichts") : QObject::tr("Licht verschieben"); break;
    case Mode::Camera: label = QObject::tr("Kamera führen"); break;
    case Mode::BodyMove:
    case Mode::BodyDepth: label = QObject::tr("Körper verschieben"); break;
    default: label = QObject::tr("3D drehen"); break;
    }
    m_canvas.editor().set3DScene(m_target, m_scene, label);
}

bool Rotate3DTool::keyPress(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape && m_dragging) {
        m_dragging = false;
        m_canvas.set3DPreview(m_target, std::nullopt);
        return true;
    }
    return false;
}

bool Rotate3DTool::nudge(const QPointF& delta)
{
    const Object3D* o = object();
    if (!o || delta.isNull())
        return false;
    // Pfeiltasten drehen in Schritten von 5° (Bildschirmrichtung)
    const QPointF dir(delta.x() > 0 ? 1 : (delta.x() < 0 ? -1 : 0), delta.y() > 0 ? 1 : (delta.y() < 0 ? -1 : 0));
    const d3::Scene s = dragged(o->scene(), Mode::Scene, dir * (5.0 / kDegPerPixel), m_canvas.viewTransform(), -1);
    m_canvas.editor().set3DScene(m_target, s, QObject::tr("3D drehen"));
    return true;
}

void Rotate3DTool::paintOverlay(QPainter& p)
{
    if (!object())
        retarget();
    QPointF c;
    double radius = 0.0;
    const Object3D* o = object();
    if (!o || !ring(&c, &radius))
        return;
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const QColor accent = Canvas::previewColor();
    QPen pen(accent, 1.0, Qt::DashLine);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(c, radius, radius);
    QColor rim = accent;
    rim.setAlpha(22);
    p.setPen(QPen(rim, kRimWidth, Qt::SolidLine, Qt::FlatCap));
    p.drawEllipse(c, radius + kRimWidth / 2.0, radius + kRimWidth / 2.0);
    // Achsenkreuz in der Mitte
    p.setPen(QPen(accent, 1.0));
    p.drawLine(c - QPointF(6, 0), c + QPointF(6, 0));
    p.drawLine(c - QPointF(0, 6), c + QPointF(0, 6));
    // Lichter als Sonnen
    const d3::Scene& scene = m_dragging ? m_scene : o->scene();
    for (int i = 0; i < scene.lights.size(); ++i) {
        const d3::Light& l = scene.lights[i];
        const QPointF h = lightHandle(i);
        const bool active = m_dragging && m_mode == Mode::Light && m_light == i;
        // nahe Lichter etwas kleiner gezeichnet; Sonne mit Strahlen, Röhre als Stab, Fläche als Rechteck
        const double rr = (active ? kHandleRadius + 2.0 : kHandleRadius) * (l.isSun() ? 1.0 : 0.85);
        QColor fill = l.shownColor().toQColor();
        if (l.intensity <= 0.0)
            fill.setAlpha(80);
        p.setBrush(fill);
        p.setPen(QPen(QColor(60, 60, 60), 1.0));
        if (l.isSun()) {
            for (int k = 0; k < 8; ++k) {
                const double a = k * M_PI / 4.0;
                const QPointF d(std::cos(a), std::sin(a));
                p.drawLine(h + d * (rr + 1.5), h + d * (rr + 4.5));
            }
        }
        p.setPen(QPen(active ? accent : QColor(60, 60, 60), active ? 2.0 : 1.0));
        if (l.kind == d3::LightKind::Tube)
            p.drawRoundedRect(QRectF(h.x() - rr * 1.6, h.y() - rr * 0.45, rr * 3.2, rr * 0.9), rr * 0.45, rr * 0.45);
        else if (l.kind == d3::LightKind::Panel)
            p.drawRect(QRectF(h.x() - rr, h.y() - rr * 0.8, rr * 2.0, rr * 1.6));
        else
            p.drawEllipse(h, rr, rr);
        if (!l.isSun() || (active && m_lightDistance)) {
            const QString text = l.isSun() ? QStringLiteral("∞")
                                 : (l.distance >= 1000.0 ? QStringLiteral("%1 m").arg(QLocale().toString(l.distance / 1000.0, 'f', 1))
                                                         : QStringLiteral("%1 mm").arg(qRound(l.distance)));
            QFont font = p.font();
            font.setPointSizeF(8.0);
            p.setFont(font);
            p.setPen(QColor(40, 40, 40));
            p.drawText(QRectF(h.x() - 40, h.y() + rr + 3, 80, 14), Qt::AlignHCenter | Qt::AlignTop, text);
        }
        // Linie zur Mitte deutet die Richtung an
        QColor guide = accent;
        guide.setAlpha(90);
        p.setPen(QPen(guide, 1.0, Qt::DotLine));
        if (QLineF(h, c).length() > rr + 2.0)
            p.drawLine(QLineF(h, c).pointAt(rr / QLineF(h, c).length()), c);
    }
    p.restore();
}

} // namespace vek
