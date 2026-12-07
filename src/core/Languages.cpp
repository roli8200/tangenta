#include "Languages.h"

#include "Document.h"
#include "Page.h"
#include "Serialization.h"
#include "Transaction.h"
#include "TableObject.h"
#include "TextObject.h"

#include <QCryptographicHash>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSet>
#include <algorithm>

#include <QJsonArray>
#include <QHash>
#include <QLocale>

#include <functional>
#include <vector>

namespace vek::doclang {

namespace {

// Verweise umschreiben: siehe serial::rewriteReferences
QJsonValue rewrite(const QJsonValue& value, const std::function<QString(const QString&, const QString&)>& map)
{
    return serial::rewriteReferences(value, map);
}

void collectIds(const QJsonObject& node, QStringList& ids)
{
    if (const QString id = node.value(QStringLiteral("id")).toString(); !id.isEmpty())
        ids << id;
    for (const QJsonValue& c : node.value(QStringLiteral("children")).toArray())
        collectIds(c.toObject(), ids);
}

QJsonObject copyTree(const QJsonObject& node, const QHash<QString, QString>& remap,
                     const std::function<QString(const QString&, const QString&)>& map)
{
    QJsonObject o = rewrite(node, map).toObject();
    const QString id = node.value(QStringLiteral("id")).toString();
    if (!id.isEmpty()) {
        o[QStringLiteral("id")] = remap.value(id, QStringLiteral("0"));
        o[QStringLiteral("source")] = id; // Gegenstück auf der Originalseite
    }
    QJsonArray children;
    for (const QJsonValue& c : node.value(QStringLiteral("children")).toArray())
        children.append(copyTree(c.toObject(), remap, map));
    if (!children.isEmpty())
        o[QStringLiteral("children")] = children;
    return o;
}

QStringList withLanguage(const QStringList& list, const QString& code)
{
    QStringList out = list;
    if (!out.contains(code))
        out << code;
    return out;
}

void setLanguageList(Transaction& tx, const Document& doc, const QStringList& list)
{
    tx.modify<Page>(doc.masterPage().id(), [&list](Page& master) {
        QJsonObject options = master.options();
        if (list.size() < 2)
            options.remove(QStringLiteral("languages"));
        else
            options[QStringLiteral("languages")] = QJsonArray::fromStringList(list);
        master.setOptions(options);
    });
}

} // namespace

const QList<Choice>& choices()
{
    static const QList<Choice> list = [] {
        QList<Choice> out;
        for (const char* code : {"de-CH", "de-DE", "de-AT", "en-US", "en-GB", "fr-FR", "fr-CH", "it-IT", "it-CH", "es-ES", "pt-PT",
                                 "pt-BR", "zh-CN", "rm", "nl", "pl", "cs", "sv", "da", "nb", "fi", "hu", "ro", "hr", "sl", "sk",
                                 "el", "tr", "ru", "uk", "ja", "ko", "ar", "he"})
            out << Choice{QString::fromLatin1(code), displayName(QString::fromLatin1(code))};
        return out;
    }();
    return list;
}

QString displayName(const QString& code)
{
    const QLocale locale(QString(code).replace(QLatin1Char('-'), QLatin1Char('_')));
    if (locale.language() == QLocale::C)
        return code;
    // Name der Sprache ohne Region («Deutsch», nicht «Schweizer Hochdeutsch»), die Region in Klammern
    // (Qt nennt Englisch je nach Land «American English» oder «British English»)
    // Qt nennt manche Sprachen mit Land («español de España», «American English»): die üblichen fest
    static const QHash<QString, QString> kNames{{QStringLiteral("de"), QStringLiteral("Deutsch")},
                                                {QStringLiteral("en"), QStringLiteral("English")},
                                                {QStringLiteral("fr"), QStringLiteral("Français")},
                                                {QStringLiteral("it"), QStringLiteral("Italiano")},
                                                {QStringLiteral("es"), QStringLiteral("Español")},
                                                {QStringLiteral("pt"), QStringLiteral("Português")},
                                                {QStringLiteral("zh"), QStringLiteral("中文")}};
    QString name = kNames.value(primary(code), QLocale(primary(code)).nativeLanguageName());
    if (name.isEmpty())
        name = locale.nativeLanguageName();
    if (!name.isEmpty())
        name[0] = name[0].toUpper();
    if (code.contains(QLatin1Char('-'))) {
        QString territory = locale.nativeTerritoryName();
        if (!territory.isEmpty())
            name += QStringLiteral(" (%1)").arg(territory);
    }
    return name.isEmpty() ? code : name;
}

QString shortName(const QString& code)
{
    // Region nur, wo sie die Sprache unterscheidet (pt-BR gegen pt-PT); sonst nur die Sprache
    const QString p = primary(code).toUpper();
    if (code.startsWith(QLatin1String("pt-")) || code.startsWith(QLatin1String("zh-")))
        return code.toUpper();
    return p;
}

QString primary(const QString& code)
{
    return code.section(QLatin1Char('-'), 0, 0).section(QLatin1Char('_'), 0, 0).toLower();
}

Copier::Copier(const Document& doc) : m_doc(doc), m_next(doc.unusedId())
{
}

void Copier::plan(const Page& page)
{
    QStringList ids;
    collectIds(serial::toJson(page, serial::Ids::Keep), ids);
    for (const QString& id : std::as_const(ids))
        if (!m_remap.contains(id))
            m_remap.insert(id, QString::number(m_next++));
}

void Copier::addCounterparts(const QHash<NodeId, NodeId>& counterparts)
{
    for (auto it = counterparts.cbegin(); it != counterparts.cend(); ++it)
        if (!m_remap.contains(QString::number(it.key())))
            m_remap.insert(QString::number(it.key()), QString::number(it.value()));
}

void Copier::planNode(const Node& node)
{
    QStringList ids;
    collectIds(serial::toJson(node, serial::Ids::Keep), ids);
    for (const QString& id : std::as_const(ids))
        if (!m_remap.contains(id))
            m_remap.insert(id, QString::number(m_next++));
}

QJsonObject Copier::mapped(const QJsonObject& properties) const
{
    const auto map = [this](const QString&, const QString& value) {
        const auto it = m_remap.constFind(value);
        return it != m_remap.constEnd() ? it.value() : value;
    };
    return rewrite(properties, map).toObject();
}

std::unique_ptr<Node> Copier::copyNode(const Node& node) const
{
    const auto map = [this](const QString& key, const QString& value) {
        if (const auto it = m_remap.constFind(value); it != m_remap.constEnd())
            return it.value();
        if (key == QLatin1String("next")) {
            const Page* target = m_doc.pageOf(value.toULongLong());
            if (target && !target->master())
                return QStringLiteral("0");
        }
        return value;
    };
    return serial::fromJson(copyTree(serial::toJson(node, serial::Ids::Keep), m_remap, map), serial::Ids::Keep);
}

std::unique_ptr<Page> Copier::copy(const Page& page) const
{
    const auto map = [this](const QString& key, const QString& value) {
        if (const auto it = m_remap.constFind(value); it != m_remap.constEnd())
            return it.value();
        // Textketten nie über Sprachen hinweg: fehlt das Gegenstück, endet die Kette hier
        if (key == QLatin1String("next")) {
            const Page* target = m_doc.pageOf(value.toULongLong());
            if (target && !target->master())
                return QStringLiteral("0");
        }
        return value;
    };
    std::unique_ptr<Node> node = serial::fromJson(copyTree(serial::toJson(page, serial::Ids::Keep), m_remap, map), serial::Ids::Keep);
    auto* typed = dynamic_cast<Page*>(node.get());
    if (!typed)
        return {};
    node.release();
    return std::unique_ptr<Page>(typed);
}

bool addLanguage(Transaction& tx, const Document& doc, const QString& code, const QString& originalCode)
{
    QStringList list = doc.languages();
    if (list.isEmpty())
        list << originalCode;
    if (code.isEmpty() || list.contains(code))
        return false;
    // Fingerabdrücke vor jeder Änderung festhalten
    QList<QString> hashes;
    Copier copier(doc);
    for (int i = 0; i < doc.originalPageCount(); ++i) {
        copier.plan(doc.originalPage(i));
        hashes << doc.contentHash(doc.originalPage(i));
    }
    std::vector<std::unique_ptr<Page>> copies;
    QList<NodeId> originals;
    for (int i = 0; i < doc.originalPageCount(); ++i) {
        copies.push_back(copier.copy(doc.originalPage(i)));
        originals << doc.originalPage(i).id();
    }
    setLanguageList(tx, doc, withLanguage(list, code));
    for (std::size_t i = 0; i < copies.size(); ++i) {
        std::unique_ptr<Page>& page = copies[i];
        if (!page)
            continue;
        // Eine leere Seite hat nichts zu übersetzen
        bool empty = true;
        for (int l = 0; empty && l < page->childCount(); ++l)
            empty = page->child(l)->childCount() == 0;
        page->setLanguage(code);
        page->setVariantOf(originals[qsizetype(i)]);
        page->setTranslated(empty);
        page->setSourceHash(hashes[qsizetype(i)]);
        page->setSourceSnapshot(snapshotOf(doc.originalPage(int(i))));
        page->setSourceId(InvalidNodeId);
        tx.insert(doc.root().id(), -1, std::move(page));
    }
    return true;
}

bool removeLanguage(Transaction& tx, const Document& doc, const QString& code)
{
    QStringList list = doc.languages();
    if (list.isEmpty() || code == list.first() || !list.contains(code))
        return false;
    QList<NodeId> doomed;
    for (int i = 1; i < doc.root().childCount(); ++i)
        if (const auto* p = node_cast<Page>(doc.root().child(i)); p && p->isVariant() && p->language() == code)
            doomed << p->id();
    for (NodeId id : std::as_const(doomed))
        tx.remove(id);
    list.removeAll(code);
    setLanguageList(tx, doc, list);
    return true;
}

NodeId refreshVariant(Transaction& tx, const Document& doc, NodeId originalId, const QString& code, bool translated)
{
    const Page* original = doc.findAs<Page>(originalId);
    if (!original || original->isVariant() || code.isEmpty() || code == doc.originalLanguage())
        return InvalidNodeId;
    const Page* old = doc.variant(originalId, code);
    const QString hash = doc.contentHash(*original);
    Copier copier(doc);
    copier.plan(*original);
    // Verweise auf andere Seiten (Textketten) zeigen auf deren Fassung in derselben Sprache
    QHash<NodeId, NodeId> counterparts;
    for (int i = 0; i < doc.originalPageCount(); ++i) {
        const Page* v = doc.variant(doc.originalPage(i).id(), code);
        if (!v || v == old)
            continue;
        std::function<void(const Node&)> walk = [&](const Node& n) {
            if (n.sourceId() != InvalidNodeId)
                counterparts.insert(n.sourceId(), n.id());
            for (int c = 0; c < n.childCount(); ++c)
                walk(*n.child(c));
        };
        walk(*v);
    }
    copier.addCounterparts(counterparts);
    std::unique_ptr<Page> page = copier.copy(*original);
    if (!page)
        return InvalidNodeId;
    page->setLanguage(code);
    page->setVariantOf(originalId);
    page->setTranslated(translated);
    page->setSourceHash(hash);
    page->setSourceSnapshot(snapshotOf(*original));
    page->setSourceId(InvalidNodeId);
    if (old) {
        page->setName(old->name());
        tx.remove(old->id());
    }
    return tx.insert(doc.root().id(), -1, std::move(page));
}

void addVariantsFor(Transaction& tx, const Document& doc, const QList<NodeId>& originals)
{
    const QStringList list = doc.languages();
    for (qsizetype l = 1; l < list.size(); ++l)
        for (NodeId id : originals)
            if (!doc.variant(id, list[l])) {
                // Neue Seite: in jeder Sprache als Kopie; eine leere Seite gilt gleich als übersetzt
                const Page* original = doc.findAs<Page>(id);
                bool empty = true;
                for (int i = 0; original && empty && i < original->childCount(); ++i)
                    empty = original->child(i)->childCount() == 0;
                refreshVariant(tx, doc, id, list[l], empty);
            }
}

// --- Was hat sich am Original geändert ---------------------------------------------------------------

namespace {

// Objekte, die einzeln verglichen werden: Gruppen und Ebenen aufgelöst, Text und Tabellen als Ganzes
template <class F>
void eachLeaf(const Node& node, const F& fn)
{
    for (int i = 0; i < node.childCount(); ++i) {
        const Node& c = *node.child(i);
        const auto* o = node_cast<DrawObject>(&c);
        if (!o) {
            eachLeaf(c, fn);
            continue;
        }
        bool inner = false;
        if (!node_cast<TextObject>(o) && !node_cast<TableObject>(o))
            for (int k = 0; !inner && k < c.childCount(); ++k)
                inner = node_cast<DrawObject>(c.child(k)) != nullptr;
        if (inner)
            eachLeaf(c, fn);
        else
            fn(*o);
    }
}

QString textOf(const DrawObject& o)
{
    if (const auto* t = node_cast<TextObject>(&o))
        return t->plainText();
    if (const auto* table = node_cast<TableObject>(&o)) {
        QStringList rows;
        for (int r = 0; r < table->rows(); ++r) {
            QStringList cells;
            for (int c = 0; c < table->columns(); ++c)
                cells << table->cell(r, c).text;
            rows << cells.join(QLatin1Char('\t'));
        }
        return rows.join(QLatin1Char('\n'));
    }
    return {};
}

QRectF rectOf(const QJsonObject& entry)
{
    const QJsonArray r = entry.value(QStringLiteral("r")).toArray();
    return r.size() == 4 ? QRectF(r[0].toDouble(), r[1].toDouble(), r[2].toDouble(), r[3].toDouble()) : QRectF();
}

// Wörter, Leerraum und Satzzeichen als eigene Stücke
QStringList tokens(const QString& text)
{
    static const QRegularExpression re(QStringLiteral("\\s+|[\\p{L}\\p{N}_]+|."), QRegularExpression::UseUnicodePropertiesOption);
    QStringList out;
    for (auto it = re.globalMatch(text); it.hasNext();)
        out << it.next().captured(0);
    return out;
}

} // namespace

QJsonObject snapshotOf(const Page& original)
{
    QJsonObject out;
    eachLeaf(original, [&out](const DrawObject& o) {
        const QByteArray json = QJsonDocument(serial::toJson(o, serial::Ids::Keep)).toJson(QJsonDocument::Compact);
        const QRectF r = o.boundingRect();
        QJsonObject entry{{QStringLiteral("h"), QString::fromLatin1(QCryptographicHash::hash(json, QCryptographicHash::Md5).toHex().left(16))},
                          {QStringLiteral("r"), QJsonArray{r.x(), r.y(), r.width(), r.height()}}};
        if (const QString text = textOf(o); !text.isEmpty())
            entry[QStringLiteral("t")] = text;
        out[QString::number(o.id())] = entry;
    });
    return out;
}

QList<SourceChange> sourceChanges(const Document& doc, const Page& variant)
{
    QList<SourceChange> out;
    const QJsonObject before = variant.sourceSnapshot();
    const Page* original = doc.findAs<Page>(variant.variantOf());
    if (before.isEmpty() || !original)
        return out;
    QHash<NodeId, NodeId> counterpart;
    std::function<void(const Node&)> walk = [&](const Node& n) {
        if (n.sourceId() != InvalidNodeId)
            counterpart.insert(n.sourceId(), n.id());
        for (int c = 0; c < n.childCount(); ++c)
            walk(*n.child(c));
    };
    walk(variant);
    auto place = [&doc](NodeId variantId, const QRectF& fallback) {
        const auto* o = doc.findAs<DrawObject>(variantId);
        return o ? o->boundingRect() : fallback;
    };
    // Lesefolge des Originals
    QList<const DrawObject*> now;
    eachLeaf(*original, [&now](const DrawObject& o) { now << &o; });
    QSet<QString> seen;
    for (const DrawObject* o : std::as_const(now)) {
        const QString key = QString::number(o->id());
        seen.insert(key);
        SourceChange c;
        c.originalId = o->id();
        c.variantId = counterpart.value(o->id(), InvalidNodeId);
        c.after = textOf(*o);
        if (!before.contains(key)) {
            c.kind = SourceChange::Kind::Added;
            c.rect = o->boundingRect();
            out << c;
            continue;
        }
        const QJsonObject old = before.value(key).toObject();
        const QByteArray json = QJsonDocument(serial::toJson(*o, serial::Ids::Keep)).toJson(QJsonDocument::Compact);
        const QString hash = QString::fromLatin1(QCryptographicHash::hash(json, QCryptographicHash::Md5).toHex().left(16));
        if (hash == old.value(QStringLiteral("h")).toString())
            continue;
        c.before = old.value(QStringLiteral("t")).toString();
        c.kind = c.before != c.after ? SourceChange::Kind::Text : SourceChange::Kind::Changed;
        c.rect = place(c.variantId, o->boundingRect());
        out << c;
    }
    for (auto it = before.constBegin(); it != before.constEnd(); ++it) {
        if (seen.contains(it.key()))
            continue;
        SourceChange c;
        c.kind = SourceChange::Kind::Removed;
        c.originalId = it.key().toULongLong();
        c.variantId = counterpart.value(c.originalId, InvalidNodeId);
        c.before = it.value().toObject().value(QStringLiteral("t")).toString();
        c.rect = place(c.variantId, rectOf(it.value().toObject()));
        out << c;
    }
    return out;
}

QString wordDiffHtml(const QString& before, const QString& after)
{
    const QStringList a = tokens(before), b = tokens(after);
    auto esc = [](const QString& s) { return s.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>")); };
    const QString del = QStringLiteral("<span style=\"color:#c0392b;text-decoration:line-through\">%1</span>");
    const QString ins = QStringLiteral("<span style=\"color:#1e8449;font-weight:600\">%1</span>");
    // Längste gemeinsame Folge; bei sehr langen Texten ganz ersetzt
    const qsizetype n = a.size(), m = b.size();
    if (n * m > 4'000'000)
        return del.arg(esc(before)) + QLatin1Char(' ') + ins.arg(esc(after));
    std::vector<int> l(std::size_t((n + 1) * (m + 1)), 0);
    auto at = [&l, m](qsizetype i, qsizetype j) -> int& { return l[std::size_t(i * (m + 1) + j)]; };
    for (qsizetype i = n - 1; i >= 0; --i)
        for (qsizetype j = m - 1; j >= 0; --j)
            at(i, j) = a[i] == b[j] ? at(i + 1, j + 1) + 1 : std::max(at(i + 1, j), at(i, j + 1));
    QString out, gone, added;
    auto flush = [&] {
        if (!gone.isEmpty())
            out += del.arg(esc(gone));
        if (!gone.isEmpty() && !added.isEmpty())
            out += QStringLiteral("&#8201;→&#8201;"); // gestrichen → neu, sonst kleben sie aneinander (Video 56: «98.30 Uhr»)
        if (!added.isEmpty())
            out += ins.arg(esc(added));
        gone.clear();
        added.clear();
    };
    qsizetype i = 0, j = 0;
    while (i < n || j < m) {
        if (i < n && j < m && a[i] == b[j]) {
            flush();
            out += esc(a[i]);
            ++i;
            ++j;
        } else if (j < m && (i == n || at(i, j + 1) >= at(i + 1, j))) {
            added += b[j++];
        } else {
            gone += a[i++];
        }
    }
    flush();
    return out;
}

QList<NodeId> applySourceChanges(Transaction& tx, const Document& doc, const Page& variant)
{
    QList<NodeId> retranslate;
    const Page* original = doc.findAs<Page>(variant.variantOf());
    if (!original)
        return retranslate;
    const QList<SourceChange> changes = sourceChanges(doc, variant);
    // Verweise (Textketten) zeigen auf die Gegenstücke derselben Sprache
    QHash<NodeId, NodeId> counterparts;
    for (int i = 0; i < doc.originalPageCount(); ++i)
        if (const Page* v = doc.variant(doc.originalPage(i).id(), variant.language())) {
            std::function<void(const Node&)> walk = [&](const Node& n) {
                if (n.sourceId() != InvalidNodeId)
                    counterparts.insert(n.sourceId(), n.id());
                for (int c = 0; c < n.childCount(); ++c)
                    walk(*n.child(c));
            };
            walk(*v);
        }
    Copier copier(doc);
    copier.addCounterparts(counterparts);
    for (const SourceChange& c : changes) {
        const auto* from = doc.findAs<DrawObject>(c.originalId);
        const bool present = c.variantId != InvalidNodeId && doc.find(c.variantId);
        if (c.kind == SourceChange::Kind::Removed) {
            if (present)
                tx.remove(c.variantId);
            continue;
        }
        if (!from)
            continue;
        if (present) {
            const auto* to = doc.findAs<DrawObject>(c.variantId);
            if (c.kind == SourceChange::Kind::Changed) {
                // Lage, Format, Bild aus dem Original; der übersetzte Text bleibt
                QJsonObject props = copier.mapped(serial::toJson(*from, serial::Ids::Keep));
                props.remove(QStringLiteral("children"));
                props[QStringLiteral("id")] = QString::number(c.variantId);
                props[QStringLiteral("source")] = QString::number(c.originalId);
                QList<TextParagraph> keepText;
                if (const auto* t = node_cast<TextObject>(to))
                    keepText = t->paragraphs();
                QList<QStringList> keepCells;
                if (const auto* table = node_cast<TableObject>(to))
                    for (int r = 0; r < table->rows(); ++r) {
                        QStringList row;
                        for (int k = 0; k < table->columns(); ++k)
                            row << table->cell(r, k).text;
                        keepCells << row;
                    }
                tx.modify<DrawObject>(c.variantId, [&](DrawObject& o) {
                    o.readProperties(props);
                    if (auto* t = node_cast<TextObject>(&o); t && !keepText.isEmpty())
                        t->setParagraphs(keepText);
                    if (auto* table = node_cast<TableObject>(&o))
                        for (int r = 0; r < std::min<int>(table->rows(), int(keepCells.size())); ++r)
                            for (int k = 0; k < std::min<int>(table->columns(), int(keepCells[r].size())); ++k)
                                table->setCellText(r, k, keepCells[r][k]);
                });
                continue;
            }
            // Text geändert: neuer Text aus dem Original, die Lage der Fassung bleibt; danach neu übersetzen
            if (const auto* t = node_cast<TextObject>(from)) {
                const QList<TextParagraph> paragraphs = t->paragraphs();
                tx.modify<TextObject>(c.variantId, [&paragraphs](TextObject& v) { v.setParagraphs(paragraphs); });
                retranslate << c.variantId;
                continue;
            }
            if (const auto* table = node_cast<TableObject>(from)) {
                const auto* own = node_cast<TableObject>(to);
                if (own && own->rows() == table->rows() && own->columns() == table->columns()) {
                    tx.modify<TableObject>(c.variantId, [table](TableObject& v) {
                        for (int r = 0; r < table->rows(); ++r)
                            for (int k = 0; k < table->columns(); ++k)
                                v.setCellText(r, k, table->cell(r, k).text);
                    });
                    retranslate << c.variantId;
                    continue;
                }
            }
            // sonst ganz ersetzen (unten wie neu)
            tx.remove(c.variantId);
        }
        // Neu im Original: Kopie in die entsprechende Ebene bzw. Gruppe der Fassung
        const Node* parent = from->parent();
        if (!parent)
            continue;
        NodeId target = counterparts.value(parent->id(), InvalidNodeId);
        if (parent == original)
            target = variant.id();
        if (target == InvalidNodeId || !doc.find(target)) {
            // Ebene fehlt: oberste Ebene der Fassung
            target = InvalidNodeId;
            for (int l = variant.childCount() - 1; l >= 0 && target == InvalidNodeId; --l)
                if (node_cast<Layer>(variant.child(l)))
                    target = variant.child(l)->id();
        }
        if (target == InvalidNodeId)
            continue;
        int index = 0;
        for (int k = 0; k < parent->childCount(); ++k)
            if (parent->child(k) == from)
                index = k;
        const Node* host = doc.find(target);
        index = std::min(index, host ? host->childCount() : 0);
        copier.planNode(*from);
        std::unique_ptr<Node> copy = copier.copyNode(*from);
        if (!copy)
            continue;
        const bool text = node_cast<TextObject>(copy.get()) || node_cast<TableObject>(copy.get());
        const NodeId id = tx.insert(target, index, std::move(copy));
        if (text && id != InvalidNodeId)
            retranslate << id;
    }
    const QString hash = doc.contentHash(*original);
    const QJsonObject snapshot = snapshotOf(*original);
    tx.modify<Page>(variant.id(), [&hash, &snapshot](Page& p) {
        p.setSourceHash(hash);
        p.setSourceSnapshot(snapshot);
    });
    return retranslate;
}

} // namespace vek::doclang
