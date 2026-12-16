#include "Icons.h"

#include "Theme.h"

#include <QFile>
#include <QGuiApplication>
#include <QScreen>
#include <QHash>
#include <QIconEngine>
#include <QPainter>
#include <QPixmapCache>
#include <QRegularExpression>
#include <QSvgRenderer>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

// Ausgegraut: Graustufen mit verminderter Deckkraft (im dunklen Schema gedämpfter, damit es nicht hell leuchtet)
QImage disabled(QImage img, bool dark)
{
    img = img.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        auto* line = reinterpret_cast<QRgb*>(img.scanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            const int gray = qGray(line[x]);
            const int light = dark ? 60 + gray * 110 / 255 : 110 + gray * 120 / 255;
            line[x] = qRgba(light, light, light, qAlpha(line[x]) * (dark ? 50 : 55) / 100);
        }
    }
    return img;
}

// Farbe eines Symbols im dunklen Schema. Die Symbole sind grau (dunkler Umriss, helle Flächen): die Helligkeit
// wird gespiegelt, so werden dunkle Striche hell und weisse Flächen dunkelgrau, der Kontrast zwischen Umriss und
// Fläche bleibt. Farbige Akzente behalten Farbton und Sättigung und werden nur so weit aufgehellt, dass sie auf
// dunklem Grund sichtbar bleiben.
QColor darkIconColor(const QColor& c)
{
    const int r = c.red(), g = c.green(), b = c.blue();
    if (std::max({r, g, b}) - std::min({r, g, b}) < 24) {
        const int v = (r + g + b) / 3;
        const int out = std::clamp(int(std::lround(236 - 0.69 * v)), 0, 255);
        return QColor(out, out, out);
    }
    float h = 0, sat = 0, l = 0;
    c.getHslF(&h, &sat, &l);
    return QColor::fromHslF(h, sat, std::clamp(0.4f + 0.45f * l, 0.0f, 1.0f)).toRgb();
}

QByteArray darkSvg(const QByteArray& svg)
{
    static const QRegularExpression hexColor(QStringLiteral("#([0-9a-fA-F]{6}|[0-9a-fA-F]{3})\\b"));
    QString text = QString::fromUtf8(svg);
    QString out;
    out.reserve(text.size());
    qsizetype last = 0;
    for (auto it = hexColor.globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        out += QStringView(text).mid(last, m.capturedStart() - last);
        out += darkIconColor(QColor(m.captured(0))).name();
        last = m.capturedEnd();
    }
    out += QStringView(text).mid(last);
    return out.toUtf8();
}

// Rendert das SVG erst, wenn eine Grösse gebraucht wird, und zwar in genau den
// Bildschirmpixeln (Grösse × Skalierung). So bleiben die Symbole bei jeder Skalierung
// scharf, auch bei 125 %, 150 % oder 175 %.
// Im dunklen Schema mit umgefärbtem SVG (ausser original: Symbole über der Zeichnung, z.B. im Mauszeiger).
class SvgIconEngine final : public QIconEngine {
public:
    SvgIconEngine(QString name, QByteArray svg, bool original = false)
        : m_name(std::move(name)), m_svg(std::move(svg)), m_original(original)
    {
    }

    QIconEngine* clone() const override { return new SvgIconEngine(m_name, m_svg, m_original); }
    QString key() const override { return QStringLiteral("vek-svg"); }
    QSize actualSize(const QSize& size, QIcon::Mode, QIcon::State) override { return size; }
    bool isNull() override { return m_svg.isEmpty(); }

    void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State state) override
    {
        const qreal scale = painter->device() ? painter->device()->devicePixelRatioF() : 1.0;
        painter->drawPixmap(rect, scaledPixmap(rect.size(), mode, state, scale));
    }

    QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override
    {
        return scaledPixmap(size, mode, state, 1.0);
    }

    QPixmap scaledPixmap(const QSize& size, QIcon::Mode mode, QIcon::State, qreal scale) override
    {
        const QSize pixels(int(std::ceil(size.width() * scale)), int(std::ceil(size.height() * scale)));
        const bool dark = !m_original && theme::isDark();
        const QString cacheKey = QStringLiteral("vek-icon/%1/%2x%3/%4%5")
                                     .arg(m_name)
                                     .arg(pixels.width())
                                     .arg(pixels.height())
                                     .arg(mode == QIcon::Disabled ? 1 : 0)
                                     .arg(dark ? QStringLiteral("d") : QString());
        QPixmap pm;
        if (!QPixmapCache::find(cacheKey, &pm)) {
            if (dark && m_darkSvg.isEmpty())
                m_darkSvg = darkSvg(m_svg);
            QImage img(pixels, QImage::Format_ARGB32_Premultiplied);
            img.fill(Qt::transparent);
            QPainter p(&img);
            QSvgRenderer(dark ? m_darkSvg : m_svg).render(&p, QRectF(QPointF(), QSizeF(pixels)));
            p.end();
            pm = QPixmap::fromImage(mode == QIcon::Disabled ? disabled(img, dark) : img);
            QPixmapCache::insert(cacheKey, pm);
        }
        pm.setDevicePixelRatio(scale);
        return pm;
    }

private:
    QString m_name;
    QByteArray m_svg;
    QByteArray m_darkSvg; // erst beim ersten dunklen Zeichnen umgefärbt
    bool m_original = false;
};

} // namespace

QIcon icon(const QString& name)
{
    static QHash<QString, QIcon> cache;
    if (auto it = cache.constFind(name); it != cache.constEnd())
        return *it;

    QFile file(QStringLiteral(":/icons/%1.svg").arg(name));
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QIcon result(new SvgIconEngine(name, file.readAll()));
    cache.insert(name, result);
    return result;
}

QIcon originalIcon(const QString& name)
{
    static QHash<QString, QIcon> cache;
    if (auto it = cache.constFind(name); it != cache.constEnd())
        return *it;
    QFile file(QStringLiteral(":/icons/%1.svg").arg(name));
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QIcon result(new SvgIconEngine(QStringLiteral("original/") + name, file.readAll(), true));
    cache.insert(name, result);
    return result;
}

QCursor arrowCursor(const QString& iconName)
{
    const QScreen* screen = QGuiApplication::primaryScreen();
    const qreal dpr = screen ? screen->devicePixelRatio() : 1.0;
    QPixmap pm(QSize(32, 32) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QPointF arrow[] = {{0.5, 0.5}, {0.5, 17.5}, {4.5, 13.5}, {7.5, 20.0}, {10.0, 19.0}, {7.0, 12.5}, {12.0, 12.5}};
    p.setPen(QPen(Qt::black, 1.0));
    p.setBrush(Qt::white);
    p.drawPolygon(arrow, 7);
    p.drawPixmap(QPointF(14, 14), originalIcon(iconName).pixmap(QSize(16, 16), dpr));
    p.end();
    return QCursor(pm, 0, 0);
}

} // namespace vek
