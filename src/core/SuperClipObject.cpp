#include "SuperClipObject.h"

namespace vek {

const DrawObject* SuperClipObject::frame() const
{
    return childCount() > 0 ? node_cast<DrawObject>(child(0)) : nullptr;
}

QList<const DrawObject*> SuperClipObject::contents() const
{
    QList<const DrawObject*> list;
    for (int i = 1; i < childCount(); ++i)
        if (const auto* o = node_cast<DrawObject>(child(i)))
            list << o;
    return list;
}

QPainterPath SuperClipObject::path() const
{
    const DrawObject* f = frame();
    if (m_cutOut) {
        // ausgestanzt: sichtbar sind die Inhalte (ohne das Loch, für Umriss und Einrasten genügt das)
        QPainterPath all;
        for (const DrawObject* c : contents())
            all.addPath(c->path());
        if (!all.isEmpty() || !f)
            return all;
    }
    return f ? f->path() : QPainterPath();
}

QRectF SuperClipObject::boundingRect() const
{
    const DrawObject* f = frame();
    if (m_cutOut) {
        QRectF all;
        for (const DrawObject* c : contents())
            all = all.united(c->boundingRect());
        if (all.isValid() || !f)
            return all;
    }
    return f ? f->boundingRect() : QRectF();
}

bool SuperClipObject::hitTest(const QPointF& point, double tolerance, bool) const
{
    const DrawObject* f = frame();
    if (m_cutOut) {
        // ausgestanzt: ein Inhalt ist getroffen, aber nicht im Loch
        if (f && f->hitTest(point, 0.0, true))
            return false;
        for (const DrawObject* c : contents())
            if (c->hitTest(point, tolerance, true))
                return true;
        return false;
    }
    // Inhalte sind nur im Rahmen sichtbar: der Rahmen als Fläche zählt
    return f && f->hitTest(point, tolerance, true);
}

void SuperClipObject::applyTransform(const QTransform& m)
{
    for (int i = 0; i < childCount(); ++i) {
        if (i > 0 && !m_locked)
            break;
        if (auto* obj = node_cast<DrawObject>(child(i)))
            obj->applyTransform(m);
    }
}

void SuperClipObject::setStyle(const Style& s)
{
    // Füllung und Kontur gehören dem Rahmen
    if (childCount() > 0)
        if (auto* f = node_cast<DrawObject>(child(0)))
            f->setStyle(s);
}

void SuperClipObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    if (!m_locked)
        out[QStringLiteral("contentsLocked")] = false;
    if (m_cutOut)
        out[QStringLiteral("cutOut")] = true;
    if (m_frameHidden)
        out[QStringLiteral("frameHidden")] = true;
}

void SuperClipObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_locked = in.value(QStringLiteral("contentsLocked")).toBool(true);
    m_cutOut = in.value(QStringLiteral("cutOut")).toBool(false);
    m_frameHidden = in.value(QStringLiteral("frameHidden")).toBool(false);
}

} // namespace vek
