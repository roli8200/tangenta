#include "Hdri3D.h"

#include <QCryptographicHash>
#include <QHash>
#include <QMutex>
#include <QObject>

#include <algorithm>
#include <cmath>

namespace vek::d3 {

HdrImage HdrImage::scaled(int maxWidth) const
{
    if (isNull() || width <= maxWidth)
        return *this;
    const int f = (width + maxWidth - 1) / maxWidth;
    HdrImage out;
    out.width = width / f;
    out.height = std::max(1, height / f);
    out.rgb.assign(size_t(out.width) * out.height * 3, 0.0f);
    for (int y = 0; y < out.height; ++y)
        for (int x = 0; x < out.width; ++x) {
            float s[3] = {0, 0, 0};
            for (int dy = 0; dy < f; ++dy)
                for (int dx = 0; dx < f; ++dx) {
                    const size_t i = (size_t(std::min(height - 1, y * f + dy)) * width + std::min(width - 1, x * f + dx)) * 3;
                    s[0] += rgb[i], s[1] += rgb[i + 1], s[2] += rgb[i + 2];
                }
            const size_t o = (size_t(y) * out.width + x) * 3;
            for (int c = 0; c < 3; ++c)
                out.rgb[o + c] = s[c] / float(f * f);
        }
    return out;
}

std::vector<std::uint32_t> HdrImage::packedRgbe() const
{
    std::vector<std::uint32_t> out(size_t(width) * height, 0u);
    for (size_t i = 0; i < out.size(); ++i) {
        const float r = rgb[i * 3], g = rgb[i * 3 + 1], b = rgb[i * 3 + 2];
        const float v = std::max({r, g, b});
        if (v < 1e-32f)
            continue;
        int e = 0;
        const float m = std::frexp(v, &e);
        const float scale = m * 256.0f / v;
        const auto c = [&](float x) { return std::uint32_t(std::clamp(int(x * scale), 0, 255)); };
        out[i] = c(r) | c(g) << 8 | c(b) << 16 | std::uint32_t(std::clamp(e + 128, 0, 255)) << 24;
    }
    return out;
}

std::vector<float> HdrImage::irradiance(int w, int h) const
{
    std::vector<float> out(size_t(w) * h * 3, 0.0f);
    if (isNull())
        return out;
    const HdrImage src = scaled(64);
    const int W = src.width, H = src.height;
    struct Sample {
        float x, y, z, r, g, b;
    };
    std::vector<Sample> samples;
    samples.reserve(size_t(W) * H);
    for (int y = 0; y < H; ++y) {
        const double theta = (y + 0.5) / H * M_PI;
        const double dOmega = (2.0 * M_PI / W) * (M_PI / H) * std::sin(theta);
        for (int x = 0; x < W; ++x) {
            const double phi = ((x + 0.5) / W - 0.5) * 2.0 * M_PI;
            const size_t i = (size_t(y) * W + x) * 3;
            samples.push_back({float(std::sin(theta) * std::cos(phi)), float(std::sin(theta) * std::sin(phi)), float(std::cos(theta)),
                               float(src.rgb[i] * dOmega), float(src.rgb[i + 1] * dOmega), float(src.rgb[i + 2] * dOmega)});
        }
    }
    for (int j = 0; j < h; ++j) {
        const double theta = (j + 0.5) / h * M_PI;
        for (int i = 0; i < w; ++i) {
            const double phi = ((i + 0.5) / w - 0.5) * 2.0 * M_PI;
            const float nx = float(std::sin(theta) * std::cos(phi)), ny = float(std::sin(theta) * std::sin(phi)), nz = float(std::cos(theta));
            double e[3] = {0, 0, 0};
            for (const Sample& s : samples) {
                const float c = nx * s.x + ny * s.y + nz * s.z;
                if (c <= 0)
                    continue;
                e[0] += s.r * c, e[1] += s.g * c, e[2] += s.b * c;
            }
            const size_t o = (size_t(j) * w + i) * 3;
            for (int c = 0; c < 3; ++c)
                out[o + c] = float(e[c] / M_PI);
        }
    }
    return out;
}

HdrImage parseHdr(const QByteArray& data, QString* error)
{
    HdrImage img;
    auto fail = [&](const QString& msg) {
        if (error)
            *error = msg;
        return HdrImage();
    };
    if (!data.startsWith("#?"))
        return fail(QObject::tr("Keine Radiance-HDR-Datei."));
    qsizetype pos = 0;
    // Kopf bis zur Leerzeile
    while (true) {
        const qsizetype nl = data.indexOf('\n', pos);
        if (nl < 0)
            return fail(QObject::tr("HDR-Kopf unvollständig."));
        const QByteArray line = data.mid(pos, nl - pos).trimmed();
        pos = nl + 1;
        if (line.isEmpty())
            break;
        if (line.startsWith("FORMAT=") && !line.contains("32-bit_rle_rgbe"))
            return fail(QObject::tr("Nicht unterstütztes HDR-Format."));
    }
    const qsizetype nl = data.indexOf('\n', pos);
    if (nl < 0)
        return fail(QObject::tr("HDR-Grösse fehlt."));
    const QList<QByteArray> res = data.mid(pos, nl - pos).simplified().split(' ');
    pos = nl + 1;
    if (res.size() != 4 || res[0] != "-Y" || res[2] != "+X")
        return fail(QObject::tr("Nicht unterstützte HDR-Ausrichtung."));
    const int H = res[1].toInt(), W = res[3].toInt();
    if (W <= 0 || H <= 0 || qint64(W) * H > 64ll * 1024 * 1024)
        return fail(QObject::tr("Ungültige HDR-Grösse."));
    img.width = W;
    img.height = H;
    img.rgb.assign(size_t(W) * H * 3, 0.0f);
    const auto* p = reinterpret_cast<const unsigned char*>(data.constData());
    const qsizetype n = data.size();
    std::vector<unsigned char> line(size_t(W) * 4);
    for (int y = 0; y < H; ++y) {
        if (pos + 4 <= n && p[pos] == 2 && p[pos + 1] == 2 && ((p[pos + 2] << 8) | p[pos + 3]) == W && W >= 8 && W < 32768) {
            pos += 4;
            for (int c = 0; c < 4; ++c) {
                int x = 0;
                while (x < W) {
                    if (pos >= n)
                        return fail(QObject::tr("HDR-Daten unvollständig."));
                    int count = p[pos++];
                    if (count > 128) {
                        count -= 128;
                        if (pos >= n || x + count > W)
                            return fail(QObject::tr("HDR-Daten beschädigt."));
                        const unsigned char v = p[pos++];
                        for (int k = 0; k < count; ++k)
                            line[size_t(x++) * 4 + c] = v;
                    } else {
                        if (count == 0 || pos + count > n || x + count > W)
                            return fail(QObject::tr("HDR-Daten beschädigt."));
                        for (int k = 0; k < count; ++k)
                            line[size_t(x++) * 4 + c] = p[pos++];
                    }
                }
            }
        } else {
            if (pos + qsizetype(W) * 4 > n)
                return fail(QObject::tr("HDR-Daten unvollständig."));
            std::copy(p + pos, p + pos + qsizetype(W) * 4, line.begin());
            pos += qsizetype(W) * 4;
        }
        for (int x = 0; x < W; ++x) {
            const unsigned char* q = line.data() + size_t(x) * 4;
            const size_t o = (size_t(y) * W + x) * 3;
            if (q[3] == 0)
                continue;
            const float f = std::ldexp(1.0f, int(q[3]) - 136);
            img.rgb[o] = q[0] * f, img.rgb[o + 1] = q[1] * f, img.rgb[o + 2] = q[2] * f;
        }
    }
    return img;
}

QByteArray writeHdr(const HdrImage& image)
{
    QByteArray out = "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y " + QByteArray::number(image.height) + " +X " + QByteArray::number(image.width) + "\n";
    const std::vector<std::uint32_t> px = image.packedRgbe();
    for (std::uint32_t v : px) {
        out.append(char(v & 255));
        out.append(char((v >> 8) & 255));
        out.append(char((v >> 16) & 255));
        out.append(char((v >> 24) & 255));
    }
    return out;
}

namespace hdrpool {

namespace {
struct Pool {
    QMutex mutex;
    QHash<QString, std::shared_ptr<const HdrImage>> images;
    QHash<QString, QByteArray> files;
};
Pool& pool()
{
    static Pool p;
    return p;
}
} // namespace

QString add(const QByteArray& hdrFile)
{
    const QString key = QString::fromLatin1(QCryptographicHash::hash(hdrFile, QCryptographicHash::Sha1).toHex());
    Pool& p = pool();
    {
        QMutexLocker lock(&p.mutex);
        if (p.images.contains(key))
            return key;
    }
    HdrImage img = parseHdr(hdrFile);
    if (img.isNull())
        return {};
    QMutexLocker lock(&p.mutex);
    p.images.insert(key, std::make_shared<const HdrImage>(std::move(img)));
    p.files.insert(key, hdrFile);
    return key;
}

std::shared_ptr<const HdrImage> image(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    return p.images.value(key);
}

QByteArray encoded(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    return p.files.value(key);
}

bool contains(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    return p.images.contains(key);
}

} // namespace hdrpool

} // namespace vek::d3
