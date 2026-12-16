#include "PageFormats.h"

#include "Language.h"

#include <QCoreApplication>
#include <QLocale>

#include <cmath>

namespace vek::pageformat {

namespace {

QString tr(const char* text)
{
    return QCoreApplication::translate("vek::pageformat", text);
}

Format paper(const char* id, const QString& name, double w, double h)
{
    return Format{QString::fromLatin1(id), name, QSizeF(w, h), {}, 0.0};
}

Format screen(const char* id, const QString& name, int w, int h)
{
    const double mm = 25.4 / kScreenDpi;
    return Format{QString::fromLatin1(id), name, QSizeF(w * mm, h * mm), QSize(w, h), kScreenDpi};
}

bool same(const QSizeF& a, const QSizeF& b)
{
    return std::abs(a.width() - b.width()) < 0.05 && std::abs(a.height() - b.height()) < 0.05;
}

} // namespace

QList<Format> formats()
{
    return {
        paper("a0", QStringLiteral("A0"), 841, 1189),
        paper("a1", QStringLiteral("A1"), 594, 841),
        paper("a2", QStringLiteral("A2"), 420, 594),
        paper("a3", QStringLiteral("A3"), 297, 420),
        paper("a4", QStringLiteral("A4"), 210, 297),
        paper("a5", QStringLiteral("A5"), 148, 210),
        paper("a6", QStringLiteral("A6"), 105, 148),
        paper("letter", tr("Letter"), 215.9, 279.4),
        paper("legal", tr("Legal"), 215.9, 355.6),
        paper("business-card", tr("Visitenkarte"), 85, 55),
        screen("instagram-post", tr("Instagram-Beitrag"), 1080, 1350),
        screen("instagram-square", tr("Instagram quadratisch"), 1080, 1080),
        screen("instagram-story", tr("Instagram-Story"), 1080, 1920),
        screen("facebook-post", tr("Facebook-Beitrag"), 1200, 630),
        screen("youtube-thumbnail", tr("YouTube-Vorschaubild"), 1280, 720),
        screen("presentation", tr("Präsentation 16:9"), 1920, 1080),
    };
}

std::optional<Format> match(const QSizeF& mm)
{
    for (const Format& f : formats())
        if (same(f.mm, mm) || (!f.screen() && same(f.mm.transposed(), mm)))
            return f;
    return std::nullopt;
}

QString orientationName(const QSizeF& mm)
{
    if (std::abs(mm.width() - mm.height()) < 0.05)
        return tr("Quadratisch");
    return mm.width() > mm.height() ? tr("Querformat") : tr("Hochformat");
}

QString number(double value)
{
    const double rounded = std::round(value * 10.0) / 10.0;
    const QLocale locale = uiLocale(); // 297,5 auf Deutsch; 1189, nicht 1'189
    if (std::abs(rounded - std::round(rounded)) < 1e-9)
        return locale.toString(qlonglong(std::llround(rounded)));
    return locale.toString(rounded, 'f', 1);
}

QString sizeText(const QSizeF& mm, bool pixels)
{
    if (pixels) {
        const double px = kScreenDpi / 25.4;
        return tr("%1 × %2 px").arg(std::lround(mm.width() * px)).arg(std::lround(mm.height() * px));
    }
    return tr("%1 × %2 mm").arg(number(mm.width()), number(mm.height()));
}

QString name(const QSizeF& mm)
{
    if (const std::optional<Format> f = match(mm))
        return f->screen() ? f->name : tr("%1 %2").arg(f->name, orientationName(mm));
    return sizeText(mm, false);
}

QString describe(const QSizeF& mm)
{
    if (const std::optional<Format> f = match(mm)) {
        if (f->screen())
            return tr("%1 · %2").arg(f->name, sizeText(mm, true));
        return tr("%1 %2 · %3").arg(f->name, orientationName(mm), sizeText(mm, false));
    }
    return tr("Eigene Grösse · %1").arg(sizeText(mm, false));
}

double exportDpi(const QSizeF& mm, double fallback)
{
    if (const std::optional<Format> f = match(mm); f && f->screen())
        return f->dpi;
    return fallback;
}

} // namespace vek::pageformat
