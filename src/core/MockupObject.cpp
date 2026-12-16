#include "MockupObject.h"

#include <QCoreApplication>
#include <QJsonArray>

#include <algorithm>

namespace vek {

namespace {

QJsonArray idArray(const QList<NodeId>& ids)
{
    QJsonArray a;
    for (NodeId id : ids)
        a.append(QString::number(id)); // als Text: JSON-Zahlen sind nur 53 Bit genau
    return a;
}

QList<NodeId> arrayIds(const QJsonValue& v)
{
    QList<NodeId> ids;
    for (const QJsonValue& x : v.toArray())
        ids << x.toString().toULongLong();
    return ids;
}

} // namespace

MockupObject::MockupObject()
{
    Style s;
    s.fill = Fill::none();
    s.stroke.reset();
    setStyle(s);
}

QPainterPath MockupObject::localPath() const
{
    QPainterPath p;
    p.addRect(QRectF(QPointF(0, 0), m_size));
    return p;
}

bool MockupObject::hitTest(const QPointF& point, double tolerance, bool) const
{
    return DrawObject::hitTest(point, tolerance, true);
}

QRectF MockupObject::sourceArea(const QRectF& bounds, double aspect, Fit fit)
{
    if (bounds.isEmpty() || aspect <= 0)
        return bounds;
    const double own = bounds.width() / bounds.height();
    QRectF r = bounds;
    const bool wider = own > aspect;
    if ((fit == Fit::Cover) == wider) {
        // gleich hoch, Breite angepasst (Füllen: schmaler, ganz zeigen: breiter)
        const double w = bounds.height() * aspect;
        r = QRectF(bounds.center().x() - w / 2.0, bounds.top(), w, bounds.height());
    } else {
        const double h = bounds.width() / aspect;
        r = QRectF(bounds.left(), bounds.center().y() - h / 2.0, bounds.width(), h);
    }
    return r;
}

QList<PropertyDescriptor> MockupObject::propertyDescriptors() const
{
    PropertyDescriptor fit;
    fit.id = QStringLiteral("fit");
    fit.label = QCoreApplication::translate("vek::MockupObject", "Design in der Fläche");
    fit.kind = PropertyDescriptor::Kind::List;
    fit.choiceLabels = {QCoreApplication::translate("vek::MockupObject", "Füllen"),
                        QCoreApplication::translate("vek::MockupObject", "Ganz zeigen")};
    return {fit};
}

QVariant MockupObject::propertyValue(const QString& id) const
{
    if (id == QLatin1String("fit"))
        return int(m_fit);
    return {};
}

bool MockupObject::setPropertyValue(const QString& id, const QVariant& value)
{
    if (id == QLatin1String("fit")) {
        m_fit = value.toInt() == 1 ? Fit::Contain : Fit::Cover;
        return true;
    }
    return false;
}

void MockupObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    out[QStringLiteral("library")] = m_libraryId;
    out[QStringLiteral("image")] = m_photoKey;
    out[QStringLiteral("mask")] = m_maskKey;
    out[QStringLiteral("pixelWidth")] = m_pixels.width();
    out[QStringLiteral("pixelHeight")] = m_pixels.height();
    out[QStringLiteral("width")] = m_size.width();
    out[QStringLiteral("height")] = m_size.height();
    QJsonArray surfaces;
    for (const mockup::Surface& s : m_surfaces)
        surfaces.append(s.toJson());
    out[QStringLiteral("surfaces")] = surfaces;
    out[QStringLiteral("pages")] = idArray(m_pages);
    if (!m_objects.isEmpty())
        out[QStringLiteral("objects")] = idArray(m_objects);
    if (m_fit == Fit::Contain)
        out[QStringLiteral("fit")] = QStringLiteral("contain");
}

void MockupObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_libraryId = in.value(QStringLiteral("library")).toString();
    m_photoKey = in.value(QStringLiteral("image")).toString();
    m_maskKey = in.value(QStringLiteral("mask")).toString();
    m_pixels = QSize(in.value(QStringLiteral("pixelWidth")).toInt(), in.value(QStringLiteral("pixelHeight")).toInt());
    m_size = QSizeF(in.value(QStringLiteral("width")).toDouble(100.0), in.value(QStringLiteral("height")).toDouble(66.67));
    m_surfaces.clear();
    for (const QJsonValue& v : in.value(QStringLiteral("surfaces")).toArray())
        m_surfaces << mockup::Surface::fromJson(v.toObject());
    m_pages = arrayIds(in.value(QStringLiteral("pages")));
    m_objects = arrayIds(in.value(QStringLiteral("objects")));
    m_fit = in.value(QStringLiteral("fit")).toString() == QLatin1String("contain") ? Fit::Contain : Fit::Cover;
}

} // namespace vek
