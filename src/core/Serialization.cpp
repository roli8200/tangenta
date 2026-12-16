#include "Serialization.h"

#include "CurveObject.h"
#include "EllipseObject.h"
#include "PolygonObject.h"
#include "GroupObject.h"
#include "ImageObject.h"
#include "Page.h"
#include "RectangleObject.h"
#include "PerfectShape.h"
#include "TextObject.h"
#include "DimensionObject.h"
#include "QrCodeObject.h"
#include "QrBillObject.h"
#include "BarcodeObject.h"
#include "ChartObject.h"
#include "TableObject.h"
#include "CloneObject.h"
#include "SuperClipObject.h"
#include "BlendObject.h"
#include "ConnectorObject.h"
#include "Object3D.h"
#include "MockupObject.h"
#include "PlacedPageObject.h"

#include <QCoreApplication>
#include <QHash>
#include <QPair>

#include <algorithm>
#include <QJsonArray>

namespace vek {

namespace serial {

namespace {

const QString kType = QStringLiteral("type");
const QString kId = QStringLiteral("id");
const QString kChildren = QStringLiteral("children");

QHash<QString, Factory>& registry()
{
    static QHash<QString, Factory> types = [] {
        QHash<QString, Factory> t;
        t.insert(QStringLiteral("document"), [] { return std::make_unique<DocumentRoot>(); });
        t.insert(QStringLiteral("masterPage"), [] { return std::make_unique<Page>(true); });
        t.insert(QStringLiteral("page"), [] { return std::make_unique<Page>(false); });
        t.insert(QStringLiteral("layer"), [] { return std::make_unique<Layer>(); });
        t.insert(QStringLiteral("group"), [] { return std::make_unique<GroupObject>(); });
        t.insert(QStringLiteral("rectangle"), [] { return std::make_unique<RectangleObject>(); });
        t.insert(QStringLiteral("perfectshape"), [] { return std::make_unique<PerfectShapeObject>(); });
        t.insert(QStringLiteral("curve"), [] { return std::make_unique<CurveObject>(); });
        t.insert(QStringLiteral("ellipse"), [] { return std::make_unique<EllipseObject>(); });
        t.insert(QStringLiteral("polygon"), [] { return std::make_unique<PolygonObject>(); });
        t.insert(QStringLiteral("text"), [] { return std::make_unique<TextObject>(); });
        t.insert(QStringLiteral("dimension"), [] { return std::make_unique<DimensionObject>(); });
        t.insert(QStringLiteral("qrcode"), [] { return std::make_unique<QrCodeObject>(); });
        t.insert(QStringLiteral("qrbill"), [] { return std::make_unique<QrBillObject>(); });
        t.insert(QStringLiteral("barcode"), [] { return std::make_unique<BarcodeObject>(); });
        t.insert(QStringLiteral("table"), [] { return std::make_unique<TableObject>(); });
        t.insert(QStringLiteral("chart"), [] { return std::make_unique<ChartObject>(); });
        t.insert(QStringLiteral("clone"), [] { return std::make_unique<CloneObject>(); });
        t.insert(QStringLiteral("superclip"), [] { return std::make_unique<SuperClipObject>(); });
        // Dateien aus Version 0.85 und älter
        t.insert(QStringLiteral("powerclip"), [] { return std::make_unique<SuperClipObject>(); });
        t.insert(QStringLiteral("blend"), [] { return std::make_unique<BlendObject>(); });
        t.insert(QStringLiteral("connector"), [] { return std::make_unique<ConnectorObject>(); });
        t.insert(QStringLiteral("image"), [] { return std::make_unique<ImageObject>(); });
        t.insert(QStringLiteral("object3d"), [] { return std::make_unique<Object3D>(); });
        t.insert(QStringLiteral("placedpage"), [] { return std::make_unique<PlacedPageObject>(); });
        t.insert(QStringLiteral("mockup"), [] { return std::make_unique<MockupObject>(); });
        return t;
    }();
    return types;
}

} // namespace

void registerType(const QString& typeName, Factory factory)
{
    registry().insert(typeName, std::move(factory));
}

QJsonObject properties(const Node& node)
{
    QJsonObject o;
    node.writeProperties(o);
    return o;
}

QJsonObject toJson(const Node& node, Ids ids)
{
    QJsonObject o = properties(node);
    o[kType] = node.typeName();
    if (ids == Ids::Keep)
        o[kId] = QString::number(node.id()); // als Text: JSON-Zahlen sind nur 53 Bit genau
    if (node.childCount() > 0) {
        QJsonArray children;
        for (int i = 0; i < node.childCount(); ++i)
            children.append(toJson(*node.child(i), ids));
        o[kChildren] = children;
    }
    return o;
}

std::unique_ptr<Node> fromJson(const QJsonObject& json, Ids ids, QString* error)
{
    const QString type = json.value(kType).toString();
    const auto it = registry().constFind(type);
    if (it == registry().constEnd()) {
        if (error)
            *error = QStringLiteral("Unbekannter Objekttyp '%1'").arg(type);
        return nullptr;
    }
    std::unique_ptr<Node> node = (*it)();
    if (ids == Ids::Drop && json.contains(QStringLiteral("next"))) {
        // Verweise auf andere Knoten (Textketten) gelten nur mit den alten Ids
        QJsonObject own = json;
        own.remove(QStringLiteral("next"));
        node->readProperties(own);
    } else {
        node->readProperties(json);
    }
    if (ids == Ids::Keep)
        setDetachedId(*node, json.value(kId).toString().toULongLong());
    else
        node->setCopiedFrom(json.value(kId).toString().toULongLong()); // Transaction schreibt Verweise auf die Kopie um

    const QJsonArray children = json.value(kChildren).toArray();
    for (const QJsonValue& c : children) {
        std::unique_ptr<Node> child = fromJson(c.toObject(), ids, error);
        if (!child)
            return nullptr;
        if (!node->canContain(*child)) {
            if (error)
                *error = QCoreApplication::translate("vek::io", "'%1' darf nicht in '%2' liegen").arg(child->typeName(), node->typeName());
            return nullptr;
        }
        attachDetachedChild(*node, std::move(child));
    }
    return node;
}

const QStringList& referenceKeys()
{
    static const QStringList keys{QStringLiteral("next"), QStringLiteral("onPath"), QStringLiteral("master"),
                                  QStringLiteral("effectSource"), QStringLiteral("target"), QStringLiteral("linkTable")};
    return keys;
}

QJsonValue rewriteReferences(const QJsonValue& value, const std::function<QString(const QString&, const QString&)>& map)
{
    if (value.isArray()) {
        QJsonArray out;
        for (const QJsonValue& v : value.toArray())
            out.append(rewriteReferences(v, map));
        return out;
    }
    if (!value.isObject())
        return value;
    QJsonObject o = value.toObject();
    for (auto it = o.begin(); it != o.end(); ++it) {
        if (it.key() == kChildren)
            continue;
        if (it.value().isString() && referenceKeys().contains(it.key()))
            it.value() = map(it.key(), it.value().toString());
        else if (it.value().isObject() || it.value().isArray())
            it.value() = rewriteReferences(it.value(), map);
    }
    return o;
}

namespace {

// Erster Durchlauf: Ids in Dateireihenfolge mit ihrer Seite (Index unter der Wurzel)
void collectIds(const QJsonObject& node, int page, QList<QPair<QString, int>>& out)
{
    if (const QString id = node.value(kId).toString(); !id.isEmpty() && id != QLatin1String("0"))
        out.append({id, page});
    for (const QJsonValue& c : node.value(kChildren).toArray())
        collectIds(c.toObject(), page, out);
}

} // namespace

IdRepair repairDuplicateIds(QJsonObject& root)
{
    IdRepair result;
    QJsonArray pages = root.value(kChildren).toArray();
    QList<QPair<QString, int>> all;
    all.append({root.value(kId).toString(), -1});
    for (int i = 0; i < pages.size(); ++i)
        collectIds(pages[i].toObject(), i, all);
    quint64 maxId = 0;
    QHash<QString, int> count;
    for (const auto& [id, page] : std::as_const(all)) {
        maxId = std::max(maxId, id.toULongLong());
        ++count[id];
    }
    bool any = false;
    for (auto it = count.cbegin(); it != count.cend() && !any; ++it)
        any = it.value() > 1;
    if (!any)
        return result;

    // Zweiter Durchlauf: spätere Vorkommen umnummerieren; je Seite alte -> neue Id merken
    QHash<QString, int> firstPage;            // Id -> Seite des ersten Vorkommens
    QHash<int, QHash<QString, QString>> moved; // Seite -> (alte Id -> neue Id)
    std::function<QJsonObject(QJsonObject, int)> renumber = [&](QJsonObject node, int page) {
        const QString id = node.value(kId).toString();
        if (!id.isEmpty() && id != QLatin1String("0") && count.value(id) > 1) {
            if (!firstPage.contains(id)) {
                firstPage.insert(id, page);
            } else {
                const QString fresh = QString::number(++maxId);
                if (!moved[page].contains(id))
                    moved[page].insert(id, fresh);
                node[kId] = fresh;
                ++result.renumbered;
            }
        }
        QJsonArray children = node.value(kChildren).toArray();
        for (int i = 0; i < children.size(); ++i)
            children[i] = renumber(children[i].toObject(), page);
        if (!children.isEmpty())
            node[kChildren] = children;
        return node;
    };
    // Dritter Durchlauf: Verweise auf mehrdeutige Ids zeigen auf das Exemplar derselben Seite
    std::function<QJsonObject(QJsonObject, int)> relink = [&](QJsonObject node, int page) {
        node = rewriteReferences(node, [&](const QString&, const QString& target) {
            if (count.value(target) < 2 || firstPage.value(target, -2) == page)
                return target;
            const QString local = moved.value(page).value(target);
            if (local.isEmpty())
                return target;
            ++result.rewritten;
            return local;
        }).toObject();
        QJsonArray children = node.value(kChildren).toArray();
        for (int i = 0; i < children.size(); ++i)
            children[i] = relink(children[i].toObject(), page);
        if (!children.isEmpty())
            node[kChildren] = children;
        return node;
    };
    for (int i = 0; i < pages.size(); ++i)
        pages[i] = renumber(pages[i].toObject(), i);
    for (int i = 0; i < pages.size(); ++i)
        pages[i] = relink(pages[i].toObject(), i);
    root[kChildren] = pages;
    return result;
}

} // namespace serial

} // namespace vek
