#include "Upscale.h"

#include "Document.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Matting.h"

#include <QBuffer>
#include <QCoreApplication>
#include <QImageWriter>
#include <QMutex>
#include <QMutexLocker>
#include <QThread>

#include <algorithm>
#include <cmath>
#include <deque>

namespace vek::upscale {

namespace {

QMutex& testMutex()
{
    static QMutex m;
    return m;
}

TileFunction& testModelSlot()
{
    static TileFunction f;
    return f;
}

TileFunction currentTestModel()
{
    QMutexLocker lock(&testMutex());
    return testModelSlot();
}

TileFunction modelFunction(Quality quality)
{
    if (TileFunction test = currentTestModel())
        return test;
    const matting::Model* m = &model(quality);
    return [m](const std::vector<float>& in, int w, int h, std::vector<float>& out, int& ow, int& oh, QString* error) {
        return matting::runImageModel(*m, in, w, h, out, ow, oh, error);
    };
}

// Flächenmittelung beim Verkleinern, Zeile für Zeile: die Zeilen des grossen Bildes kommen der Reihe nach (aus den
// Kacheln), fertige Zeilen des kleinen Bildes gehen sofort ins Ergebnis. Grenzen in ganzen Zahlen (Einheiten 1/dst bzw.
// 1/src), damit sich keine Rundungsfehler aufsummieren.
class AreaResampler {
public:
    AreaResampler(int srcWidth, int srcHeight, const QSize& dst)
        : m_sw(srcWidth), m_sh(srcHeight), m_dw(dst.width()), m_dh(dst.height()), m_out(dst, QImage::Format_RGB32)
    {
        // waagrecht: je Zielpunkt die Quellpunkte mit Gewicht
        m_first.resize(m_dw);
        m_offset.resize(m_dw + 1);
        for (int x = 0; x < m_dw; ++x) {
            const qint64 a = qint64(x) * m_sw, b = qint64(x + 1) * m_sw; // in 1/dw
            const int i0 = int(a / m_dw), i1 = int((b + m_dw - 1) / m_dw);
            m_first[x] = i0;
            m_offset[x] = int(m_weights.size());
            for (int i = i0; i < i1 && i < m_sw; ++i) {
                const qint64 lo = std::max(a, qint64(i) * m_dw), hi = std::min(b, qint64(i + 1) * m_dw);
                m_weights.push_back(float(double(hi - lo) / double(m_sw)));
            }
        }
        m_offset[m_dw] = int(m_weights.size());
        m_row.assign(std::size_t(m_dw) * 3, 0.f);
    }

    // nächste Quellzeile (RGB 0..1, m_sw Punkte)
    void push(const float* rgb)
    {
        for (int x = 0; x < m_dw; ++x) {
            float r = 0, g = 0, b = 0;
            const float* src = rgb + std::size_t(m_first[x]) * 3;
            for (int k = m_offset[x], i = 0; k < m_offset[x + 1]; ++k, ++i) {
                const float w = m_weights[k];
                r += w * src[i * 3];
                g += w * src[i * 3 + 1];
                b += w * src[i * 3 + 2];
            }
            m_row[std::size_t(x) * 3] = r;
            m_row[std::size_t(x) * 3 + 1] = g;
            m_row[std::size_t(x) * 3 + 2] = b;
        }
        // senkrecht: Quellzeile [y, y+1) in 1/dh, Zielzeilen [yd*sh, (yd+1)*sh)
        const qint64 a = qint64(m_y) * m_dh, b = qint64(m_y + 1) * m_dh;
        for (int yd = int(a / m_sh); yd < m_dh && qint64(yd) * m_sh < b; ++yd) {
            const qint64 lo = std::max(a, qint64(yd) * m_sh), hi = std::min(b, qint64(yd + 1) * m_sh);
            if (hi <= lo)
                continue;
            const float w = float(double(hi - lo) / double(m_sh));
            std::vector<float>& acc = pending(yd);
            for (std::size_t i = 0; i < m_row.size(); ++i)
                acc[i] += w * m_row[i];
        }
        ++m_y;
        // fertig ist jede Zielzeile, deren Ende die Quelle erreicht hat
        while (!m_pending.empty() && qint64(m_pendingTop + 1) * m_sh <= qint64(m_y) * m_dh) {
            emitRow(m_pendingTop, m_pending.front());
            m_pending.pop_front();
            ++m_pendingTop;
        }
    }

    QImage finish()
    {
        while (!m_pending.empty()) {
            emitRow(m_pendingTop, m_pending.front());
            m_pending.pop_front();
            ++m_pendingTop;
        }
        return m_out;
    }

private:
    std::vector<float>& pending(int yd)
    {
        if (m_pending.empty())
            m_pendingTop = yd;
        while (m_pendingTop + int(m_pending.size()) <= yd)
            m_pending.emplace_back(std::size_t(m_dw) * 3, 0.f);
        return m_pending[std::size_t(yd - m_pendingTop)];
    }

    void emitRow(int yd, const std::vector<float>& acc)
    {
        if (yd < 0 || yd >= m_dh)
            return;
        auto* line = reinterpret_cast<QRgb*>(m_out.scanLine(yd));
        auto v = [](float f) { return std::clamp(int(std::lround(f * 255.f)), 0, 255); };
        for (int x = 0; x < m_dw; ++x)
            line[x] = qRgb(v(acc[std::size_t(x) * 3]), v(acc[std::size_t(x) * 3 + 1]), v(acc[std::size_t(x) * 3 + 2]));
    }

    int m_sw, m_sh, m_dw, m_dh;
    QImage m_out;
    std::vector<int> m_first, m_offset;
    std::vector<float> m_weights;
    std::vector<float> m_row;
    std::deque<std::vector<float>> m_pending;
    int m_pendingTop = 0;
    int m_y = 0;
};

bool opaque(const QImage& image)
{
    if (!image.hasAlphaChannel())
        return true;
    if (image.depth() == 64) {
        const QImage img = image.convertToFormat(QImage::Format_RGBA64);
        for (int y = 0; y < img.height(); ++y) {
            const auto* px = reinterpret_cast<const QRgba64*>(img.constScanLine(y));
            for (int x = 0; x < img.width(); ++x)
                if (px[x].alpha() != 65535)
                    return false;
        }
        return true;
    }
    const QImage img = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        const auto* px = reinterpret_cast<const QRgb*>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x)
            if (qAlpha(px[x]) != 255)
                return false;
    }
    return true;
}

// Unter ganz durchsichtigen Pixeln steht meist Schwarz; das Modell zöge es an den Kanten als dunklen Saum herein. Darum dort
// die Farbe der nächsten sichtbaren Umgebung einsetzen (aus immer gröberen Mittelungen des vormultiplizierten Bildes).
QImage withoutHiddenBlack(const QImage& image)
{
    QImage straight = image.convertToFormat(QImage::Format_ARGB32);
    QList<QImage> levels;
    QImage level = image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    while (levels.size() < 10 && std::max(level.width(), level.height()) > 1) {
        level = level.scaled(std::max(1, level.width() / 2), std::max(1, level.height() / 2), Qt::IgnoreAspectRatio,
                             Qt::SmoothTransformation);
        levels << level;
    }
    for (int y = 0; y < straight.height(); ++y) {
        auto* px = reinterpret_cast<QRgb*>(straight.scanLine(y));
        for (int x = 0; x < straight.width(); ++x) {
            if (qAlpha(px[x]) != 0)
                continue;
            for (int l = 0; l < levels.size(); ++l) {
                const QImage& lv = levels[l];
                const int lx = std::min(lv.width() - 1, (x >> (l + 1))), ly = std::min(lv.height() - 1, (y >> (l + 1)));
                const QRgb c = reinterpret_cast<const QRgb*>(lv.constScanLine(ly))[lx];
                if (const int a = qAlpha(c); a > 0) {
                    px[x] = qRgba(std::min(255, qRed(c) * 255 / a), std::min(255, qGreen(c) * 255 / a), std::min(255, qBlue(c) * 255 / a), 0);
                    break;
                }
            }
        }
    }
    return straight;
}

QSize midSize(const QSize& target)
{
    return QSize((target.width() + 3) / 4, (target.height() + 3) / 4);
}

} // namespace

const matting::Model& model(Quality quality)
{
    return quality == Quality::Fast ? matting::upscaleFastModel() : matting::upscaleModel();
}

bool ready(Quality quality, QString* why)
{
    if (currentTestModel())
        return true;
    QString error;
    if (!matting::runtimeAvailable(&error)) {
        if (why)
            *why = error;
        return false;
    }
    if (!matting::modelPresent(model(quality))) {
        if (why)
            *why = QCoreApplication::translate("vek::upscale", "Das Modell %1 fehlt.").arg(model(quality).name);
        return false;
    }
    return true;
}

QSizeF placedSize(const QSizeF& localSize, const QTransform& t)
{
    return QSizeF(localSize.width() * std::hypot(t.m11(), t.m12()), localSize.height() * std::hypot(t.m21(), t.m22()));
}

double effectiveDpi(const QSize& pixels, const QSizeF& localSize, const QTransform& transform)
{
    const QSizeF mm = placedSize(localSize, transform);
    if (pixels.isEmpty() || mm.width() <= 1e-9 || mm.height() <= 1e-9)
        return 0.0;
    return std::min(pixels.width() / (mm.width() / 25.4), pixels.height() / (mm.height() / 25.4));
}

double factorFor(Target target, double dpi)
{
    double f = 1.0;
    switch (target) {
    case Target::Print300: f = dpi > 0 ? 300.0 / dpi : 1.0; break;
    case Target::Print400: f = dpi > 0 ? 400.0 / dpi : 1.0; break;
    case Target::Double: f = 2.0; break;
    case Target::Quadruple: f = 4.0; break;
    }
    return std::min(f, kMaxFactor);
}

QSize targetSize(const QSize& pixels, double factor)
{
    if (pixels.isEmpty())
        return {};
    return QSize(std::max(1, int(std::lround(pixels.width() * factor))), std::max(1, int(std::lround(pixels.height() * factor))));
}

int passes(const QSize& from, const QSize& to)
{
    if (from.isEmpty() || to.isEmpty() || (to.width() <= from.width() && to.height() <= from.height()))
        return 0;
    if (to.width() <= 4 * from.width() && to.height() <= 4 * from.height())
        return 1;
    return 2;
}

qint64 workPixels(const QSize& from, const QSize& to)
{
    switch (passes(from, to)) {
    case 0: return 0;
    case 1: return qint64(from.width()) * from.height();
    default: {
        const QSize mid = midSize(to);
        return qint64(from.width()) * from.height() + qint64(mid.width()) * mid.height();
    }
    }
}

DeviceKind deviceKind(Quality quality)
{
    if (currentTestModel())
        return DeviceKind::Cpu;
    const matting::DeviceUse use = matting::deviceFor(model(quality));
    if (use.provider == aidevice::Provider::Cpu)
        return DeviceKind::Cpu;
    return use.discrete ? DeviceKind::Discrete : DeviceKind::Integrated;
}

QString deviceKey(Quality quality)
{
    return currentTestModel() ? QStringLiteral("cpu") : matting::deviceFor(model(quality)).key;
}

Quality defaultQuality(DeviceKind best)
{
    // nur eine eigenständige Grafikkarte macht «Beste Qualität» schnell genug; die Grafik im Prozessor rechnet kaum
    // schneller als der Prozessor selbst (ROKA 15.12.2026)
    return best == DeviceKind::Discrete ? Quality::Best : Quality::Fast;
}

Quality defaultQuality()
{
    // auch mit Prüfmodell: es zählt die Karte, die das echte Modell nähme
    const matting::DeviceUse use = matting::deviceFor(matting::upscaleModel());
    return defaultQuality(use.provider == aidevice::Provider::Cpu ? DeviceKind::Cpu
                          : use.discrete                          ? DeviceKind::Discrete
                                                                  : DeviceKind::Integrated);
}

double cpuThreadFactor(int threads)
{
    return threads > 0 && threads < 8 ? 8.0 / threads : 1.0;
}

double referenceSecondsPerMegapixel(Quality quality, DeviceKind device, int threads)
{
    // gemessen 14.12.2026 am Kalenderfoto 2000 x 3008 -> 3581 x 5386 (Kacheln 256 px):
    //   Core i7-10700 (8 Kerne, ein Faden je Kern, ONNX Runtime 1.32): Schnell 74 s, Beste Qualität 1554 s
    //   Quadro P620 (2 GB, DirectML, ONNX Runtime 1.24.4): Schnell 22 s, Beste Qualität 334 s
    //   UHD Graphics 630 (DirectML): Schnell 73 s; Beste Qualität am Ausschnitt etwa 1,5- bis 2-mal so schnell wie der Prozessor
    // Der Dialog nimmt danach die auf dem Rechner gemessene Zeit je Rechenweg
    switch (device) {
    case DeviceKind::Discrete: return quality == Quality::Fast ? 3.6 : 55.5;
    case DeviceKind::Integrated: return quality == Quality::Fast ? 12.2 : 175.0;
    case DeviceKind::Cpu: break;
    }
    return (quality == Quality::Fast ? 12.5 : 258.0) * cpuThreadFactor(threads > 0 ? threads : QThread::idealThreadCount());
}

Tiling automaticTiling(DeviceKind device, qint64 memoryMB)
{
    Tiling t;
    t.tile = 256;
    if (device == DeviceKind::Discrete && memoryMB >= 8192)
        t.tile = 512;
    else if (device == DeviceKind::Discrete && memoryMB >= 4096)
        t.tile = 384;
    return t;
}

Tiling automaticTiling(Quality quality)
{
    if (currentTestModel())
        return automaticTiling(DeviceKind::Cpu, 0);
    const matting::DeviceUse use = matting::deviceFor(model(quality));
    const DeviceKind kind = use.provider == aidevice::Provider::Cpu ? DeviceKind::Cpu : use.discrete ? DeviceKind::Discrete : DeviceKind::Integrated;
    return automaticTiling(kind, use.memoryMB);
}

QList<Candidate> lowResolutionImages(const Document& doc, double belowDpi)
{
    QList<Candidate> out;
    for (const DrawObject* o : doc.allObjects()) {
        const auto* image = node_cast<ImageObject>(o);
        if (!image)
            continue;
        Candidate c;
        c.id = image->id();
        c.key = image->key();
        c.pixels = imagepool::size(image->key());
        c.placed = placedSize(image->size(), image->transform());
        c.dpi = effectiveDpi(c.pixels, image->size(), image->transform());
        if (c.dpi > 0 && std::lround(c.dpi) < belowDpi)
            out << c;
    }
    return out;
}

QList<int> tileStarts(int length, int tile, int overlap)
{
    if (length <= tile)
        return {0};
    const int stride = std::max(1, tile - overlap);
    QList<int> starts;
    for (int s = 0; s + tile < length; s += stride)
        starts << s;
    if (starts.last() != length - tile)
        starts << length - tile;
    return starts;
}

QImage upscaleTiled(const QImage& image, const QSize& target, const TileFunction& model, const Tiling& tiling,
                    const std::atomic<bool>* cancel, const Progress& progress, QString* error)
{
    auto fail = [error](const QString& text) {
        if (error)
            *error = text;
        return QImage();
    };
    const int W = image.width(), H = image.height();
    if (image.isNull() || target.isEmpty() || !model)
        return fail(QCoreApplication::translate("vek::upscale", "Kein Bild"));
    const int outW = 4 * W, outH = 4 * H;
    if (target.width() > outW || target.height() > outH)
        return fail(QCoreApplication::translate("vek::upscale", "Mehr als vierfach geht in einem Durchgang nicht"));
    // Eingabe: 16 Bit bleiben 16 Bit (genauer für das Modell), sonst 8 Bit
    const bool deep = image.depth() == 64;
    const QImage src = deep ? image.convertToFormat(QImage::Format_RGBX64) : image.convertToFormat(QImage::Format_RGB888);
    const int T = std::max(16, tiling.tile > 0 ? tiling.tile : 256);
    const int overlap = std::clamp(tiling.overlap, 0, T / 2);
    const int margin = std::clamp(tiling.margin, 0, std::max(0, (overlap - 2) / 2));
    const double M = 4.0 * margin, R = 4.0 * (overlap - 2 * margin);
    auto ramp = [M, R](double d) { return R > 0 ? std::clamp((d - M) / R, 0.0, 1.0) : (d >= M ? 1.0 : 0.0); };
    const QList<int> xs = tileStarts(W, T, overlap), ys = tileStarts(H, T, overlap);
    const int tw = std::min(T, W), th = std::min(T, H);
    const int total = int(xs.size() * ys.size());
    AreaResampler resampler(outW, outH, target);
    // Band der vierfachen Zeilen, die noch Beiträge bekommen: je Zeile r, g, b, Gewicht
    std::deque<std::vector<float>> band;
    int bandTop = 0;
    std::vector<float> in(std::size_t(3) * tw * th), out, finished(std::size_t(outW) * 3);
    std::vector<double> wx(std::size_t(4) * tw), wy(std::size_t(4) * th);
    int done = 0;
    for (int row = 0; row < ys.size(); ++row) {
        const int y0 = ys[row];
        while (bandTop + int(band.size()) < 4 * (y0 + th))
            band.emplace_back(std::size_t(outW) * 4, 0.f);
        for (int v = 0; v < 4 * th; ++v)
            wy[v] = (y0 > 0 ? ramp(v + 0.5) : 1.0) * (y0 + th < H ? ramp(4.0 * th - v - 0.5) : 1.0);
        for (const int x0 : xs) {
            if (cancel && cancel->load())
                return fail(QCoreApplication::translate("vek::upscale", "Abgebrochen."));
            // Kachel als NCHW 0..1
            const std::size_t plane = std::size_t(tw) * th;
            for (int y = 0; y < th; ++y) {
                if (deep) {
                    const auto* line = reinterpret_cast<const QRgba64*>(src.constScanLine(y0 + y)) + x0;
                    for (int x = 0; x < tw; ++x) {
                        const std::size_t i = std::size_t(y) * tw + x;
                        in[i] = line[x].red() / 65535.f;
                        in[plane + i] = line[x].green() / 65535.f;
                        in[2 * plane + i] = line[x].blue() / 65535.f;
                    }
                } else {
                    const uchar* line = src.constScanLine(y0 + y) + std::size_t(x0) * 3;
                    for (int x = 0; x < tw; ++x) {
                        const std::size_t i = std::size_t(y) * tw + x;
                        in[i] = line[x * 3] / 255.f;
                        in[plane + i] = line[x * 3 + 1] / 255.f;
                        in[2 * plane + i] = line[x * 3 + 2] / 255.f;
                    }
                }
            }
            int ow = 0, oh = 0;
            QString runError;
            if (!model(in, tw, th, out, ow, oh, &runError))
                return fail(runError.isEmpty() ? QCoreApplication::translate("vek::upscale", "Das Modell hat nicht gerechnet") : runError);
            if (ow != 4 * tw || oh != 4 * th || out.size() < std::size_t(3) * ow * oh)
                return fail(QCoreApplication::translate("vek::upscale", "Unerwartete Ausgabe des Modells"));
            for (int u = 0; u < ow; ++u)
                wx[u] = (x0 > 0 ? ramp(u + 0.5) : 1.0) * (x0 + tw < W ? ramp(4.0 * tw - u - 0.5) : 1.0);
            const std::size_t outPlane = std::size_t(ow) * oh;
            for (int v = 0; v < oh; ++v) {
                if (wy[v] <= 0)
                    continue;
                std::vector<float>& acc = band[std::size_t(4 * y0 + v - bandTop)];
                float* a = acc.data() + std::size_t(4 * x0) * 4;
                const float* r = out.data() + std::size_t(v) * ow;
                for (int u = 0; u < ow; ++u) {
                    const float w = float(wx[u] * wy[v]);
                    if (w <= 0)
                        continue;
                    a[u * 4] += w * r[u];
                    a[u * 4 + 1] += w * r[outPlane + u];
                    a[u * 4 + 2] += w * r[2 * outPlane + u];
                    a[u * 4 + 3] += w;
                }
            }
            ++done;
            if (progress)
                progress(double(done) / total);
        }
        // Zeilen oberhalb der nächsten Kachelreihe bekommen nichts mehr: fertig mischen und verkleinern
        const int finalUntil = row + 1 < ys.size() ? 4 * ys[row + 1] : outH;
        while (bandTop < finalUntil && !band.empty()) {
            const std::vector<float>& acc = band.front();
            for (int x = 0; x < outW; ++x) {
                const float w = acc[std::size_t(x) * 4 + 3];
                const float k = w > 0 ? 1.f / w : 0.f;
                for (int c = 0; c < 3; ++c)
                    finished[std::size_t(x) * 3 + c] = std::clamp(acc[std::size_t(x) * 4 + c] * k, 0.f, 1.f);
            }
            resampler.push(finished.data());
            band.pop_front();
            ++bandTop;
        }
    }
    return resampler.finish();
}

QImage upscale(const QImage& image, const QSize& target, Quality quality, const std::atomic<bool>* cancel, const Progress& progress,
               QString* error, const Tiling& tiling)
{
    if (image.isNull() || target.isEmpty()) {
        if (error)
            *error = QCoreApplication::translate("vek::upscale", "Kein Bild");
        return {};
    }
    const bool alpha = !opaque(image);
    const int p = passes(image.size(), target);
    if (p == 0) // nicht grösser: nur verkleinern, ohne KI
        return image.convertToFormat(alpha ? QImage::Format_ARGB32 : QImage::Format_RGB32)
            .scaled(target, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    if (target.width() > 16 * image.width() || target.height() > 16 * image.height()) {
        if (error)
            *error = QCoreApplication::translate("vek::upscale", "Höchstens %1-fach").arg(int(kMaxFactor));
        return {};
    }
    const TileFunction fn = modelFunction(quality);
    // Kachelgrösse nach Rechenweg (Grafikspeicher), sofern nicht vorgegeben
    Tiling tiles = tiling;
    if (tiles.tile <= 0)
        tiles.tile = automaticTiling(quality).tile;
    // mit Alpha: 8 Bit genügen (die Kanten kommen aus der weich skalierten Maske)
    const QImage rgb = alpha ? withoutHiddenBlack(image) : image;
    QImage result;
    if (p == 1) {
        result = upscaleTiled(rgb, target, fn, tiles, cancel, progress, error);
    } else {
        // zweimal vierfach: erst auf ein Viertel des Ziels, dann aufs Ziel
        const QSize mid = midSize(target);
        const double first = double(image.width()) * image.height(), second = double(mid.width()) * mid.height();
        const double share = first / (first + second);
        const QImage half = upscaleTiled(rgb, mid, fn, tiles, cancel, [&](double f) {
            if (progress)
                progress(f * share);
        }, error);
        if (half.isNull())
            return {};
        result = upscaleTiled(half, target, fn, tiles, cancel, [&](double f) {
            if (progress)
                progress(share + f * (1 - share));
        }, error);
    }
    if (result.isNull() || !alpha)
        return result;
    // Alpha getrennt und weich skaliert
    QImage mask(image.size(), QImage::Format_Grayscale8);
    const QImage straight = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < image.height(); ++y) {
        const auto* px = reinterpret_cast<const QRgb*>(straight.constScanLine(y));
        uchar* m = mask.scanLine(y);
        for (int x = 0; x < image.width(); ++x)
            m[x] = uchar(qAlpha(px[x]));
    }
    mask = mask.scaled(target, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QImage combined = result.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < combined.height(); ++y) {
        auto* px = reinterpret_cast<QRgb*>(combined.scanLine(y));
        const uchar* m = mask.constScanLine(y);
        for (int x = 0; x < combined.width(); ++x)
            px[x] = qRgba(qRed(px[x]), qGreen(px[x]), qBlue(px[x]), m[x]);
    }
    return combined;
}

QString outputSuffix(const QString& sourceSuffix, bool hasAlpha)
{
    if (hasAlpha)
        return QStringLiteral("png");
    static const QStringList lossless{QStringLiteral("png"), QStringLiteral("gif"), QStringLiteral("bmp"), QStringLiteral("dib"),
                                      QStringLiteral("ico"), QStringLiteral("cur"), QStringLiteral("pbm"), QStringLiteral("pgm"),
                                      QStringLiteral("ppm"), QStringLiteral("xbm"), QStringLiteral("xpm"), QStringLiteral("tga"),
                                      QStringLiteral("svg"), QStringLiteral("wbmp")};
    return lossless.contains(sourceSuffix.toLower()) ? QStringLiteral("png") : QStringLiteral("jpg");
}

QByteArray encode(const QImage& image, const QString& suffix, double dpi)
{
    const bool jpeg = suffix == QLatin1String("jpg");
    QImage img = jpeg ? image.convertToFormat(QImage::Format_RGB32) : image;
    if (dpi > 0) {
        img.setDotsPerMeterX(int(std::lround(dpi / 0.0254)));
        img.setDotsPerMeterY(int(std::lround(dpi / 0.0254)));
    }
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    QImageWriter writer(&buffer, jpeg ? "jpeg" : "png");
    if (jpeg)
        writer.setQuality(95);
    if (!writer.write(img))
        return {};
    return bytes;
}

qint64 estimatedBytes(const QSize& pixels, const QString& suffix)
{
    // gemessen an hochgerechneten Fotos: JPEG Qualität 95 etwa 0,5 Byte je Pixel, PNG etwa 2,2
    const double perPixel = suffix == QLatin1String("jpg") ? 0.5 : 2.2;
    return qint64(double(pixels.width()) * pixels.height() * perPixel);
}

QString process(const QString& key, const QSize& target, double dpi, Quality quality, const std::atomic<bool>* cancel,
                const Progress& progress, QString* error)
{
    const QImage source = imagepool::image(key);
    if (source.isNull()) {
        if (error)
            *error = QCoreApplication::translate("vek::upscale", "Das Bild fehlt im Bildspeicher.");
        return {};
    }
    const QImage result = upscale(source, target, quality, cancel, progress, error);
    if (result.isNull())
        return {};
    const QString suffix = outputSuffix(imagepool::suffix(key), result.hasAlphaChannel());
    const QByteArray bytes = encode(result, suffix, dpi);
    if (bytes.isEmpty()) {
        if (error)
            *error = QCoreApplication::translate("vek::upscale", "Das Bild liess sich nicht speichern.");
        return {};
    }
    return imagepool::add(bytes, false);
}

void setTestModel(TileFunction model)
{
    QMutexLocker lock(&testMutex());
    testModelSlot() = std::move(model);
}

bool hasTestModel()
{
    return bool(currentTestModel());
}

} // namespace vek::upscale
