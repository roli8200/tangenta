#include "LabelModel.h"
#include "TrFallback.h"

#include "Document.h"
#include "DrawObject.h"
#include "Page.h"
#include "Serialization.h"
#include "Transaction.h"

#include <QCoreApplication>
#include <QHash>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSet>

#include <algorithm>

namespace vek::labelmodel {

int defaultScope(const QString& purposeKey)
{
    // Beschriftungen, Ordnerrücken, Gläser und Geschenke, Rund, Eigene: «Nur dieses»; Absender, Adressen, Namensschilder, Inventar: «Alle»
    static const QSet<QString> only = {QStringLiteral("captions"), QStringLiteral("spines"), QStringLiteral("jars"), QStringLiteral("round"),
                                       QStringLiteral("custom")};
    return only.contains(purposeKey) ? 1 : 0;
}

namespace {

using J = QJsonObject;

const QString kChildren = QStringLiteral("children");
const QString kId = QStringLiteral("id");
const QString kType = QStringLiteral("type");
const QString kParagraphs = QStringLiteral("paragraphs");

int g_suppress = 0;
QList<Kept> g_kept;

QString tr(const char* text)
{
    return translateIn({"vek::labelmodel", "vek::labelmodel::Extractor"}, text);
}

// Mit Mehrzahl (%n)
QString tr(const char* text, const char* comment, int n)
{
    return translateIn({"vek::labelmodel", "vek::labelmodel::Extractor"}, text, comment, n);
}

// --- Seitenbäume als JSON ---------------------------------------------------------------------------------------------

QString idOf(const J& n)
{
    return n.value(kId).toString();
}

bool hasNode(const J& n, const QString& id)
{
    if (idOf(n) == id)
        return true;
    const QJsonArray ch = n.value(kChildren).toArray();
    return std::any_of(ch.begin(), ch.end(), [&](const QJsonValue& c) { return hasNode(c.toObject(), id); });
}

bool editNode(J& n, const QString& id, const std::function<void(J&)>& fn)
{
    if (idOf(n) == id) {
        fn(n);
        return true;
    }
    QJsonArray ch = n.value(kChildren).toArray();
    for (int i = 0; i < ch.size(); ++i) {
        J c = ch[i].toObject();
        if (editNode(c, id, fn)) {
            ch[i] = c;
            n[kChildren] = ch;
            return true;
        }
    }
    return false;
}

bool removeNode(J& n, const QString& id)
{
    QJsonArray ch = n.value(kChildren).toArray();
    for (int i = 0; i < ch.size(); ++i) {
        J c = ch[i].toObject();
        if (idOf(c) == id) {
            ch.removeAt(i);
            if (ch.isEmpty())
                n.remove(kChildren);
            else
                n[kChildren] = ch;
            return true;
        }
        if (removeNode(c, id)) {
            ch[i] = c;
            n[kChildren] = ch;
            return true;
        }
    }
    return false;
}

bool insertNode(J& root, const QString& parent, int index, const J& node)
{
    return editNode(root, parent, [&](J& p) {
        QJsonArray ch = p.value(kChildren).toArray();
        ch.insert(index < 0 || index > ch.size() ? ch.size() : index, node);
        p[kChildren] = ch;
    });
}

void collectIds(const J& n, QSet<QString>& out)
{
    out.insert(idOf(n));
    for (const QJsonValue& c : n.value(kChildren).toArray())
        collectIds(c.toObject(), out);
}

// Eigenschaften zusammenführen: null entfernt den Schlüssel (er fehlt, wenn er der Vorgabe entspricht)
void mergeProps(J& obj, const J& props)
{
    for (auto it = props.begin(); it != props.end(); ++it) {
        if (it->isNull())
            obj.remove(it.key());
        else
            obj[it.key()] = *it;
    }
}

// Unterschied before -> after; ein Schlüssel, der nur vorher da war, steht als null drin
J diffProps(const J& before, const J& after)
{
    J d;
    for (auto it = after.begin(); it != after.end(); ++it)
        if (!before.contains(it.key()) || before.value(it.key()) != *it)
            d[it.key()] = *it;
    for (auto it = before.begin(); it != before.end(); ++it)
        if (!after.contains(it.key()))
            d[it.key()] = QJsonValue(QJsonValue::Null);
    return d;
}

QJsonValue valueOf(const J& obj, const QString& key)
{
    return obj.contains(key) ? obj.value(key) : QJsonValue(QJsonValue::Null);
}

bool hasPlaceholder(const QString& text)
{
    static const QRegularExpression re(QStringLiteral("\\{[^{}]+\\}"));
    return re.match(text).hasMatch();
}

// Zustand der Seite vor den Änderungen dieser Transaktion
J revertChanges(J page, const std::vector<Change>& changes)
{
    for (auto it = changes.rbegin(); it != changes.rend(); ++it) {
        const Change& c = *it;
        switch (c.kind) {
        case Change::Kind::Modify:
            for (auto k = c.before.begin(); k != c.before.end(); ++k) {
                const J before = k->toObject();
                const J after = c.after.value(k.key()).toObject();
                editNode(page, k.key(), [&](J& n) { mergeProps(n, diffProps(after, before)); });
            }
            break;
        case Change::Kind::Insert:
            removeNode(page, QString::number(c.id));
            break;
        case Change::Kind::Remove:
            insertNode(page, QString::number(c.parentId), c.index, c.before);
            break;
        }
    }
    return page;
}

// --- Zustand aus den Optionen -----------------------------------------------------------------------------------------

State readOptions(const J& opts)
{
    State st;
    labelfill::fromJson(opts.value(QStringLiteral("doc/label/table")).toString(), &st.table, &st.settings);
    const QString design = opts.value(QStringLiteral("doc/label/design")).toString();
    if (!design.isEmpty())
        st.design = QJsonDocument::fromJson(design.toUtf8()).object();
    const QString designList = opts.value(QStringLiteral("doc/label/designs")).toString();
    if (!designList.isEmpty())
        for (const QJsonValue& v : QJsonDocument::fromJson(designList.toUtf8()).array())
            st.designs.append({v.toObject().value(QStringLiteral("name")).toString(), v.toObject().value(QStringLiteral("tree")).toObject()});
    st.cur = opts.value(QStringLiteral("doc/label/cur")).toInt(0);
    st.scope = opts.contains(QStringLiteral("doc/label/scope")) ? opts.value(QStringLiteral("doc/label/scope")).toInt(0)
                                                                : defaultScope(opts.value(QStringLiteral("doc/label/purpose")).toString());
    st.valid = opts.value(QStringLiteral("doc/label/labels")).toInt() == 1 && st.table.rowCount() > 0;
    if (st.cur < 0 || st.cur >= st.table.rowCount())
        st.cur = 0;
    if (!st.designs.isEmpty())
        st.design = st.designs[designIndex(st, st.cur)].tree;
    return st;
}

QString designsJson(const QList<Design>& designs)
{
    QJsonArray a;
    for (const Design& d : designs)
        a.append(J{{QStringLiteral("name"), d.name}, {QStringLiteral("tree"), d.tree}});
    return QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact));
}

QString compact(const J& o)
{
    return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact));
}

// Optionen der Masterseite innerhalb einer Transaktion ändern
void writeOptions(Transaction& tx, const Document& doc, const QMap<QString, QJsonValue>& values)
{
    J opts = doc.masterPage().options();
    for (auto it = values.begin(); it != values.end(); ++it) {
        if (it->isNull() || (it->isString() && it->toString().isEmpty()))
            opts.remove(it.key());
        else
            opts[it.key()] = *it;
    }
    tx.modify<Page>(doc.masterPage().id(), [&opts](Page& p) { p.setOptions(opts); });
}

// --- Rückrechnung ------------------------------------------------------------------------------------------------------

// Farbangaben aus einem Wert entfernen (Vergleich «nur die Farbe hat sich geändert»)
QJsonValue withoutColor(const QJsonValue& v)
{
    if (v.isObject()) {
        J o;
        const J in = v.toObject();
        for (auto it = in.begin(); it != in.end(); ++it)
            if (it.key() != QLatin1String("color"))
                o[it.key()] = withoutColor(*it);
        return o;
    }
    if (v.isArray()) {
        QJsonArray a;
        for (const QJsonValue& e : v.toArray())
            a.append(withoutColor(e));
        return a;
    }
    return v;
}

// Was für eine Änderung ist key (G vorher, d nachher)?
QString kindOf(const QString& key, const J& gn, const J& d)
{
    if (key == kParagraphs) {
        const QJsonArray a = gn.value(kParagraphs).toArray();
        const QJsonArray b = d.value(kParagraphs).toArray();
        if (plainText(a) != plainText(b))
            return QStringLiteral("text");
        return withoutColor(a) == withoutColor(b) ? QStringLiteral("color") : QStringLiteral("font");
    }
    if (key == QLatin1String("style") || key.endsWith(QLatin1String("ColorStyle")) || key == QLatin1String("objectStyle"))
        return QStringLiteral("color");
    if (key == QLatin1String("transform"))
        return QStringLiteral("position");
    if (key == QLatin1String("width") || key == QLatin1String("height") || key == QLatin1String("frame"))
        return QStringLiteral("size");
    if (key == QLatin1String("hidden"))
        return QStringLiteral("visible");
    if (key == QLatin1String("image") || key == QLatin1String("source"))
        return QStringLiteral("image");
    return QStringLiteral("other");
}

class Extractor {
public:
    Extractor(State& st, const J& g, const QSet<QString>& structural)
        : m_st(st), m_g(g), m_struct(structural)
    {
        m_nur = st.scope == 1;
        m_dv = st.table.deviation(st.cur);
        m_p = m_dv.value(QStringLiteral("p")).toObject();
        m_rm = m_dv.value(QStringLiteral("rm")).toArray();
        m_add = m_dv.value(QStringLiteral("add")).toArray();
    }

    const J& design() const { return m_g; }
    const QList<Kept>& kept() const { return m_kept; }

    void modify(const QString& id, const J& d, const J& before)
    {
        // Objekt, das es nur auf diesem Etikett gibt
        const int ai = addIndexContaining(id);
        if (ai >= 0) {
            J e = m_add[ai].toObject();
            J node = e.value(QStringLiteral("node")).toObject();
            editNode(node, id, [&](J& n) { mergeProps(n, d); });
            e[QStringLiteral("node")] = node;
            m_add[ai] = e;
            return;
        }
        const J gn = findNode(m_g, id);
        if (gn.isEmpty())
            return;
        const QString type = gn.value(kType).toString();
        const bool page = type == QLatin1String("page") || type == QLatin1String("layer");
        if (m_nur && !page)
            modifyOnlyThis(id, d, before, gn, type);
        else
            modifyAll(id, d, before, gn, type);
    }

    void insert(const QString& parent, int index, const J& node)
    {
        const int ai = addIndexContaining(parent);
        if (ai >= 0) {
            J e = m_add[ai].toObject();
            J tree = e.value(QStringLiteral("node")).toObject();
            insertNode(tree, parent, index, node);
            e[QStringLiteral("node")] = tree;
            m_add[ai] = e;
            return;
        }
        if (!hasNode(m_g, parent))
            return;
        if (m_nur) {
            J e;
            e[QStringLiteral("parent")] = parent;
            e[QStringLiteral("index")] = index;
            e[QStringLiteral("node")] = node;
            m_add.append(e);
        } else {
            insertNode(m_g, parent, index, node);
        }
    }

    void remove(const QString& id)
    {
        const int ai = addIndexContaining(id);
        if (ai >= 0) {
            J e = m_add[ai].toObject();
            J tree = e.value(QStringLiteral("node")).toObject();
            if (idOf(tree) == id) {
                m_add.removeAt(ai);
            } else {
                removeNode(tree, id);
                e[QStringLiteral("node")] = tree;
                m_add[ai] = e;
            }
            return;
        }
        if (!hasNode(m_g, id))
            return;
        if (m_nur) {
            if (!m_rm.contains(id))
                m_rm.append(id);
            m_p.remove(id);
            return;
        }
        removeNode(m_g, id);
        if (m_struct.contains(id))
            return; // umgeordnet: wird gleich wieder eingefügt, die Abweichungen bleiben
        m_p.remove(id);
        for (int i = m_rm.size() - 1; i >= 0; --i)
            if (m_rm[i].toString() == id)
                m_rm.removeAt(i);
        for (int r = 0; r < m_st.table.rowCount(); ++r) {
            if (r == m_st.cur || designIndex(m_st, r) != designIndex(m_st, m_st.cur))
                continue;
            J dv = m_st.table.deviation(r);
            if (dv.isEmpty())
                continue;
            J p = dv.value(QStringLiteral("p")).toObject();
            QJsonArray rm = dv.value(QStringLiteral("rm")).toArray();
            p.remove(id);
            for (int i = rm.size() - 1; i >= 0; --i)
                if (rm[i].toString() == id)
                    rm.removeAt(i);
            setKey(dv, QStringLiteral("p"), p.isEmpty() ? QJsonValue() : QJsonValue(p));
            setKey(dv, QStringLiteral("rm"), rm.isEmpty() ? QJsonValue() : QJsonValue(rm));
            m_st.table.setDeviation(r, dv);
        }
        for (auto it = m_st.table.bind.begin(); it != m_st.table.bind.end();) {
            if (it.value() == id)
                it = m_st.table.bind.erase(it);
            else
                ++it;
        }
    }

    // Die Abweichungen der aktuellen Zeile zurück in die Liste
    void finish()
    {
        J out = m_dv;
        setKey(out, QStringLiteral("p"), m_p.isEmpty() ? QJsonValue() : QJsonValue(m_p));
        setKey(out, QStringLiteral("rm"), m_rm.isEmpty() ? QJsonValue() : QJsonValue(m_rm));
        setKey(out, QStringLiteral("add"), m_add.isEmpty() ? QJsonValue() : QJsonValue(m_add));
        m_st.table.setDeviation(m_st.cur, out);
    }

private:
    static void setKey(J& o, const QString& key, const QJsonValue& v)
    {
        if (v.isUndefined() || v.isNull())
            o.remove(key);
        else
            o[key] = v;
    }

    int addIndexContaining(const QString& id) const
    {
        for (int i = 0; i < m_add.size(); ++i)
            if (hasNode(m_add[i].toObject().value(QStringLiteral("node")).toObject(), id))
                return i;
        return -1;
    }

    int boundColumn(const QString& id) const
    {
        const QStringList cols = m_st.table.columns();
        for (auto it = m_st.table.bind.begin(); it != m_st.table.bind.end(); ++it)
            if (it.value() == id)
                return int(cols.indexOf(it.key()));
        return -1;
    }

    void modifyAll(const QString& id, J d, const J& before, const J& gn, const QString& type)
    {
        const int col = type == QLatin1String("text") && d.contains(kParagraphs) ? boundColumn(id) : -1;
        // Eigener Text dieses Etiketts (nicht in einer Spalte der Liste), und diese Änderung lässt den Text, wie er ist: «Alle» gilt dem
        // Format (Farbe, Schrift …) und nimmt den eigenen Text nicht in die Gestaltung. Das Etikett behält Text und folgt dem Format.
        bool ownText = false;
        if (type == QLatin1String("text") && col < 0 && d.contains(kParagraphs)) {
            const QJsonArray after = d.value(kParagraphs).toArray();
            const QString plainBefore = plainText(before.value(kParagraphs).toArray());
            const QString plainG = plainText(gn.value(kParagraphs).toArray());
            if (before.contains(kParagraphs) && plainText(after) == plainBefore && plainBefore != plainG) {
                d[kParagraphs] = applyCellText(after, plainG);
                ownText = true;
            }
        }
        if (col >= 0) {
            // Gebundener Text: die Zelle dieser Zeile ist der Text dieses Etiketts
            const QString cell = m_st.table.cell(m_st.cur, col);
            const QJsonArray after = d.value(kParagraphs).toArray();
            if (!cell.isEmpty() && plainText(after) == cell) {
                d[kParagraphs] = applyCellText(after, plainText(gn.value(kParagraphs).toArray())); // nur das Format
            } else {
                m_st.table.setCell(m_st.cur, col, QString()); // neuer Text für alle
                // Andere Etiketten mit eigenem Text (eigene Zelle) behalten ihn
                for (int r = 0; r < m_st.table.rowCount(); ++r)
                    if (r != m_st.cur && designIndex(m_st, r) == designIndex(m_st, m_st.cur) && !m_st.table.cell(r, col).isEmpty())
                        m_kept.append({r, id, kParagraphs, QStringLiteral("text")});
            }
        }
        editNode(m_g, id, [&](J& n) { mergeProps(n, d); });
        // Dieses Etikett übernimmt die Änderung und verliert dafür die eigene Abweichung
        J pe = m_p.value(id).toObject();
        for (auto it = d.begin(); it != d.end(); ++it)
            pe.remove(it.key());
        if (ownText)
            pe[kParagraphs] = applyCellText(d.value(kParagraphs).toArray(), plainText(before.value(kParagraphs).toArray()));
        if (pe.isEmpty())
            m_p.remove(id);
        else
            m_p[id] = pe;
        // Andere Etiketten mit eigenem Wert behalten ihn
        for (int r = 0; r < m_st.table.rowCount(); ++r) {
            if (r == m_st.cur || designIndex(m_st, r) != designIndex(m_st, m_st.cur))
                continue;
            const J pr = m_st.table.deviation(r).value(QStringLiteral("p")).toObject().value(id).toObject();
            for (auto it = d.begin(); it != d.end(); ++it)
                if (pr.contains(it.key()))
                    m_kept.append({r, id, it.key(), kindOf(it.key(), gn, d)});
        }
    }

    void modifyOnlyThis(const QString& id, const J& d, const J& before, const J& gn, const QString& type)
    {
        J pe = m_p.value(id).toObject();
        J rest = d;
        if (d.contains(kParagraphs) && type == QLatin1String("text")) {
            const QJsonArray after = d.value(kParagraphs).toArray();
            const QJsonArray gPar = gn.value(kParagraphs).toArray();
            const QString plain = plainText(after);
            int col = boundColumn(id);
            if (col < 0 && plain != plainText(before.value(kParagraphs).toArray()) && !hasPlaceholder(plainText(gPar))) {
                // Erster eigener Text: eine Spalte der Liste, benannt wie das Objekt
                const QString name = m_g.isEmpty() ? QString() : gn.value(QStringLiteral("name")).toString();
                const QString column = m_st.table.addColumn(name.isEmpty() ? tr("Text") : name);
                m_st.table.bind.insert(column, id);
                col = int(m_st.table.columns().indexOf(column));
            }
            if (col >= 0) {
                m_st.table.setCell(m_st.cur, col, plain != plainText(gPar) ? plain : QString());
                if (after == applyCellText(gPar, plain))
                    pe.remove(kParagraphs);
                else
                    pe[kParagraphs] = after;
                rest.remove(kParagraphs);
            }
        }
        for (auto it = rest.begin(); it != rest.end(); ++it) {
            if (*it == valueOf(gn, it.key()))
                pe.remove(it.key());
            else
                pe[it.key()] = *it;
        }
        if (pe.isEmpty())
            m_p.remove(id);
        else
            m_p[id] = pe;
    }

    State& m_st;
    J m_g;
    QSet<QString> m_struct;
    bool m_nur = false;
    J m_dv;
    J m_p;
    QJsonArray m_rm;
    QJsonArray m_add;
    QList<Kept> m_kept;
};

// --- Seite im Editor an einen Seitenbaum angleichen ---------------------------------------------------------------------

void syncNode(Transaction& tx, const Node& live, const J& target)
{
    J want = target;
    want.remove(kType);
    want.remove(kId);
    want.remove(kChildren);
    if (serial::properties(live) != want)
        tx.modify(live.id(), [&target](Node& n) { n.readProperties(target); });
    const QJsonArray wanted = target.value(kChildren).toArray();
    QSet<QString> wantedIds;
    for (const QJsonValue& c : wanted)
        wantedIds.insert(idOf(c.toObject()));
    for (int i = live.childCount() - 1; i >= 0; --i)
        if (!wantedIds.contains(QString::number(live.child(i)->id())))
            tx.remove(live.child(i)->id());
    for (int i = 0; i < wanted.size(); ++i) {
        const J t = wanted[i].toObject();
        const QString id = idOf(t);
        if (i < live.childCount() && QString::number(live.child(i)->id()) == id) {
            syncNode(tx, *live.child(i), t);
            continue;
        }
        for (int k = 0; k < live.childCount(); ++k)
            if (QString::number(live.child(k)->id()) == id) {
                tx.remove(live.child(k)->id()); // an falscher Stelle: neu einsetzen
                break;
            }
        if (std::unique_ptr<Node> node = serial::fromJson(t, serial::Ids::Keep))
            tx.insert(live.id(), i, std::move(node));
    }
}

void collectSubtreeIds(const Node& n, QSet<NodeId>& out)
{
    out.insert(n.id());
    for (int i = 0; i < n.childCount(); ++i)
        collectSubtreeIds(*n.child(i), out);
}

} // namespace

// --- Öffentlich: reine Funktionen ---------------------------------------------------------------------------------------

QString plainText(const QJsonArray& paragraphs)
{
    QStringList lines;
    for (const QJsonValue& p : paragraphs) {
        QString line;
        for (const QJsonValue& r : p.toObject().value(QStringLiteral("runs")).toArray())
            line += r.toObject().value(QStringLiteral("text")).toString();
        lines << line;
    }
    return lines.join(QLatin1Char('\n'));
}

QJsonArray applyCellText(const QJsonArray& paragraphs, const QString& text)
{
    if (!paragraphs.isEmpty() && plainText(paragraphs) == text)
        return paragraphs;
    QJsonArray out;
    const QStringList lines = text.split(QLatin1Char('\n'));
    for (int i = 0; i < lines.size(); ++i) {
        J para = paragraphs.isEmpty() ? J() : paragraphs[std::min<int>(i, int(paragraphs.size()) - 1)].toObject();
        const QJsonArray runs = para.value(QStringLiteral("runs")).toArray();
        J run = runs.isEmpty() ? J() : runs[0].toObject();
        run[QStringLiteral("text")] = lines[i];
        para[QStringLiteral("runs")] = QJsonArray{run};
        out.append(para);
    }
    return out;
}

QJsonObject findNode(const QJsonObject& tree, const QString& id)
{
    if (idOf(tree) == id)
        return tree;
    for (const QJsonValue& c : tree.value(kChildren).toArray()) {
        const J found = findNode(c.toObject(), id);
        if (!found.isEmpty())
            return found;
    }
    return {};
}

QJsonObject materialize(const QJsonObject& design, const labelfill::Table& table, int row)
{
    const J dv = table.deviation(row);
    if (dv.value(QStringLiteral("own")).isObject())
        return dv.value(QStringLiteral("own")).toObject();
    J tree = design;
    for (const QJsonValue& id : dv.value(QStringLiteral("rm")).toArray())
        removeNode(tree, id.toString());
    const J p = dv.value(QStringLiteral("p")).toObject();
    for (auto it = p.begin(); it != p.end(); ++it)
        editNode(tree, it.key(), [&](J& n) { mergeProps(n, it->toObject()); });
    for (const QJsonValue& v : dv.value(QStringLiteral("add")).toArray()) {
        const J e = v.toObject();
        insertNode(tree, e.value(QStringLiteral("parent")).toString(), e.value(QStringLiteral("index")).toInt(-1),
                   e.value(QStringLiteral("node")).toObject());
    }
    if (!table.bind.isEmpty()) {
        const QStringList cols = table.columns();
        for (auto it = table.bind.begin(); it != table.bind.end(); ++it) {
            const qsizetype c = cols.indexOf(it.key());
            const QString text = c < 0 ? QString() : table.cell(row, int(c));
            if (!text.isEmpty())
                editNode(tree, it.value(), [&](J& n) { n[kParagraphs] = applyCellText(n.value(kParagraphs).toArray(), text); });
        }
    }
    return tree;
}

// --- Öffentlich: Zustand ------------------------------------------------------------------------------------------------

State read(const Document& doc)
{
    State st = readOptions(doc.masterPage().options());
    if (doc.pageCount() != 1)
        st.valid = false;
    return st;
}

// Baum einer Gestaltung auf eine neue Seitengrösse: Inhalt bleibt in der Mitte (wie Editor::setPageSize)
static QJsonObject resizedTree(const QJsonObject& tree, const QSizeF& size)
{
    if (tree.isEmpty())
        return tree;
    std::unique_ptr<Node> node = serial::fromJson(tree, serial::Ids::Keep);
    Page* page = node_cast<Page>(node.get());
    if (!page)
        return tree;
    const QSizeF old = page->size();
    if (old == size)
        return tree;
    const QPointF shift((size.width() - old.width()) / 2, (size.height() - old.height()) / 2);
    page->setSize(size);
    for (Guide& g : page->guides())
        g.anchor += shift;
    if (!shift.isNull())
        for (int l = 0; l < page->childCount(); ++l)
            for (int i = 0; i < page->child(l)->childCount(); ++i)
                if (auto* o = node_cast<DrawObject>(page->child(l)->child(i)))
                    o->applyTransform(xform::translation(shift));
    return serial::toJson(*node);
}

void resizeDesigns(Transaction& tx, Document& doc, const QSizeF& size)
{
    State st = readOptions(doc.masterPage().options());
    if (!st.valid)
        return;
    QMap<QString, QJsonValue> out;
    if (!st.designs.isEmpty()) {
        for (Design& d : st.designs)
            d.tree = resizedTree(d.tree, size);
        out.insert(QStringLiteral("doc/label/designs"), designsJson(st.designs));
    } else if (!st.design.isEmpty()) {
        out.insert(QStringLiteral("doc/label/design"), compact(resizedTree(st.design, size)));
    }
    bool tableChanged = false;
    for (int r = 0; r < st.table.rowCount(); ++r) {
        J dv = st.table.deviation(r);
        if (dv.value(QStringLiteral("own")).isObject()) {
            dv[QStringLiteral("own")] = resizedTree(dv.value(QStringLiteral("own")).toObject(), size);
            st.table.setDeviation(r, dv);
            tableChanged = true;
        }
    }
    if (tableChanged)
        out.insert(QStringLiteral("doc/label/table"), labelfill::toJson(st.table, st.settings));
    if (!out.isEmpty())
        writeOptions(tx, doc, out);
}

bool available(const Document& doc)
{
    return read(doc).valid;
}

Suppress::Suppress()
{
    ++g_suppress;
}

Suppress::~Suppress()
{
    --g_suppress;
}

QList<Kept> keptOverrides()
{
    return g_kept;
}

void clearKept()
{
    g_kept.clear();
}

void install(Document& doc)
{
    doc.setCommitHook(&commitHook);
}

void commitHook(Transaction& tx)
{
    if (g_suppress > 0)
        return;
    Document& doc = tx.document();
    const J opts = doc.masterPage().options();
    if (opts.value(QStringLiteral("doc/label/labels")).toInt() != 1 || opts.value(QStringLiteral("doc/label/table")).toString().isEmpty()
        || doc.pageCount() != 1)
        return;
    State st = readOptions(opts);
    if (!st.valid)
        return;
    const int cur = st.cur;
    const QString origTable = labelfill::toJson(st.table, st.settings);
    const J origDesign = st.design;
    const QString origDesigns = designsJson(st.designs);

    // Änderungen an der Seite (nicht an der Masterseite)
    QSet<NodeId> masterIds;
    collectSubtreeIds(doc.masterPage(), masterIds);
    masterIds.insert(doc.root().id());
    std::vector<const Change*> pcs;
    for (const Change& c : tx.changes().changes) {
        if (c.kind == Change::Kind::Modify) {
            for (auto it = c.after.begin(); it != c.after.end(); ++it)
                if (!masterIds.contains(it.key().toULongLong())) {
                    pcs.push_back(&c);
                    break;
                }
        } else if (!masterIds.contains(c.parentId)) {
            pcs.push_back(&c);
        }
    }
    if (pcs.empty())
        return;

    const J pageNow = serial::toJson(doc.page(0));
    J dv = st.table.deviation(cur);
    const bool alle = st.scope == 0;
    g_kept.clear(); // der Hinweis gilt nur für den letzten Schritt
    if (alle) {
        for (int r = 0; r < st.table.rowCount(); ++r)
            if (r != cur && designIndex(st, r) == designIndex(st, cur) && st.table.deviation(r).contains(QStringLiteral("own")))
                g_kept.append({r, QString(), QStringLiteral("own"), QStringLiteral("own")});
    }

    QMap<QString, QJsonValue> out;
    auto store = [&](const J& g) {
        // Abweichungen und Gestaltung zurück in die Optionen, aber nur, wenn sich etwas geändert hat
        bool any = !st.table.bind.isEmpty();
        for (int r = 0; r < st.table.rowCount() && !any; ++r)
            any = st.table.hasDeviation(r);
        const QString table = labelfill::toJson(st.table, st.settings);
        if (table != origTable)
            out.insert(QStringLiteral("doc/label/table"), table);
        if (!st.designs.isEmpty()) {
            // Mehrere Gestaltungen: G der Gestaltung des Etiketts steht ausdrücklich in der Liste
            st.designs[designIndex(st, cur)].tree = g;
            const QString list = designsJson(st.designs);
            if (list != origDesigns) {
                out.insert(QStringLiteral("doc/label/designs"), list);
                out.insert(QStringLiteral("doc/label/v"), 2);
            }
            if (!out.isEmpty())
                writeOptions(tx, doc, out);
            return;
        }
        const J design = any ? g : J();
        if (design != origDesign) {
            out.insert(QStringLiteral("doc/label/design"), design.isEmpty() ? QString() : compact(design));
            if (any)
                out.insert(QStringLiteral("doc/label/v"), 2);
        }
        if (!out.isEmpty())
            writeOptions(tx, doc, out);
    };

    // Dieses Etikett hat eine eigene Gestaltung: sie folgt der Seite, «Alle» erreicht sie nicht
    if (dv.value(QStringLiteral("own")).isObject()) {
        dv[QStringLiteral("own")] = pageNow;
        st.table.setDeviation(cur, dv);
        store(st.design);
        return;
    }
    if (st.design.isEmpty() && alle)
        return; // keine Abweichung: G ist die Seite selbst
    const J g = st.design.isEmpty() ? revertChanges(pageNow, tx.changes().changes) : st.design;

    // Umordnen, Gruppieren: Remove und Insert derselben Id
    QSet<QString> removedIds, insertedIds, structural;
    for (const Change* c : pcs) {
        if (c->kind == Change::Kind::Remove)
            removedIds.insert(QString::number(c->id));
        else if (c->kind == Change::Kind::Insert)
            insertedIds.insert(QString::number(c->id));
    }
    structural = removedIds & insertedIds;
    if (!alle && !structural.isEmpty()) {
        // Nicht als Eigenschaften, Hinzufügen oder Löschen darstellbar: eigene Gestaltung dieses Etiketts
        dv[QStringLiteral("own")] = pageNow;
        st.table.setDeviation(cur, dv);
        store(g);
        return;
    }
    QSet<QString> insertedAll;
    for (const Change* c : pcs)
        if (c->kind == Change::Kind::Insert)
            if (const Node* n = doc.find(c->id))
                collectIds(serial::toJson(*n), insertedAll);

    Extractor ex(st, g, structural);
    for (const Change* c : pcs) {
        switch (c->kind) {
        case Change::Kind::Modify:
            for (auto it = c->after.begin(); it != c->after.end(); ++it) {
                if (masterIds.contains(it.key().toULongLong()) || insertedAll.contains(it.key()))
                    continue;
                const J before = c->before.value(it.key()).toObject();
                const J d = diffProps(before, it->toObject());
                if (!d.isEmpty())
                    ex.modify(it.key(), d, before);
            }
            break;
        case Change::Kind::Insert:
            if (const Node* n = doc.find(c->id))
                ex.insert(QString::number(c->parentId), c->index, serial::toJson(*n));
            break;
        case Change::Kind::Remove:
            ex.remove(QString::number(c->id));
            break;
        }
    }
    ex.finish();
    if (alle)
        g_kept.append(ex.kept());
    store(ex.design());
}

void setScope(Document& doc, int scope)
{
    if (read(doc).scope == scope && doc.masterPage().options().contains(QStringLiteral("doc/label/scope")))
        return;
    const Suppress quiet;
    Transaction tx(doc, tr("Alle oder nur dieses Etikett"));
    writeOptions(tx, doc, {{QStringLiteral("doc/label/scope"), scope}});
    tx.commitWithoutUndo();
}

bool namesView(const Document& doc)
{
    return doc.masterPage().options().value(QStringLiteral("doc/label/names")).toInt(0) == 1;
}

void setNamesView(Document& doc, bool names)
{
    if (namesView(doc) == names)
        return;
    const Suppress quiet;
    Transaction tx(doc, tr("Daten oder Platzhalter"));
    writeOptions(tx, doc, {{QStringLiteral("doc/label/names"), names ? QJsonValue(1) : QJsonValue()}});
    tx.commitWithoutUndo();
}

bool go(Document& doc, int row)
{
    const State st = read(doc);
    if (!st.valid || row < 0 || row >= st.table.rowCount())
        return false;
    if (row == st.cur)
        return true;
    const Suppress quiet;
    Transaction tx(doc, tr("Etikett wechseln"));
    if (const J g = designOf(st, row); !g.isEmpty())
        syncNode(tx, doc.page(0), materialize(g, st.table, row));
    writeOptions(tx, doc, {{QStringLiteral("doc/label/cur"), row == 0 ? QJsonValue() : QJsonValue(row)}});
    tx.commit();
    return true;
}

int designIndex(const State& st, int row)
{
    if (st.designs.isEmpty())
        return 0;
    return std::clamp(st.table.design(row), 0, int(st.designs.size()) - 1);
}

QJsonObject designOf(const State& st, int row)
{
    return st.designs.isEmpty() ? st.design : st.designs[designIndex(st, row)].tree;
}

int designCount(const State& st)
{
    return std::max(1, int(st.designs.size()));
}

QString designName(const State& st, int index)
{
    if (index >= 0 && index < st.designs.size() && !st.designs[index].name.isEmpty())
        return st.designs[index].name;
    return tr("Gestaltung %1").arg(index + 1);
}

int designLabels(const State& st, int index)
{
    int n = 0;
    for (int r = 0, rows = labelCount(st); r < rows; ++r)
        if (designIndex(st, r) == index)
            ++n;
    return n;
}

bool rowDeviates(const State& st, int row)
{
    if (st.table.hasDeviation(row))
        return true;
    const QStringList cols = st.table.columns();
    for (auto it = st.table.bind.cbegin(); it != st.table.bind.cend(); ++it) {
        const qsizetype c = cols.indexOf(it.key());
        if (c >= 0 && !st.table.cell(row, int(c)).isEmpty())
            return true;
    }
    return false;
}

int labelCount(const State& st)
{
    int n = st.table.rowCount();
    while (n > 1 && n - 1 != st.cur && st.table.rowIsEmpty(n - 1))
        --n;
    return std::max(1, n);
}

namespace {

// Seite und Optionen eines geänderten Zustands in einer Transaktion: Liste, Gestaltung, Zeile; die Seite folgt der Zeile cur
void writeState(Transaction& tx, Document& doc, State st)
{
    const int rows = st.table.rowCount();
    st.cur = std::clamp(st.cur, 0, std::max(0, rows - 1));
    QMap<QString, QJsonValue> out;
    out.insert(QStringLiteral("doc/label/table"), labelfill::toJson(st.table, st.settings));
    out.insert(QStringLiteral("doc/label/cur"), st.cur == 0 ? QJsonValue() : QJsonValue(st.cur));
    bool any = !st.table.bind.isEmpty();
    for (int r = 0; r < rows && !any; ++r)
        any = st.table.hasDeviation(r);
    if (!st.designs.isEmpty()) {
        out.insert(QStringLiteral("doc/label/designs"), designsJson(st.designs));
        out.insert(QStringLiteral("doc/label/design"), QString());
        out.insert(QStringLiteral("doc/label/v"), 2);
    } else if (!any && !st.design.isEmpty()) {
        // keine Abweichung mehr: G ist wieder die Seite selbst (sie steht schon im Editor, siehe unten)
        out.insert(QStringLiteral("doc/label/design"), QString());
        out.insert(QStringLiteral("doc/label/v"), QString());
    }
    if (const J g = designOf(st, st.cur); !g.isEmpty())
        syncNode(tx, doc.page(0), materialize(g, st.table, st.cur));
    writeOptions(tx, doc, out);
}

} // namespace

bool storeTable(Document& doc, const labelfill::Table& table, const labelfill::Settings& settings, const QString& label)
{
    State st = read(doc);
    if (!st.valid)
        return false;
    st.table = table;
    st.settings = settings;
    const Suppress quiet;
    Transaction tx(doc, label);
    writeState(tx, doc, st);
    tx.commit();
    return true;
}

int newLabel(Document& doc)
{
    State st = read(doc);
    if (!st.valid)
        return -1;
    const int at = std::min(st.cur + 1, st.table.rowCount());
    // Ein neues Etikett übernimmt die gebundenen Textspalten der Zeile (feste Texte der Gestaltung); Felder einer importierten Liste (Adressen, Namen)
    // bleiben leer, sonst gäbe es die Adresse doppelt. Eine von Hand getippte Liste wird wie bisher kopiert.
    QStringList values = st.table.row(st.cur);
    if (!st.table.source.isEmpty()) {
        const QStringList cols = st.table.columns();
        for (int c = 0; c < values.size() && c < cols.size(); ++c)
            if (!st.table.bind.contains(cols[c]))
                values[c].clear();
    }
    J dv = st.table.deviation(st.cur);
    const int design = st.table.design(st.cur);
    st.table.addRow(at, values);
    dv[QStringLiteral("keep")] = true; // ein leeres neues Etikett wird trotzdem gedruckt
    st.table.setDeviation(at, dv);
    st.table.setDesign(at, design);
    st.cur = at;
    const Suppress quiet;
    Transaction tx(doc, tr("Neues Etikett"));
    writeState(tx, doc, st);
    writeOptions(tx, doc, {{QStringLiteral("doc/label/scope"), 1}});
    tx.commit();
    return at;
}

namespace {

// Gestaltung ohne Inhalt: die Seite mit ihren Ebenen, aber ohne Objekte
J emptiedDesign(J tree)
{
    QJsonArray kept;
    for (const QJsonValue& c : tree.value(kChildren).toArray()) {
        J layer = c.toObject();
        if (layer.value(kType).toString() != QLatin1String("layer"))
            continue;
        layer.remove(kChildren);
        kept.append(layer);
    }
    tree[kChildren] = kept;
    return tree;
}

} // namespace

int newDesign(Document& doc, bool copy, const QString& name)
{
    State st = read(doc);
    if (!st.valid)
        return -1;
    const J page = serial::toJson(doc.page(0));
    if (st.designs.isEmpty())
        st.designs.append({QString(), st.design.isEmpty() ? page : st.design});
    const int k = int(st.designs.size());
    st.designs.append({name, copy ? page : emptiedDesign(page)});
    const int at = std::min(st.cur + 1, st.table.rowCount());
    st.table.addRow(at, copy ? st.table.row(st.cur) : QStringList());
    J dv;
    dv[QStringLiteral("keep")] = true; // ein leeres Etikett wird trotzdem gedruckt
    st.table.setDeviation(at, dv);
    st.table.setDesign(at, k);
    st.cur = at;
    const Suppress quiet;
    Transaction tx(doc, tr("Neue Gestaltung"));
    writeState(tx, doc, st);
    tx.commit();
    return at;
}

bool renameDesign(Document& doc, int index, const QString& name)
{
    State st = read(doc);
    if (!st.valid || index < 0 || index >= designCount(st))
        return false;
    if (st.designs.isEmpty())
        st.designs.append({QString(), st.design.isEmpty() ? serial::toJson(doc.page(0)) : st.design});
    if (st.designs[index].name == name)
        return false;
    st.designs[index].name = name;
    const Suppress quiet;
    Transaction tx(doc, tr("Gestaltung umbenennen"));
    writeState(tx, doc, st);
    tx.commit();
    return true;
}

bool deleteDesign(Document& doc, int index)
{
    State st = read(doc);
    if (!st.valid || st.designs.size() < 2 || index < 0 || index >= st.designs.size() || designLabels(st, index) > 0
        || designIndex(st, st.cur) == index)
        return false;
    // auch die leere Schlusszeile kann noch auf die Gestaltung zeigen
    for (int r = 0; r < st.table.rowCount(); ++r) {
        const int d = designIndex(st, r);
        if (d == index)
            st.table.setDesign(r, designIndex(st, st.cur));
    }
    st.designs.removeAt(index);
    for (int r = 0; r < st.table.rowCount(); ++r)
        if (st.table.design(r) > index)
            st.table.setDesign(r, st.table.design(r) - 1);
    // st.cur zeigt jetzt auf die um eins verschobene Gestaltung; die Seite im Editor bleibt, wie sie ist
    st.design = designOf(st, st.cur);
    const Suppress quiet;
    Transaction tx(doc, tr("Gestaltung löschen"));
    writeState(tx, doc, st);
    tx.commit();
    return true;
}

bool resetLabel(Document& doc)
{
    State st = read(doc);
    if (!st.valid || !rowDeviates(st, st.cur))
        return false;
    J dv;
    if (st.table.deviation(st.cur).value(QStringLiteral("keep")).toBool())
        dv[QStringLiteral("keep")] = true;
    st.table.setDeviation(st.cur, dv);
    // eigener Text einer Textspalte: die Zelle wird leer («wie alle»)
    const QStringList cols = st.table.columns();
    for (auto it = st.table.bind.cbegin(); it != st.table.bind.cend(); ++it) {
        const qsizetype c = cols.indexOf(it.key());
        if (c >= 0)
            st.table.setCell(st.cur, int(c), QString());
    }
    const Suppress quiet;
    Transaction tx(doc, tr("Wie die anderen"));
    writeState(tx, doc, st);
    tx.commit();
    return true;
}

namespace {

// Spalte der Liste, an die das Objekt gebunden ist (-1: keine)
int boundColumnOf(const State& st, const QString& id)
{
    const QStringList cols = st.table.columns();
    for (auto it = st.table.bind.cbegin(); it != st.table.bind.cend(); ++it)
        if (it.value() == id)
            return int(cols.indexOf(it.key()));
    return -1;
}

} // namespace

bool objectDeviates(const State& st, int row, const QString& id)
{
    if (!st.valid || row < 0 || row >= st.table.rowCount())
        return false;
    const J dv = st.table.deviation(row);
    if (dv.value(QStringLiteral("own")).isObject())
        return false;
    if (dv.value(QStringLiteral("p")).toObject().contains(id))
        return true;
    const int c = boundColumnOf(st, id);
    return c >= 0 && !st.table.cell(row, c).isEmpty();
}

bool resetObjects(Document& doc, const QStringList& ids)
{
    State st = read(doc);
    if (!st.valid)
        return false;
    bool any = false;
    for (const QString& id : ids) {
        if (!objectDeviates(st, st.cur, id))
            continue;
        J dv = st.table.deviation(st.cur);
        J p = dv.value(QStringLiteral("p")).toObject();
        p.remove(id);
        if (p.isEmpty())
            dv.remove(QStringLiteral("p"));
        else
            dv[QStringLiteral("p")] = p;
        st.table.setDeviation(st.cur, dv);
        if (const int c = boundColumnOf(st, id); c >= 0)
            st.table.setCell(st.cur, c, QString());
        any = true;
    }
    if (!any)
        return false;
    const Suppress quiet;
    Transaction tx(doc, tr("Wie bei allen"));
    writeState(tx, doc, st);
    tx.commit();
    return true;
}

bool alsoThere(Document& doc)
{
    State st = read(doc);
    if (!st.valid)
        return false;
    bool any = false;
    for (const Kept& k : g_kept) {
        if (k.key == QLatin1String("own") || k.row < 0 || k.row >= st.table.rowCount())
            continue;
        J dv = st.table.deviation(k.row);
        J p = dv.value(QStringLiteral("p")).toObject();
        J pe = p.value(k.id).toObject();
        // eigener Text einer Spalte der Liste: die Zelle ist der eigene Wert
        const int cell = k.key == kParagraphs ? boundColumnOf(st, k.id) : -1;
        const bool ownCell = cell >= 0 && !st.table.cell(k.row, cell).isEmpty();
        if (!pe.contains(k.key) && !ownCell)
            continue;
        pe.remove(k.key);
        if (pe.isEmpty())
            p.remove(k.id);
        else
            p[k.id] = pe;
        if (p.isEmpty())
            dv.remove(QStringLiteral("p"));
        else
            dv[QStringLiteral("p")] = p;
        st.table.setDeviation(k.row, dv);
        if (k.key == kParagraphs)
            if (const int c = boundColumnOf(st, k.id); c >= 0)
                st.table.setCell(k.row, c, QString());
        any = true;
    }
    if (!any)
        return false;
    g_kept.clear();
    const Suppress quiet;
    Transaction tx(doc, tr("Auch dort ändern"));
    writeState(tx, doc, st);
    tx.commit();
    return true;
}

QString keptHint(const QList<Kept>& kept, bool* canAlso)
{
    constexpr qsizetype kMostNamed = 3;
    if (canAlso)
        *canAlso = false;
    if (kept.isEmpty())
        return {};
    // je Art: die Etiketten (1-basiert, aufsteigend)
    static const QStringList order = {QStringLiteral("color"), QStringLiteral("text"), QStringLiteral("font"), QStringLiteral("position"),
                                      QStringLiteral("size"), QStringLiteral("visible"), QStringLiteral("image"), QStringLiteral("other")};
    QStringList sentences;
    QList<int> ownRows;
    for (const QString& what : order) {
        QList<int> rows;
        for (const Kept& k : kept)
            if (k.what == what && !rows.contains(k.row + 1))
                rows << k.row + 1;
        if (rows.isEmpty())
            continue;
        std::sort(rows.begin(), rows.end());
        QStringList names;
        for (const int r : rows)
            names << QString::number(r);
        const QString list = names.size() == 1 ? names.first() : names.mid(0, names.size() - 1).join(QStringLiteral(", ")) + tr(" und ") + names.last();
        QString one, many; // «seine eigene Farbe» / «ihre eigene Farbe»
        if (what == QLatin1String("color")) { one = tr("seine eigene Farbe"); many = tr("ihre eigene Farbe"); }
        else if (what == QLatin1String("text")) { one = tr("seinen eigenen Text"); many = tr("ihren eigenen Text"); }
        else if (what == QLatin1String("font")) { one = tr("seine eigene Schrift"); many = tr("ihre eigene Schrift"); }
        else if (what == QLatin1String("position")) { one = tr("seine eigene Lage"); many = tr("ihre eigene Lage"); }
        else if (what == QLatin1String("size")) { one = tr("seine eigene Grösse"); many = tr("ihre eigene Grösse"); }
        else if (what == QLatin1String("visible")) { one = tr("seine eigene Sichtbarkeit"); many = tr("ihre eigene Sichtbarkeit"); }
        else if (what == QLatin1String("image")) { one = tr("sein eigenes Bild"); many = tr("ihr eigenes Bild"); }
        else { one = tr("seine eigene Einstellung"); many = tr("ihre eigene Einstellung"); }
        // Bis drei Etiketten mit Nummern, darüber nur die Zahl («12 Etiketten behalten ihre eigene Farbe»)
        if (rows.size() > kMostNamed)
            sentences << tr("%n Etiketten behalten %1", nullptr, int(rows.size())).arg(many);
        else
            sentences << (rows.size() == 1 ? tr("Etikett %1 behält %2").arg(list, one) : tr("Etikett %1 behalten %2").arg(list, many));
        if (canAlso)
            *canAlso = true;
    }
    for (const Kept& k : kept)
        if (k.what == QLatin1String("own") && !ownRows.contains(k.row + 1))
            ownRows << k.row + 1;
    if (!ownRows.isEmpty()) {
        std::sort(ownRows.begin(), ownRows.end());
        QStringList names;
        for (const int r : ownRows)
            names << QString::number(r);
        sentences << (ownRows.size() == 1 ? tr("Etikett %1 hat eine eigene Gestaltung").arg(names.first())
                                          : tr("Etikett %1 haben eine eigene Gestaltung").arg(names.join(QStringLiteral(", "))));
    }
    return sentences.join(QStringLiteral("; "));
}

std::function<std::shared_ptr<const Page>(int row)> pageForRows(const Document& doc)
{
    auto st = std::make_shared<State>(read(doc));
    if (!st->valid || st->design.isEmpty())
        return {};
    auto cache = std::make_shared<QHash<int, std::shared_ptr<const Page>>>();
    return [st, cache](int row) -> std::shared_ptr<const Page> {
        if (row < 0 || row >= st->table.rowCount() || row == st->cur)
            return nullptr;
        if (st->designs.isEmpty() && st->design.isEmpty())
            return nullptr;
        bool own = st->table.hasDeviation(row);
        if (!own && !st->table.bind.isEmpty()) {
            const QStringList cols = st->table.columns();
            for (auto it = st->table.bind.begin(); it != st->table.bind.end() && !own; ++it) {
                const qsizetype c = cols.indexOf(it.key());
                own = c >= 0 && !st->table.cell(row, int(c)).isEmpty();
            }
        }
        const int key = own ? row : -1 - designIndex(*st, row); // Zeilen ohne eigene Werte teilen sich die Gestaltung
        if (const auto it = cache->constFind(key); it != cache->constEnd())
            return *it;
        std::unique_ptr<Node> node = serial::fromJson(materialize(designOf(*st, row), st->table, row), serial::Ids::Keep);
        std::shared_ptr<const Page> page;
        if (node && dynamic_cast<Page*>(node.get()))
            page.reset(static_cast<Page*>(node.release()));
        cache->insert(key, page);
        return page;
    };
}

} // namespace vek::labelmodel
