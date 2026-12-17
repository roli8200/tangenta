#include "ElementData.h"

#include "DrawObject.h"
#include "ResourcePacks.h"
#include "Serialization.h"
#include "SimpleFontCombos.h"

#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QTransform>

#include <algorithm>
#include <cmath>

namespace vek::simple::elementdata {

namespace {

QString g_sourceDir;
int g_generation = 0;
QHash<QString, QList<Entry>> g_entries;
QHash<QString, QJsonObject> g_objects;

const char* const kContext = "vek::SimpleSidebar";

QString nextArg(const QString& s, int& pos)
{
    int depth = 0;
    const int start = pos;
    for (; pos < s.size(); ++pos) {
        const QChar c = s.at(pos);
        if (c == QLatin1Char('('))
            ++depth;
        else if (c == QLatin1Char(')')) {
            if (depth == 0)
                break;
            --depth;
        } else if (c == QLatin1Char(',') && depth == 0)
            break;
    }
    return s.mid(start, pos - start).trimmed();
}

Color colorOf(const QString& expr, const Context& ctx)
{
    const QString e = expr.trimmed();
    if (e.startsWith(QLatin1Char('#')))
        return Color::fromHex(e).value_or(Color(0, 0, 0));
    const int open = e.indexOf(QLatin1Char('('));
    if (open < 0) {
        const ElementColors& c = ctx.colors;
        if (e == QLatin1String("primary"))
            return c.primary;
        if (e == QLatin1String("second"))
            return c.second;
        if (e == QLatin1String("text"))
            return c.text;
        if (e == QLatin1String("dark"))
            return c.dark;
        if (e == QLatin1String("light"))
            return c.light;
        return ctx.roles.value(e, Color(0, 0, 0));
    }
    const QString fn = e.left(open);
    QStringList args;
    int pos = open + 1;
    while (pos < e.size() && e.at(pos) != QLatin1Char(')')) {
        args << nextArg(e, pos);
        if (pos < e.size() && e.at(pos) == QLatin1Char(','))
            ++pos;
    }
    if (fn == QLatin1String("mix") && args.size() == 3)
        return mixColor(colorOf(args[0], ctx), colorOf(args[1], ctx), args[2].toDouble());
    if (fn == QLatin1String("alpha") && args.size() == 2) {
        Color c = colorOf(args[0], ctx);
        c.a = std::uint8_t(std::clamp(args[1].toInt(), 0, 255));
        return c;
    }
    if (fn == QLatin1String("best") && args.size() >= 2) {
        QList<Color> options;
        for (int i = 1; i < args.size(); ++i)
            options << colorOf(args[i], ctx);
        return bestContrast(colorOf(args[0], ctx), options);
    }
    return Color(0, 0, 0);
}

bool containsOps(const QJsonObject& node)
{
    if (node.contains(QLatin1String("$op")) || node.contains(QLatin1String("$rotate")))
        return true;
    for (const QJsonValue c : node.value(QLatin1String("children")).toArray())
        if (containsOps(c.toObject()))
            return true;
    return false;
}

std::unique_ptr<DrawObject> toObject(std::unique_ptr<Node> node)
{
    auto* o = dynamic_cast<DrawObject*>(node.get());
    if (!o)
        return {};
    node.release();
    return std::unique_ptr<DrawObject>(o);
}

std::unique_ptr<DrawObject> build(const QJsonObject& node, const Context& ctx)
{
    const double scale = ctx.width / 100.0;
    if (node.contains(QLatin1String("$op"))) {
        if (!ctx.ops)
            return {};
        return ctx.ops(resolve(node.value(QLatin1String("$op")), ctx, 1.0).toObject());
    }
    if (!containsOps(node))
        return toObject(serial::fromJson(resolve(node, ctx, scale).toObject(), serial::Ids::Drop));
    QJsonObject shell = node;
    shell.remove(QStringLiteral("children"));
    shell.remove(QStringLiteral("$rotate"));
    shell = resolve(shell, ctx, scale).toObject();
    shell.insert(QStringLiteral("children"), QJsonArray());
    std::unique_ptr<DrawObject> out = toObject(serial::fromJson(shell, serial::Ids::Drop));
    if (!out)
        return {};
    for (const QJsonValue c : node.value(QLatin1String("children")).toArray())
        if (std::unique_ptr<DrawObject> child = build(c.toObject(), ctx))
            attachDetachedChild(*out, std::move(child));
    if (const double rotate = resolve(node.value(QLatin1String("$rotate")), ctx, scale).toDouble(); rotate != 0) {
        const QPointF center = out->boundingRect().center();
        out->applyTransform(QTransform::fromTranslate(-center.x(), -center.y()) * QTransform().rotate(rotate)
                            * QTransform::fromTranslate(center.x(), center.y()));
    }
    return out;
}

} // namespace

QString packFile(const QString& key)
{
    return QStringLiteral("data/elements-%1.rcc").arg(key);
}

bool ensurePack(const QString& key)
{
    if (!g_sourceDir.isEmpty())
        return QFile::exists(g_sourceDir + QLatin1Char('/') + key + QStringLiteral("/index.json"));
    return resourcepacks::ensure(packFile(key));
}

QString missingHint(const QString& title, const QString& key)
{
    return QCoreApplication::translate("vek::SimpleSidebar", "«%1» ist nicht installiert: Die Datei %2 fehlt neben dem Programm. "
                                                             "Installieren Sie TANGENTA neu, dann sind die Elemente wieder da.")
        .arg(title, packFile(key));
}

void setSourceDirectory(const QString& dir)
{
    g_sourceDir = dir;
    g_entries.clear();
    g_objects.clear();
    ++g_generation;
}

QJsonObject readJson(const QString& key, const QString& file)
{
    if (!ensurePack(key))
        return {};
    QFile f(g_sourceDir.isEmpty() ? QStringLiteral(":/elements/%1/%2").arg(key, file) : g_sourceDir + QStringLiteral("/%1/%2").arg(key, file));
    if (!f.open(QIODevice::ReadOnly))
        return {};
    return QJsonDocument::fromJson(f.readAll()).object();
}

const QList<Entry>& entries(const QString& key)
{
    // Sprache der Oberfläche gewechselt: Namen neu übersetzen
    static QString language;
    if (const QString now = QCoreApplication::translate("vek::SimpleSidebar", "Formen"); now != language) {
        if (!language.isNull())
            reset();
        language = now;
    }
    if (const auto it = g_entries.constFind(key); it != g_entries.constEnd())
        return *it;
    QList<Entry> out;
    const QJsonArray items = readJson(key, QStringLiteral("index.json")).value(QLatin1String("items")).toArray();
    out.reserve(items.size());
    for (const QJsonValue v : items) {
        QJsonObject o = v.toObject();
        Entry e;
        e.id = o.take(QLatin1String("id")).toString();
        e.group = text(o.take(QLatin1String("group")));
        e.name = text(o.take(QLatin1String("name")));
        e.english = o.take(QLatin1String("english")).toString();
        e.keywords = o.take(QLatin1String("keywords")).toString();
        for (auto it = o.begin(); it != o.end(); ++it)
            if (it.value().isObject() && (it.value().toObject().contains(QLatin1String("$tr")) || it.value().toObject().contains(QLatin1String("$cat"))))
                it.value() = text(it.value());
        e.extra = o;
        out << e;
    }
    return *g_entries.insert(key, out);
}

const Entry* entry(const QString& key, const QString& id)
{
    for (const Entry& e : entries(key))
        if (e.id == id)
            return &e;
    return nullptr;
}

bool available(const QString& key)
{
    return !entries(key).isEmpty();
}

void reset()
{
    g_entries.clear();
    ++g_generation;
}

int generation()
{
    return g_generation;
}

QJsonObject objectTemplate(const QString& key, const QString& id)
{
    auto it = g_objects.find(key);
    if (it == g_objects.end())
        it = g_objects.insert(key, readJson(key, QStringLiteral("objects.json")));
    return it->value(id).toObject();
}

QString sectionOf(const QString& id)
{
    static QHash<QString, QString> index;
    static int built = -1;
    static const QStringList keys{QStringLiteral("shapes"), QStringLiteral("lines"), QStringLiteral("strokes"), QStringLiteral("stickers"),
                                  QStringLiteral("frames"), QStringLiteral("textdesigns")};
    if (built != g_generation || index.isEmpty()) {
        index.clear();
        for (const QString& key : keys)
            for (const Entry& e : entries(key))
                index.insert(e.id, key);
        built = g_generation;
    }
    return index.value(id);
}

std::unique_ptr<DrawObject> make(const QString& key, const QString& id, double width, const ElementColors& colors, const QString& headingFont,
                                 const QString& bodyFont)
{
    const QJsonObject tmpl = objectTemplate(key, id);
    if (tmpl.isEmpty())
        return {};
    Context ctx;
    ctx.width = width;
    ctx.colors = colors;
    std::optional<combos::Fonts> fonts;
    if (key == QLatin1String("stickers")) {
        ctx.ops = [&](const QJsonObject& op) { return stickerPart(op, width, colors); };
    } else if (key == QLatin1String("textdesigns")) {
        if (!headingFont.isEmpty())
            fonts = combos::Fonts{headingFont, bodyFont};
        ctx.roles = combos::roles(colors);
        ctx.ops = [&](const QJsonObject& op) { return combos::part(op, width, colors, fonts); };
    }
    return instantiate(tmpl, ctx);
}

std::unique_ptr<DrawObject> instantiate(const QJsonObject& tmpl, const Context& context)
{
    if (tmpl.isEmpty())
        return {};
    return build(tmpl, context);
}

QString text(const QJsonValue& value)
{
    if (value.isString())
        return value.toString();
    const QJsonObject o = value.toObject();
    if (o.contains(QLatin1String("$cat"))) {
        QString s;
        for (const QJsonValue p : o.value(QLatin1String("$cat")).toArray())
            s += text(p);
        return s;
    }
    if (!o.contains(QLatin1String("$tr")))
        return {};
    const QByteArray ctx = o.value(QLatin1String("ctx")).toString(QString::fromLatin1(kContext)).toUtf8();
    const QByteArray src = o.value(QLatin1String("$tr")).toString().toUtf8();
    const QByteArray cmt = o.value(QLatin1String("cmt")).toString().toUtf8();
    QString s = QCoreApplication::translate(ctx.constData(), src.constData(), cmt.isEmpty() ? nullptr : cmt.constData());
    for (const QJsonValue a : o.value(QLatin1String("args")).toArray())
        s = s.arg(text(a));
    return s;
}

Color color(const QString& expression, const Context& context)
{
    return colorOf(expression, context);
}

QJsonValue resolve(const QJsonValue& value, const Context& ctx, double scale)
{
    if (value.isDouble())
        return value.toDouble() * scale;
    if (value.isArray()) {
        QJsonArray out;
        for (const QJsonValue v : value.toArray())
            out.append(resolve(v, ctx, scale));
        return out;
    }
    if (!value.isObject())
        return value;
    const QJsonObject o = value.toObject();
    if (o.contains(QLatin1String("$k")))
        return o.value(QLatin1String("$k"));
    if (o.contains(QLatin1String("$a"))) {
        const QJsonArray a = o.value(QLatin1String("$a")).toArray();
        return a.at(0).toDouble() + a.at(1).toDouble() * ctx.width;
    }
    if (o.contains(QLatin1String("$c"))) {
        const QJsonArray c = o.value(QLatin1String("$c")).toArray();
        double v = c.at(0).toDouble() * ctx.width;
        if (!c.at(1).isNull())
            v = std::max(v, c.at(1).toDouble());
        if (!c.at(2).isNull())
            v = std::min(v, c.at(2).toDouble());
        return v;
    }
    if (o.contains(QLatin1String("$color")))
        return colorOf(o.value(QLatin1String("$color")).toString(), ctx).toHex();
    if (o.contains(QLatin1String("$tr")) || o.contains(QLatin1String("$cat")))
        return text(o);
    QJsonObject out;
    for (auto it = o.begin(); it != o.end(); ++it)
        out.insert(it.key(), it.key() == QLatin1String("$op") ? resolve(it.value(), ctx, 1.0) : resolve(it.value(), ctx, scale));
    return out;
}

Color bestContrast(const Color& bg, const QList<Color>& options)
{
    auto lum = [](const Color& c) {
        auto ch = [](int v) {
            const double x = v / 255.0;
            return x <= 0.03928 ? x / 12.92 : std::pow((x + 0.055) / 1.055, 2.4);
        };
        return 0.2126 * ch(c.r) + 0.7152 * ch(c.g) + 0.0722 * ch(c.b);
    };
    const double lb = lum(bg);
    Color out = options.value(0);
    double bestRatio = -1;
    for (const Color& c : options) {
        const double lc = lum(c);
        const double ratio = (std::max(lb, lc) + 0.05) / (std::min(lb, lc) + 0.05);
        if (ratio > bestRatio) {
            bestRatio = ratio;
            out = c;
        }
    }
    return out;
}


} // namespace vek::simple::elementdata
