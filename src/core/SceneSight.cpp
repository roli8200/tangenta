#include "SceneSight.h"

#include "Matting.h"

#include <QCryptographicHash>
#include <QHash>
#include <QMutex>
#include <QMutexLocker>
#include <QPainter>

#include <algorithm>
#include <cmath>
#include <vector>

namespace vek::sight {

namespace {

constexpr int kSide = 768;

struct Plane {
    int w = 0, h = 0;
    std::vector<float> v;
    Plane(int width, int height, float fill = 0.f) : w(width), h(height), v(std::size_t(width) * height, fill) {}
    float at(int x, int y) const { return v[std::size_t(std::clamp(y, 0, h - 1)) * w + std::clamp(x, 0, w - 1)]; }
};

Plane fromGray(const QImage& img, int w, int h)
{
    const QImage g = img.convertToFormat(QImage::Format_Grayscale8).scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    Plane p(w, h);
    for (int y = 0; y < h; ++y) {
        const uchar* line = g.constScanLine(y);
        for (int x = 0; x < w; ++x)
            p.v[std::size_t(y) * w + x] = line[x] / 255.f;
    }
    return p;
}

QImage toGray(const Plane& p)
{
    QImage img(p.w, p.h, QImage::Format_Grayscale8);
    for (int y = 0; y < p.h; ++y) {
        uchar* line = img.scanLine(y);
        for (int x = 0; x < p.w; ++x)
            line[x] = uchar(std::clamp(int(std::lround(p.v[std::size_t(y) * p.w + x] * 255.f)), 0, 255));
    }
    return img;
}

// Kastenfilter dreimal ~ Gauss
void blur(Plane& p, double sigma)
{
    if (sigma < 0.5)
        return;
    const int r = std::max(1, int(std::lround(std::sqrt(12.0 * sigma * sigma / 3.0 + 1.0) / 2.0)));
    std::vector<float> tmp(p.v.size());
    for (int pass = 0; pass < 3; ++pass) {
        for (int y = 0; y < p.h; ++y) {
            double acc = 0;
            for (int x = -r; x <= r; ++x)
                acc += p.at(x, y);
            for (int x = 0; x < p.w; ++x) {
                tmp[std::size_t(y) * p.w + x] = float(acc / (2 * r + 1));
                acc += p.at(x + r + 1, y) - p.at(x - r, y);
            }
        }
        p.v.swap(tmp);
        for (int x = 0; x < p.w; ++x) {
            double acc = 0;
            for (int y = -r; y <= r; ++y)
                acc += p.at(x, y);
            for (int y = 0; y < p.h; ++y) {
                tmp[std::size_t(y) * p.w + x] = float(acc / (2 * r + 1));
                acc += p.at(x, y + r + 1) - p.at(x, y - r);
            }
        }
        p.v.swap(tmp);
    }
}

float percentile(const Plane& p, double f)
{
    std::vector<float> s;
    s.reserve(p.v.size() / 4 + 1);
    for (std::size_t i = 0; i < p.v.size(); i += 4)
        s.push_back(p.v[i]);
    auto it = s.begin() + std::ptrdiff_t(std::clamp(f, 0.0, 1.0) * double(s.size() - 1));
    std::nth_element(s.begin(), it, s.end());
    return *it;
}

// Wo im Bild etwas geschieht: Kontrast zur Umgebung (Kanten, Fenster, Masten), weich gemacht
Plane activity(const Plane& gray)
{
    Plane soft = gray;
    blur(soft, 2.0);
    Plane a(gray.w, gray.h);
    for (std::size_t i = 0; i < a.v.size(); ++i)
        a.v[i] = std::abs(gray.v[i] - soft.v[i]);
    blur(a, 6.0);
    const float top = std::max(1e-4f, percentile(a, 0.95));
    for (float& v : a.v)
        v = std::clamp(v / top, 0.f, 1.f);
    return a;
}

// Ohne Tiefenmodell: oben ist meist ferner, Dunst (hell, wenig Kontrast) und Unschärfe sind fern
Plane guessNearness(const Plane& gray, const Plane& act)
{
    Plane n(gray.w, gray.h);
    Plane bright = gray;
    blur(bright, 12.0);
    for (int y = 0; y < n.h; ++y)
        for (int x = 0; x < n.w; ++x) {
            const std::size_t i = std::size_t(y) * n.w + x;
            const float low = float(y) / std::max(1, n.h - 1);
            const float haze = std::clamp((bright.v[i] - 0.55f) / 0.35f, 0.f, 1.f) * (1.f - act.v[i]);
            n.v[i] = std::clamp(0.55f * low + 0.35f * act.v[i] + 0.1f - 0.3f * haze, 0.f, 1.f);
        }
    blur(n, 10.0);
    return n;
}

QMutex& cacheMutex()
{
    static QMutex m;
    return m;
}

QHash<QByteArray, View>& cache()
{
    static QHash<QByteArray, View> c;
    return c;
}

// Schlüssel nach dem Inhalt: Vorschau (verkleinert) und volles Bild sehen dasselbe
QByteArray keyOf(const QImage& image, bool withSubject)
{
    const QImage thumb = image.convertToFormat(QImage::Format_RGB888).scaled(48, 32, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QCryptographicHash hash(QCryptographicHash::Md5);
    for (int y = 0; y < thumb.height(); ++y)
        hash.addData(QByteArrayView(reinterpret_cast<const char*>(thumb.constScanLine(y)), thumb.width() * 3));
    const double aspect = double(image.width()) / std::max(1, image.height());
    hash.addData(QByteArray::number(aspect, 'f', 3));
    hash.addData(withSubject ? "s" : "-");
    hash.addData(matting::depthModelReady() ? "d" : "-");
    return hash.result();
}

} // namespace

View look(const QImage& image, bool withSubject)
{
    if (image.isNull())
        return {};
    const QByteArray key = keyOf(image, withSubject);
    {
        QMutexLocker lock(&cacheMutex());
        if (const auto it = cache().constFind(key); it != cache().constEnd())
            return it.value();
    }
    const double k = std::min(1.0, double(kSide) / std::max(image.width(), image.height()));
    const int w = std::max(8, int(std::lround(image.width() * k))), h = std::max(8, int(std::lround(image.height() * k)));
    QImage small = image.convertToFormat(QImage::Format_ARGB32).scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    if (small.hasAlphaChannel()) { // durchsichtig = Papier
        QImage flat(small.size(), QImage::Format_RGB32);
        flat.fill(Qt::white);
        QPainter(&flat).drawImage(0, 0, small);
        small = flat;
    }
    const Plane gray = fromGray(small, w, h);
    const Plane act = activity(gray);
    View view;
    Plane near(w, h);
    if (matting::depthModelReady()) {
        const QImage depth = matting::depthMap(small, matting::depthModel());
        if (!depth.isNull()) {
            near = fromGray(depth, w, h);
            view.depthFromModel = true;
        }
    }
    if (!view.depthFromModel)
        near = guessNearness(gray, act);
    Plane subject(w, h);
    // Motivmodell (9 s) nur bei richtigen Bildern; kleine Bilder (Symbole, Tests) sieht das Tiefenmodell allein
    if (withSubject && std::max(image.width(), image.height()) >= 400 && matting::modelPresent(matting::defaultModel())
        && matting::runtimeAvailable()) {
        const QImage mask = matting::subjectMask(small, matting::defaultModel());
        if (!mask.isNull()) {
            subject = fromGray(mask, w, h);
            // ein Motiv, das das halbe Bild füllt, ist keins (Freistellen hat dann den Vordergrund erwischt)
            double sum = 0;
            for (float v : subject.v)
                sum += v;
            if (sum / subject.v.size() < 0.45) {
                blur(subject, 3.0);
                view.subjectFromModel = true;
            } else {
                std::fill(subject.v.begin(), subject.v.end(), 0.f);
            }
        }
    }
    // Wichtigkeit: vorne und Motiv ausführen, fern andeuten; wo nichts geschieht (Himmel, Wasserfläche) zählt es weniger
    Plane imp(w, h);
    for (std::size_t i = 0; i < imp.v.size(); ++i) {
        const float n = near.v[i];
        imp.v[i] = std::clamp(0.12f + 0.62f * n * n + 0.45f * subject.v[i] * (0.55f + 0.45f * n) + 0.25f * act.v[i] * (0.4f + 0.6f * n),
                              0.f, 1.f);
    }
    blur(imp, 4.0);
    const float top = std::max(0.2f, percentile(imp, 0.97));
    for (float& v : imp.v)
        v = std::clamp(v / top, 0.f, 1.f);
    view.nearness = toGray(near);
    view.subject = view.subjectFromModel ? toGray(subject) : QImage();
    view.importance = toGray(imp);
    QMutexLocker lock(&cacheMutex());
    if (cache().size() > 12)
        cache().clear();
    cache().insert(key, view);
    return view;
}

void forget()
{
    QMutexLocker lock(&cacheMutex());
    cache().clear();
}

} // namespace vek::sight
