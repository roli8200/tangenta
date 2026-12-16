#include "ImageShrink.h"

#include "CloneObject.h"
#include "Document.h"
#include "DocumentIO.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Transaction.h"

#include <QBuffer>
#include <QColorSpace>
#include <QHash>
#include <QImageReader>
#include <QImageWriter>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>

#include <algorithm>
#include <cmath>

namespace vek::imageshrink {

namespace {

struct Use {
    NodeId id = 0;
    double dpi = 0.0;
    bool distorted = false;
    bool effects = false;
};

void collect(const Node& node, QHash<QString, QList<Use>>& uses, QList<const CloneObject*>& clones)
{
    if (const auto* image = node_cast<ImageObject>(&node))
        uses[image->key()].append({image->id(), effectiveDpi(*image), image->hasEnvelope(), !image->bitmapEffects().isEmpty()});
    if (const auto* clone = node_cast<CloneObject>(&node))
        clones.append(clone);
    for (int i = 0; i < node.childCount(); ++i)
        collect(*node.child(i), uses, clones);
}

bool opaque(const QImage& image)
{
    if (!image.hasAlphaChannel())
        return true;
    const QImage argb = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < argb.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(argb.constScanLine(y));
        for (int x = 0; x < argb.width(); ++x)
            if (qAlpha(line[x]) != 255)
                return false;
    }
    return true;
}

QByteArray encode(const QImage& image, const char* format, int quality)
{
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    QImageWriter writer(&buffer, format);
    writer.setQuality(quality);
    writer.setOptimizedWrite(true);
    return writer.write(image) ? bytes : QByteArray();
}

// Deckend als 8-Bit-JPEG, sonst PNG mit stärkster Kompression (Qt: Qualität 0 = zlib-Stufe 9)
QByteArray encodeJpeg(const QImage& image, int quality)
{
    const QImage rgb = image.format() == QImage::Format_Grayscale8 ? image : image.convertToFormat(QImage::Format_RGB32);
    return encode(rgb, "jpeg", quality);
}

QByteArray encodePng(const QImage& image, bool isOpaque)
{
    const bool deep = image.depth() > 32;
    QImage out;
    if (image.format() == QImage::Format_Grayscale8 || image.format() == QImage::Format_Grayscale16)
        out = image;
    else if (deep)
        out = image.convertToFormat(isOpaque ? QImage::Format_RGBX64 : QImage::Format_RGBA64);
    else
        out = image.convertToFormat(isOpaque ? QImage::Format_RGB32 : QImage::Format_ARGB32);
    return encode(out, "png", 0);
}

// Weich verkleinern; mit Transparenz vormultipliziert, damit die Ränder keine Farbsäume bekommen
QImage resample(const QImage& image, const QSize& size)
{
    QImage source = image;
    if (image.format() != QImage::Format_Grayscale8 && image.format() != QImage::Format_Grayscale16) {
        const bool deep = image.depth() > 32;
        if (image.hasAlphaChannel())
            source = image.convertToFormat(deep ? QImage::Format_RGBA64_Premultiplied : QImage::Format_ARGB32_Premultiplied);
        else
            source = image.convertToFormat(deep ? QImage::Format_RGBX64 : QImage::Format_RGB32);
    }
    QImage out = source.scaled(size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    out.setColorSpace(image.colorSpace());
    return out;
}

} // namespace

double effectiveDpi(const ImageObject& image)
{
    const QSize pixels = imagepool::size(image.key());
    const QTransform& m = image.transform();
    const double widthMm = image.size().width() * std::hypot(m.m11(), m.m12());
    const double heightMm = image.size().height() * std::hypot(m.m21(), m.m22());
    if (pixels.isEmpty() || widthMm <= 0 || heightMm <= 0)
        return 0.0;
    return std::min(pixels.width() / (widthMm / 25.4), pixels.height() / (heightMm / 25.4));
}

QList<Entry> shrink(Document& doc, const Settings& s)
{
    QHash<QString, QList<Use>> uses;
    QList<const CloneObject*> clones;
    collect(doc.root(), uses, clones);
    // Was das Dokument sonst noch mit einem Bild macht, bleibt in voller Auflösung (Muster kacheln mit eigener
    // Grösse, 3D-Texturen, Tabellenzellen, platzierte Seiten; Klone zeigen das Original in eigener Grösse)
    QSet<QString> other;
    for (const QString& key : io::imageKeys(doc.root(), false))
        other.insert(key);
    QStringList cloneTexts;
    for (const CloneObject* clone : std::as_const(clones)) {
        QJsonObject json;
        clone->writeProperties(json);
        cloneTexts << QString::fromUtf8(QJsonDocument(json).toJson(QJsonDocument::Compact));
    }

    QList<Entry> out;
    QList<std::pair<NodeId, QString>> replace;
    QStringList keys = uses.keys();
    keys.sort();
    for (const QString& key : std::as_const(keys)) {
        const QList<Use>& list = uses.value(key);
        Entry e;
        e.oldKey = key;
        e.uses = int(list.size());
        e.oldPixels = imagepool::size(key);
        e.oldFormat = imagepool::suffix(key);
        e.newFormat = e.oldFormat;
        const QByteArray original = imagepool::encoded(key);
        e.oldBytes = e.newBytes = original.size();
        e.dpi = 0.0;
        bool unknown = false, distorted = false, effects = false;
        for (const Use& u : list) {
            unknown = unknown || u.dpi <= 0.0;
            distorted = distorted || u.distorted;
            effects = effects || u.effects;
            e.dpi = e.dpi > 0.0 ? std::min(e.dpi, u.dpi) : u.dpi;
        }
        e.newDpi = e.dpi;
        e.newPixels = e.oldPixels;
        const bool usedElsewhere = other.contains(key)
                                   || std::any_of(cloneTexts.begin(), cloneTexts.end(), [&key](const QString& t) { return t.contains(key); });
        if (usedElsewhere || unknown)
            e.action = QStringLiteral("other-use");
        else if (distorted)
            e.action = QStringLiteral("distorted");
        else if (effects)
            e.action = QStringLiteral("effects");
        else if (e.oldFormat != QLatin1String("png") && e.oldFormat != QLatin1String("jpg"))
            e.action = QStringLiteral("format");
        else if (std::max(e.oldPixels.width(), e.oldPixels.height()) < s.minSide)
            e.action = QStringLiteral("small");
        if (!e.action.isEmpty()) {
            out << e;
            continue;
        }
        const bool tooLarge = e.dpi > s.dpi * s.tolerance;
        if (!tooLarge && e.oldFormat == QLatin1String("jpg")) {
            e.action = QStringLiteral("fine"); // JPEG nicht ohne Not neu packen
            out << e;
            continue;
        }
        // Wie der Pool: Ausrichtung aus EXIF angewendet, Farbprofil bleibt am Bild
        QBuffer buffer;
        buffer.setData(original);
        buffer.open(QIODevice::ReadOnly);
        QImageReader reader(&buffer);
        reader.setAutoTransform(true);
        QImage image = reader.read();
        if (image.isNull() || image.size() != e.oldPixels || image.format() == QImage::Format_CMYK8888) {
            e.action = QStringLiteral("format");
            out << e;
            continue;
        }
        if (tooLarge) {
            // Aufrunden: auch in der grössten Platzierung nie unter dpi
            const double f = s.dpi / e.dpi;
            e.newPixels = QSize(std::max(1, int(std::ceil(e.oldPixels.width() * f - 1e-3))),
                                std::max(1, int(std::ceil(e.oldPixels.height() * f - 1e-3))));
            image = resample(image, e.newPixels);
            e.newDpi = e.dpi * double(e.newPixels.width()) / e.oldPixels.width();
            const int dpm = int(std::lround(e.newDpi / 0.0254));
            image.setDotsPerMeterX(dpm);
            image.setDotsPerMeterY(dpm);
        }
        const bool isOpaque = opaque(image);
        QByteArray bytes;
        if (isOpaque && e.oldFormat == QLatin1String("jpg")) {
            bytes = encodeJpeg(image, s.jpegQuality);
            e.newFormat = QStringLiteral("jpg");
        } else {
            const QByteArray png = encodePng(image, isOpaque);
            const QByteArray jpeg = isOpaque ? encodeJpeg(image, s.jpegQuality) : QByteArray();
            // Foto: JPEG höchstens halb so gross wie das PNG; Grafik mit Flächen bleibt verlustfrei
            if (!jpeg.isEmpty() && jpeg.size() * 2 <= png.size()) {
                bytes = jpeg;
                e.newFormat = QStringLiteral("jpg");
            } else {
                bytes = png;
                e.newFormat = QStringLiteral("png");
            }
        }
        // Ohne Verkleinern lohnt sich nur ein deutlicher Gewinn
        const bool gain = !bytes.isEmpty() && (tooLarge ? bytes.size() < original.size() : bytes.size() < original.size() * 0.9);
        const QString newKey = gain ? imagepool::add(bytes) : QString();
        if (newKey.isEmpty() || newKey == key) {
            e.action = QStringLiteral("no-gain");
            e.newPixels = e.oldPixels;
            e.newDpi = e.dpi;
            e.newFormat = e.oldFormat;
            out << e;
            continue;
        }
        e.newKey = newKey;
        e.newBytes = bytes.size();
        e.action = tooLarge ? QStringLiteral("resampled")
                            : (e.newFormat != e.oldFormat ? QStringLiteral("converted") : QStringLiteral("recompressed"));
        for (const Use& u : list)
            replace.append({u.id, newKey});
        out << e;
    }
    if (!replace.isEmpty()) {
        Transaction tx(doc, QStringLiteral("Bilder auf Druckauflösung"));
        for (const auto& [id, newKey] : std::as_const(replace))
            tx.modify<ImageObject>(id, [&newKey](ImageObject& image) { image.setKey(newKey); });
        tx.commitWithoutUndo();
    }
    return out;
}

} // namespace vek::imageshrink
