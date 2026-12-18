#include "SetupManifest.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <algorithm>

namespace vek::setup {

QStringList Manifest::templateLanguages() const
{
    QStringList out;
    for (const TemplateInfo& t : templates)
        if (!out.contains(t.lang))
            out << t.lang;
    return out;
}

QStringList Manifest::uiLanguageCodes() const
{
    QStringList out;
    for (const UiLanguageInfo& l : uiLanguages)
        out << l.code;
    return out;
}

QStringList Manifest::templateCategories() const
{
    QStringList out;
    for (const TemplateInfo& t : templates)
        if (!out.contains(t.category))
            out << t.category;
    std::sort(out.begin(), out.end());
    return out;
}

QStringList Manifest::modelGroups() const
{
    QStringList out;
    for (const ModelInfo& m : models)
        if (!out.contains(m.group))
            out << m.group;
    return out;
}

QString Manifest::setupFileName() const
{
    if (!setupFile.isEmpty())
        return setupFile;
    return QStringLiteral("%1-%2-x64-setup%3.exe").arg(product, version, offline() ? QStringLiteral("-offline") : QString());
}

QString Manifest::setupDownloadUrl() const
{
    if (!setupUrl.isEmpty())
        return setupUrl;
    return QStringLiteral("https://github.com/roli8200/tangenta/releases/download/v%1/%2").arg(version, setupFileName());
}

const ModelInfo* Manifest::model(const QString& file) const
{
    for (const ModelInfo& m : models)
        if (m.file.compare(file, Qt::CaseInsensitive) == 0)
            return &m;
    return nullptr;
}

const FontInfo* Manifest::font(const QString& name) const
{
    for (const FontInfo& f : fonts)
        if (f.name.compare(name, Qt::CaseInsensitive) == 0)
            return &f;
    return nullptr;
}

Manifest Manifest::load(const QString& path, QString* error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error)
            *error = QStringLiteral("%1: %2").arg(path, file.errorString());
        return {};
    }
    Manifest m = fromJson(file.readAll(), error);
    m.folder = QFileInfo(path).absolutePath();
    return m;
}

Manifest Manifest::fromJson(const QByteArray& json, QString* error)
{
    QJsonParseError parse{};
    const QJsonObject o = QJsonDocument::fromJson(json, &parse).object();
    Manifest m;
    if (parse.error != QJsonParseError::NoError || o.isEmpty()) {
        if (error)
            *error = parse.errorString();
        return m;
    }
    const auto str = [](const QJsonObject& x, const char* key) { return x.value(QLatin1String(key)).toString(); };
    const auto num = [](const QJsonObject& x, const char* key) { return qint64(x.value(QLatin1String(key)).toDouble()); };
    m.product = o.value(QStringLiteral("product")).toString(QStringLiteral("TANGENTA"));
    m.version = str(o, "version");
    m.upgradeCode = str(o, "upgradeCode");
    m.productCode = str(o, "productCode");
    m.variant = o.value(QStringLiteral("variant")).toString(QStringLiteral("online"));
    m.msi = str(o, "msi");
    m.manufacturer = str(o, "manufacturer");
    m.setupFile = str(o, "setupFile");
    m.setupUrl = str(o, "setupUrl");
    m.programBytes = num(o, "programBytes");
    m.build = o.value(QStringLiteral("build")).toInt();
    m.directMlEmbedded = o.value(QStringLiteral("directMl")).toBool();
    for (const QJsonValue& v : o.value(QStringLiteral("models")).toArray()) {
        const QJsonObject x = v.toObject();
        ModelInfo mi;
        mi.id = str(x, "id");
        mi.file = str(x, "file");
        mi.name = str(x, "name");
        mi.url = str(x, "url");
        mi.sha256 = str(x, "sha256").toLower();
        mi.license = str(x, "license");
        mi.group = str(x, "group");
        mi.bytes = num(x, "bytes");
        mi.always = x.value(QStringLiteral("always")).toBool();
        if (!mi.file.isEmpty())
            m.models << mi;
    }
    for (const QJsonValue& v : o.value(QStringLiteral("fonts")).toArray()) {
        const QJsonObject x = v.toObject();
        FontInfo f;
        f.name = str(x, "family");
        f.category = str(x, "category");
        f.license = str(x, "license");
        f.preview = str(x, "preview");
        f.bytes = num(x, "bytes");
        f.faces = x.value(QStringLiteral("faces")).toInt();
        for (const QJsonValue& file : x.value(QStringLiteral("files")).toArray())
            f.files << file.toString().toLower();
        if (!f.name.isEmpty())
            m.fonts << f;
    }
    for (const QJsonValue& v : o.value(QStringLiteral("templates")).toArray()) {
        const QJsonObject x = v.toObject();
        TemplateInfo t;
        t.lang = str(x, "lang");
        t.category = str(x, "category");
        t.folder = str(x, "folder");
        t.count = x.value(QStringLiteral("count")).toInt();
        t.bytes = num(x, "bytes");
        if (!t.lang.isEmpty() && !t.category.isEmpty())
            m.templates << t;
    }
    for (const QJsonValue& v : o.value(QStringLiteral("uiLanguages")).toArray()) {
        const QJsonObject x = v.toObject();
        const QString code = str(x, "code").toLower();
        if (!code.isEmpty() && code != QLatin1String("de"))
            m.uiLanguages << UiLanguageInfo{code, num(x, "bytes")};
    }
    for (const QJsonValue& v : o.value(QStringLiteral("slides")).toArray()) {
        const QJsonObject x = v.toObject();
        m.slides << Slide{str(x, "image"), str(x, "caption"), str(x, "lang")};
    }
    return m;
}

} // namespace vek::setup
