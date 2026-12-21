#include "Document.h"

#include <functional>

#include <QCryptographicHash>
#include <QSet>
#include <QLocale>
#include <QFileInfo>
#include <QDate>
#include <QJsonArray>
#include <QJsonDocument>

#include "BaselineGrid.h"
#include "CiCascade.h"

#include "CloneObject.h"
#include "PlacedPageObject.h"

#include "Serialization.h"
#include "StyleSheet.h"
#include "TextObject.h"
#include "ConnectorObject.h"
#include "QrBillObject.h"
#include "TemplateFields.h"

namespace vek {

Document::Document(const QSizeF& pageSize, QObject* parent)
    : Document(std::make_unique<DocumentRoot>(), parent)
{
    insertNode(m_root->id(), -1, createPage(pageSize, tr("Master-Ebene 1"), true));
    insertNode(m_root->id(), -1, createPage(pageSize, tr("Ebene 1")));
}

Document::Document(std::unique_ptr<DocumentRoot> root, QObject* parent)
    : QObject(parent), m_root(std::move(root))
{
    indexSubtree(*m_root);
    updateTextFlow();
}

namespace {

// Grösste Id in einem Teil der Etiketten-Optionen (JSON-Texte): «id», «parent», Schlüssel von «p», Einträge von «rm», Werte von «bind»
NodeId maxIdIn(const QJsonValue& v, const QString& key = QString())
{
    NodeId best = 0;
    auto asId = [](const QJsonValue& x) -> NodeId { return x.isString() ? NodeId(x.toString().toULongLong()) : NodeId(0); };
    if (v.isObject()) {
        const QJsonObject o = v.toObject();
        for (auto it = o.begin(); it != o.end(); ++it) {
            if ((it.key() == QLatin1String("id") || it.key() == QLatin1String("parent")) && it->isString())
                best = std::max(best, asId(*it));
            if (key == QLatin1String("p") || key == QLatin1String("bind"))
                best = std::max(best, key == QLatin1String("p") ? NodeId(it.key().toULongLong()) : asId(*it));
            best = std::max(best, maxIdIn(*it, it.key()));
        }
    } else if (v.isArray()) {
        for (const QJsonValue& c : v.toArray()) {
            if (key == QLatin1String("rm"))
                best = std::max(best, asId(c));
            best = std::max(best, maxIdIn(c, key == QLatin1String("rm") ? QString() : key));
        }
    }
    return best;
}

} // namespace

NodeId Document::labelOptionIds(const QJsonObject& options)
{
    NodeId best = 0;
    for (const char* key : {"doc/label/table", "doc/label/design", "doc/label/designs"}) {
        const QString text = options.value(QLatin1String(key)).toString();
        if (text.isEmpty())
            continue;
        const QJsonDocument parsed = QJsonDocument::fromJson(text.toUtf8());
        best = std::max(best, maxIdIn(parsed.isArray() ? QJsonValue(parsed.array()) : QJsonValue(parsed.object())));
    }
    return best;
}

std::unique_ptr<Document> Document::fromTree(std::unique_ptr<Node> root, QString* error)
{
    auto fail = [error](const QString& msg) {
        if (error)
            *error = msg;
        return std::unique_ptr<Document>();
    };
    auto* typedRoot = node_cast<DocumentRoot>(root.get());
    if (!typedRoot)
        return fail(tr("Die Wurzel ist kein Dokument."));
    if (root->childCount() < 2 || !node_cast<Page>(root->child(0))->master())
        return fail(tr("Masterseite oder Seiten fehlen."));
    for (int i = 1; i < root->childCount(); ++i) {
        if (node_cast<Page>(root->child(i))->master())
            return fail(tr("Mehr als eine Masterseite."));
    }
    root.release();
    std::unique_ptr<Document> doc(new Document(std::unique_ptr<DocumentRoot>(typedRoot), nullptr));
    // Etiketten: Ids, die nur in den Optionen der Masterseite stehen (Abweichungen, Gestaltung), nicht doppelt vergeben
    doc->reserveIds(labelOptionIds(doc->masterPage().options()) + 1);
    return doc;
}

Document::~Document() = default;

const Page& Document::masterPage() const
{
    return *static_cast<const Page*>(m_root->child(0));
}

int Document::pageCount() const
{
    ensurePageList();
    return int(m_pages.size());
}

const Page& Document::page(int index) const
{
    ensurePageList();
    return *m_pages[std::size_t(index)];
}

int Document::pageIndex(NodeId pageId) const
{
    ensurePageList();
    const auto it = m_pageIndex.find(pageId);
    return it == m_pageIndex.end() ? -1 : it->second;
}

void Document::ensurePageList() const
{
    if (!m_listDirty)
        return;
    m_listDirty = false;
    m_originals.clear();
    m_pages.clear();
    m_pageIndex.clear();
    for (int i = 1; i < m_root->childCount(); ++i)
        if (const auto* p = node_cast<Page>(m_root->child(i)); p && !p->master() && !p->isVariant())
            m_originals.push_back(p);
    const QString language = activeLanguage();
    if (!isMultilingual() || language == originalLanguage()) {
        m_pages = m_originals;
    } else {
        std::unordered_map<NodeId, const Page*> found;
        for (int i = 1; i < m_root->childCount(); ++i)
            if (const auto* p = node_cast<Page>(m_root->child(i)); p && p->isVariant() && p->language() == language)
                found[p->variantOf()] = p;
        for (const Page* o : m_originals) {
            const auto it = found.find(o->id());
            m_pages.push_back(it != found.end() ? it->second : o);
        }
    }
    for (std::size_t i = 0; i < m_pages.size(); ++i)
        m_pageIndex[m_pages[i]->id()] = int(i);
}

QStringList Document::languages() const
{
    QStringList out;
    if (m_root->childCount() == 0)
        return out;
    for (const QJsonValue& v : masterPage().options().value(QStringLiteral("languages")).toArray())
        if (const QString code = v.toString(); !code.isEmpty() && !out.contains(code))
            out << code;
    return out;
}

QString Document::originalLanguage() const
{
    return languages().value(0);
}

QString Document::activeLanguage() const
{
    const QStringList all = languages();
    return !m_language.isEmpty() && all.contains(m_language) ? m_language : all.value(0);
}

void Document::setActiveLanguage(const QString& code)
{
    const QString wanted = code == originalLanguage() ? QString() : code;
    if (wanted == m_language || (!wanted.isEmpty() && !languages().contains(wanted)))
        return;
    m_language = wanted;
    m_listDirty = true;
    // Platzierte Seiten zeigen die Fassung der neuen Sprache (Rahmen, Nummer)
    placed::resolveAll(*this);
    emit languageChanged();
    emit changed();
}

int Document::originalPageCount() const
{
    ensurePageList();
    return int(m_originals.size());
}

const Page& Document::originalPage(int index) const
{
    ensurePageList();
    return *m_originals[std::size_t(index)];
}

const Page* Document::variant(NodeId originalId, const QString& language) const
{
    for (int i = 1; i < m_root->childCount(); ++i)
        if (const auto* p = node_cast<Page>(m_root->child(i)); p && p->variantOf() == originalId && p->language() == language)
            return p;
    return nullptr;
}

QList<const Page*> Document::variants(NodeId originalId) const
{
    QList<const Page*> out;
    for (int i = 1; i < m_root->childCount(); ++i)
        if (const auto* p = node_cast<Page>(m_root->child(i)); p && p->variantOf() == originalId)
            out << p;
    return out;
}

const Page& Document::page(int index, const QString& language) const
{
    const Page& original = originalPage(index);
    if (language.isEmpty() || language == originalLanguage())
        return original;
    const Page* v = variant(original.id(), language);
    return v ? *v : original;
}

const Page& Document::originalOf(const Page& page) const
{
    if (!page.isVariant())
        return page;
    const Page* original = findAs<Page>(page.variantOf());
    return original ? *original : page;
}

QString Document::languageOf(const Page& page) const
{
    return page.isVariant() ? page.language() : originalLanguage();
}

Document::VariantState Document::variantState(int index, const QString& language) const
{
    if (index < 0 || index >= originalPageCount() || !isMultilingual() || language.isEmpty() || language == originalLanguage())
        return VariantState::Original;
    const Page& original = originalPage(index);
    const Page* v = variant(original.id(), language);
    if (!v)
        return VariantState::Missing;
    if (v->sourceHash() != contentHash(original))
        return VariantState::Outdated;
    return v->translated() ? VariantState::Translated : VariantState::Copy;
}

QString Document::contentHash(const Page& page) const
{
    const auto rev = m_pageRevision.find(page.id());
    const quint64 revision = rev == m_pageRevision.end() ? 0 : rev->second;
    if (const auto it = m_hashes.find(page.id()); it != m_hashes.end() && it->second.first == revision)
        return it->second.second;
    QJsonObject json = serial::toJson(page, serial::Ids::Keep);
    // Nur der Inhalt zählt, nicht Name und Angaben zur Sprachfassung
    for (const QString& key : {QStringLiteral("language"), QStringLiteral("variantOf"), QStringLiteral("translated"),
                               QStringLiteral("sourceHash"), QStringLiteral("sourceSnapshot"), QStringLiteral("name")})
        json.remove(key);
    const QString hash = QString::fromLatin1(
        QCryptographicHash::hash(QJsonDocument(json).toJson(QJsonDocument::Compact), QCryptographicHash::Md5).toHex());
    m_hashes[page.id()] = {revision, hash};
    return hash;
}

void Document::touchNode(NodeId id)
{
    const Node* n = find(id);
    if (!n)
        return;
    if (node_cast<Page>(n) || n == m_root.get())
        m_listDirty = true;
    if (const Page* p = pageOf(id))
        ++m_pageRevision[p->id()];
}

void Document::touch(const Change& change)
{
    touchNode(change.id);
    touchNode(change.parentId);
    if (change.kind == Change::Kind::Modify)
        for (auto it = change.after.begin(); it != change.after.end(); ++it)
            touchNode(it.key().toULongLong());
}

const Node* Document::find(NodeId id) const
{
    const auto it = m_nodes.find(id);
    return it == m_nodes.end() ? nullptr : it->second;
}

Node* Document::findMutable(NodeId id)
{
    const auto it = m_nodes.find(id);
    return it == m_nodes.end() ? nullptr : it->second;
}

const Page* Document::pageOf(NodeId id) const
{
    for (const Node* n = find(id); n; n = n->parent()) {
        if (auto* p = node_cast<Page>(n))
            return p;
    }
    return nullptr;
}

void Document::indexSubtree(Node& node)
{
    // Ids bleiben über Undo/Redo und Speichern stabil; nur neue oder kollidierende Knoten
    // bekommen eine frische Id.
    if (node.m_id == InvalidNodeId || m_nodes.count(node.m_id))
        node.m_id = m_nextId++;
    else if (node.m_id >= m_nextId)
        m_nextId = node.m_id + 1;
    m_nodes[node.m_id] = &node;
    for (auto& c : node.m_children)
        indexSubtree(*c);
}

void Document::unindexSubtree(const Node& node)
{
    m_nodes.erase(node.m_id);
    for (const auto& c : node.m_children)
        unindexSubtree(*c);
}

NodeId Document::insertNode(NodeId parentId, int index, std::unique_ptr<Node> node)
{
    Node* parent = findMutable(parentId);
    Q_ASSERT(parent && node && !node->m_parent);
    Q_ASSERT(parent->canContain(*node));
    auto& siblings = parent->m_children;
    if (index < 0 || index > static_cast<int>(siblings.size()))
        index = static_cast<int>(siblings.size());
    node->m_parent = parent;
    Node* raw = node.get();
    siblings.insert(siblings.begin() + index, std::move(node));
    indexSubtree(*raw);
    touchNode(raw->m_id);
    return raw->m_id;
}

std::unique_ptr<Node> Document::detachNode(NodeId id)
{
    touchNode(id);
    Node* node = findMutable(id);
    Q_ASSERT(node && node->m_parent);
    auto& siblings = node->m_parent->m_children;
    auto it = siblings.begin() + node->indexInParent();
    std::unique_ptr<Node> owned = std::move(*it);
    siblings.erase(it);
    owned->m_parent = nullptr;
    unindexSubtree(*owned);
    return owned;
}

void Document::apply(const Change& change, bool forward)
{
    switch (change.kind) {
    case Change::Kind::Insert:
    case Change::Kind::Remove: {
        const bool insert = (change.kind == Change::Kind::Insert) == forward;
        if (insert) {
            const QJsonObject& tree = change.kind == Change::Kind::Insert ? change.after : change.before;
            std::unique_ptr<Node> node = serial::fromJson(tree, serial::Ids::Keep);
            Q_ASSERT(node);
            insertNode(change.parentId, change.index, std::move(node));
        } else {
            detachNode(change.id);
        }
        break;
    }
    case Change::Kind::Modify: {
        const QJsonObject& states = forward ? change.after : change.before;
        for (auto it = states.begin(); it != states.end(); ++it) {
            Node* n = findMutable(it.key().toULongLong());
            Q_ASSERT(n);
            n->readProperties(it.value().toObject());
            touchNode(n->m_id);
        }
        break;
    }
    }
}

void Document::commitChanges(ChangeSet set)
{
    // Änderungen an Eigenschaften liefen direkt am Knoten: Seitenlisten und Fingerabdrücke nachführen
    for (const Change& c : set.changes)
        if (c.kind == Change::Kind::Modify)
            touch(c);
    const bool wasModified = isModified();
    m_history.push(std::move(set));
    emitChanged(wasModified);
}

void Document::commitWithoutUndo()
{
    // Änderungen sind schon angewendet; nur melden, Verlauf und Speicherzustand bleiben
    emitChanged(isModified());
}

bool Document::mergeUndo(std::size_t mark, const QString& label)
{
    if (m_inTransaction)
        return false;
    const bool wasModified = isModified();
    if (!m_history.merge(mark, label))
        return false;
    emitChanged(wasModified); // Beschriftung von Rückgängig ändert sich
    return true;
}

void Document::undo()
{
    if (!canUndo() || m_inTransaction)
        return;
    const bool wasModified = isModified();
    const ChangeSet& set = m_history.nextUndo();
    for (auto it = set.changes.rbegin(); it != set.changes.rend(); ++it)
        apply(*it, false);
    m_history.stepBack();
    emitChanged(wasModified);
}

void Document::redo()
{
    if (!canRedo() || m_inTransaction)
        return;
    const bool wasModified = isModified();
    for (const Change& c : m_history.nextRedo().changes)
        apply(c, true);
    m_history.stepForward();
    emitChanged(wasModified);
}

void Document::refreshDerived()
{
    if (m_inTransaction)
        return;
    emitChanged(isModified());
}

void Document::setClean()
{
    const bool wasModified = isModified();
    m_history.setClean();
    if (wasModified)
        emit modifiedChanged(false);
}

QList<Color> Document::paletteColors() const
{
    QList<Color> out;
    for (const QJsonValue& v : masterPage().options().value(QStringLiteral("palette")).toArray())
        if (const std::optional<Color> c = Color::fromHex(v.toString()))
            out << *c;
    return out;
}

StyleSheet Document::styles() const
{
    return StyleSheet::fromJson(masterPage().options().value(QStringLiteral("styles")).toObject());
}

QList<const DrawObject*> Document::allObjects() const
{
    QList<const DrawObject*> out;
    std::function<void(const Node&)> walk = [&](const Node& n) {
        if (const auto* o = dynamic_cast<const DrawObject*>(&n))
            out << o;
        for (int i = 0; i < n.childCount(); ++i)
            walk(*n.child(i));
    };
    walk(*m_root);
    return out;
}

void Document::setTemplateLanguage(const QString& code)
{
    if (code == m_templateLanguage)
        return;
    m_templateLanguage = code;
    updateTextFlow(); // QR-Zahlteil beschriftet in der Sprache der Vorlage
}

void Document::updateTextFlow()
{
    ++m_flowRevision;
    std::vector<const TextObject*> texts;
    std::vector<const ConnectorObject*> connectors;
    std::vector<const CloneObject*> clones;
    std::vector<const QrBillObject*> bills;
    for (const auto& [id, node] : m_nodes) {
        if (const auto* t = node_cast<TextObject>(node))
            texts.push_back(t);
        else if (const auto* c = node_cast<ConnectorObject>(node))
            connectors.push_back(c);
        else if (const auto* k = node_cast<CloneObject>(node))
            clones.push_back(k);
        else if (const auto* b = node_cast<QrBillObject>(node))
            bills.push_back(b);
    }
    // QR-Rechnungen: Werte verknüpfter Tabellenzellen (z. B. das Total) und die Sprache ihrer Seite
    for (const QrBillObject* b : bills) {
        const Page* page = pageOf(b->id());
        QString language = page && !page->master() ? languageOf(*page) : originalLanguage();
        if (language.isEmpty()) // einsprachig: Sprache der Vorlage, sonst die Oberflächensprache
            language = m_templateLanguage.isEmpty() ? templatefields::fallbackLanguage() : m_templateLanguage;
        b->resolve([this](NodeId id) { return findAs<DrawObject>(id); }, language);
    }
    // Klone und Symbolinstanzen folgen ihrem Original (Klon eines Klons: mehrere Durchgänge)
    for (int pass = 0; pass < 4; ++pass) {
        bool changed = false;
        for (const CloneObject* k : clones)
            changed = k->resolve([this](NodeId id) { return findAs<DrawObject>(id); }) || changed;
        if (!changed)
            break;
    }
    // Platzierte Seiten: Rahmen, Seitennummer, Schnappschuss und Zustand nachführen (ohne Dateizugriff)
    placed::resolveAll(*this);
    // Silbentrennung in der Sprache der Seite (mehrsprachige Dokumente), sonst in der Sprache der Vorlage (mitgelieferte
    // Vorlagen en/fr/it und daraus erstellte Dokumente; vorher trennte TANGENTA dort mit deutschen Mustern: «pie-ce»);
    // ohne Angabe Deutsch wie bisher
    const bool multilingual = isMultilingual();
    for (const TextObject* t : texts) {
        const Page* page = multilingual ? pageOf(t->id()) : nullptr;
        t->setHyphenationLanguage(page ? languageOf(*page) : m_templateLanguage);
    }
    // Text an Pfad: Umriss des Pfadobjekts übernehmen
    // Nur ein Pfad auf derselben Seite (oder der Masterseite) zählt (Fehlerbericht 05.12.: Text folgte nach doppelten
    // Ids einer Linie auf einer anderen Seite)
    for (const TextObject* t : texts)
        if (t->onPath())
            t->resolvePath([this, t](NodeId id) -> const DrawObject* {
                const DrawObject* path = findAs<DrawObject>(id);
                if (!path)
                    return nullptr;
                const Page* own = pageOf(t->id());
                const Page* other = pageOf(id);
                return !own || !other || own == other || other->master() ? path : nullptr;
            });
    // Grundlinienraster: Mengentextrahmen bekommen die Rasterlinien ihrer Seite (lokal zum Rahmen)
    // (Beim Einlesen läuft das schon im Konstruktor; ein leerer Baum hat noch keine Masterseite)
    const Page* master = m_root->childCount() > 0 ? node_cast<Page>(m_root->child(0)) : nullptr;
    const QJsonObject options = master ? master->options() : QJsonObject();
    const bool gridOn = master && BaselineGrid::alignsText(options);
    const BaselineGrid grid = BaselineGrid::fromJson(options);
    for (const TextObject* t : texts) {
        QList<double> local;
        const QTransform& m = t->transform();
        // Nur ungedrehte, nicht gespiegelte Rahmen: sonst liegen die Zeilen nicht waagrecht
        if (gridOn && t->kind() == TextObject::Kind::Paragraph && t->followsBaselineGrid() && !t->onPath()
            && !t->hasEnvelope() && m.type() <= QTransform::TxScale && m.m11() > 0.0 && m.m22() > 0.0) {
            const Page* page = pageOf(t->id());
            const double height = (page ? page->size() : master->size()).height();
            // Mitwachsender Rahmen: Rasterlinien bis zum Seitenende (die Höhe ergibt sich erst aus dem Satz)
            const double frameHeight = t->growsWithText() ? height : t->frameSize().height();
            for (const double y : grid.lines(height)) {
                const double ly = (y - m.dy()) / m.m22();
                if (ly >= 0.0 && ly <= frameHeight + 1.0)
                    local << ly;
            }
        }
        t->setBaselineGridLines(local);
    }
    // Textumfluss: Mengentext fliesst um Objekte mit Umfluss auf derselben Seite (Masterseite: auf allen)
    struct Obstacle {
        NodeId id;
        const Page* page;
        QPainterPath area;
    };
    std::vector<Obstacle> obstacles;
    for (const auto& [id, node] : m_nodes) {
        if (const auto* o = dynamic_cast<const DrawObject*>(node); o && o->textWrap() != DrawObject::TextWrap::None) {
            const QPainterPath area = o->textWrapArea();
            if (!area.isEmpty())
                obstacles.push_back(Obstacle{id, pageOf(id), area});
        }
    }
    for (const TextObject* t : texts) {
        QPainterPath local;
        if (t->kind() == TextObject::Kind::Paragraph && !obstacles.empty() && t->transform().isInvertible()) {
            const Page* page = pageOf(t->id());
            const QTransform inverse = t->transform().inverted();
            const QRectF frame(QPointF(0, 0), t->growsWithText() ? QSizeF(t->frameWidth(), 100000.0) : t->frameSize());
            for (const Obstacle& o : obstacles) {
                if (o.id == t->id() || (o.page != page && o.page != master))
                    continue;
                const QPainterPath mapped = inverse.map(o.area);
                if (mapped.boundingRect().intersects(frame))
                    local = local.united(mapped);
            }
        }
        t->setWrapObstacles(local);
    }
    // Textvariablen: Werte kommen je Seite aus diesem Dokument
    for (const TextObject* t : texts)
        if (t->hasVariables())
            t->setVariableResolver([this](int page, const QString& spec) { return variableValue(page, spec); }, m_flowRevision);
    TextObject::linkChains(std::move(texts));
    // Verbindungslinien folgen ihren Objekten
    for (const ConnectorObject* c : connectors)
        c->resolve([this](NodeId id) { return findAs<DrawObject>(id); });
}

const QList<Document::PlacedParagraph>& Document::placedParagraphs() const
{
    if (m_placedRevision == m_flowRevision && m_flowRevision != 0)
        return m_placed;
    struct Entry {
        PlacedParagraph p;
        double y = 0, x = 0;
        int order = 0;
    };
    std::vector<Entry> entries;
    int order = 0;
    auto plain = [](const TextParagraph& p) {
        QString t;
        for (const TextRun& r : p.runs)
            t += r.text;
        // Felder und Variablen gehören nicht in Kolumnentitel und Verzeichnisse
        for (const QString& spec : TextObject::variableSpecs(t))
            t.remove(TextObject::variableText(spec));
        t.remove(QChar(TextObject::kPageNumberField));
        t.remove(QChar(TextObject::kPageCountField));
        return t.simplified();
    };
    for (int pi = 0; pi < pageCount(); ++pi) {
        std::function<void(const Node&)> walk = [&](const Node& n) {
            if (const auto* t = node_cast<TextObject>(&n); t && !t->isFollower()) {
                const QList<NodeId> chain = t->chain();
                QList<QList<TextParagraph>> byFrame;
                if (chain.size() > 1)
                    byFrame = t->paragraphsByFrame();
                else
                    byFrame << t->paragraphs();
                int index = 0;
                for (int f = 0; f < byFrame.size(); ++f) {
                    const TextObject* frame = f < chain.size() ? findAs<TextObject>(chain[f]) : t;
                    if (!frame)
                        frame = t;
                    const Page* fp = pageOf(frame->id());
                    const int framePage = fp ? pageIndex(fp->id()) : pi;
                    const QPointF at = frame->transform().map(QPointF(0, 0));
                    for (const TextParagraph& para : byFrame[f]) {
                        entries.push_back({{framePage, plain(para), para.style, para.anchor, t->id(), index}, at.y(), at.x(), order++});
                        ++index;
                    }
                }
                return;
            }
            for (int i = 0; i < n.childCount(); ++i)
                walk(*n.child(i));
        };
        walk(page(pi));
    }
    std::stable_sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) {
        if (a.p.page != b.p.page)
            return a.p.page < b.p.page;
        if (a.p.object == b.p.object)
            return a.order < b.order;
        if (std::abs(a.y - b.y) > 0.5)
            return a.y < b.y;
        if (std::abs(a.x - b.x) > 0.5)
            return a.x < b.x;
        return a.order < b.order;
    });
    m_placed.clear();
    for (const Entry& e : entries)
        m_placed << e.p;
    m_placedRevision = m_flowRevision;
    return m_placed;
}

const Document::PlacedParagraph* Document::paragraphWithAnchor(const QString& anchor) const
{
    if (anchor.isEmpty())
        return nullptr;
    for (const PlacedParagraph& p : placedParagraphs())
        if (p.anchor == anchor)
            return &p;
    return nullptr;
}

QList<Document::StyledParagraph> Document::paragraphsWithStyle(const QString& style) const
{
    QList<StyledParagraph> out;
    for (const PlacedParagraph& p : placedParagraphs())
        if (p.style == style && !p.text.isEmpty())
            out << StyledParagraph{p.page, p.text, p.object, p.paragraph};
    return out;
}

QString Document::variableValue(int page, const QString& spec) const
{
    // Schutz: eine Variable, deren Wert den Satz eines Textes braucht, der selbst Variablen hat
    static thread_local int depth = 0;
    if (depth > 0)
        return {};
    ++depth;
    struct Leave {
        ~Leave() { --depth; }
    } leave;
    const QString kind = spec.section(QLatin1Char(':'), 0, 0);
    if (kind == QLatin1String("heading")) {
        const QString style = spec.section(QLatin1Char(':'), 1, 1);
        const bool last = spec.section(QLatin1Char(':'), 2, 2) == QLatin1String("last");
        const QList<StyledParagraph> list = paragraphsWithStyle(style);
        QString before, first, latest;
        for (const StyledParagraph& p : list) {
            if (p.page < page - 1)
                before = p.text;
            else if (p.page == page - 1) {
                if (first.isEmpty())
                    first = p.text;
                latest = p.text;
            }
        }
        if (!first.isEmpty())
            return last ? latest : first;
        return before;
    }
    if (kind == QLatin1String("date")) {
        const QString format = spec.section(QLatin1Char(':'), 1);
        const QDate today = QDate::currentDate();
        return format.isEmpty() ? QLocale().toString(today, QLocale::ShortFormat) : today.toString(format);
    }
    if (kind == QLatin1String("file"))
        return QFileInfo(m_fileName).completeBaseName();
    if (kind == QLatin1String("ci")) {
        // Textvariable aus dem CI (ROKA 07.12.2026), z.B. «Impressum»; folgt dem übernommenen Stand
        const ci::Link link = ci::linkOf(*this);
        const ci::ResolvedElement* e = link.find(ci::Kind::Variable, spec.section(QLatin1Char(':'), 1));
        return e ? e->element.text() : QString();
    }
    if (kind == QLatin1String("fnbase")) {
        // Fussnoten vor diesem Text (Lesereihenfolge der Texte); gezählt werden die fn-Variablen
        const NodeId head = spec.section(QLatin1Char(':'), 1, 1).toULongLong();
        int count = 0;
        QSet<NodeId> seen;
        for (const PlacedParagraph& p : placedParagraphs()) {
            if (p.object == head)
                return QString::number(count);
            if (seen.contains(p.object))
                continue;
            seen.insert(p.object);
            if (const auto* t = findAs<TextObject>(p.object))
                for (const TextParagraph& para : t->paragraphs())
                    for (const TextRun& r : para.runs)
                        for (const QString& v : TextObject::variableSpecs(r.text))
                            count += v.startsWith(QLatin1String("fn:")) ? 1 : 0;
        }
        return QString::number(count);
    }
    if (kind == QLatin1String("ref")) {
        // ref:<Anker>:page|text – Seite bzw. Text des verankerten Absatzes (Inhaltsverzeichnis, Querverweise)
        const PlacedParagraph* target = paragraphWithAnchor(spec.section(QLatin1Char(':'), 1, 1));
        if (!target)
            return QStringLiteral("??");
        return spec.section(QLatin1Char(':'), 2, 2) == QLatin1String("text") ? target->text : QString::number(target->page + 1);
    }
    return {};
}

void Document::emitChanged(bool wasModified)
{
    updateTextFlow();
    emit changed();
    if (wasModified != isModified())
        emit modifiedChanged(isModified());
}

} // namespace vek
