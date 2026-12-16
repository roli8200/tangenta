// Seiten einer Vorlage: Zahl, Vorschaubild je Seite, ähnliche Vorlagen (ROKA 15.12.2026)
#include "TemplatePages.h"

#include "Canvas.h"
#include "DocumentIO.h"
#include "Editor.h"
#include "TemplateSearch.h"

#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QHash>
#include <QStandardPaths>

#include <algorithm>
#include <cmath>
#include <memory>

namespace vek::templates {

namespace {

QString stamp(const QString& path)
{
    const QFileInfo info(path);
    return info.absoluteFilePath() + QLatin1Char('|') + QString::number(info.lastModified().toMSecsSinceEpoch());
}

// Die zuletzt geöffnete Vorlage bleibt geladen: beim Durchblättern kommen ihre Seiten nacheinander. Nur das Dokument (die
// Zeichenfläche entsteht je Bild neu: ein Fenster darf das Programmende nicht überleben)
struct Loaded {
    QString key;
    std::unique_ptr<Editor> editor;
};

Loaded& loaded()
{
    static Loaded* l = new Loaded; // bewusst nie freigegeben (Programmende)
    return *l;
}

Editor* editorFor(const QString& path)
{
    Loaded& l = loaded();
    const QString key = stamp(path);
    if (l.key == key && l.editor)
        return l.editor.get();
    l.editor.reset();
    l.key.clear();
    std::unique_ptr<Document> doc = io::load(path);
    if (!doc)
        return nullptr;
    l.editor = std::make_unique<Editor>();
    l.editor->setDocument(std::move(doc), path);
    l.key = key;
    return l.editor.get();
}

} // namespace

int pageCount(const QString& path)
{
    static QHash<QString, int> counts;
    const QString key = stamp(path);
    if (const auto it = counts.constFind(key); it != counts.constEnd())
        return *it;
    const int n = int(io::pageSizes(path).size());
    counts.insert(key, n);
    return n;
}

QImage pagePreview(const TemplateInfo& t, int page, int maxSide)
{
    if (page <= 0)
        return preview(t, maxSide);
    static QHash<QString, QImage> memory; // die zuletzt gebrauchten (klein gehalten)
    const QString key = QString::fromLatin1(QCryptographicHash::hash((stamp(t.path) + QStringLiteral("|p%1").arg(page)).toUtf8(),
                                                                     QCryptographicHash::Sha1).toHex());
    const QString memoryKey = key + QString::number(maxSide);
    if (const auto it = memory.constFind(memoryKey); it != memory.constEnd())
        return *it;
    const QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/template-previews");
    const QString cached = cacheDir + QLatin1Char('/') + key + QStringLiteral(".png");
    QImage img;
    if (!img.load(cached)) {
        Editor* editor = editorFor(t.path);
        if (!editor || page >= editor->document().pageCount())
            return {};
        Canvas canvas(*editor);
        img = QImage::fromData(renderThumbnail(canvas, page, std::max(maxSide, 480)), "PNG");
        if (img.isNull())
            return {};
        QDir().mkpath(cacheDir);
        img.save(cached);
    }
    img = img.scaled(maxSide, maxSide, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if (memory.size() > 200)
        memory.clear();
    memory.insert(memoryKey, img);
    return img;
}

QList<TemplateInfo> similar(const TemplateInfo& t, const QList<TemplateInfo>& all, int count)
{
    const ColorBucket color = cachedColor(t.path);
    // Seitenverhältnis je Datei nur einmal lesen (die Detailansicht fragt bei jeder Vorlage alle anderen ab)
    static QHash<QString, double> ratios;
    auto ratio = [](const QString& path) {
        const QString key = stamp(path);
        if (const auto it = ratios.constFind(key); it != ratios.constEnd())
            return *it;
        const QSizeF s = io::firstPageSize(path);
        const double v = s.isEmpty() ? 0.0 : s.width() / s.height();
        ratios.insert(key, v);
        return v;
    };
    const double r = ratio(t.path);
    QList<std::pair<int, int>> scored; // Punkte, Index
    for (int i = 0; i < all.size(); ++i) {
        const TemplateInfo& o = all[i];
        if (o.path == t.path)
            continue;
        int score = 0;
        if (o.category == t.category)
            score += 4;
        if (color != ColorBucket::Unknown && cachedColor(o.path) == color)
            score += 2;
        if (r > 0) {
            const double ro = ratio(o.path);
            if (ro > 0 && std::abs(ro - r) / r < 0.02)
                score += 1;
        }
        if (score > 0)
            scored.append({score, i});
    }
    std::stable_sort(scored.begin(), scored.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    QList<TemplateInfo> out;
    for (const auto& [score, i] : std::as_const(scored)) {
        if (out.size() >= count)
            break;
        out << all[i];
    }
    return out;
}

} // namespace vek::templates
