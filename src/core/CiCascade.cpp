#include "CiCascade.h"
#include "TrFallback.h"

#include "Document.h"
#include "DrawObject.h"
#include "GroupObject.h"
#include "ImageObject.h"
#include "Serialization.h"
#include "StyleSheet.h"
#include "SuperClipObject.h"
#include "TableObject.h"
#include "TextObject.h"

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QSet>

#include <functional>

namespace vek::ci {

namespace {

QString tr(const char* text)
{
    return translateIn({"vek::ci", "vek::ci::Change", "vek::ci::ChainChange", "vek::ci::Violation", "vek::ci::ResolvedElement", "vek::ci::Element"}, text);
}

QJsonObject originToJson(const Origin& o)
{
    return QJsonObject{{QStringLiteral("id"), o.id}, {QStringLiteral("name"), o.name}, {QStringLiteral("level"), levelKey(o.level)}};
}

Origin originFromJson(const QJsonObject& o)
{
    return Origin{o.value(QStringLiteral("id")).toString(), o.value(QStringLiteral("name")).toString(),
                  levelFromKey(o.value(QStringLiteral("level")).toString()).value_or(Level::Customer)};
}

QString describe(const Element& e)
{
    QString s = e.summary();
    if (e.locked)
        s += (s.isEmpty() ? QString() : QStringLiteral(", ")) + tr("gesperrt");
    return s;
}

bool sameRgb(const Color& a, const Color& b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

} // namespace

// --- Herkunft ----------------------------------------------------------------------------------------------------

QString ResolvedElement::originText() const
{
    QString s = tr("%1 %2").arg(levelName(origin.level), origin.name);
    if (element.locked)
        s += tr(", gesperrt");
    if (!overridden.isEmpty())
        s += tr(" (übersteuert %1)").arg(levelName(overridden.last().level));
    return s;
}

QJsonObject ResolvedElement::toJson() const
{
    QJsonObject o = element.toJson();
    o[QStringLiteral("origin")] = originToJson(origin);
    if (!overridden.isEmpty()) {
        QJsonArray list;
        for (const Origin& x : overridden)
            list << originToJson(x);
        o[QStringLiteral("overridden")] = list;
    }
    return o;
}

std::optional<ResolvedElement> ResolvedElement::fromJson(const QJsonObject& json)
{
    const std::optional<Element> e = Element::fromJson(json);
    if (!e)
        return std::nullopt;
    ResolvedElement r;
    r.element = *e;
    r.origin = originFromJson(json.value(QStringLiteral("origin")).toObject());
    for (const QJsonValue& v : json.value(QStringLiteral("overridden")).toArray())
        r.overridden << originFromJson(v.toObject());
    return r;
}

const ResolvedElement* Resolved::find(Kind kind, const QString& name) const
{
    for (const ResolvedElement& e : elements)
        if (e.element.kind == kind && e.element.name == name)
            return &e;
    return nullptr;
}

QList<ChainEntry> Resolved::chainEntries() const
{
    QList<ChainEntry> out;
    for (const Package& p : chain)
        out << ChainEntry{p.id, p.name, p.level, p.version, QString::fromLatin1(p.fileHash.toHex())};
    return out;
}

// --- Zusammenführen ----------------------------------------------------------------------------------------------

Resolved merge(const QList<Package>& chainTopFirst)
{
    Resolved r;
    r.chain = chainTopFirst;
    for (const Package& p : chainTopFirst) {
        const Origin origin{p.id, p.name, p.level};
        r.foreignColors = r.foreignColors && p.foreignColors;
        r.foreignFonts = r.foreignFonts && p.foreignFonts;
        if (!p.baseStyle.isEmpty())
            r.baseStyle = p.baseStyle;
        for (Element e : p.elements) {
            // Vorlagen: Pfad relativ zum Paket auch absolut merken (das Dokument kennt nur seinen Verweis)
            if (e.kind == Kind::Template && !p.file.isEmpty()) {
                const QString path = e.value.value(QStringLiteral("path")).toString();
                if (!path.isEmpty())
                    e.value[QStringLiteral("absolute")] = QDir::cleanPath(QDir(QFileInfo(p.file).absolutePath()).filePath(path));
            }
            auto it = std::find_if(r.elements.begin(), r.elements.end(),
                                   [&](const ResolvedElement& x) { return x.element.kind == e.kind && x.element.name == e.name; });
            if (it == r.elements.end()) {
                r.elements << ResolvedElement{e, origin, {}};
            } else if (it->element.locked) {
                // Sperre oben gewinnt immer
                r.conflicts << Conflict{e.kind, e.name, it->origin, origin};
            } else {
                it->overridden << it->origin;
                it->element = e;
                it->origin = origin;
            }
        }
    }
    resolveColorReferences(r.elements);
    return r;
}

namespace {
// Alle Zeichenobjekte eines Teilbaums an die Farbstile anpassen; true = etwas geändert
bool restyleTree(Node& node, const StyleSheet& colors)
{
    bool changed = false;
    if (auto* o = dynamic_cast<DrawObject*>(&node))
        changed = colors.restyle(*o);
    for (int i = 0; i < node.childCount(); ++i)
        changed = restyleTree(*node.child(i), colors) || changed;
    return changed;
}

bool restyleObjects(QJsonArray& objects, const StyleSheet& colors)
{
    bool changed = false;
    for (qsizetype i = 0; i < objects.size(); ++i) {
        std::unique_ptr<Node> node = serial::fromJson(objects.at(i).toObject(), serial::Ids::Drop);
        if (node && restyleTree(*node, colors)) {
            objects[i] = serial::toJson(*node, serial::Ids::Drop);
            changed = true;
        }
    }
    return changed;
}
} // namespace

bool linkColor(CharFormat& format, const QList<std::pair<QString, Color>>& colors)
{
    if (!format.color || !format.colorStyle.isEmpty())
        return false;
    for (const auto& [name, c] : colors)
        if (c == *format.color) {
            format.colorStyle = name;
            return true;
        }
    return false;
}

bool linkColors(QJsonArray& objects, const QList<std::pair<QString, Color>>& colors)
{
    auto nameOf = [&colors](const Color& c) {
        for (const auto& [name, value] : colors)
            if (value == c)
                return name;
        return QString();
    };
    const std::function<bool(Node&)> link = [&](Node& node) {
        bool changed = false;
        if (auto* o = dynamic_cast<DrawObject*>(&node)) {
            const Style& s = o->style();
            if (o->fillColorStyle().isEmpty() && s.fill.type == Fill::Type::Solid)
                if (const QString n = nameOf(s.fill.color); !n.isEmpty()) {
                    o->setFillColorStyle(n);
                    changed = true;
                }
            if (o->strokeColorStyle().isEmpty() && s.stroke)
                if (const QString n = nameOf(*s.stroke); !n.isEmpty()) {
                    o->setStrokeColorStyle(n);
                    changed = true;
                }
            if (auto* t = dynamic_cast<TextObject*>(o)) {
                bool hit = false;
                for (const TextParagraph& p : t->paragraphs())
                    for (const TextRun& r : p.runs) {
                        CharFormat f = r.format;
                        hit = hit || linkColor(f, colors);
                    }
                if (hit) {
                    t->applyToParagraphs([&](TextParagraph& p) {
                        for (TextRun& r : p.runs)
                            linkColor(r.format, colors);
                    });
                    changed = true;
                }
            }
        }
        for (int i = 0; i < node.childCount(); ++i)
            changed = link(*node.child(i)) || changed;
        return changed;
    };
    bool any = false;
    for (qsizetype i = 0; i < objects.size(); ++i) {
        std::unique_ptr<Node> node = serial::fromJson(objects.at(i).toObject(), serial::Ids::Drop);
        if (node && link(*node)) {
            objects[i] = serial::toJson(*node, serial::Ids::Drop);
            any = true;
        }
    }
    return any;
}

void resolveColorReferences(QList<ResolvedElement>& elements)
{
    StyleSheet colors;
    for (const ResolvedElement& e : elements)
        if (const std::optional<Color> c = e.element.color())
            colors.colors << ColorStyle{e.element.name, *c};
    if (colors.colors.isEmpty())
        return;
    for (ResolvedElement& r : elements) {
        Element& e = r.element;
        switch (e.kind) {
        case Kind::Paragraph: {
            ParagraphStyle s = e.paragraphStyle();
            if (colors.resolveColor(s.chars))
                e.value = Element::makeParagraph(s, e.locked).value;
            break;
        }
        case Kind::Character: {
            CharacterStyle s = e.characterStyle();
            if (colors.resolveColor(s.chars))
                e.value = Element::makeCharacter(s, e.locked).value;
            break;
        }
        case Kind::Logo: {
            QJsonArray objects = e.value.value(QStringLiteral("objects")).toArray();
            if (restyleObjects(objects, colors))
                e.value[QStringLiteral("objects")] = objects;
            break;
        }
        case Kind::Master: {
            QJsonArray layers = e.value.value(QStringLiteral("layers")).toArray();
            bool changed = false;
            for (qsizetype i = 0; i < layers.size(); ++i) {
                QJsonObject layer = layers.at(i).toObject();
                QJsonArray objects = layer.value(QStringLiteral("objects")).toArray();
                if (restyleObjects(objects, colors)) {
                    layer[QStringLiteral("objects")] = objects;
                    layers[i] = layer;
                    changed = true;
                }
            }
            if (changed)
                e.value[QStringLiteral("layers")] = layers;
            break;
        }
        default:
            break;
        }
    }
}

Resolved resolve(const Package& leaf, const Loader& loader)
{
    QList<Package> up{leaf};
    QSet<QString> ids{leaf.id};
    QString error;
    auto names = [&up](const QString& last) {
        QStringList n;
        for (auto it = up.crbegin(); it != up.crend(); ++it)
            n << it->name;
        n.prepend(last);
        return n.join(QStringLiteral(" → "));
    };
    while (!up.last().parent.isEmpty()) {
        const ParentRef ref = up.last().parent;
        if (!ref.id.isEmpty() && ids.contains(ref.id)) {
            error = tr("Die CI-Kette enthält einen Zyklus: %1").arg(names(ref.name));
            break;
        }
        QString loadError;
        std::optional<Package> parent = loader ? loader(ref, up.last(), &loadError) : std::nullopt;
        if (!parent) {
            error = tr("Das übergeordnete CI «%1» wurde nicht gefunden. %2")
                        .arg(ref.name.isEmpty() ? QFileInfo(ref.path).completeBaseName() : ref.name, loadError)
                        .trimmed();
            break;
        }
        if (ids.contains(parent->id)) {
            error = tr("Die CI-Kette enthält einen Zyklus: %1").arg(names(parent->name));
            break;
        }
        ids.insert(parent->id);
        up << *parent;
        if (up.size() > 16) {
            error = tr("Die CI-Kette ist zu lang (mehr als 16 Ebenen).");
            break;
        }
    }
    std::reverse(up.begin(), up.end());
    Resolved r = merge(up);
    r.error = error;
    return r;
}

std::optional<Package> findParent(const ParentRef& parent, const QString& childFile, const QStringList& globalFolders, QString* error)
{
    QStringList candidates;
    if (!parent.path.isEmpty()) {
        const QString childDir = childFile.isEmpty() ? QDir::currentPath() : QFileInfo(childFile).absolutePath();
        candidates << QDir::cleanPath(QDir(childDir).filePath(parent.path));
        for (const QString& folder : globalFolders)
            if (!folder.isEmpty())
                candidates << QDir(folder).filePath(QFileInfo(parent.path).fileName());
    }
    QString mismatch;
    auto tryFile = [&](const QString& file) -> std::optional<Package> {
        if (!QFileInfo(file).isFile())
            return std::nullopt;
        QString loadError;
        std::optional<Package> p = load(file, &loadError);
        if (!p) {
            mismatch = loadError;
            return std::nullopt;
        }
        if (!parent.id.isEmpty() && p->id != parent.id) {
            mismatch = tr("%1 ist ein anderes CI (Kennung passt nicht).").arg(QDir::toNativeSeparators(file));
            return std::nullopt;
        }
        return p;
    };
    for (const QString& c : std::as_const(candidates))
        if (std::optional<Package> p = tryFile(c))
            return p;
    // Nach Kennung im globalen Ordner (das Paket wurde dort umbenannt oder einsortiert)
    if (!parent.id.isEmpty())
        for (const QString& folder : globalFolders)
            for (const QString& file : packagesIn(folder))
                if (manifest(file).value(QStringLiteral("id")).toString() == parent.id)
                    if (std::optional<Package> p = tryFile(file))
                        return p;
    if (error)
        *error = mismatch.isEmpty() ? tr("Gesucht: %1").arg(QDir::toNativeSeparators(candidates.value(0, parent.id))) : mismatch;
    return std::nullopt;
}

Resolved resolvePackage(const Package& leaf, const QStringList& globalFolders, const TrustPolicy& policy)
{
    Resolved r = resolve(leaf, [&globalFolders](const ParentRef& ref, const Package& child, QString* error) {
        return findParent(ref, child.file, globalFolders, error);
    });
    // Vertrauen von oben nach unten: Schlüssel angenommener Ebenen gelten für die darunter
    QList<QByteArray> inherited;
    for (const Package& p : std::as_const(r.chain)) {
        Trust trust = Trust::Unsigned;
        QString reason;
        const bool accepted = accept(p, policy, inherited, &trust, &reason);
        r.trust << trust;
        if (!accepted) {
            r.error = reason;
            break;
        }
        for (const QByteArray& k : p.trustedKeys)
            if (!inherited.contains(k))
                inherited << k;
    }
    return r;
}

Resolved resolveFile(const QString& path, const QStringList& globalFolders, const TrustPolicy& policy)
{
    QString error;
    const std::optional<Package> leaf = load(path, &error);
    if (!leaf) {
        Resolved r;
        r.error = tr("Das CI-Paket %1 lässt sich nicht lesen: %2").arg(QDir::toNativeSeparators(path), error);
        return r;
    }
    return resolvePackage(*leaf, globalFolders, policy);
}

QStringList packagesIn(const QString& folder)
{
    QStringList out;
    if (folder.isEmpty() || !QFileInfo(folder).isDir())
        return out;
    const QString pattern = QStringLiteral("*.") + QLatin1String(FileSuffix);
    for (const QFileInfo& f : QDir(folder).entryInfoList({pattern}, QDir::Files, QDir::Name))
        out << f.absoluteFilePath();
    for (const QFileInfo& d : QDir(folder).entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name))
        for (const QFileInfo& f : QDir(d.absoluteFilePath()).entryInfoList({pattern}, QDir::Files, QDir::Name))
            out << f.absoluteFilePath();
    return out;
}

// --- Änderungen --------------------------------------------------------------------------------------------------

QString Change::text() const
{
    const QString what = tr("%1 «%2»").arg(kindName(kind), name);
    switch (type) {
    case Type::Added: return after.isEmpty() ? tr("Neu: %1").arg(what) : tr("Neu: %1 (%2)").arg(what, after);
    case Type::Removed: return tr("Entfernt: %1").arg(what);
    case Type::Changed:
        return before == after ? tr("Geändert: %1").arg(what) : tr("Geändert: %1 (%2 → %3)").arg(what, before, after);
    }
    return what;
}

QList<Change> diff(const QList<ResolvedElement>& before, const QList<ResolvedElement>& after)
{
    QList<Change> out;
    auto find = [](const QList<ResolvedElement>& list, const Element& e) -> const ResolvedElement* {
        for (const ResolvedElement& x : list)
            if (x.element.kind == e.kind && x.element.name == e.name)
                return &x;
        return nullptr;
    };
    for (const ResolvedElement& a : after) {
        const ResolvedElement* b = find(before, a.element);
        if (!b)
            out << Change{Change::Type::Added, a.element.kind, a.element.name, {}, describe(a.element)};
        else if (b->element != a.element)
            out << Change{Change::Type::Changed, a.element.kind, a.element.name, describe(b->element), describe(a.element)};
    }
    for (const ResolvedElement& b : before)
        if (!find(after, b.element))
            out << Change{Change::Type::Removed, b.element.kind, b.element.name, describe(b.element), {}};
    return out;
}

QString ChainChange::text() const
{
    if (before.id.isEmpty())
        return tr("%1 (%2) neu in der Kette, Version %3").arg(after.name, levelName(after.level)).arg(after.version);
    if (after.id.isEmpty())
        return tr("%1 (%2) nicht mehr in der Kette").arg(before.name, levelName(before.level));
    if (before.version == after.version)
        return tr("%1 (%2), Version %3, geändert").arg(after.name, levelName(after.level)).arg(after.version);
    return tr("%1 (%2), Version %3 → %4").arg(after.name, levelName(after.level)).arg(before.version).arg(after.version);
}

QList<ChainChange> chainChanges(const QList<ChainEntry>& before, const QList<ChainEntry>& after)
{
    QList<ChainChange> out;
    for (const ChainEntry& a : after) {
        auto it = std::find_if(before.begin(), before.end(), [&](const ChainEntry& b) { return b.id == a.id; });
        if (it == before.end())
            out << ChainChange{{}, a};
        else if (it->version != a.version || (!it->hash.isEmpty() && !a.hash.isEmpty() && it->hash != a.hash))
            out << ChainChange{*it, a};
    }
    for (const ChainEntry& b : before)
        if (std::none_of(after.begin(), after.end(), [&](const ChainEntry& a) { return a.id == b.id; }))
            out << ChainChange{b, {}};
    return out;
}

// --- Verweis im Dokument -----------------------------------------------------------------------------------------

QJsonObject Link::toJson() const
{
    QJsonArray chainJson;
    for (const ChainEntry& c : chain)
        chainJson << QJsonObject{{QStringLiteral("id"), c.id}, {QStringLiteral("name"), c.name}, {QStringLiteral("level"), levelKey(c.level)},
                                 {QStringLiteral("version"), c.version}, {QStringLiteral("hash"), c.hash}};
    QJsonArray list;
    for (const ResolvedElement& e : elements)
        list << e.toJson();
    return QJsonObject{{QStringLiteral("id"), id},
                       {QStringLiteral("name"), name},
                       {QStringLiteral("level"), levelKey(level)},
                       {QStringLiteral("version"), version},
                       {QStringLiteral("path"), path},
                       {QStringLiteral("hash"), hash},
                       {QStringLiteral("chain"), chainJson},
                       {QStringLiteral("foreignColors"), foreignColors},
                       {QStringLiteral("foreignFonts"), foreignFonts},
                       {QStringLiteral("baseStyle"), baseStyle},
                       {QStringLiteral("elements"), list}};
}

Link Link::fromJson(const QJsonObject& json)
{
    Link l;
    l.id = json.value(QStringLiteral("id")).toString();
    l.name = json.value(QStringLiteral("name")).toString();
    l.level = levelFromKey(json.value(QStringLiteral("level")).toString()).value_or(Level::Customer);
    l.version = json.value(QStringLiteral("version")).toInt();
    l.path = json.value(QStringLiteral("path")).toString();
    l.hash = json.value(QStringLiteral("hash")).toString();
    for (const QJsonValue& v : json.value(QStringLiteral("chain")).toArray()) {
        const QJsonObject c = v.toObject();
        l.chain << ChainEntry{c.value(QStringLiteral("id")).toString(), c.value(QStringLiteral("name")).toString(),
                              levelFromKey(c.value(QStringLiteral("level")).toString()).value_or(Level::Customer),
                              c.value(QStringLiteral("version")).toInt(), c.value(QStringLiteral("hash")).toString()};
    }
    l.foreignColors = json.value(QStringLiteral("foreignColors")).toBool(true);
    l.foreignFonts = json.value(QStringLiteral("foreignFonts")).toBool(true);
    l.baseStyle = json.value(QStringLiteral("baseStyle")).toString();
    for (const QJsonValue& v : json.value(QStringLiteral("elements")).toArray())
        if (const std::optional<ResolvedElement> e = ResolvedElement::fromJson(v.toObject()))
            l.elements << *e;
    return l;
}

const ResolvedElement* Link::find(Kind kind, const QString& name) const
{
    for (const ResolvedElement& e : elements)
        if (e.element.kind == kind && e.element.name == name)
            return &e;
    return nullptr;
}

bool Link::isLocked(Kind kind, const QString& name, QString* lockedBy) const
{
    const ResolvedElement* e = find(kind, name);
    if (!e || !e->element.locked)
        return false;
    if (lockedBy)
        *lockedBy = e->origin.name;
    return true;
}

QList<Color> Link::colors() const
{
    QList<Color> out;
    for (const ResolvedElement& e : elements)
        if (const std::optional<Color> c = e.element.color(); c && !out.contains(*c))
            out << *c;
    return out;
}

QList<std::pair<QString, Color>> Link::namedColors() const
{
    QList<std::pair<QString, Color>> out;
    for (const ResolvedElement& e : elements)
        if (const std::optional<Color> c = e.element.color())
            out << std::pair{e.element.name, *c};
    return out;
}

QStringList Link::fonts() const
{
    QStringList out;
    for (const ResolvedElement& e : elements) {
        if (e.element.kind != Kind::Font && e.element.kind != Kind::Paragraph && e.element.kind != Kind::Character)
            continue;
        const QString f = e.element.family();
        if (!f.isEmpty() && !out.contains(f, Qt::CaseInsensitive))
            out << f;
    }
    return out;
}

bool Link::allowsColor(const Color& color) const
{
    if (isEmpty() || foreignColors)
        return true;
    for (const ResolvedElement& e : elements)
        if (const std::optional<Color> c = e.element.color(); c && sameRgb(*c, color))
            return true;
    return false;
}

bool Link::allowsFont(const QString& family) const
{
    if (isEmpty() || foreignFonts || family.isEmpty())
        return true;
    const QString resolved = TextObject::resolvedFamily(family);
    for (const QString& f : fonts())
        if (family.compare(f, Qt::CaseInsensitive) == 0 || resolved.compare(f, Qt::CaseInsensitive) == 0
            || family.startsWith(f + QLatin1Char(' '), Qt::CaseInsensitive))
            return true;
    return false;
}

const ResolvedElement* Link::pageSetup() const
{
    const ResolvedElement* best = nullptr;
    for (const ResolvedElement& e : elements)
        if (e.element.kind == Kind::Page && (!best || int(e.origin.level) > int(best->origin.level)))
            best = &e;
    return best;
}

bool Link::differsFrom(const Resolved& resolved) const
{
    return foreignColors != resolved.foreignColors || foreignFonts != resolved.foreignFonts || baseStyle != resolved.baseStyle
           || !diff(elements, resolved.elements).isEmpty();
}

QString Link::baseParagraphStyle() const
{
    auto has = [this](const QString& name) { return !name.isEmpty() && find(Kind::Paragraph, name); };
    if (has(baseStyle))
        return baseStyle;
    for (const char* name : {"Grundtext", "Standard", "Fliesstext", "Text", "Body"})
        if (has(QString::fromUtf8(name)))
            return QString::fromUtf8(name);
    for (const ResolvedElement& e : elements)
        if (e.element.kind == Kind::Paragraph)
            return e.element.name;
    return {};
}

std::optional<Color> Link::darkestColor() const
{
    std::optional<Color> best;
    double luminance = 1000.0;
    for (const Color& c : colors()) {
        const double l = 0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b;
        if (l < luminance) {
            luminance = l;
            best = Color(c.r, c.g, c.b);
        }
    }
    return best;
}

std::optional<Color> Link::textColor() const
{
    if (const ResolvedElement* base = find(Kind::Paragraph, baseParagraphStyle()))
        if (const std::optional<Color> c = base->element.paragraphStyle().chars.color)
            return c;
    return darkestColor();
}

Link makeLink(const Resolved& resolved, const QString& path)
{
    Link l;
    if (resolved.chain.isEmpty())
        return l;
    const Package& leaf = resolved.chain.last();
    l.id = leaf.id;
    l.name = leaf.name;
    l.level = leaf.level;
    l.version = leaf.version;
    l.path = path;
    l.hash = QString::fromLatin1(leaf.fileHash.toHex());
    l.chain = resolved.chainEntries();
    l.foreignColors = resolved.foreignColors;
    l.foreignFonts = resolved.foreignFonts;
    l.baseStyle = resolved.baseStyle;
    l.elements = resolved.elements;
    return l;
}

Link linkOf(const Document& doc)
{
    return Link::fromJson(doc.masterPage().options().value(QLatin1String(DocumentKey)).toObject());
}

// --- Prüfung -----------------------------------------------------------------------------------------------------

bool fillVisible(const DrawObject& object)
{
    if (object.style().fill.type == Fill::Type::None)
        return false;
    if (const auto* t = node_cast<TextObject>(&object)) {
        // Die Füllung färbt nur Läufe ohne eigene Farbe
        for (const TextParagraph& p : t->paragraphs())
            for (const TextRun& r : p.runs)
                if (!r.text.isEmpty() && !r.format.color)
                    return true;
        return false;
    }
    return true;
}

bool strokeVisible(const DrawObject& object)
{
    const Style& s = object.style();
    if (!s.stroke || s.strokeWidth <= 0)
        return false;
    if (const auto* t = node_cast<TextObject>(&object))
        return !t->isEmpty();
    return true;
}

QString Violation::text() const
{
    switch (what) {
    case What::Fill: return tr("Füllfarbe %1 gehört nicht zum CI").arg(value);
    case What::Stroke: return tr("Konturfarbe %1 gehört nicht zum CI").arg(value);
    case What::TextColor: return tr("Textfarbe %1 gehört nicht zum CI").arg(value);
    case What::Font: return tr("Schrift «%1» gehört nicht zum CI").arg(value);
    }
    return {};
}

QList<Violation> check(const Document& doc, const Link& link)
{
    QList<Violation> out;
    if (link.isEmpty() || (link.foreignColors && link.foreignFonts))
        return out;
    auto pageOf = [&doc](NodeId id) {
        const Page* p = doc.pageOf(id);
        return !p || p->master() ? -1 : doc.pageIndex(p->id());
    };
    for (const DrawObject* o : doc.allObjects()) {
        // Gruppen und SuperClips zeichnen nichts selbst; Bilder haben eigene Farben
        if (node_cast<GroupObject>(o) || node_cast<SuperClipObject>(o) || node_cast<ImageObject>(o))
            continue;
        QList<std::pair<Violation::What, QString>> found;
        auto colorCheck = [&](Violation::What what, const Color& c) {
            if (!link.allowsColor(c)) {
                const QString hex = Color(c.r, c.g, c.b).toHex();
                if (!found.contains(std::pair{what, hex}))
                    found << std::pair{what, hex};
            }
        };
        if (!link.foreignColors) {
            // Nur, was zu sehen ist: Vorgaben ohne Wirkung (Füllung eines Texts mit eigenen Zeichenfarben, leerer
            // Text, Kontur der Breite 0) gehören nicht in die Liste
            const Style& s = o->style();
            if (fillVisible(*o)) {
                if (s.fill.type == Fill::Type::Solid)
                    colorCheck(Violation::What::Fill, s.fill.color);
                else
                    for (const GradientStop& stop : s.fill.stops)
                        colorCheck(Violation::What::Fill, stop.color);
            }
            if (strokeVisible(*o))
                colorCheck(Violation::What::Stroke, *s.stroke);
        }
        if (const auto* t = node_cast<TextObject>(o)) {
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs) {
                    if (r.text.isEmpty())
                        continue;
                    if (!link.foreignColors && r.format.color)
                        colorCheck(Violation::What::TextColor, *r.format.color);
                    if (!link.foreignFonts && !link.allowsFont(r.format.family) && !found.contains(std::pair{Violation::What::Font, r.format.family}))
                        found << std::pair{Violation::What::Font, r.format.family};
                }
        } else if (const auto* table = node_cast<TableObject>(o)) {
            const QString family = table->textFormat().family;
            if (!link.foreignFonts && !link.allowsFont(family))
                found << std::pair{Violation::What::Font, family};
        }
        for (const auto& [what, value] : std::as_const(found))
            out << Violation{what, o->id(), pageOf(o->id()), value, o->name()};
    }
    std::stable_sort(out.begin(), out.end(), [](const Violation& a, const Violation& b) { return a.page < b.page; });
    return out;
}

} // namespace vek::ci
