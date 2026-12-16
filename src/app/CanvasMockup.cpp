// Mockups auf der Zeichenfläche (ROKA 15.12.2026): Foto mit dem Design in den Flächen, am Bildschirm in der Auflösung,
// in der es zu sehen ist, in PDF und Druck in voller Auflösung. Das Design (Seite bzw. Objekte) wird mit derselben
// Zeichenfläche gerechnet wie die Ausgabe; das Ergebnis bleibt im Zwischenspeicher, bis sich Quelle oder Mockup ändern.
#include "Canvas.h"

#include "Document.h"
#include "Editor.h"
#include "ImagePool.h"
#include "MockupObject.h"
#include "Page.h"
#include "TextObject.h"

#include <QCache>
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

// Verschachtelt (die Quelle eines Mockups enthält ein Mockup): innere zeigen nur das Foto, sonst zeigte sich ein
// Mockup auf seiner eigenen Seite endlos selbst
int g_mockupDepth = 0;

struct DepthGuard {
    DepthGuard() { ++g_mockupDepth; }
    ~DepthGuard() { --g_mockupDepth; }
};

// Fertige Bilder (Kosten in KB), gemeinsam für alle Zeichenflächen; der Schlüssel enthält den Inhalt der Quelle
QCache<QString, QImage>& composites()
{
    static QCache<QString, QImage> cache(160 * 1024);
    return cache;
}

} // namespace

QImage Canvas::mockupDesign(const MockupObject& o, int surface, const QSize& px) const
{
    if (px.isEmpty() || surface < 0 || surface >= o.surfaces().size())
        return {};
    const Document& doc = m_editor.document();
    const mockup::Surface& s = o.surfaces()[surface];
    QRectF bounds;
    const Page* page = nullptr;
    int pageIndex = -1;
    QList<const DrawObject*> objects;
    if (o.showsObjects()) {
        // Objekte in der Reihenfolge des Dokuments (die Liste ist beim Einfügen so sortiert)
        for (NodeId id : o.objects()) {
            const auto* d = doc.findAs<DrawObject>(id);
            if (!d || d->hidden() || d == &o || node_cast<MockupObject>(d))
                continue;
            const double pad = d->style().stroke ? d->style().strokeWidth / 2.0 : 0.0;
            const QRectF r = d->boundingRect().adjusted(-pad, -pad, pad, pad);
            bounds = bounds.isNull() ? r : bounds.united(r);
            objects << d;
        }
        if (objects.isEmpty())
            return {};
    } else {
        pageIndex = doc.pageIndex(o.page(surface));
        if (pageIndex < 0)
            return {};
        page = &doc.page(pageIndex);
        bounds = QRectF(QPointF(0, 0), page->size());
    }
    const QRectF area = MockupObject::sourceArea(bounds, s.aspect, o.fit());
    if (area.isEmpty())
        return {};
    QImage image(px, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    // Ansicht vorübergehend auf das Bild umstellen (wie renderPage, aber alles wiederhergestellt: das Mockup wird
    // mitten im Zeichnen einer Seite oder einer Ausgabe gerechnet)
    auto* self = const_cast<Canvas*>(this);
    const double zoom = m_zoom;
    const QPointF origin = m_origin;
    const QList<NodeId> hidden = m_hidden;
    const QList<NodeId> filter = m_renderFilter;
    const bool rendering = m_rendering, output = m_output, skipDesktop = m_skipDesktop;
    const std::optional<QRectF> renderArea = m_renderArea;
    const double pxPerMm = std::min(px.width() / area.width(), px.height() / area.height());
    self->m_zoom = pxPerMm;
    self->m_origin = -area.topLeft() * pxPerMm + QPointF((px.width() - area.width() * pxPerMm) / 2.0, (px.height() - area.height() * pxPerMm) / 2.0);
    self->m_hidden.clear();
    self->m_renderFilter.clear();
    m_rendering = true;
    m_output = true;
    m_skipDesktop = false;
    m_renderArea = QRectF(QPointF(0, 0), QSizeF(px));
    {
        const DepthGuard guard;
        if (page) {
            const TextObject::FieldScope fields(pageIndex + 1, doc.pageCount());
            paintPage(p, doc.masterPage());
            paintPage(p, *page);
        } else {
            for (const DrawObject* d : std::as_const(objects))
                paintObject(p, *d);
        }
    }
    p.end();
    self->m_zoom = zoom;
    self->m_origin = origin;
    self->m_hidden = hidden;
    self->m_renderFilter = filter;
    m_rendering = rendering;
    m_output = output;
    m_skipDesktop = skipDesktop;
    m_renderArea = renderArea;
    return image;
}

QImage Canvas::mockupImage(const MockupObject& o, double scale) const
{
    const QSize full = o.pixelSize();
    if (!full.isValid() || o.photoKey().isEmpty())
        return {};
    scale = std::clamp(scale, 1.0 / 64.0, 1.0);
    const QSize needed(std::max(1, int(std::ceil(full.width() * scale))), std::max(1, int(std::ceil(full.height() * scale))));
    const QImage photo = imagepool::displayImage(o.photoKey(), needed);
    if (photo.isNull())
        return {};
    const double s = double(photo.width()) / full.width();
    const QImage mask = o.maskKey().isEmpty() ? QImage() : imagepool::displayImage(o.maskKey(), photo.size());
    QList<QImage> designs;
    for (int i = 0; i < o.surfaces().size(); ++i)
        designs << (g_mockupDepth > 0 ? QImage() : mockupDesign(o, i, mockup::designSize(o.surfaces()[i], s)));
    return mockup::compose(photo, mask, o.surfaces(), designs, s);
}

void Canvas::paintMockup(QPainter& p, const MockupObject& o) const
{
    const QTransform toScreen = o.transform() * viewTransform();
    const QSize full = o.pixelSize();
    // Auflösung: am Bildschirm und in Bildern so viel wie zu sehen (Halbierungsstufen), PDF und Druck voll
    double scale = 1.0;
    const int device = p.device() ? p.device()->devType() : 0;
    if (full.isValid() && (device == QInternal::Widget || device == QInternal::Pixmap || device == QInternal::Image)) {
        const QTransform toDevice = QTransform::fromScale(o.size().width() / full.width(), o.size().height() / full.height()) * toScreen * p.deviceTransform();
        const QSizeF shown = toDevice.mapRect(QRectF(QPointF(0, 0), QSizeF(full))).size();
        const double need = std::max(shown.width() / full.width(), shown.height() / full.height());
        while (scale / 2.0 >= need && scale > 1.0 / 32.0)
            scale /= 2.0;
    }
    // Schlüssel: Mockup und Inhalt der Quelle
    const Document& doc = m_editor.document();
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(o.photoKey().toUtf8());
    hash.addData(o.maskKey().toUtf8());
    QJsonArray surfaces;
    for (const mockup::Surface& s : o.surfaces())
        surfaces.append(s.toJson());
    hash.addData(QJsonDocument(surfaces).toJson(QJsonDocument::Compact));
    hash.addData(QByteArray::number(int(o.fit())));
    hash.addData(QByteArray::number(scale, 'g', 6));
    hash.addData(QByteArray::number(g_mockupDepth > 0 ? 1 : 0));
    if (g_mockupDepth == 0) {
        if (o.showsObjects()) {
            for (NodeId id : o.objects()) {
                const auto* d = doc.findAs<DrawObject>(id);
                hash.addData(d && !d->hidden() ? fxKey(*d) : QByteArray("-"));
            }
        } else {
            hash.addData(doc.contentHash(doc.masterPage()).toUtf8());
            hash.addData(doc.activeLanguage().toUtf8());
            for (int i = 0; i < o.surfaces().size(); ++i) {
                const int index = doc.pageIndex(o.page(i));
                hash.addData(QByteArray::number(index));
                if (index >= 0)
                    hash.addData(doc.contentHash(doc.page(index)).toUtf8());
            }
            hash.addData(QByteArray::number(doc.pageCount()));
        }
    }
    const QString key = QString::fromLatin1(hash.result().toHex());
    QImage image;
    if (const QImage* cached = composites().object(key)) {
        image = *cached;
    } else {
        image = mockupImage(o, scale);
        if (!image.isNull())
            composites().insert(key, new QImage(image), std::max<qsizetype>(1, image.sizeInBytes() / 1024));
    }
    p.save();
    if (image.isNull()) {
        // Foto fehlt: graue Fläche wie bei einem fehlenden Bild
        p.fillPath(toScreen.map(o.localPath()), QColor(0xd0, 0xd0, 0xd0));
    } else {
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.setTransform(QTransform::fromScale(o.size().width() / image.width(), o.size().height() / image.height()) * toScreen, true);
        p.drawImage(QPointF(0, 0), image);
    }
    p.restore();
}

} // namespace vek
