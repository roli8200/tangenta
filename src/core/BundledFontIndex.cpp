#include "BundledFontIndex.h"

#ifdef VEK_RESOURCE_PACKS
#include "ResourcePacks.h"
#endif
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPair>
#include <QRegularExpression>
#include <QSet>

#include <algorithm>

namespace vek::bundledfonts {

namespace {

const QString kIndex = QStringLiteral("fonts-index.json");

Face faceFromJson(const QJsonObject& o, const QString& folder)
{
    Face f;
    f.family = o.value(QStringLiteral("family")).toString();
    f.style = o.value(QStringLiteral("style")).toString();
    f.fullName = o.value(QStringLiteral("fullname")).toString();
    f.kind = o.value(QStringLiteral("kind")).toString(QStringLiteral("TrueType"));
    f.file = o.value(QStringLiteral("file")).toString();
    f.license = o.value(QStringLiteral("license")).toString();
    f.category = o.value(QStringLiteral("category")).toString();
    f.bytes = QFileInfo(QDir(folder).filePath(f.file)).size();
    return f;
}

// Angabe in Wörter zerlegen; @Datei liest die Datei (eine Angabe je Zeile, einmal tief)
QStringList tokens(const QString& spec, int depth = 0)
{
    static const QRegularExpression separators(QStringLiteral("[,;\\r\\n]"));
    QStringList out;
    for (QString part : spec.split(separators, Qt::SkipEmptyParts)) {
        part = part.trimmed();
        if (part.size() > 1 && part.startsWith(QLatin1Char('"')) && part.endsWith(QLatin1Char('"')))
            part = part.mid(1, part.size() - 2).trimmed();
        if (part.isEmpty())
            continue;
        if (part.startsWith(QLatin1Char('@')) && depth == 0) {
            QFile file(part.mid(1));
            if (file.open(QIODevice::ReadOnly | QIODevice::Text))
                out += tokens(QString::fromUtf8(file.readAll()), depth + 1);
            continue;
        }
        out << part;
    }
    return out;
}

} // namespace

QStringList categories()
{
    return {QStringLiteral("san"), QStringLiteral("ser"), QStringLiteral("dis"), QStringLiteral("hand"),
            QStringLiteral("tech"), QStringLiteral("dek"), QStringLiteral("hist")};
}

QString categoryKey(const QString& category)
{
    static const QHash<QString, QString> keys = {
        {QStringLiteral("san"), QStringLiteral("Sans")},     {QStringLiteral("ser"), QStringLiteral("Serif")},
        {QStringLiteral("dis"), QStringLiteral("Display")},  {QStringLiteral("hand"), QStringLiteral("Script")},
        {QStringLiteral("tech"), QStringLiteral("Mono")},    {QStringLiteral("dek"), QStringLiteral("Decorative")},
        {QStringLiteral("hist"), QStringLiteral("Historic")}};
    return keys.value(category);
}

QStringList recommended()
{
    QStringList out;
#ifdef VEK_RESOURCE_PACKS
    resourcepacks::ensure(QStringLiteral("data/fonts.rcc")); // im Programm neben der exe, im Setup eingebettet
#endif
    QFile file(QStringLiteral(":/fonts/fonts-recommended.json"));
    if (!file.open(QIODevice::ReadOnly))
        return out;
    for (const QJsonValue& v : QJsonDocument::fromJson(file.readAll()).object().value(QStringLiteral("families")).toArray())
        out << v.toString();
    return out;
}

QList<Family> families(const QString& folder, const QString& approvedFile)
{
    QList<Family> out;
    if (folder.isEmpty())
        return out;
    QFile file(QDir(folder).filePath(kIndex));
    if (!file.open(QIODevice::ReadOnly))
        return out;
    // Freigegebene Familien (ROKA 03.12.): «Barlow Condensed Black» gehört zur längsten passenden, «Barlow Condensed»
    QList<QPair<QString, QString>> approved; // Name, Kategorie
    QFile approvedList(approvedFile.isEmpty() ? QDir(folder).filePath(QStringLiteral("fonts-approved.json")) : approvedFile);
    if (approvedList.open(QIODevice::ReadOnly))
        for (const QJsonValue& v : QJsonDocument::fromJson(approvedList.readAll()).array())
            approved.append({v.toObject().value(QStringLiteral("family")).toString(), v.toObject().value(QStringLiteral("category")).toString()});
    const auto groupOf = [&approved](const QString& family) -> QPair<QString, QString> {
        QPair<QString, QString> best;
        for (const auto& a : std::as_const(approved)) {
            const bool hit = family.compare(a.first, Qt::CaseInsensitive) == 0
                             || (family.startsWith(a.first + QLatin1Char(' '), Qt::CaseInsensitive));
            if (hit && a.first.size() > best.first.size())
                best = a;
        }
        return best;
    };
    QHash<QString, int> byName;
    for (const QJsonValue& v : QJsonDocument::fromJson(file.readAll()).array()) {
        Face face = faceFromJson(v.toObject(), folder);
        if (face.fullName.isEmpty() || face.bytes <= 0)
            continue; // Datei fehlt (z.B. nicht geladen): nicht anbieten
        QString group = face.family;
        const QPair<QString, QString> a = groupOf(face.family);
        if (!a.first.isEmpty()) {
            group = a.first;
            if (!a.second.isEmpty())
                face.category = a.second;
        }
        // Schnitt innerhalb der Familie: Rest des Windows-Familiennamens + Stil («Black Italic», «Condensed Light»)
        const QString rest = face.family.mid(group.size()).trimmed();
        if (rest.isEmpty())
            face.label = face.style;
        else
            face.label = face.style.compare(QLatin1String("Regular"), Qt::CaseInsensitive) == 0 ? rest : rest + QLatin1Char(' ') + face.style;
        int i = byName.value(group.toLower(), -1);
        if (i < 0) {
            i = int(out.size());
            byName.insert(group.toLower(), i);
            Family f;
            f.name = group;
            f.category = face.category;
            f.license = face.license;
            out << f;
        }
        out[i].faces << face;
        out[i].bytes += face.bytes;
    }
    const QStringList order = categories();
    std::stable_sort(out.begin(), out.end(), [&order](const Family& a, const Family& b) {
        const qsizetype ca = order.indexOf(a.category), cb = order.indexOf(b.category);
        if (ca != cb)
            return ca < cb;
        return a.name.compare(b.name, Qt::CaseInsensitive) < 0;
    });
    return out;
}

QStringList familiesForSpec(const QList<Family>& all, const QString& spec, bool defaultIsAll, QStringList* unknown)
{
    QSet<QString> wanted; // Familien klein
    bool everything = false;
    const QStringList words = tokens(spec);
    if (words.isEmpty())
        everything = defaultIsAll;
    // Familie über ihren Namen oder einen Windows-Familiennamen eines Schnitts («Barlow Black»)
    QHash<QString, QString> byName;
    for (const Family& f : all) {
        byName.insert(f.name.toLower(), f.name.toLower());
        for (const Face& face : f.faces)
            byName.insert(face.family.toLower(), f.name.toLower());
    }
    QHash<QString, QString> groups; // Sans -> san
    for (const QString& c : categories())
        groups.insert(categoryKey(c).toLower(), c);
    for (const QString& word : words) {
        const QString w = word.toLower();
        if (w == QLatin1String("all"))
            everything = true;
        else if (w == QLatin1String("none"))
            continue;
        else if (w == QLatin1String("default") || w == QLatin1String("ask"))
            everything = everything || defaultIsAll;
        else if (w == QLatin1String("recommended")) {
            for (const QString& r : recommended())
                if (byName.contains(r.toLower()))
                    wanted.insert(byName.value(r.toLower()));
        } else if (groups.contains(w)) {
            for (const Family& f : all)
                if (f.category == groups.value(w))
                    wanted.insert(f.name.toLower());
        } else if (byName.contains(w))
            wanted.insert(byName.value(w));
        else if (unknown)
            *unknown << word;
    }
    QStringList out;
    for (const Family& f : all)
        if (everything || wanted.contains(f.name.toLower()))
            out << f.name;
    return out;
}

QString specFor(const QList<Family>& all, const QStringList& selectedFamilies)
{
    QSet<QString> selected;
    for (const QString& s : selectedFamilies)
        selected.insert(s.toLower());
    int count = 0;
    for (const Family& f : all)
        count += selected.contains(f.name.toLower()) ? 1 : 0;
    if (count == 0)
        return QStringLiteral("None");
    if (count == all.size())
        return QStringLiteral("All");
    QStringList parts;
    for (const QString& c : categories()) {
        QStringList members;
        bool complete = true;
        for (const Family& f : all) {
            if (f.category != c)
                continue;
            if (selected.contains(f.name.toLower()))
                members << f.name;
            else
                complete = false;
        }
        if (complete && !members.isEmpty())
            parts << categoryKey(c);
        else
            parts += members;
    }
    for (const Family& f : all)
        if (!categories().contains(f.category) && selected.contains(f.name.toLower()))
            parts << f.name;
    return parts.join(QLatin1Char(','));
}

} // namespace vek::bundledfonts
