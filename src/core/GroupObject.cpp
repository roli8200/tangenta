#include "GroupObject.h"

#include "TextObject.h"

#include <QJsonObject>

namespace vek {

QPainterPath GroupObject::path() const
{
    QPainterPath p;
    for (int i = 0; i < childCount(); ++i) {
        if (auto* obj = node_cast<DrawObject>(child(i)))
            p.addPath(obj->path());
    }
    return p;
}

QRectF GroupObject::boundingRect() const
{
    QRectF r;
    for (int i = 0; i < childCount(); ++i) {
        if (auto* obj = node_cast<DrawObject>(child(i)))
            r = r.isNull() ? obj->boundingRect() : r.united(obj->boundingRect());
    }
    return r;
}

bool GroupObject::hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const
{
    for (int i = childCount() - 1; i >= 0; --i) {
        auto* obj = node_cast<DrawObject>(child(i));
        if (obj && obj->hitTest(point, tolerance, treatAsFilled))
            return true;
    }
    return false;
}

void GroupObject::applyTransform(const QTransform& m)
{
    for (int i = 0; i < childCount(); ++i) {
        if (auto* obj = node_cast<DrawObject>(child(i)))
            obj->applyTransform(m);
    }
}

void GroupObject::setStyle(const Style& s)
{
    for (int i = 0; i < childCount(); ++i) {
        if (auto* obj = node_cast<DrawObject>(child(i)))
            obj->setStyle(s);
    }
}

void GroupObject::editStyle(const std::function<void(Style&)>& fn)
{
    for (int i = 0; i < childCount(); ++i) {
        if (auto* obj = node_cast<DrawObject>(child(i)))
            obj->editStyle(fn);
    }
}

namespace {

// Gleiche Farbe (die Deckkraft zählt mit)
bool same(const Color& a, const Color& b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

void recolorNode(Node& node, const Color& from, const Color& to)
{
    if (auto* group = dynamic_cast<GroupObject*>(&node)) {
        if (group->accent() && same(*group->accent(), from))
            group->setAccent(to);
        for (int i = 0; i < group->childCount(); ++i)
            recolorNode(*group->child(i), from, to);
        return;
    }
    auto* o = dynamic_cast<DrawObject*>(&node);
    if (!o)
        return;
    Style s = o->style();
    bool changed = false;
    if (s.fill.type == Fill::Type::Solid && same(s.fill.color, from)) {
        s.fill.color = to;
        changed = true;
    }
    if (s.stroke && same(*s.stroke, from)) {
        s.stroke = to;
        changed = true;
    }
    if (changed)
        o->setStyle(s);
    if (auto* text = dynamic_cast<TextObject*>(o)) {
        QList<TextParagraph> paragraphs = text->paragraphs();
        bool runs = false;
        for (TextParagraph& p : paragraphs)
            for (TextRun& r : p.runs)
                if (r.format.color && same(*r.format.color, from)) {
                    r.format.color = to;
                    runs = true;
                }
        if (runs)
            text->setParagraphs(paragraphs);
    }
}

} // namespace

bool GroupObject::recolorAccent(const Color& to)
{
    if (!m_accent)
        return false;
    const Color from = *m_accent;
    for (int i = 0; i < childCount(); ++i)
        recolorNode(*child(i), from, to);
    m_accent = to;
    return true;
}

void GroupObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    if (m_accent)
        out[QStringLiteral("accent")] = m_accent->toHex();
}

void GroupObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_accent = in.contains(QStringLiteral("accent")) ? Color::fromHex(in.value(QStringLiteral("accent")).toString()) : std::nullopt;
}

} // namespace vek
