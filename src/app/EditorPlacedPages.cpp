// Platzierte Seiten (ROKA 02.12.): eine Seite dieses oder eines anderen Dokuments als verknüpftes Objekt

#include "Editor.h"

#include "BlendObject.h"
#include "GroupObject.h"
#include "PlacedPageObject.h"
#include "RectangleObject.h"
#include "Serialization.h"
#include "SuperClipObject.h"
#include "TextObject.h"
#include "Transaction.h"

#include <QDir>
#include <QFileInfo>
#include <QHash>
#include <QJsonArray>
#include <QSet>

#include <functional>

namespace vek {

namespace {

QList<const PlacedPageObject*> placedObjects(const Document& doc)
{
    QList<const PlacedPageObject*> out;
    for (const DrawObject* o : doc.allObjects())
        if (const auto* p = node_cast<PlacedPageObject>(o))
            out << p;
    return out;
}

// Fremde Quelle: Verweise (Klon, Verbinder, Text am Pfad, verknüpfter Effekt) auf Objekte, die nicht mitkopiert werden,
// lösen – sie meinten Objekte der anderen Datei, hier träfen sie ein beliebiges Objekt mit derselben Nummer
QJsonObject dropOuterReferences(QJsonObject json, const QSet<QString>& inside)
{
    json = serial::rewriteReferences(json, [&inside](const QString& key, const QString& target) {
               return key == QLatin1String("next") || target.isEmpty() || inside.contains(target) ? target : QStringLiteral("0");
           }).toObject();
    QJsonArray children = json.value(QStringLiteral("children")).toArray();
    for (qsizetype i = 0; i < children.size(); ++i)
        children[i] = dropOuterReferences(children[i].toObject(), inside);
    if (!children.isEmpty())
        json[QStringLiteral("children")] = children;
    return json;
}

void collectIds(const Node& node, QSet<QString>& out)
{
    out.insert(QString::number(node.id()));
    for (int i = 0; i < node.childCount(); ++i)
        collectIds(*node.child(i), out);
}

// Kopie wie in der platzierten Seite auf die Seite legen; Konturen skalieren mit (dort zeichnet der Maler sie verzerrt)
void transformCopy(DrawObject& copy, const QTransform& t)
{
    QList<std::pair<DrawObject*, bool>> flags;
    std::function<void(DrawObject&)> mark = [&](DrawObject& n) {
        if (node_cast<GroupObject>(&n) || node_cast<SuperClipObject>(&n) || node_cast<BlendObject>(&n)) {
            for (int i = 0; i < n.childCount(); ++i)
                if (auto* c = node_cast<DrawObject>(n.child(i)))
                    mark(*c);
            return;
        }
        flags << std::pair{&n, n.style().scaleWithObject};
        Style s = n.style();
        s.scaleWithObject = true;
        n.setStyle(s);
    };
    mark(copy);
    auto* clip = node_cast<SuperClipObject>(&copy);
    if (clip && !clip->contentsLocked()) {
        for (int i = 0; i < clip->childCount(); ++i)
            if (auto* c = node_cast<DrawObject>(clip->child(i)))
                c->applyTransform(t);
    } else {
        copy.applyTransform(t);
    }
    for (auto& [n, was] : flags) {
        Style s = n->style();
        s.scaleWithObject = was;
        n->setStyle(s);
    }
}

} // namespace

void Editor::setFilePath(const QString& path)
{
    if (!path.isEmpty()) {
        updatePlacedPagePaths(path);
        updateCiPath(path);
    }
    m_filePath = path;
    if (m_doc)
        m_doc->setFileName(path);
}

placed::Context Editor::placedContext() const
{
    const QString file = m_filePath.isEmpty() ? QString() : QFileInfo(m_filePath).absoluteFilePath();
    return {m_doc.get(), file, m_doc.get(), file};
}

NodeId Editor::placePage(const QString& file, NodeId pageId, QString* error)
{
    auto fail = [error](const QString& why) {
        if (error)
            *error = why;
        return InvalidNodeId;
    };
    const placed::Context ctx = placedContext();
    const QString language = m_doc->activeLanguage();
    auto object = std::make_unique<PlacedPageObject>();
    QString absolute = file.isEmpty() ? QString() : QFileInfo(file).absoluteFilePath();
    // Die eigene Datei: wie «Dieses Dokument» (der aktuelle Stand, nicht der gespeicherte)
    if (placed::sameFile(absolute, ctx.file))
        absolute.clear();
    if (!absolute.isEmpty()) {
        QString why;
        if (!placed::load(absolute, false, &why))
            return fail(why);
        object->setFile(placed::relativePath(absolute, ctx.file), absolute);
        // Verschachtelte Quellen der Datei gleich mitladen (Selbstbezug über andere Dateien erkennen)
        if (const std::shared_ptr<const Document> source = placed::cached(absolute))
            placed::refresh({source.get(), absolute, ctx.root, ctx.rootFile});
    }
    object->setSourcePage(pageId);
    const placed::Source src = placed::resolve(*object, ctx, language);
    if (!src.page)
        return fail(tr("Diese Seite gibt es in der Quelle nicht."));
    const NodeId original = src.doc->originalOf(*src.page).id();
    object->setSourcePage(original);
    const NodeId layer = activeLayer();
    if (placed::createsCycle(*object, m_doc->pageOf(layer), ctx, language))
        return fail(tr("Die Seite würde sich selbst zeigen (auch über eine andere Datei). Wählen Sie eine andere Seite."));
    object->setSourceState(src.page->size(), placed::contentBounds(placed::layers(src, true)), src.pageIndex + 1);
    if (object->isExternal())
        object->setSnapshot(placed::snapshotOf(*src.doc, original, true), placed::hashOf(*src.doc, original, true));
    // Mittig auf der aktuellen Seite, in Originalgrösse
    const QSizeF size = src.page->size();
    const QSizeF page = currentPage().size();
    object->setTransform(QTransform::fromTranslate((page.width() - size.width()) / 2.0, (page.height() - size.height()) / 2.0));
    return addObject(std::move(object), tr("Seite platzieren"));
}

placed::Source Editor::placedSource(NodeId id) const
{
    const auto* o = m_doc->findAs<PlacedPageObject>(id);
    if (!o)
        return {};
    // Objekt auf einer anderen Seite: dieselbe Auflösung (der Kontext ist immer dieses Dokument)
    return placed::resolve(*o, placedContext(), m_doc->activeLanguage());
}

bool Editor::setPlacedPageSource(NodeId id, NodeId pageId, QString* error)
{
    const auto* o = m_doc->findAs<PlacedPageObject>(id);
    if (!o || isLocked(id) || o->sourcePage() == pageId)
        return false;
    const placed::Context ctx = placedContext();
    const QString language = m_doc->activeLanguage();
    PlacedPageObject probe;
    probe.readProperties(serial::properties(*o));
    probe.setSourcePage(pageId);
    const placed::Source src = placed::resolve(probe, ctx, language);
    if (!src.page) {
        if (error)
            *error = tr("Diese Seite gibt es in der Quelle nicht.");
        return false;
    }
    if (placed::createsCycle(probe, m_doc->pageOf(id), ctx, language)) {
        if (error)
            *error = tr("Die Seite würde sich selbst zeigen (auch über eine andere Datei). Wählen Sie eine andere Seite.");
        return false;
    }
    const NodeId original = src.doc->originalOf(*src.page).id();
    const bool snapshot = o->isExternal() && !src.fromSnapshot;
    Transaction tx(*m_doc, tr("Quellseite wählen"));
    tx.modify<PlacedPageObject>(id, [&](PlacedPageObject& p) {
        p.setSourcePage(original);
        p.setSourceState(src.page->size(), placed::contentBounds(placed::layers(src, p.includeMaster())), src.pageIndex + 1);
        if (snapshot)
            p.setSnapshot(placed::snapshotOf(*src.doc, original, p.includeMaster()), placed::hashOf(*src.doc, original, p.includeMaster()));
    });
    tx.commit();
    return true;
}

bool Editor::refreshPlacedPages(bool force)
{
    const QList<const PlacedPageObject*> list = placedObjects(*m_doc);
    if (list.isEmpty())
        return false;
    const placed::Context ctx = placedContext();
    const QStringList changed = placed::refresh(ctx, force);
    // Auch ohne neu geladene Datei kann sich der Zustand ändern (Datei verschwunden, wieder da)
    bool stale = !changed.isEmpty();
    const QString language = m_doc->activeLanguage();
    for (const PlacedPageObject* o : list) {
        if (stale)
            break;
        if (!o->isExternal() || o->status() == PlacedPageObject::Status::Cycle)
            continue;
        const placed::Source src = placed::resolve(*o, ctx, language);
        stale = src.status != o->status() || (src.page && !src.fromSnapshot && src.page->size() != o->pageSize());
    }
    if (stale)
        m_doc->refreshDerived();
    return stale;
}

QStringList Editor::placedPageFiles() const
{
    return placed::linkedFiles(placedContext());
}

QList<NodeId> Editor::brokenPlacedPages() const
{
    using S = PlacedPageObject::Status;
    QList<NodeId> out;
    for (const PlacedPageObject* o : placedObjects(*m_doc))
        if (o->status() == S::Missing || o->status() == S::PageMissing || o->status() == S::Cycle)
            out << o->id();
    return out;
}

NodeId Editor::unlinkPlacedPage(NodeId id)
{
    const auto* o = m_doc->findAs<PlacedPageObject>(id);
    if (!o || isLocked(id) || !o->parent())
        return InvalidNodeId;
    const placed::Context ctx = placedContext();
    const placed::Source src = placed::resolve(*o, ctx, m_doc->activeLanguage());
    if (!src.page)
        return InvalidNodeId;
    const bool foreign = src.doc != m_doc.get();
    const QList<const Layer*> layers = placed::layers(src, o->includeMaster());
    QSet<QString> inside;
    for (const Layer* l : layers)
        for (int i = 0; i < l->childCount(); ++i)
            collectIds(*l->child(i), inside);

    auto group = std::make_unique<GroupObject>();
    QRectF bounds;
    for (const Layer* l : layers)
        for (int i = 0; i < l->childCount(); ++i) {
            const auto* c = node_cast<DrawObject>(l->child(i));
            if (!c)
                continue;
            QJsonObject json = serial::toJson(*c, serial::Ids::Keep);
            if (foreign)
                json = dropOuterReferences(json, inside);
            std::unique_ptr<Node> copy = serial::fromJson(json, serial::Ids::Drop);
            auto* d = node_cast<DrawObject>(copy.get());
            if (!d)
                continue;
            const QRectF b = c->boundingRect();
            bounds = bounds.isNull() ? b : bounds.united(b);
            if (foreign) {
                // Platzierte Seiten in der fremden Quelle: ihre Pfade galten relativ zu jener Datei, «dieses
                // Dokument» meinte jene Datei
                std::function<void(Node&)> repath = [&](Node& n) {
                    if (auto* nested = node_cast<PlacedPageObject>(&n)) {
                        QString absolute = src.file;
                        if (nested->isExternal()) {
                            const QStringList candidates = placed::candidatePaths(*nested, src.file);
                            absolute = candidates.value(0);
                            for (const QString& path : candidates)
                                if (QFileInfo(path).isFile()) {
                                    absolute = path;
                                    break;
                                }
                        }
                        if (placed::sameFile(absolute, ctx.file))
                            nested->setFile(QString(), QString());
                        else if (!absolute.isEmpty())
                            nested->setFile(placed::relativePath(absolute, ctx.file), QFileInfo(absolute).absoluteFilePath());
                    }
                    for (int k = 0; k < n.childCount(); ++k)
                        repath(*n.child(k));
                };
                repath(*d);
            }
            transformCopy(*d, o->transform());
            attachDetachedChild(*group, std::move(copy));
        }
    if (group->childCount() == 0)
        return InvalidNodeId;

    std::unique_ptr<DrawObject> result = std::move(group);
    const QRectF frame = o->frame();
    if (!frame.adjusted(-0.01, -0.01, 0.01, 0.01).contains(bounds)) {
        // Ragt über den Rahmen: wie in der platzierten Seite beschnitten (SuperClip mit unsichtbarem Rahmen)
        auto clip = std::make_unique<SuperClipObject>();
        auto box = std::make_unique<RectangleObject>(frame.size());
        Style none;
        none.fill = Fill::none();
        none.stroke.reset();
        box->setStyle(none);
        box->setTransform(QTransform::fromTranslate(frame.x(), frame.y()));
        box->applyTransform(o->transform());
        clip->setFrameHidden(true);
        attachDetachedChild(*clip, std::move(box));
        attachDetachedChild(*clip, std::move(result));
        result = std::move(clip);
    }

    Transaction tx(*m_doc, tr("Verknüpfung lösen"));
    const NodeId parent = o->parent()->id();
    const int index = o->indexInParent();
    tx.remove(id);
    const NodeId made = tx.insert(parent, index, std::move(result));
    // Textketten der Quelle auch in der Kopie (serial::fromJson löst «next» beim Kopieren)
    QHash<NodeId, NodeId> copies; // Original -> Kopie
    QList<const TextObject*> texts;
    std::function<void(const Node&)> walk = [&](const Node& n) {
        if (n.copiedFrom() != InvalidNodeId)
            copies.insert(n.copiedFrom(), n.id());
        if (const auto* t = node_cast<TextObject>(&n))
            texts << t;
        for (int i = 0; i < n.childCount(); ++i)
            walk(*n.child(i));
    };
    if (const Node* inserted = m_doc->find(made))
        walk(*inserted);
    QList<std::pair<NodeId, NodeId>> links;
    for (const TextObject* t : std::as_const(texts))
        if (const auto* original = src.doc->findAs<TextObject>(t->copiedFrom()); original && copies.contains(original->nextFrame()))
            links << std::pair{t->id(), copies.value(original->nextFrame())};
    for (const auto& [from, to] : std::as_const(links))
        tx.modify<TextObject>(from, [to](TextObject& t) { t.setNextFrame(to); });
    tx.commit();
    setSelection({made});
    return made;
}

namespace {

const QString kClipboardSource = QStringLiteral("clipboardSource");

// fn auf jede platzierte Seite im Baum (JSON) anwenden
QJsonObject mapPlacedJson(QJsonObject json, const std::function<QJsonObject(QJsonObject)>& fn)
{
    if (json.value(QStringLiteral("type")).toString() == QLatin1String("placedpage"))
        json = fn(json);
    QJsonArray children = json.value(QStringLiteral("children")).toArray();
    for (qsizetype i = 0; i < children.size(); ++i)
        children[i] = mapPlacedJson(children[i].toObject(), fn);
    if (!children.isEmpty())
        json[QStringLiteral("children")] = children;
    return json;
}

} // namespace

QJsonObject Editor::placedPagesForClipboard(const QJsonObject& json) const
{
    const QString token = QString::number(quintptr(m_doc.get()));
    const QString file = placedContext().file;
    return mapPlacedJson(json, [&](QJsonObject o) {
        if (o.value(QStringLiteral("file")).toString().isEmpty() && o.value(QStringLiteral("fileAbsolute")).toString().isEmpty())
            o[kClipboardSource] = QJsonObject{{QStringLiteral("doc"), token}, {QStringLiteral("file"), file}};
        return o;
    });
}

QJsonObject Editor::placedPagesFromClipboard(const QJsonObject& json) const
{
    const QString token = QString::number(quintptr(m_doc.get()));
    const QString host = placedContext().file;
    return mapPlacedJson(json, [&](QJsonObject o) {
        const QJsonObject source = o.take(kClipboardSource).toObject();
        if (source.isEmpty() || source.value(QStringLiteral("doc")).toString() == token)
            return o;
        const QString file = source.value(QStringLiteral("file")).toString();
        if (file.isEmpty()) {
            // Aus einem ungespeicherten Dokument: hier gibt es die Seite nicht
            o[QStringLiteral("sourcePage")] = QStringLiteral("0");
        } else if (!placed::sameFile(file, host)) {
            o[QStringLiteral("file")] = placed::relativePath(file, host);
            o[QStringLiteral("fileAbsolute")] = file;
            placed::load(file);
        }
        return o;
    });
}

void Editor::updatePlacedPagePaths(const QString& filePath)
{
    if (!m_doc)
        return;
    const QList<const PlacedPageObject*> list = placedObjects(*m_doc);
    if (list.isEmpty())
        return;
    const QString host = QFileInfo(filePath).absoluteFilePath();
    const placed::Context ctx = placedContext(); // noch der bisherige Speicherort
    QList<std::pair<NodeId, std::pair<QString, QString>>> updates;
    for (const PlacedPageObject* o : list) {
        if (!o->isExternal())
            continue;
        QString absolute;
        const QStringList candidates = placed::candidatePaths(*o, ctx.file);
        for (const QString& path : candidates)
            if (placed::cached(path) || QFileInfo(path).isFile()) {
                absolute = path;
                break;
            }
        if (absolute.isEmpty())
            absolute = o->absoluteFile().isEmpty() ? candidates.value(0) : o->absoluteFile();
        if (absolute.isEmpty())
            continue;
        absolute = QFileInfo(absolute).absoluteFilePath();
        const QString relative = placed::relativePath(absolute, host);
        if (relative != o->file() || absolute != o->absoluteFile())
            updates << std::pair{o->id(), std::pair{relative, absolute}};
    }
    if (updates.isEmpty())
        return;
    Transaction tx(*m_doc, QString());
    for (const auto& [id, paths] : std::as_const(updates))
        tx.modify<PlacedPageObject>(id, [&paths](PlacedPageObject& p) { p.setFile(paths.first, paths.second); });
    tx.commitWithoutUndo();
}

} // namespace vek
