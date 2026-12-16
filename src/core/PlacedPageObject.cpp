#include "PlacedPageObject.h"

#include "Document.h"
#include "DocumentIO.h"
#include "Page.h"
#include "Serialization.h"

#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMutex>
#include <QSet>

#include <algorithm>
#include <map>
#include <set>
#include <tuple>

namespace vek {

namespace {

// Wie Editor::desktopLayerName(): Ablage neben dem Papier, gehört nie zur Seite
const QString kDesktopLayer = QStringLiteral("Arbeitsfläche");

const QString kFile = QStringLiteral("file");
const QString kAbsolute = QStringLiteral("fileAbsolute");
const QString kPage = QStringLiteral("sourcePage");
const QString kClip = QStringLiteral("clipToPage");
const QString kMaster = QStringLiteral("includeMaster");
const QString kPageSize = QStringLiteral("pageSize");
const QString kContent = QStringLiteral("content");
const QString kNumber = QStringLiteral("pageNumber");
const QString kSnapshot = QStringLiteral("snapshot");
const QString kHash = QStringLiteral("sourceHash");

} // namespace

PlacedPageObject::PlacedPageObject()
{
    // Ohne Hintergrund und Rahmenlinie: man sieht nur die Seite
    Style s = style();
    s.fill = Fill::none();
    s.stroke.reset();
    setStyle(s);
}

QRectF PlacedPageObject::frame() const
{
    const QRectF page(QPointF(0, 0), m_pageSize);
    if (m_clipToPage || m_content.isEmpty())
        return page;
    return m_content;
}

QPainterPath PlacedPageObject::localPath() const
{
    QPainterPath p;
    p.addRect(frame());
    return p;
}

bool PlacedPageObject::hitTest(const QPointF& point, double tolerance, bool /*treatAsFilled*/) const
{
    return DrawObject::hitTest(point, tolerance, true);
}

void PlacedPageObject::setSnapshot(const QJsonObject& snapshot, const QString& hash) const
{
    m_snapshot = snapshot;
    m_sourceHash = hash;
    m_snapshotDoc.reset();
}

std::shared_ptr<const Document> PlacedPageObject::snapshotDocument() const
{
    if (!m_snapshotDoc && !m_snapshot.isEmpty()) {
        std::unique_ptr<Node> root = serial::fromJson(m_snapshot, serial::Ids::Keep);
        if (root)
            if (std::unique_ptr<Document> doc = Document::fromTree(std::move(root)))
                m_snapshotDoc = std::shared_ptr<const Document>(std::move(doc));
    }
    return m_snapshotDoc;
}

QList<PropertyDescriptor> PlacedPageObject::propertyDescriptors() const
{
    using K = PropertyDescriptor::Kind;
    PropertyDescriptor clip;
    clip.id = kClip;
    clip.label = QObject::tr("Auf die Seite beschneiden (aus: auf den Inhalt)");
    clip.icon = QStringLiteral("bitmap-crop");
    clip.kind = K::Toggle;
    clip.separatorBefore = true;
    PropertyDescriptor master;
    master.id = kMaster;
    master.label = QObject::tr("Objekte der Masterseite einbeziehen");
    master.icon = QStringLiteral("page-from-master");
    master.kind = K::Toggle;
    return {clip, master};
}

QVariant PlacedPageObject::propertyValue(const QString& id) const
{
    if (id == kClip)
        return m_clipToPage;
    if (id == kMaster)
        return m_includeMaster;
    if (id == kPage)
        return QString::number(m_page);
    return {};
}

bool PlacedPageObject::setPropertyValue(const QString& id, const QVariant& value)
{
    if (id == kClip)
        m_clipToPage = value.toBool();
    else if (id == kMaster)
        m_includeMaster = value.toBool();
    else if (id == kPage)
        m_page = value.toString().toULongLong();
    else
        return false;
    return true;
}

void PlacedPageObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    if (!m_file.isEmpty())
        out[kFile] = m_file;
    if (!m_absoluteFile.isEmpty())
        out[kAbsolute] = m_absoluteFile;
    // Keine Verweis-Eigenschaft (serial::referenceKeys): Kopien zeigen weiter auf dieselbe Quellseite
    out[kPage] = QString::number(m_page);
    if (!m_clipToPage)
        out[kClip] = false;
    if (!m_includeMaster)
        out[kMaster] = false;
    out[kPageSize] = QJsonArray{m_pageSize.width(), m_pageSize.height()};
    if (!m_content.isEmpty())
        out[kContent] = QJsonArray{m_content.x(), m_content.y(), m_content.width(), m_content.height()};
    if (m_pageNumber > 0)
        out[kNumber] = m_pageNumber;
    if (!m_snapshot.isEmpty()) {
        out[kSnapshot] = m_snapshot;
        out[kHash] = m_sourceHash;
    }
}

void PlacedPageObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_file = in.value(kFile).toString();
    m_absoluteFile = in.value(kAbsolute).toString();
    m_page = in.value(kPage).toString().toULongLong();
    m_clipToPage = in.value(kClip).toBool(true);
    m_includeMaster = in.value(kMaster).toBool(true);
    const QJsonArray size = in.value(kPageSize).toArray();
    m_pageSize = size.size() == 2 ? QSizeF(size[0].toDouble(), size[1].toDouble()) : QSizeF(210.0, 297.0);
    const QJsonArray content = in.value(kContent).toArray();
    m_content = content.size() == 4 ? QRectF(content[0].toDouble(), content[1].toDouble(), content[2].toDouble(), content[3].toDouble())
                                    : QRectF();
    m_pageNumber = in.value(kNumber).toInt(0);
    // Schnappschuss nur ersetzen, wenn er sich geändert hat (Rückgängig beim Verschieben baut sonst jedes Mal neu)
    const QString hash = in.value(kHash).toString();
    if (hash != m_sourceHash || (hash.isEmpty() && !m_snapshot.isEmpty()))
        setSnapshot(in.value(kSnapshot).toObject(), hash);
}

namespace placed {

namespace {

QString normalized(const QString& path)
{
    QString p = QDir::cleanPath(QFileInfo(path).absoluteFilePath());
#ifdef Q_OS_WIN
    p = p.toLower();
#endif
    return p;
}

struct Entry {
    std::shared_ptr<const Document> doc;
    QDateTime modified;
    qint64 size = -1;
    bool missing = false; // fehlt oder liess sich nicht lesen
    QString error;
};

QRecursiveMutex& cacheMutex()
{
    static QRecursiveMutex mutex;
    return mutex;
}

std::map<QString, Entry>& cache()
{
    static std::map<QString, Entry> entries;
    return entries;
}

void markMissing(const QString& path, const QString& error)
{
    QMutexLocker lock(&cacheMutex());
    Entry& e = cache()[normalized(path)];
    e.doc.reset();
    e.missing = true;
    e.error = error;
}

// Alle platzierten Seiten unter node (auch in Gruppen und SuperClips)
void collectPlaced(const Node& node, QList<const PlacedPageObject*>& out)
{
    if (const auto* p = node_cast<PlacedPageObject>(&node))
        out << p;
    for (int i = 0; i < node.childCount(); ++i)
        collectPlaced(*node.child(i), out);
}

QString md5(const QByteArray& data)
{
    return QString::fromLatin1(QCryptographicHash::hash(data, QCryptographicHash::Md5).toHex());
}

} // namespace

bool sameFile(const QString& a, const QString& b)
{
    return !a.isEmpty() && !b.isEmpty() && normalized(a) == normalized(b);
}

QString relativePath(const QString& absolute, const QString& hostFile)
{
    if (absolute.isEmpty() || hostFile.isEmpty())
        return {};
    const QString rel = QFileInfo(hostFile).absoluteDir().relativeFilePath(QFileInfo(absolute).absoluteFilePath());
    // Anderes Laufwerk: Qt liefert den absoluten Pfad zurück
    if (QDir::isAbsolutePath(rel))
        return {};
    return rel;
}

QStringList candidatePaths(const PlacedPageObject& o, const QString& hostFile)
{
    QStringList out;
    auto add = [&out](const QString& path) {
        if (path.isEmpty())
            return;
        const QString clean = QDir::cleanPath(path);
        for (const QString& known : std::as_const(out))
            if (sameFile(known, clean))
                return;
        out << clean;
    };
    if (!o.file().isEmpty()) {
        if (QDir::isAbsolutePath(o.file()))
            add(o.file());
        else if (!hostFile.isEmpty())
            add(QFileInfo(hostFile).absoluteDir().absoluteFilePath(o.file()));
    }
    add(o.absoluteFile());
    return out;
}

std::shared_ptr<const Document> cached(const QString& absolutePath)
{
    QMutexLocker lock(&cacheMutex());
    const auto it = cache().find(normalized(absolutePath));
    return it == cache().end() ? nullptr : it->second.doc;
}

bool missing(const QString& absolutePath)
{
    QMutexLocker lock(&cacheMutex());
    const auto it = cache().find(normalized(absolutePath));
    return it != cache().end() && it->second.missing;
}

bool load(const QString& absolutePath, bool force, QString* error)
{
    const QFileInfo info(absolutePath);
    if (!info.isFile()) {
        const QString why = QObject::tr("Die Datei %1 fehlt.").arg(QDir::toNativeSeparators(absolutePath));
        markMissing(absolutePath, why);
        if (error)
            *error = why;
        return false;
    }
    const QString key = normalized(absolutePath);
    {
        QMutexLocker lock(&cacheMutex());
        const auto it = cache().find(key);
        if (!force && it != cache().end() && it->second.doc && it->second.modified == info.lastModified() && it->second.size == info.size())
            return true;
    }
    // Ohne Sperre laden: das neue Dokument löst beim Aufbau seine eigenen platzierten Seiten auf (ohne Dateizugriff)
    QString why;
    std::unique_ptr<Document> doc = io::load(info.absoluteFilePath(), &why);
    QMutexLocker lock(&cacheMutex());
    Entry& e = cache()[key];
    e.modified = info.lastModified();
    e.size = info.size();
    if (!doc) {
        e.doc.reset();
        e.missing = true;
        e.error = why;
        if (error)
            *error = why;
        return false;
    }
    doc->setFileName(info.absoluteFilePath());
    e.doc = std::shared_ptr<const Document>(std::move(doc));
    e.missing = false;
    e.error.clear();
    return true;
}

void clearCache()
{
    QMutexLocker lock(&cacheMutex());
    cache().clear();
}

Source resolve(const PlacedPageObject& o, const Context& ctx, const QString& language)
{
    using Status = PlacedPageObject::Status;
    Source s;
    if (!o.isExternal()) {
        s.doc = ctx.doc;
        s.file = ctx.file;
    } else {
        const QStringList paths = candidatePaths(o, ctx.file);
        for (const QString& path : paths) {
            if (ctx.root && sameFile(path, ctx.rootFile)) {
                // Verweis auf das geöffnete Dokument selbst: dessen Stand, nicht der auf der Platte
                s.doc = ctx.root;
                s.file = ctx.rootFile;
                break;
            }
            if (std::shared_ptr<const Document> d = cached(path)) {
                s.holder = d;
                s.doc = d.get();
                s.file = path;
                break;
            }
        }
        if (!s.doc) {
            const bool gone = !paths.isEmpty() && std::all_of(paths.cbegin(), paths.cend(), [](const QString& p) { return missing(p); });
            s.status = gone ? Status::Missing : Status::Unresolved;
            if (std::shared_ptr<const Document> snap = o.snapshotDocument()) {
                s.holder = snap;
                s.doc = snap.get();
                s.file = paths.value(0);
                s.fromSnapshot = true;
            }
        }
    }
    if (!s.doc)
        return s;
    const Page* original = s.doc->findAs<Page>(o.sourcePage());
    if (original && original->isVariant())
        original = &s.doc->originalOf(*original);
    if (!original || original->master() || original->isVariant()) {
        if (!s.fromSnapshot)
            s.status = Status::PageMissing;
        return s;
    }
    for (int i = 0; i < s.doc->originalPageCount(); ++i)
        if (&s.doc->originalPage(i) == original) {
            s.pageIndex = i;
            break;
        }
    s.page = original;
    if (!language.isEmpty() && language != s.doc->originalLanguage())
        if (const Page* v = s.doc->variant(original->id(), language))
            s.page = v;
    if (!s.fromSnapshot)
        s.status = Status::Ok;
    return s;
}

QList<const Layer*> layers(const Source& source, bool includeMaster)
{
    QList<const Layer*> out;
    if (!source.doc || !source.page)
        return out;
    auto add = [&out](const Page& page) {
        for (int i = 0; i < page.childCount(); ++i)
            if (const auto* l = node_cast<Layer>(page.child(i)); l && l->visible() && !(page.master() && l->name() == kDesktopLayer))
                out << l;
    };
    if (includeMaster)
        add(source.doc->masterPage());
    add(*source.page);
    return out;
}

QRectF contentBounds(const QList<const Layer*>& layers)
{
    QRectF r;
    for (const Layer* l : layers)
        for (int i = 0; i < l->childCount(); ++i)
            if (const auto* o = node_cast<DrawObject>(l->child(i))) {
                const QRectF b = o->boundingRect();
                if (b.isValid() || b.width() > 0 || b.height() > 0)
                    r = r.isNull() ? b : r.united(b);
            }
    return r;
}

bool createsCycle(const PlacedPageObject& candidate, const Page* hostPage, const Context& ctx, const QString& language)
{
    if (!hostPage || !ctx.doc)
        return false;
    const Document* target = ctx.doc;
    std::set<std::tuple<const Document*, const Page*, bool>> visited;
    std::function<bool(const Source&, bool, const Context&, int)> visit = [&](const Source& src, bool master, const Context& outer,
                                                                             int depth) -> bool {
        if (!src.doc || !src.page || depth > 32)
            return false;
        if (src.doc == target && (src.page == hostPage || (master && &src.doc->masterPage() == hostPage)))
            return true;
        if (!visited.insert({src.doc, src.page, master}).second)
            return false;
        const Context inner = src.context(outer);
        QList<const PlacedPageObject*> nested;
        for (const Layer* l : layers(src, master))
            collectPlaced(*l, nested);
        for (const PlacedPageObject* y : std::as_const(nested))
            if (visit(resolve(*y, inner, language), y->includeMaster(), inner, depth + 1))
                return true;
        return false;
    };
    return visit(resolve(candidate, ctx, language), candidate.includeMaster(), ctx, 0);
}

QStringList refresh(const Context& ctx, bool force)
{
    QStringList changed;
    if (!ctx.doc)
        return changed;
    QSet<QString> seen;
    std::function<void(const Document&, const QString&, int)> walk = [&](const Document& doc, const QString& file, int depth) {
        if (depth > 16)
            return;
        QList<const PlacedPageObject*> list;
        collectPlaced(doc.root(), list);
        for (const PlacedPageObject* p : std::as_const(list)) {
            if (!p->isExternal())
                continue;
            const QStringList paths = candidatePaths(*p, file);
            QString found;
            bool isRoot = false;
            for (const QString& path : paths) {
                if (ctx.root && sameFile(path, ctx.rootFile)) {
                    isRoot = true;
                    break;
                }
                if (QFileInfo(path).isFile()) {
                    found = path;
                    break;
                }
            }
            if (isRoot)
                continue;
            if (found.isEmpty()) {
                for (const QString& path : paths)
                    markMissing(path, QObject::tr("Die Datei %1 fehlt.").arg(QDir::toNativeSeparators(path)));
                continue;
            }
            const QString key = normalized(found);
            if (seen.contains(key))
                continue;
            seen.insert(key);
            const std::shared_ptr<const Document> before = cached(found);
            load(found, force);
            const std::shared_ptr<const Document> after = cached(found);
            if (after != before)
                changed << found;
            if (after)
                walk(*after, found, depth + 1);
        }
    };
    walk(*ctx.doc, ctx.file, 0);
    return changed;
}

QStringList linkedFiles(const Context& ctx)
{
    QStringList out;
    if (!ctx.doc)
        return out;
    QSet<QString> seen;
    std::function<void(const Document&, const QString&, int)> walk = [&](const Document& doc, const QString& file, int depth) {
        if (depth > 16)
            return;
        QList<const PlacedPageObject*> list;
        collectPlaced(doc.root(), list);
        for (const PlacedPageObject* p : std::as_const(list)) {
            if (!p->isExternal())
                continue;
            for (const QString& path : candidatePaths(*p, file)) {
                if (ctx.root && sameFile(path, ctx.rootFile))
                    break;
                const std::shared_ptr<const Document> d = cached(path);
                if (!d)
                    continue;
                if (!seen.contains(normalized(path))) {
                    seen.insert(normalized(path));
                    out << QFileInfo(path).absoluteFilePath();
                    walk(*d, path, depth + 1);
                }
                break;
            }
        }
    };
    walk(*ctx.doc, ctx.file, 0);
    return out;
}

void resolveAll(const Document& doc)
{
    QList<const PlacedPageObject*> list;
    collectPlaced(doc.root(), list);
    if (list.isEmpty())
        return;
    const QString file = doc.fileName().isEmpty() ? QString() : QFileInfo(doc.fileName()).absoluteFilePath();
    const Context ctx{&doc, file, &doc, file};
    const QString language = doc.activeLanguage();
    for (const PlacedPageObject* o : std::as_const(list)) {
        const Source s = resolve(*o, ctx, language);
        PlacedPageObject::Status status = s.status;
        if (s.page && createsCycle(*o, doc.pageOf(o->id()), ctx, language))
            status = PlacedPageObject::Status::Cycle;
        o->setStatus(status);
        if (!s.page || s.fromSnapshot)
            continue;
        const QRectF content = o->clipToPage() ? o->contentRect() : contentBounds(layers(s, o->includeMaster()));
        o->setSourceState(s.page->size(), content, s.pageIndex + 1);
        // Fremde Datei: Schnappschuss nachführen, wenn sich die Quelle geändert hat
        if (o->isExternal() && s.doc != &doc) {
            const NodeId original = s.doc->originalOf(*s.page).id();
            const QString hash = hashOf(*s.doc, original, o->includeMaster());
            if (hash != o->sourceHash())
                o->setSnapshot(snapshotOf(*s.doc, original, o->includeMaster()), hash);
        }
    }
}

QJsonObject snapshotOf(const Document& doc, NodeId originalPage, bool includeMaster)
{
    const Page* original = doc.findAs<Page>(originalPage);
    if (!original)
        return {};
    QJsonObject master = serial::toJson(doc.masterPage(), serial::Ids::Keep);
    // Masterseite: ohne Arbeitsfläche; ohne Masterseite nur die unsichtbaren Ebenen (Symboldefinitionen)
    QJsonArray layers;
    for (const QJsonValue& v : master.value(QStringLiteral("children")).toArray()) {
        const QJsonObject layer = v.toObject();
        const bool visible = layer.value(QStringLiteral("visible")).toBool(true);
        if (layer.value(QStringLiteral("name")).toString() == kDesktopLayer || (!includeMaster && visible))
            continue;
        layers.append(layer);
    }
    if (layers.isEmpty())
        master.remove(QStringLiteral("children"));
    else
        master[QStringLiteral("children")] = layers;
    // Seitenhintergrund (auch ein Bild daraus) gehört nicht zur platzierten Seite
    QJsonObject options = master.value(QStringLiteral("options")).toObject();
    for (const QString& key : options.keys())
        if (key.startsWith(QLatin1String("doc/background/")))
            options.remove(key);
    if (master.contains(QStringLiteral("options")))
        master[QStringLiteral("options")] = options;
    QJsonArray pages{master, serial::toJson(*original, serial::Ids::Keep)};
    for (const Page* v : doc.variants(originalPage))
        pages.append(serial::toJson(*v, serial::Ids::Keep));
    QJsonObject root;
    root[QStringLiteral("type")] = doc.root().typeName();
    root[QStringLiteral("id")] = QString::number(doc.root().id());
    root[QStringLiteral("children")] = pages;
    return root;
}

QString hashOf(const Document& doc, NodeId originalPage, bool includeMaster)
{
    const Page* original = doc.findAs<Page>(originalPage);
    if (!original)
        return {};
    QString all = doc.contentHash(doc.masterPage()) + doc.contentHash(*original);
    for (const Page* v : doc.variants(originalPage))
        all += doc.contentHash(*v);
    all += includeMaster ? QLatin1Char('m') : QLatin1Char('-');
    return md5(all.toLatin1());
}

} // namespace placed

} // namespace vek
