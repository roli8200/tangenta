// «Einfach» › Elemente › Symbole: Tabler Icons (MIT-Lizenz, github.com/tabler/tabler-icons) aus einer Textdatei
// (tools/tabler-icons.py) und eigene Stichwörter in sieben Sprachen (resources/elements/icon-keywords.txt)
#include "SimpleElements.h"
#include "ResourcePacks.h"
#include "StartupTrace.h"

#include "CurveObject.h"
#include "GroupObject.h"
#include "Language.h"
#include "PathOps.h"
#include "SvgImport.h"

#include <QFile>
#include <QHash>
#include <QLocale>
#include <QRegularExpression>

#include <algorithm>

namespace vek::simple::icons {

namespace {

// Spalten der Stichwortdatei nach der Kennung: de en fr it es pt zh
constexpr int kLanguages = 7;

struct Library {
    QList<Icon> icons;
    QHash<QString, int> index;
    QString version;
    QHash<QString, QStringList> words;      // Symbol → Wörter je Sprache (Spalte)
    QHash<QString, QStringList> categories; // Kategorie (englisch) → Wörter je Sprache
    QHash<QString, int> rank;               // Reihenfolge in der Stichwortdatei
    QHash<int, QPainterPath> paths;         // Zwischenspeicher: index * 4 + (gefüllt ? 2 : 0) + (Fläche ? 1 : 0)
};

int uiColumn()
{
    switch (uiLocale().language()) {
    case QLocale::German: return 0;
    case QLocale::French: return 2;
    case QLocale::Italian: return 3;
    case QLocale::Spanish: return 4;
    case QLocale::Portuguese: return 5;
    case QLocale::Chinese: return 6;
    default: return 1;
    }
}

Library load()
{
    startuptrace::Scope startupTrace("Tabler-Symbole laden");
    Library lib;
    resourcepacks::ensure(QStringLiteral("data/elements.rcc")); // erst beim Öffnen des Registers
    QFile data(QStringLiteral(":/elements/tabler-icons.tsv"));
    if (data.open(QIODevice::ReadOnly)) {
        const QByteArray all = data.readAll();
        static const QRegularExpression version(QStringLiteral("Tabler Icons ([0-9.]+)"));
        int start = 0;
        while (start < all.size()) {
            int end = all.indexOf('\n', start);
            if (end < 0)
                end = int(all.size());
            const QByteArray line = all.mid(start, end - start);
            start = end + 1;
            if (line.isEmpty())
                continue;
            if (line.startsWith('#')) {
                if (lib.version.isEmpty())
                    if (const auto m = version.match(QString::fromUtf8(line)); m.hasMatch())
                        lib.version = m.captured(1);
                continue;
            }
            const QList<QByteArray> f = line.split('\t');
            if (f.size() < 6)
                continue;
            Icon ic;
            ic.name = QString::fromUtf8(f[0]);
            ic.category = QString::fromUtf8(f[1]);
            ic.tags = QString::fromUtf8(f[2]);
            ic.stroke = QString::fromLatin1(f[3]);
            ic.fill = QString::fromLatin1(f[4]);
            ic.filled = QString::fromLatin1(f[5]);
            lib.index.insert(ic.name, int(lib.icons.size()));
            lib.icons << ic;
        }
    }
    QFile keywords(QStringLiteral(":/elements/icon-keywords.txt"));
    if (keywords.open(QIODevice::ReadOnly | QIODevice::Text)) {
        int order = 0;
        while (!keywords.atEnd()) {
            const QString line = QString::fromUtf8(keywords.readLine()).trimmed();
            if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
                continue;
            QStringList cols = line.split(QLatin1Char('|'));
            if (cols.size() < 1 + kLanguages)
                continue;
            for (QString& c : cols)
                c = c.trimmed();
            const QString key = cols.takeFirst();
            if (key.startsWith(QLatin1Char('@'))) {
                lib.categories.insert(key.mid(1), cols);
            } else {
                lib.words.insert(key, cols);
                lib.rank.insert(key, order++);
            }
        }
    }
    return lib;
}

Library& lib()
{
    static Library l = load();
    return l;
}

QString firstWord(const QString& column)
{
    return column.section(QLatin1Char(','), 0, 0).trimmed();
}

QPainterPath parse(const QString& joined)
{
    QPainterPath out;
    for (const QString& d : joined.split(QLatin1Char('|'), Qt::SkipEmptyParts))
        out.addPath(svg::parsePathData(d));
    return out;
}

} // namespace

const QList<Icon>& all()
{
    return lib().icons;
}

int indexOf(const QString& name)
{
    return lib().index.value(name, -1);
}

QString version()
{
    return lib().version;
}

QString displayName(int index)
{
    if (index < 0 || index >= all().size())
        return {};
    const QString& name = all()[index].name;
    const QStringList cols = lib().words.value(name);
    QString out = cols.isEmpty() ? QString() : firstWord(cols.value(uiColumn()));
    if (out.isEmpty())
        out = QString(name).replace(QLatin1Char('-'), QLatin1Char(' '));
    if (!out.isEmpty())
        out[0] = out[0].toUpper();
    return out;
}

QString keywords(int index)
{
    if (index < 0 || index >= all().size())
        return {};
    const Icon& ic = all()[index];
    QStringList out{QString(ic.name).replace(QLatin1Char('-'), QLatin1Char(' ')), QString(ic.tags).replace(QLatin1Char(','), QLatin1Char(' '))};
    for (const QString& c : lib().words.value(ic.name))
        out << QString(c).replace(QLatin1Char(','), QLatin1Char(' '));
    // Abwandlungen («heart-plus», «arrow-right-circle») erben die Wörter des Grundsymbols der Stichwortdatei: «Herz»
    // findet alle Herzen
    if (!lib().words.contains(ic.name)) {
        QString base = ic.name;
        while (base.contains(QLatin1Char('-'))) {
            base = base.left(base.lastIndexOf(QLatin1Char('-')));
            if (const auto it = lib().words.constFind(base); it != lib().words.constEnd()) {
                for (const QString& c : *it)
                    out << QString(c).replace(QLatin1Char(','), QLatin1Char(' '));
                break;
            }
        }
    }
    return out.join(QLatin1Char(' '));
}

QString categoryKeywords(const QString& category)
{
    QStringList out{category};
    for (const QString& c : lib().categories.value(category))
        out << QString(c).replace(QLatin1Char(','), QLatin1Char(' '));
    return out.join(QLatin1Char(' '));
}

QString categoryName(const QString& category)
{
    const QStringList cols = lib().categories.value(category);
    const QString name = cols.isEmpty() ? QString() : firstWord(cols.value(uiColumn()));
    return name.isEmpty() ? category : name;
}

int rank(int index)
{
    if (index < 0 || index >= all().size())
        return 1 << 20;
    return lib().rank.value(all()[index].name, 1000 + index);
}

QPainterPath strokePath(int index, bool filled)
{
    if (index < 0 || index >= all().size() || filled)
        return {};
    Library& l = lib();
    const int key = index * 4;
    if (auto it = l.paths.constFind(key); it != l.paths.constEnd())
        return *it;
    const QPainterPath p = parse(all()[index].stroke);
    l.paths.insert(key, p);
    return p;
}

QPainterPath fillPath(int index, bool filled)
{
    if (index < 0 || index >= all().size())
        return {};
    Library& l = lib();
    const int key = index * 4 + (filled ? 2 : 0) + 1;
    if (auto it = l.paths.constFind(key); it != l.paths.constEnd())
        return *it;
    QPainterPath p = parse(filled ? all()[index].filled : all()[index].fill);
    p.setFillRule(Qt::WindingFill); // SVG: nonzero
    l.paths.insert(key, p);
    return p;
}

std::unique_ptr<DrawObject> make(int index, bool filled, double size, const Color& color)
{
    if (index < 0 || index >= all().size())
        return {};
    const double s = size / 24.0;
    const QTransform scale = QTransform::fromScale(s, s);
    // Kontur wie im Original: 2 von 24 Einheiten, runde Enden und Ecken, wächst mit dem Objekt
    Style line;
    line.fill = Fill::none();
    line.stroke = color;
    line.strokeWidth = 2.0 * s;
    line.cap = Style::Cap::Round;
    line.join = Style::Join::Round;
    line.scaleWithObject = true;
    std::vector<std::unique_ptr<DrawObject>> parts;
    if (const QPainterPath stroke = strokePath(index, filled); !stroke.isEmpty()) {
        std::unique_ptr<CurveObject> c = CurveObject::fromPath(scale.map(stroke));
        c->setStyle(line);
        parts.push_back(std::move(c));
    }
    if (QPainterPath area = fillPath(index, filled); !area.isEmpty()) {
        // Kurven füllen gerade-ungerade: Überschneidungen der Nonzero-Fläche zusammenführen
        QPainterPath mapped = scale.map(area);
        mapped.setFillRule(Qt::WindingFill);
        std::unique_ptr<CurveObject> c = CurveObject::fromPath(pathops::withoutOverlaps(mapped, std::max(0.005, s * 0.01)));
        Style st = line;
        st.fill = Fill::solid(color);
        if (filled)
            st.stroke.reset(); // gefüllte Fassung: nur Fläche
        c->setStyle(st);
        parts.push_back(std::move(c));
    }
    if (parts.empty())
        return {};
    // Immer als Gruppe mit Hauptfarbe: eine neue Füllfarbe aus der Kontextleiste färbt Linien und Flächen um, ohne die
    // offenen Linien eines Umriss-Symbols zu füllen (GroupObject::accent)
    auto group = std::make_unique<GroupObject>();
    group->setName(displayName(index));
    group->setAccent(color);
    for (std::unique_ptr<DrawObject>& p : parts) {
        p->setName(displayName(index));
        attachDetachedChild(*group, std::move(p));
    }
    return group;
}

} // namespace vek::simple::icons
