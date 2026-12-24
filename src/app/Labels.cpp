#include "Labels.h"
#include "TrFallback.h"

#include "Options.h"

#include <QCoreApplication>
#include <QFile>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSettings>
#include <QVariantMap>

#include <cmath>

namespace vek {

namespace {

QString tr(const char* text) { return translateIn({"vek::LabelStock", "vek"}, text); }

// Bogengrössen mit Namen (mm); Reihenfolge wie in den Daten («s»)
QSizeF namedSheet(const QString& key)
{
    if (key == QLatin1String("A4"))
        return {210, 297};
    if (key == QLatin1String("Letter"))
        return {215.9, 279.4};
    if (key == QLatin1String("A5"))
        return {148, 210};
    if (key == QLatin1String("A6"))
        return {105, 148};
    if (key == QLatin1String("A3"))
        return {297, 420};
    return {};
}

// Die 15 Bögen früherer Fassungen: nur zum Wiederfinden gespeicherter Dokumentnamen (alle A4)
QList<LabelStock> legacyStocks()
{
    auto make = [](const char* maker, const char* name, double w, double h, int cols, int rows, double left, double top,
                   double hGap, double vGap) {
        LabelStock s;
        s.maker = QString::fromUtf8(maker);
        s.name = QString::fromUtf8(name);
        s.label = QSizeF(w, h);
        s.columns = cols;
        s.rows = rows;
        s.left = left;
        s.top = top;
        s.hGap = hGap;
        s.vGap = vGap;
        return s;
    };
    return {
        make("Avery Zweckform", "3474 (70 × 37)", 70, 37, 3, 8, 0, 0.5, 0, 0),
        make("Avery Zweckform", "3475 (70 × 36)", 70, 36, 3, 8, 0, 4.5, 0, 0),
        make("Avery Zweckform", "3422 (70 × 35)", 70, 35, 3, 8, 0, 8.5, 0, 0),
        make("Avery Zweckform", "3652 (70 × 42,3)", 70, 42.3, 3, 7, 0, 0.45, 0, 0),
        make("Avery Zweckform", "3659 (97 × 42,3)", 97, 42.3, 2, 7, 8, 0.45, 0, 0),
        make("Avery Zweckform", "3425 (105 × 57)", 105, 57, 2, 5, 0, 6, 0, 0),
        make("Avery Zweckform", "3483 (105 × 148)", 105, 148, 2, 2, 0, 0.5, 0, 0),
        make("Avery Zweckform", "L7159 (63,5 × 33,9)", 63.5, 33.9, 3, 8, 7.2, 12.9, 2.5, 0),
        make("Avery Zweckform", "L7160 (63,5 × 38,1)", 63.5, 38.1, 3, 7, 7.2, 15.1, 2.5, 0),
        make("Avery Zweckform", "L7163 (99,1 × 38,1)", 99.1, 38.1, 2, 7, 4.7, 15.1, 2.5, 0),
        make("Avery Zweckform", "L7165 (99,1 × 67,7)", 99.1, 67.7, 2, 4, 4.7, 13.1, 2.5, 0),
        make("Avery Zweckform", "L7173 (99,1 × 57)", 99.1, 57, 2, 5, 4.7, 6, 2.5, 0),
        make("Avery Zweckform", "L7651 (38,1 × 21,2)", 38.1, 21.2, 5, 13, 4.7, 10.7, 2.5, 0),
        make("Herma", "4360 (70 × 36)", 70, 36, 3, 8, 0, 4.5, 0, 0),
        make("Herma", "4453 (105 × 48)", 105, 48, 2, 6, 0, 4.5, 0, 0),
    };
}

QList<LabelStock> loadCatalog()
{
    QList<LabelStock> result;
    QFile file(QStringLiteral(":/labels/labels.json"));
    if (!file.open(QIODevice::ReadOnly))
        return result;
    const QJsonArray items = QJsonDocument::fromJson(file.readAll()).object().value(QLatin1String("labels")).toArray();
    QHash<QString, int> used;
    for (const QJsonValue& value : items) {
        const QJsonObject e = value.toObject();
        const QString sheetKey = e.value(QLatin1String("s")).isString() ? e.value(QLatin1String("s")).toString() : QString();
        QSizeF sheet = namedSheet(sheetKey);
        const QJsonArray sheetArray = e.value(QLatin1String("s")).toArray();
        if (sheetArray.size() == 2)
            sheet = QSizeF(sheetArray[0].toDouble(), sheetArray[1].toDouble());
        LabelStock proto;
        proto.maker = e.value(QLatin1String("m")).toString();
        proto.description = e.value(QLatin1String("d")).toString();
        proto.categories = e.value(QLatin1String("c")).toString();
        proto.label = QSizeF(e.value(QLatin1String("w")).toDouble(), e.value(QLatin1String("h")).toDouble());
        if (sheetKey == QLatin1String("roll"))
            sheet = proto.label; // Rolle mit fester Etikettengrösse: Bogen = Etikett
        proto.sheet = sheet;
        const QString f = e.value(QLatin1String("f")).toString();
        proto.shape = f == QLatin1String("o") ? LabelShape::Round
            : f == QLatin1String("e")         ? LabelShape::Ellipse
            : f == QLatin1String("d")         ? LabelShape::Disc
                                              : LabelShape::Rectangle;
        proto.corner = e.value(QLatin1String("rc")).toDouble();
        proto.outer = e.value(QLatin1String("ra")).toDouble();
        proto.hole = e.value(QLatin1String("ho")).toDouble();
        const QJsonArray grids = e.value(QLatin1String("g")).toArray();
        if (grids.isEmpty() || proto.label.isEmpty() || sheet.isEmpty())
            continue;
        for (int g = 0; g < grids.size(); ++g) {
            const QJsonArray a = grids[g].toArray();
            const int nx = a.at(0).toInt(), ny = a.at(1).toInt();
            const double x0 = a.at(2).toDouble(), y0 = a.at(3).toDouble(), dx = a.at(4).toDouble(), dy = a.at(5).toDouble();
            if (g == 0) {
                proto.columns = std::max(1, nx);
                proto.rows = std::max(1, ny);
                proto.left = x0;
                proto.top = y0;
                proto.hGap = nx > 1 ? std::max(0.0, dx - proto.label.width()) : 0.0;
                proto.vGap = ny > 1 ? std::max(0.0, dy - proto.label.height()) : 0.0;
            } else {
                for (int j = 0; j < ny; ++j)
                    for (int i = 0; i < nx; ++i)
                        proto.extra.append(QPointF(x0 + i * dx, y0 + j * dy));
            }
        }
        const QString size = labelNumber(proto.label.width(), 1) + QStringLiteral(" × ") + labelNumber(proto.label.height(), 1);
        for (const QJsonValue& part : e.value(QLatin1String("p")).toArray()) {
            LabelStock s = proto;
            s.name = part.toString() + QStringLiteral(" (") + size + QLatin1Char(')');
            // Gleiche Nummer derselben Marke mit anderer Geometrie: durchzählen, damit der Dokumentname eindeutig bleibt
            const int n = ++used[s.fullName()];
            if (n > 1)
                s.name += QStringLiteral(" #") + QString::number(n);
            result.append(s);
        }
    }
    return result;
}

QString normalized(QString text)
{
    text = text.toLower();
    text.replace(QStringLiteral("ä"), QStringLiteral("ae")).replace(QStringLiteral("ö"), QStringLiteral("oe")).replace(QStringLiteral("ü"), QStringLiteral("ue"));
    return text;
}

QString categoryWords(const QString& codes)
{
    static const QHash<QString, QString> words = {
        {QStringLiteral("ro"), QStringLiteral("rund round")},
        {QStringLiteral("el"), QStringLiteral("oval elliptisch elliptical")},
        {QStringLiteral("sq"), QStringLiteral("quadratisch square")},
        {QStringLiteral("re"), QStringLiteral("rechteckig rectangular")},
        {QStringLiteral("bc"), QStringLiteral("visitenkarte business card")},
        {QStringLiteral("ca"), QStringLiteral("karte card")},
        {QStringLiteral("nb"), QStringLiteral("namensschild name badge")},
        {QStringLiteral("me"), QStringLiteral("cd dvd medien media")},
        {QStringLiteral("ma"), QStringLiteral("versand post adresse mail shipping")},
        {QStringLiteral("fo"), QStringLiteral("faltkarte foldable")},
        {QStringLiteral("ph"), QStringLiteral("foto photo")},
        {QStringLiteral("fi"), QStringLiteral("ablage ordner filing")},
    };
    QStringList out;
    for (const QString& c : codes.split(QLatin1Char(' '), Qt::SkipEmptyParts))
        out << words.value(c);
    return out.join(QLatin1Char(' '));
}

QString customKey() { return QStringLiteral("labels/custom"); }

QJsonObject toJson(const LabelStock& s)
{
    QJsonObject o;
    o[QLatin1String("name")] = s.name;
    o[QLatin1String("sw")] = s.sheet.width();
    o[QLatin1String("sh")] = s.sheet.height();
    o[QLatin1String("w")] = s.label.width();
    o[QLatin1String("h")] = s.label.height();
    o[QLatin1String("cols")] = s.columns;
    o[QLatin1String("rows")] = s.rows;
    o[QLatin1String("left")] = s.left;
    o[QLatin1String("top")] = s.top;
    o[QLatin1String("hgap")] = s.hGap;
    o[QLatin1String("vgap")] = s.vGap;
    o[QLatin1String("shape")] = int(s.shape);
    o[QLatin1String("corner")] = s.corner;
    o[QLatin1String("outer")] = s.outer;
    o[QLatin1String("hole")] = s.hole;
    QJsonArray extra;
    for (const QPointF& p : s.extra)
        extra.append(QJsonArray{p.x(), p.y()});
    o[QLatin1String("extra")] = extra;
    return o;
}

LabelStock fromJson(const QJsonObject& o)
{
    LabelStock s;
    s.custom = true;
    s.maker = customLabelMaker();
    s.name = o.value(QLatin1String("name")).toString();
    s.sheet = QSizeF(o.value(QLatin1String("sw")).toDouble(210), o.value(QLatin1String("sh")).toDouble(297));
    s.label = QSizeF(o.value(QLatin1String("w")).toDouble(), o.value(QLatin1String("h")).toDouble());
    s.columns = std::max(1, o.value(QLatin1String("cols")).toInt(1));
    s.rows = std::max(1, o.value(QLatin1String("rows")).toInt(1));
    s.left = o.value(QLatin1String("left")).toDouble();
    s.top = o.value(QLatin1String("top")).toDouble();
    s.hGap = o.value(QLatin1String("hgap")).toDouble();
    s.vGap = o.value(QLatin1String("vgap")).toDouble();
    s.shape = LabelShape(std::clamp(o.value(QLatin1String("shape")).toInt(), 0, 3));
    s.corner = o.value(QLatin1String("corner")).toDouble();
    s.outer = o.value(QLatin1String("outer")).toDouble();
    s.hole = o.value(QLatin1String("hole")).toDouble();
    for (const QJsonValue& v : o.value(QLatin1String("extra")).toArray())
        s.extra.append(QPointF(v.toArray().at(0).toDouble(), v.toArray().at(1).toDouble()));
    s.description = tr("Eigenes Etikett");
    return s;
}

QString extraToText(const QList<QPointF>& extra)
{
    QStringList parts;
    for (const QPointF& p : extra)
        parts << QString::number(p.x(), 'f', 3) + QLatin1Char(',') + QString::number(p.y(), 'f', 3);
    return parts.join(QLatin1Char(';'));
}

QList<QPointF> extraFromText(const QString& text)
{
    QList<QPointF> out;
    for (const QString& part : text.split(QLatin1Char(';'), Qt::SkipEmptyParts)) {
        const QStringList xy = part.split(QLatin1Char(','));
        if (xy.size() == 2)
            out.append(QPointF(xy[0].toDouble(), xy[1].toDouble()));
    }
    return out;
}

} // namespace

QString labelNumber(double value, int decimals)
{
    QString s = QString::number(value, 'f', decimals);
    if (s.contains(QLatin1Char('.'))) {
        while (s.endsWith(QLatin1Char('0')))
            s.chop(1);
        if (s.endsWith(QLatin1Char('.')))
            s.chop(1);
    }
    return s.replace(QLatin1Char('.'), QLatin1Char(','));
}

QPainterPath LabelStock::outline() const
{
    QPainterPath path;
    const QRectF box(QPointF(0, 0), label);
    switch (shape) {
    case LabelShape::Rectangle:
        if (corner > 0.01)
            path.addRoundedRect(box, std::min(corner, std::min(box.width(), box.height()) / 2), std::min(corner, std::min(box.width(), box.height()) / 2));
        else
            path.addRect(box);
        break;
    case LabelShape::Round:
    case LabelShape::Ellipse:
        path.addEllipse(box);
        break;
    case LabelShape::Disc: {
        const double r = outer > 0 ? outer : std::min(box.width(), box.height()) / 2;
        QPainterPath disc;
        disc.addEllipse(box.center(), r, r);
        QPainterPath clip;
        clip.addRect(box);
        path = disc.intersected(clip);
        if (hole > 0) {
            QPainterPath h;
            h.addEllipse(box.center(), hole, hole);
            path = path.subtracted(h);
        }
        break;
    }
    }
    return path;
}

QString LabelStock::sheetText() const
{
    auto close = [&](const QSizeF& s) { return std::abs(s.width() - sheet.width()) < 0.6 && std::abs(s.height() - sheet.height()) < 0.6; };
    if (close({210, 297}))
        return QStringLiteral("A4");
    if (close({215.9, 279.4}))
        return QStringLiteral("Letter");
    if (close({148, 210}))
        return QStringLiteral("A5");
    if (close({105, 148}))
        return QStringLiteral("A6");
    if (close({297, 420}))
        return QStringLiteral("A3");
    if (close({215.9, 355.6}))
        return QStringLiteral("Legal");
    return labelNumber(sheet.width(), 1) + QStringLiteral(" × ") + labelNumber(sheet.height(), 1) + QStringLiteral(" mm");
}

QString LabelStock::summary() const
{
    QString text = labelNumber(label.width()) + QStringLiteral(" × ") + labelNumber(label.height()) + QStringLiteral(" mm");
    if (shape == LabelShape::Round || shape == LabelShape::Disc)
        text = tr("Durchmesser %1 mm").arg(labelNumber(shape == LabelShape::Disc && outer > 0 ? outer * 2 : label.width()));
    text += QStringLiteral(" · ");
    if (extra.isEmpty() && perSheet() > 1)
        text += QStringLiteral("%1 × %2 = ").arg(columns).arg(rows);
    text += tr("%1 je Bogen").arg(perSheet());
    return text + QStringLiteral(" · ") + sheetText();
}

QString LabelStock::treeText() const
{
    const QString id = name.section(QLatin1String(" ("), 0, 0);
    return id + QStringLiteral(" – ") + labelNumber(label.width(), 1) + QStringLiteral(" × ") + labelNumber(label.height(), 1)
        + tr(" mm, %1 je Bogen").arg(perSheet());
}

QString LabelStock::problem() const
{
    if (label.width() <= 0.1 || label.height() <= 0.1)
        return tr("Das Etikett braucht eine Breite und eine Höhe.");
    const double tol = 0.6; // Druckerränder: bis 0,6 mm über den Rand sind in den Vorlagen üblich
    for (int i = 0; i < perSheet(); ++i) {
        const QRectF r = labelRect(i);
        if (r.left() < -tol || r.top() < -tol || r.right() > sheet.width() + tol || r.bottom() > sheet.height() + tol)
            return tr("Die Etiketten passen nicht auf den Bogen: Etikett %1 ragt über den Rand.").arg(i + 1);
    }
    if (hGap < -0.05 || vGap < -0.05)
        return tr("Die Abstände dürfen nicht negativ sein.");
    return {};
}

bool LabelStock::sameGeometry(const LabelStock& o) const
{
    auto eq = [](double a, double b) { return std::abs(a - b) < 0.011; };
    return eq(sheet.width(), o.sheet.width()) && eq(sheet.height(), o.sheet.height()) && eq(label.width(), o.label.width())
        && eq(label.height(), o.label.height()) && columns == o.columns && rows == o.rows && eq(left, o.left) && eq(top, o.top)
        && eq(hGap, o.hGap) && eq(vGap, o.vGap) && shape == o.shape && eq(corner, o.corner) && eq(outer, o.outer) && eq(hole, o.hole)
        && extra == o.extra;
}

const QList<LabelStock>& labelStocks()
{
    static const QList<LabelStock> catalog = loadCatalog();
    return catalog;
}

QString customLabelMaker() { return tr("Eigene Etiketten"); }

std::optional<LabelStock> findLabelStock(const QString& fullName)
{
    if (fullName.isEmpty())
        return std::nullopt;
    static const QHash<QString, int> index = [] {
        QHash<QString, int> h;
        const QList<LabelStock>& all = labelStocks();
        for (int i = 0; i < all.size(); ++i)
            h.insert(all[i].fullName(), i);
        return h;
    }();
    if (index.contains(fullName))
        return labelStocks()[index.value(fullName)];
    for (const LabelStock& s : customLabelStocks())
        if (s.fullName() == fullName)
            return s;
    for (const LabelStock& s : legacyStocks())
        if (s.fullName() == fullName)
            return s;
    return std::nullopt;
}

QList<LabelStock> customLabelStocks()
{
    QList<LabelStock> out;
    QSettings settings;
    const QJsonArray a = QJsonDocument::fromJson(settings.value(customKey()).toString().toUtf8()).array();
    for (const QJsonValue& v : a) {
        LabelStock s = fromJson(v.toObject());
        if (!s.name.isEmpty())
            out.append(s);
    }
    return out;
}

void saveCustomLabelStock(const LabelStock& stock)
{
    QJsonArray a;
    bool replaced = false;
    for (const LabelStock& s : customLabelStocks()) {
        if (s.name == stock.name) {
            a.append(toJson(stock));
            replaced = true;
        } else {
            a.append(toJson(s));
        }
    }
    if (!replaced)
        a.append(toJson(stock));
    QSettings settings;
    settings.setValue(customKey(), QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact)));
}

void removeCustomLabelStock(const QString& name)
{
    QJsonArray a;
    for (const LabelStock& s : customLabelStocks())
        if (s.name != name)
            a.append(toJson(s));
    QSettings settings;
    settings.setValue(customKey(), QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact)));
}

bool labelMatchesQuery(const LabelStock& s, const QString& query)
{
    const QString q = query.trimmed();
    if (q.isEmpty())
        return true;
    QString shapeWords;
    switch (s.shape) {
    case LabelShape::Rectangle:
        shapeWords = s.corner > 0.01 ? QStringLiteral("rechteckig eckenradius") : QStringLiteral("rechteckig eckig");
        break;
    case LabelShape::Round:
        shapeWords = QStringLiteral("rund kreis round");
        break;
    case LabelShape::Ellipse:
        shapeWords = QStringLiteral("oval ellipse elliptisch");
        break;
    case LabelShape::Disc:
        shapeWords = QStringLiteral("cd dvd disc scheibe rund");
        break;
    }
    const QString hay = normalized(s.maker + QLatin1Char(' ') + s.name + QLatin1Char(' ') + s.description + QLatin1Char(' ') + s.sheetText()
                                   + QLatin1Char(' ') + shapeWords + QLatin1Char(' ') + categoryWords(s.categories) + QStringLiteral(" etikett label"));
    const QString flat = hay.simplified();
    // «70 x 37», «70×37 mm»: Breite und Höhe (auch gedreht), 0,6 mm Toleranz
    static const QRegularExpression sizeRe(QStringLiteral("([0-9]+(?:[.,][0-9]+)?)\\s*(?:x|×|\\*|mal)\\s*([0-9]+(?:[.,][0-9]+)?)(?:\\s*mm)?"),
                                           QRegularExpression::CaseInsensitiveOption);
    QString rest = q;
    const auto m = sizeRe.match(q);
    if (m.hasMatch()) {
        const double a = QString(m.captured(1)).replace(QLatin1Char(','), QLatin1Char('.')).toDouble();
        const double b = QString(m.captured(2)).replace(QLatin1Char(','), QLatin1Char('.')).toDouble();
        const double w = s.label.width(), h = s.label.height();
        auto near = [](double x, double y) { return std::abs(x - y) <= 0.6; };
        if (!((near(a, w) && near(b, h)) || (near(a, h) && near(b, w))))
            return false;
        rest.remove(int(m.capturedStart()), int(m.capturedLength())); // übrige Wörter («zweckform 70 x 37») müssen auch passen
    }
    static const QRegularExpression blanks(QStringLiteral("\\s+"));
    const QStringList tokens = normalized(rest).split(blanks, Qt::SkipEmptyParts);
    for (const QString& token : tokens) {
        if (token == QLatin1String("mm"))
            continue;
        if (flat.contains(token))
            continue;
        bool ok = false;
        const double n = QString(token).replace(QLatin1Char(','), QLatin1Char('.')).toDouble(&ok);
        if (ok && (std::abs(n - s.label.width()) <= 0.6 || std::abs(n - s.label.height()) <= 0.6))
            continue;
        return false;
    }
    return true;
}

LabelStock labelStockFromOptions(const Options& o)
{
    return labelStockFromValues([&o](const QString& key) { return o.value(key); });
}

LabelStock labelStockFromValues(const std::function<QVariant(const QString&)>& v)
{
    LabelStock s;
    const QString name = v(QStringLiteral("doc/label/name")).toString();
    s.name = name;
    s.label = QSizeF(v(QStringLiteral("doc/label/w")).toDouble(), v(QStringLiteral("doc/label/h")).toDouble());
    s.columns = std::max(1, v(QStringLiteral("doc/label/cols")).toInt());
    s.rows = std::max(1, v(QStringLiteral("doc/label/rows")).toInt());
    s.left = v(QStringLiteral("doc/label/left")).toDouble();
    s.top = v(QStringLiteral("doc/label/top")).toDouble();
    s.hGap = v(QStringLiteral("doc/label/hgap")).toDouble();
    s.vGap = v(QStringLiteral("doc/label/vgap")).toDouble();
    s.shape = LabelShape(std::clamp(v(QStringLiteral("doc/label/shape")).toInt(), 0, 3));
    s.corner = v(QStringLiteral("doc/label/corner")).toDouble();
    s.outer = v(QStringLiteral("doc/label/outer")).toDouble();
    s.hole = v(QStringLiteral("doc/label/hole")).toDouble();
    s.extra = extraFromText(v(QStringLiteral("doc/label/extra")).toString());
    const double sw = v(QStringLiteral("doc/label/sheetW")).toDouble(), sh = v(QStringLiteral("doc/label/sheetH")).toDouble();
    if (sw > 0 && sh > 0) {
        s.sheet = QSizeF(sw, sh);
    } else if (const auto known = findLabelStock(name)) {
        s.sheet = known->sheet; // altes Dokument ohne gespeicherte Bogengrösse: Rückfall über den Namen, sonst A4
    }
    return s;
}

QSet<int> labelUsedSlots(const Options& o)
{
    QSet<int> used;
    for (const QString& part : o.text(QStringLiteral("doc/label/used")).split(QLatin1Char(','), Qt::SkipEmptyParts)) {
        bool ok = false;
        const int n = part.trimmed().toInt(&ok);
        if (ok && n >= 1)
            used.insert(n - 1);
    }
    return used;
}

QString labelUsedSlotsText(const QSet<int>& used)
{
    QList<int> sorted(used.cbegin(), used.cend());
    std::sort(sorted.begin(), sorted.end());
    QStringList parts;
    for (int n : sorted)
        parts << QString::number(n + 1);
    return parts.join(QLatin1Char(','));
}

LabelPrintSettings labelPrintSettingsFromOptions(const Options& o)
{
    LabelPrintSettings p;
    p.start = std::max(1, o.integer(QStringLiteral("doc/label/start")));
    p.fill = std::clamp(o.integer(QStringLiteral("doc/label/fill")), 0, 2);
    p.repeat = std::max(1, o.integer(QStringLiteral("doc/label/repeat")));
    p.marks = o.flag(QStringLiteral("doc/label/marks"));
    p.used = labelUsedSlots(o);
    return p;
}

QVariantMap labelStockToOptions(const LabelStock& s)
{
    return {
        {QStringLiteral("doc/label/name"), s.fullName()},
        {QStringLiteral("doc/label/sheetW"), s.sheet.width()},
        {QStringLiteral("doc/label/sheetH"), s.sheet.height()},
        {QStringLiteral("doc/label/w"), s.label.width()},
        {QStringLiteral("doc/label/h"), s.label.height()},
        {QStringLiteral("doc/label/cols"), s.columns},
        {QStringLiteral("doc/label/rows"), s.rows},
        {QStringLiteral("doc/label/left"), s.left},
        {QStringLiteral("doc/label/top"), s.top},
        {QStringLiteral("doc/label/hgap"), s.hGap},
        {QStringLiteral("doc/label/vgap"), s.vGap},
        {QStringLiteral("doc/label/shape"), int(s.shape)},
        {QStringLiteral("doc/label/corner"), s.corner},
        {QStringLiteral("doc/label/outer"), s.outer},
        {QStringLiteral("doc/label/hole"), s.hole},
        {QStringLiteral("doc/label/extra"), extraToText(s.extra)},
    };
}

} // namespace vek
