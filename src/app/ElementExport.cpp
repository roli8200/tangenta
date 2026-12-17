#include "ElementExport.h"

#include "Canvas.h"
#include "Document.h"
#include "DrawObject.h"
#include "Editor.h"
#include "GroupObject.h"
#include "ElementData.h"
#include "Serialization.h"
#include "SimpleElements.h"
#include "SimpleFontCombos.h"
#include "Transaction.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPainter>
#include <QRegularExpression>
#include <QTranslator>

#include <cmath>
#include <vector>
#include <cstdio>

namespace vek::simple::elementexport {

namespace {

namespace ed = elementdata;

void say(const QString& s)
{
    std::fputs(qPrintable(s + QLatin1Char('\n')), stdout);
    std::fflush(stdout);
}

// Objekt aus den Daten (wie die Abschnitte es zur Laufzeit tun)
std::unique_ptr<DrawObject> fromData(const QString& key, const QString& id, double width, const ElementColors& colors,
                                     const std::optional<combos::Fonts>& fonts = std::nullopt)
{
    if (key == QLatin1String("textdesigns")) {
        std::unique_ptr<GroupObject> g = combos::make(id, width, colors, fonts);
        return std::unique_ptr<DrawObject>(g.release());
    }
    return makeElement(id, Editor(), width, colors);
}

void writeFile(const QString& path, const QByteArray& data)
{
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        f.write(data);
}

// index.json: Einträge eingerückt, je Eintrag eine Zeile
QByteArray indexBytes(const QJsonObject& index)
{
    QByteArray out = "{\n";
    const QStringList keys = index.keys();
    for (int k = 0; k < keys.size(); ++k) {
        out += "  \"" + keys[k].toUtf8() + "\": ";
        const QJsonValue v = index.value(keys[k]);
        if (v.isArray()) {
            out += "[\n";
            const QJsonArray a = v.toArray();
            for (int i = 0; i < a.size(); ++i)
                out += "    " + QJsonDocument(QJsonArray{a[i]}).toJson(QJsonDocument::Compact).mid(1).chopped(1) + (i + 1 < a.size() ? ",\n" : "\n");
            out += "  ]";
        } else {
            out += QJsonDocument(QJsonArray{v}).toJson(QJsonDocument::Compact).mid(1).chopped(1);
        }
        out += k + 1 < keys.size() ? ",\n" : "\n";
    }
    return out + "}\n";
}

// objects.json: je Vorlage eine Zeile, in der Reihenfolge des Index
QByteArray objectsBytes(const QList<std::pair<QString, QJsonValue>>& objects)
{
    QByteArray out = "{\n";
    for (int i = 0; i < objects.size(); ++i)
        out += "\"" + objects[i].first.toUtf8() + "\": " + QJsonDocument(objects[i].second.toObject()).toJson(QJsonDocument::Compact)
               + (i + 1 < objects.size() ? ",\n" : "\n");
    return out + "}\n";
}

ElementColors testColors(int set)
{
    ElementColors c;
    if (set == 0) {
        Editor editor;
        return elementColors(editor);
    }
    if (set == 1) {
        c.primary = Color(0x1d, 0x35, 0x57);
        c.second = Color(0xe6, 0x39, 0x46);
        c.text = Color(0x1d, 0x35, 0x57);
        c.dark = Color(0x0b, 0x0b, 0x0b);
        c.light = Color(0xff, 0xff, 0xff);
        c.font = QStringLiteral("Georgia");
        c.ci = true;
    } else {
        c.primary = Color(0xff, 0xd1, 0x66);
        c.second = Color(0x06, 0xd6, 0xa0);
        c.text = Color(0x33, 0x33, 0x33);
        c.dark = Color(0x22, 0x22, 0x22);
        c.light = Color(0xff, 0xfa, 0xf0);
        c.font = QStringLiteral("Arial");
    }
    return c;
}

// Kontaktbogen: Kacheln von 96 px, 16 je Zeile
QImage sheet(const std::vector<std::unique_ptr<DrawObject>>& objects)
{
    const int tile = 96, cols = 16;
    const int n = int(objects.size());
    const int rows = std::max(1, (n + cols - 1) / cols);
    QImage img(cols * tile, rows * tile, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::white);
    Editor editor;
    Canvas canvas(editor);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    for (int i = 0; i < n; ++i) {
        if (!objects[size_t(i)])
            continue;
        std::unique_ptr<DrawObject> o(static_cast<DrawObject*>(serial::fromJson(serial::toJson(*objects[size_t(i)], serial::Ids::Drop), serial::Ids::Drop).release()));
        if (!o)
            continue;
        const QRectF b = o->boundingRect();
        if (b.width() <= 0 && b.height() <= 0)
            continue;
        auto doc = std::make_unique<Document>(QSizeF(std::max(1.0, b.width()), std::max(1.0, b.height())));
        const NodeId layer = doc->page(0).child(0)->id();
        {
            o->applyTransform(QTransform::fromTranslate(-b.left(), -b.top()));
            Transaction tx(*doc, QStringLiteral("Bogen"));
            tx.insert(layer, -1, std::move(o));
            tx.commit();
        }
        editor.setDocument(std::move(doc), QString());
        const double scale = std::min((tile - 12) / std::max(1.0, b.width()), (tile - 12) / std::max(1.0, b.height()));
        const QPointF offset((i % cols) * tile + (tile - b.width() * scale) / 2.0, (i / cols) * tile + (tile - b.height() * scale) / 2.0);
        p.save();
        p.setClipRect(QRect((i % cols) * tile, (i / cols) * tile, tile, tile));
        canvas.renderPage(p, 0, scale, offset, false);
        p.restore();
    }
    return img;
}

} // namespace

QStringList objectSections()
{
    return {QStringLiteral("shapes"), QStringLiteral("lines"), QStringLiteral("strokes"), QStringLiteral("stickers"), QStringLiteral("frames"),
            QStringLiteral("textdesigns")};
}

QStringList dataSections()
{
    return objectSections() + QStringList{QStringLiteral("backgrounds"), QStringLiteral("more"), QStringLiteral("layouts"), QStringLiteral("palettes")};
}

namespace {
// Kurve von 100 mm: alle Zahlen wachsen mit, nur die Knotenart (dritter Wert) bleibt
QJsonValue scaledPaths(const QJsonValue& paths)
{
    QJsonArray out;
    for (const QJsonValue p : paths.toArray()) {
        QJsonObject o = p.toObject();
        QJsonArray nodes;
        for (const QJsonValue n : o.value(QLatin1String("nodes")).toArray()) {
            QJsonArray a = n.toArray();
            if (a.size() > 2 && a[2].toDouble() != 0)
                a[2] = QJsonObject{{QStringLiteral("$k"), a[2].toDouble()}};
            nodes.append(a);
        }
        o.insert(QStringLiteral("nodes"), nodes);
        out.append(o);
    }
    return out;
}
} // namespace

QJsonValue numbersAt(const QJsonValue& t, double width, double scale)
{
    if (scale < 0)
        scale = width / 100.0;
    if (t.isDouble())
        return t.toDouble() * scale;
    if (t.isArray()) {
        QJsonArray out;
        for (const QJsonValue v : t.toArray())
            out.append(numbersAt(v, width, scale));
        return out;
    }
    if (!t.isObject())
        return t;
    const QJsonObject o = t.toObject();
    if (o.contains(QLatin1String("$k")) || o.contains(QLatin1String("$a")) || o.contains(QLatin1String("$c")))
        return ed::resolve(o, [&] {
            ed::Context c;
            c.width = width;
            return c;
        }(), scale);
    if (o.contains(QLatin1String("$op")) || o.contains(QLatin1String("$color")) || o.contains(QLatin1String("$tr")) || o.contains(QLatin1String("$cat")))
        return o;
    QJsonObject out;
    for (auto it = o.begin(); it != o.end(); ++it)
        out.insert(it.key(), numbersAt(it.value(), width, scale));
    return out;
}

QJsonValue mergeWidths(const QList<QJsonValue>& s, QString* error, bool* fitted, bool forcePaths)
{
    const QJsonValue& first = s.first();
    for (const QJsonValue& v : s)
        if (v.type() != first.type()) {
            *error = QStringLiteral("Typ");
            return {};
        }
    if (first.isDouble()) {
        QList<double> v;
        for (const QJsonValue& x : s)
            v << x.toDouble();
        auto near = [](double a, double b) { return std::abs(a - b) <= 1e-7 * std::max(1.0, std::max(std::abs(a), std::abs(b))); };
        bool prop = true, cons = true, lin = true, clamp = true;
        const double b = (v[1] - v[0]) / (kWidths[1] - kWidths[0]);
        const double a = v[0] - b * kWidths[0];
        // begrenzt: k·Breite zwischen lo und hi (Linienstärken)
        const double k = v[0] / kWidths[0];
        double lo = -1e300, hi = 1e300;
        for (int i = 0; i < v.size(); ++i) {
            if (v[i] > k * kWidths[i] + 1e-9)
                lo = std::max(lo, v[i]);
            if (v[i] < k * kWidths[i] - 1e-9)
                hi = std::min(hi, v[i]);
        }
        for (int i = 0; i < v.size(); ++i) {
            prop = prop && near(v[i], v[0] * kWidths[i] / kWidths[0]);
            cons = cons && near(v[i], v[0]);
            lin = lin && near(v[i], a + b * kWidths[i]);
            clamp = clamp && near(v[i], std::clamp(k * kWidths[i], lo, hi));
        }
        if (prop)
            return v[0];
        if (cons)
            return QJsonObject{{QStringLiteral("$k"), v[0]}};
        if (lin)
            return QJsonObject{{QStringLiteral("$a"), QJsonArray{a, b}}};
        if (clamp)
            return QJsonObject{{QStringLiteral("$c"), QJsonArray{k, lo > -1e299 ? QJsonValue(lo) : QJsonValue(), hi < 1e299 ? QJsonValue(hi) : QJsonValue()}}};
        *error = QStringLiteral("Zahl %1/%2/%3/%4").arg(v[0]).arg(v[1]).arg(v[2]).arg(v[3]);
        return {};
    }
    if (first.isArray()) {
        QJsonArray out;
        const int n = int(first.toArray().size());
        for (const QJsonValue& v : s)
            if (v.toArray().size() != n) {
                *error = QStringLiteral("Länge");
                return {};
            }
        for (int i = 0; i < n; ++i) {
            QList<QJsonValue> parts;
            for (const QJsonValue& v : s)
                parts << v.toArray().at(i);
            const QJsonValue m = mergeWidths(parts, error, fitted, forcePaths);
            if (!error->isEmpty()) {
                error->prepend(QStringLiteral("[%1]").arg(i));
                return {};
            }
            out.append(m);
        }
        return out;
    }
    if (first.isObject()) {
        const QJsonObject o = first.toObject();
        if (o.contains(QLatin1String("$op")) || o.contains(QLatin1String("$color")) || o.contains(QLatin1String("$tr")) || o.contains(QLatin1String("$cat"))) {
            for (const QJsonValue& v : s)
                if (v != first) {
                    *error = QStringLiteral("Baustein");
                    return {};
                }
            return first;
        }
        QJsonObject out;
        for (const QJsonValue& v : s)
            if (v.toObject().keys() != o.keys()) {
                *error = QStringLiteral("Schlüssel");
                return {};
            }
        for (auto it = o.begin(); it != o.end(); ++it) {
            QList<QJsonValue> parts;
            for (const QJsonValue& v : s)
                parts << v.toObject().value(it.key());
            QJsonValue m = forcePaths && it.key() == QLatin1String("paths") ? QJsonValue() : mergeWidths(parts, error, fitted, forcePaths);
            if (it.key() == QLatin1String("paths") && fitted && (forcePaths || !error->isEmpty())) {
                error->clear();
                *fitted = true;
                m = scaledPaths(parts.first());
            }
            if (!error->isEmpty()) {
                error->prepend(QLatin1Char('/') + it.key());
                return {};
            }
            out.insert(it.key(), m);
        }
        return out;
    }
    for (const QJsonValue& v : s)
        if (v != first) {
            *error = QStringLiteral("Wert %1").arg(v.toString());
            return {};
        }
    return first;
}

bool sameJson(const QJsonValue& a, const QJsonValue& b, QString* where, const QString& path)
{
    auto fail = [&] {
        if (where)
            *where = path;
        return false;
    };
    if (a.isDouble() && b.isDouble()) {
        const double x = a.toDouble(), y = b.toDouble();
        return std::abs(x - y) <= 1e-6 * std::max(1.0, std::max(std::abs(x), std::abs(y))) || fail();
    }
    if (a.type() != b.type())
        return fail();
    if (a.isArray()) {
        const QJsonArray x = a.toArray(), y = b.toArray();
        if (x.size() != y.size())
            return fail();
        for (int i = 0; i < x.size(); ++i)
            if (!sameJson(x[i], y[i], where, path + QStringLiteral("[%1]").arg(i)))
                return false;
        return true;
    }
    if (a.isObject()) {
        const QJsonObject x = a.toObject(), y = b.toObject();
        if (x.keys() != y.keys())
            return fail();
        for (auto it = x.begin(); it != x.end(); ++it)
            if (!sameJson(it.value(), y.value(it.key()), where, path + QLatin1Char('/') + it.key()))
                return false;
        return true;
    }
    return a == b || fail();
}

bool rewrite(const QString& fromDir, const QString& toDir, QString* error)
{
    for (const QString& key : dataSections()) {
        const QDir dir(fromDir + QLatin1Char('/') + key);
        if (!dir.exists()) {
            *error = QStringLiteral("%1 fehlt").arg(key);
            return false;
        }
        for (const QString& file : dir.entryList({QStringLiteral("*.json")}, QDir::Files, QDir::Name)) {
            QFile f(dir.filePath(file));
            if (!f.open(QIODevice::ReadOnly)) {
                *error = file;
                return false;
            }
            QJsonParseError pe;
            const QJsonObject o = QJsonDocument::fromJson(f.readAll(), &pe).object();
            if (pe.error != QJsonParseError::NoError) {
                *error = QStringLiteral("%1/%2: %3").arg(key, file, pe.errorString());
                return false;
            }
            QByteArray bytes;
            if (file == QLatin1String("objects.json")) {
                // Reihenfolge des Index
                QList<std::pair<QString, QJsonValue>> list;
                QFile idx(dir.filePath(QStringLiteral("index.json")));
                if (!idx.open(QIODevice::ReadOnly)) {
                    *error = QStringLiteral("%1: index.json").arg(key);
                    return false;
                }
                for (const QJsonValue e : QJsonDocument::fromJson(idx.readAll()).object().value(QLatin1String("items")).toArray()) {
                    const QString id = e.toObject().value(QLatin1String("id")).toString();
                    if (o.contains(id))
                        list.append({id, o.value(id)});
                }
                if (list.size() != o.size()) {
                    *error = QStringLiteral("%1: Vorlagen ohne Eintrag").arg(key);
                    return false;
                }
                bytes = objectsBytes(list);
            } else {
                bytes = indexBytes(o);
            }
            writeFile(toDir + QStringLiteral("/%1/%2").arg(key, file), bytes);
        }
    }
    return true;
}

int roundTrip(const QString& fromDir, const QString& workDir, QString* where)
{
    QString error;
    if (!rewrite(fromDir, workDir, &error)) {
        *where = error;
        return 1;
    }
    // Beide Fassungen laden: gleiche Einträge (Kennung, Namen, Gruppen) und gleiche Objekte
    const ElementColors colors = testColors(1);
    QHash<QString, QList<QJsonObject>> objects[2];
    QHash<QString, QStringList> names[2];
    for (int side = 0; side < 2; ++side) {
        ed::setSourceDirectory(side == 0 ? fromDir : workDir);
        for (const QString& key : objectSections())
            for (const ed::Entry& e : ed::entries(key)) {
                names[side][key] << e.id + QLatin1Char('|') + e.name + QLatin1Char('|') + e.group;
                std::unique_ptr<DrawObject> o = ed::make(key, e.id, 57.0, colors);
                objects[side][key] << (o ? serial::toJson(*o, serial::Ids::Drop) : QJsonObject());
            }
    }
    ed::setSourceDirectory(QString());
    int failed = 0;
    for (const QString& key : objectSections()) {
        if (names[0][key] != names[1][key] || names[0][key].isEmpty()) {
            ++failed;
            *where = key;
        }
        for (int i = 0; i < objects[0][key].size(); ++i)
            if (!sameJson(objects[0][key][i], objects[1][key].value(i))) {
                ++failed;
                *where = key + QLatin1Char(' ') + names[0][key].value(i);
            }
    }
    return failed;
}

bool contactSheet(const QString& key, const QString& pngFile, int* count)
{
    const ElementColors colors = testColors(0);
    std::vector<std::unique_ptr<DrawObject>> objects;
    for (const ed::Entry& e : ed::entries(key))
        objects.push_back(fromData(key, e.id, 40.0, colors));
    if (count)
        *count = int(objects.size());
    return !objects.empty() && sheet(objects).save(pngFile);
}

int run(const QStringList& args)
{
    const QString cmd = args.value(0);
    if (cmd == QLatin1String("rewrite") && args.size() == 3) {
        QString error;
        if (!rewrite(args[1], args[2], &error)) {
            say(QStringLiteral("Fehler: ") + error);
            return 1;
        }
        say(QStringLiteral("geschrieben: ") + args[2]);
        return 0;
    }
    if (cmd == QLatin1String("sheets") && args.size() >= 3) {
        if (!args[1].isEmpty() && args[1] != QLatin1String("-"))
            ed::setSourceDirectory(args[1]);
        QDir().mkpath(args[2]);
        for (const QString& key : objectSections()) {
            int n = 0;
            contactSheet(key, args[2] + QStringLiteral("/%1.png").arg(key), &n);
            QStringList names;
            for (const ed::Entry& e : ed::entries(key))
                names << e.id + QLatin1Char('\t') + e.name;
            writeFile(args[2] + QStringLiteral("/%1.txt").arg(key), names.join(QLatin1Char('\n')).toUtf8() + '\n');
            say(QStringLiteral("%1: %2").arg(key).arg(n));
        }
        return 0;
    }
    if (cmd == QLatin1String("verify") && args.size() == 3) {
        QString where;
        const int failed = roundTrip(args[1], args[2], &where);
        say(failed ? QStringLiteral("FAIL %1 (%2)").arg(failed).arg(where) : QStringLiteral("Rundlauf gleich"));
        return failed ? 1 : 0;
    }
    say(QStringLiteral("tangenta-element-export rewrite <von> <nach> | verify <von> <arbeitsordner> | sheets <ordner|-> <ziel>"));
    return 2;
}

} // namespace vek::simple::elementexport
