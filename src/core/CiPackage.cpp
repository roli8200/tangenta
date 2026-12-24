#include "CiPackage.h"
#include "TrFallback.h"

#include "Ed25519.h"
#include "ImagePool.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>
#include <QUuid>

#include <miniz.h>

#include <algorithm>

namespace vek::ci {

namespace {

QString tr(const char* text)
{
    return translateIn({"vek::ci", "vek::ci::Change", "vek::ci::ChainChange", "vek::ci::Violation", "vek::ci::ResolvedElement", "vek::ci::Element"}, text);
}

const char* const kMimetypeEntry = "mimetype";
const char* const kManifestEntry = "manifest.json";
const char* const kCiEntry = "ci.json";
const char* const kSignatureEntry = "signature.json";
const QString kImagePrefix = QStringLiteral("images/");

template <class T>
T fail(QString* error, const QString& msg)
{
    if (error)
        *error = msg;
    return T();
}

// Bilder in Objekt-JSON (Logos, Masterseite): Bildobjekte und Bitmap-Muster
void collectImages(const QJsonValue& v, QStringList& keys)
{
    if (v.isArray()) {
        for (const QJsonValue& c : v.toArray())
            collectImages(c, keys);
    } else if (v.isObject()) {
        const QJsonObject o = v.toObject();
        if (o.value(QStringLiteral("type")).toString() == QLatin1String("image")) {
            const QString key = o.value(QStringLiteral("image")).toString();
            if (!key.isEmpty() && !keys.contains(key))
                keys << key;
        }
        if (const QString key = o.value(QStringLiteral("imageKey")).toString(); !key.isEmpty() && !keys.contains(key))
            keys << key;
        for (auto it = o.begin(); it != o.end(); ++it)
            if (it->isArray() || it->isObject())
                collectImages(*it, keys);
    }
}

QString hex(const QByteArray& bytes)
{
    return QString::fromLatin1(bytes.toHex());
}

} // namespace

// --- Ebenen und Arten ------------------------------------------------------------------------------------------

QString levelKey(Level level)
{
    switch (level) {
    case Level::Customer: return QStringLiteral("customer");
    case Level::Project: return QStringLiteral("project");
    case Level::Publication: return QStringLiteral("publication");
    }
    return {};
}

std::optional<Level> levelFromKey(const QString& key)
{
    for (Level l : {Level::Customer, Level::Project, Level::Publication})
        if (levelKey(l) == key)
            return l;
    return std::nullopt;
}

QString levelName(Level level)
{
    switch (level) {
    case Level::Customer: return tr("Kunde");
    case Level::Project: return tr("Projekt");
    case Level::Publication: return tr("Publikation");
    }
    return {};
}

const QList<Kind>& allKinds()
{
    static const QList<Kind> kinds{Kind::Color, Kind::Paragraph, Kind::Character, Kind::Font, Kind::Logo,
                                   Kind::Variable, Kind::Page, Kind::Master, Kind::Template};
    return kinds;
}

QString kindKey(Kind kind)
{
    switch (kind) {
    case Kind::Color: return QStringLiteral("color");
    case Kind::Paragraph: return QStringLiteral("paragraph");
    case Kind::Character: return QStringLiteral("character");
    case Kind::Font: return QStringLiteral("font");
    case Kind::Logo: return QStringLiteral("logo");
    case Kind::Variable: return QStringLiteral("variable");
    case Kind::Page: return QStringLiteral("page");
    case Kind::Master: return QStringLiteral("master");
    case Kind::Template: return QStringLiteral("template");
    }
    return {};
}

std::optional<Kind> kindFromKey(const QString& key)
{
    for (Kind k : allKinds())
        if (kindKey(k) == key)
            return k;
    return std::nullopt;
}

QString kindName(Kind kind)
{
    switch (kind) {
    case Kind::Color: return tr("Farbe");
    case Kind::Paragraph: return tr("Absatzstil");
    case Kind::Character: return tr("Zeichenstil");
    case Kind::Font: return tr("Schrift");
    case Kind::Logo: return tr("Logo");
    case Kind::Variable: return tr("Textvariable");
    case Kind::Page: return tr("Seite und Satzspiegel");
    case Kind::Master: return tr("Masterseite");
    case Kind::Template: return tr("Vorlage");
    }
    return {};
}

QString kindPluralName(Kind kind)
{
    switch (kind) {
    case Kind::Color: return tr("Farben");
    case Kind::Paragraph: return tr("Absatzstile");
    case Kind::Character: return tr("Zeichenstile");
    case Kind::Font: return tr("Schriften");
    case Kind::Logo: return tr("Logos");
    case Kind::Variable: return tr("Textvariablen");
    case Kind::Page: return tr("Seite und Satzspiegel");
    case Kind::Master: return tr("Masterseiten");
    case Kind::Template: return tr("Vorlagen");
    }
    return {};
}

// --- Element ---------------------------------------------------------------------------------------------------

QJsonObject Element::toJson() const
{
    QJsonObject o{{QStringLiteral("kind"), kindKey(kind)}, {QStringLiteral("name"), name}, {QStringLiteral("value"), value}};
    if (locked)
        o[QStringLiteral("locked")] = true;
    return o;
}

std::optional<Element> Element::fromJson(const QJsonObject& json)
{
    const std::optional<Kind> kind = kindFromKey(json.value(QStringLiteral("kind")).toString());
    const QString name = json.value(QStringLiteral("name")).toString();
    if (!kind || name.isEmpty())
        return std::nullopt; // unbekannte Art aus einer neueren Fassung: überspringen
    Element e;
    e.kind = *kind;
    e.name = name;
    e.locked = json.value(QStringLiteral("locked")).toBool(false);
    e.value = json.value(QStringLiteral("value")).toObject();
    return e;
}

Element Element::makeColor(const QString& name, const Color& color, bool locked)
{
    return Element{Kind::Color, name, locked, QJsonObject{{QStringLiteral("color"), color.toHex()}}};
}

Element Element::makeParagraph(const ParagraphStyle& style, bool locked)
{
    StyleSheet sheet;
    sheet.paragraphs << style;
    QJsonObject v = sheet.toJson().value(QStringLiteral("paragraph")).toArray().first().toObject();
    v.remove(QStringLiteral("name"));
    return Element{Kind::Paragraph, style.name, locked, v};
}

Element Element::makeCharacter(const CharacterStyle& style, bool locked)
{
    StyleSheet sheet;
    sheet.characters << style;
    QJsonObject v = sheet.toJson().value(QStringLiteral("character")).toArray().first().toObject();
    v.remove(QStringLiteral("name"));
    return Element{Kind::Character, style.name, locked, v};
}

Element Element::makeFont(const QString& role, const QString& family, bool locked)
{
    return Element{Kind::Font, role, locked, QJsonObject{{QStringLiteral("family"), family}}};
}

Element Element::makeVariable(const QString& name, const QString& text, bool locked)
{
    return Element{Kind::Variable, name, locked, QJsonObject{{QStringLiteral("text"), text}}};
}

std::optional<Color> Element::color() const
{
    if (kind != Kind::Color)
        return std::nullopt;
    return Color::fromHex(value.value(QStringLiteral("color")).toString());
}

ParagraphStyle Element::paragraphStyle() const
{
    QJsonObject v = value;
    v[QStringLiteral("name")] = name;
    const StyleSheet sheet = StyleSheet::fromJson(QJsonObject{{QStringLiteral("paragraph"), QJsonArray{v}}});
    return sheet.paragraphs.value(0);
}

CharacterStyle Element::characterStyle() const
{
    QJsonObject v = value;
    v[QStringLiteral("name")] = name;
    const StyleSheet sheet = StyleSheet::fromJson(QJsonObject{{QStringLiteral("character"), QJsonArray{v}}});
    return sheet.characters.value(0);
}

QString Element::family() const
{
    if (kind == Kind::Font)
        return value.value(QStringLiteral("family")).toString();
    if (kind == Kind::Paragraph)
        return paragraphStyle().chars.family;
    if (kind == Kind::Character)
        return characterStyle().chars.family;
    return {};
}

QString Element::text() const
{
    return value.value(QStringLiteral("text")).toString();
}

QString Element::summary() const
{
    auto mm = [](double v) { return QString::number(v, 'g', 4); };
    switch (kind) {
    case Kind::Color:
        return color() ? color()->toHex() : QString();
    case Kind::Paragraph: {
        const ParagraphStyle s = paragraphStyle();
        return tr("%1, %2 pt").arg(s.chars.family, QString::number(s.chars.sizePt, 'g', 4));
    }
    case Kind::Character: {
        const CharacterStyle s = characterStyle();
        return tr("%1, %2 pt").arg(s.chars.family, QString::number(s.chars.sizePt, 'g', 4));
    }
    case Kind::Font:
        return family();
    case Kind::Logo: {
        const int n = int(value.value(QStringLiteral("objects")).toArray().size());
        return QCoreApplication::translate("vek::ci", "%n Objekt(e)", nullptr, n);
    }
    case Kind::Variable: {
        QString t = text().simplified();
        if (t.size() > 60)
            t = t.left(57) + QStringLiteral("…");
        return t;
    }
    case Kind::Page: {
        const PageSetup p = PageSetup::fromJson(value);
        QString s = tr("%1 × %2 mm").arg(mm(p.width), mm(p.height));
        if (p.top > 0 || p.bottom > 0 || p.inner > 0 || p.outer > 0)
            s += tr(", Ränder %1/%2/%3/%4 mm").arg(mm(p.top), mm(p.outer), mm(p.bottom), mm(p.inner));
        if (p.columns > 1)
            s += tr(", %1 Spalten").arg(p.columns);
        if (p.baseline > 0)
            s += tr(", Grundlinienraster %1 mm").arg(mm(p.baseline));
        return s;
    }
    case Kind::Master: {
        int n = 0;
        for (const QJsonValue& l : value.value(QStringLiteral("layers")).toArray())
            n += int(l.toObject().value(QStringLiteral("objects")).toArray().size());
        return QCoreApplication::translate("vek::ci", "%n Objekt(e)", nullptr, n);
    }
    case Kind::Template: {
        const QString title = value.value(QStringLiteral("title")).toString();
        return title.isEmpty() ? QFileInfo(value.value(QStringLiteral("path")).toString()).completeBaseName() : title;
    }
    }
    return {};
}

QJsonObject PageSetup::toJson() const
{
    QJsonObject o{{QStringLiteral("width"), width}, {QStringLiteral("height"), height}};
    auto put = [&o](const char* key, double v) {
        if (v > 0)
            o[QLatin1String(key)] = v;
    };
    put("top", top);
    put("bottom", bottom);
    put("inner", inner);
    put("outer", outer);
    if (columns > 1)
        o[QStringLiteral("columns")] = columns;
    put("gutter", gutter);
    put("baseline", baseline);
    put("baselineTop", baselineTop);
    put("grid", grid);
    return o;
}

PageSetup PageSetup::fromJson(const QJsonObject& json)
{
    PageSetup p;
    p.width = json.value(QStringLiteral("width")).toDouble(210.0);
    p.height = json.value(QStringLiteral("height")).toDouble(297.0);
    p.top = json.value(QStringLiteral("top")).toDouble();
    p.bottom = json.value(QStringLiteral("bottom")).toDouble();
    p.inner = json.value(QStringLiteral("inner")).toDouble();
    p.outer = json.value(QStringLiteral("outer")).toDouble();
    p.columns = std::max(1, json.value(QStringLiteral("columns")).toInt(1));
    p.gutter = json.value(QStringLiteral("gutter")).toDouble();
    p.baseline = json.value(QStringLiteral("baseline")).toDouble();
    p.baselineTop = json.value(QStringLiteral("baselineTop")).toDouble();
    p.grid = json.value(QStringLiteral("grid")).toDouble();
    return p;
}

// --- Paket -----------------------------------------------------------------------------------------------------

Package Package::create(const QString& name, Level level)
{
    Package p;
    p.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    p.name = name;
    p.level = level;
    return p;
}

const Element* Package::find(Kind kind, const QString& name) const
{
    for (const Element& e : elements)
        if (e.kind == kind && e.name == name)
            return &e;
    return nullptr;
}

Element* Package::find(Kind kind, const QString& name)
{
    for (Element& e : elements)
        if (e.kind == kind && e.name == name)
            return &e;
    return nullptr;
}

void Package::put(const Element& element)
{
    if (Element* e = find(element.kind, element.name))
        *e = element;
    else
        elements << element;
}

bool Package::remove(Kind kind, const QString& name)
{
    const auto before = elements.size();
    elements.removeIf([&](const Element& e) { return e.kind == kind && e.name == name; });
    return elements.size() != before;
}

QList<Element> Package::elementsOf(Kind kind) const
{
    QList<Element> out;
    for (const Element& e : elements)
        if (e.kind == kind)
            out << e;
    return out;
}

QJsonObject Package::toJson() const
{
    QJsonObject o{{QStringLiteral("id"), id},
                  {QStringLiteral("name"), name},
                  {QStringLiteral("level"), levelKey(level)},
                  {QStringLiteral("version"), version},
                  {QStringLiteral("foreignColors"), foreignColors},
                  {QStringLiteral("foreignFonts"), foreignFonts}};
    if (!description.isEmpty())
        o[QStringLiteral("description")] = description;
    if (!baseStyle.isEmpty())
        o[QStringLiteral("baseStyle")] = baseStyle;
    if (!parent.isEmpty())
        o[QStringLiteral("parent")] = QJsonObject{{QStringLiteral("id"), parent.id}, {QStringLiteral("name"), parent.name},
                                                   {QStringLiteral("path"), parent.path}};
    if (!trustedKeys.isEmpty()) {
        QJsonArray keys;
        for (const QByteArray& k : trustedKeys)
            keys << keyToText(k);
        o[QStringLiteral("trustedKeys")] = keys;
    }
    QJsonArray list;
    for (const Element& e : elements)
        list << e.toJson();
    o[QStringLiteral("elements")] = list;
    return o;
}

Package Package::fromJson(const QJsonObject& json)
{
    Package p;
    p.id = json.value(QStringLiteral("id")).toString();
    p.name = json.value(QStringLiteral("name")).toString();
    p.level = levelFromKey(json.value(QStringLiteral("level")).toString()).value_or(Level::Customer);
    p.version = json.value(QStringLiteral("version")).toInt();
    p.description = json.value(QStringLiteral("description")).toString();
    p.foreignColors = json.value(QStringLiteral("foreignColors")).toBool(true);
    p.foreignFonts = json.value(QStringLiteral("foreignFonts")).toBool(true);
    p.baseStyle = json.value(QStringLiteral("baseStyle")).toString();
    const QJsonObject parent = json.value(QStringLiteral("parent")).toObject();
    p.parent = ParentRef{parent.value(QStringLiteral("id")).toString(), parent.value(QStringLiteral("name")).toString(),
                         parent.value(QStringLiteral("path")).toString()};
    for (const QJsonValue& k : json.value(QStringLiteral("trustedKeys")).toArray())
        p.trustedKeys << keysFromText(k.toString());
    for (const QJsonValue& v : json.value(QStringLiteral("elements")).toArray())
        if (const std::optional<Element> e = Element::fromJson(v.toObject()))
            p.elements << *e;
    return p;
}

// --- Datei -----------------------------------------------------------------------------------------------------

QByteArray canonicalContent(const QMap<QString, QByteArray>& entries)
{
    QByteArray out = "TANGENTA-CI 1\n";
    for (auto it = entries.cbegin(); it != entries.cend(); ++it) { // QMap: nach Namen sortiert
        if (it.key() == QLatin1String(kMimetypeEntry) || it.key() == QLatin1String(kSignatureEntry))
            continue;
        out += it.key().toUtf8() + ' ' + QCryptographicHash::hash(it.value(), QCryptographicHash::Sha256).toHex() + '\n';
    }
    return out;
}

QByteArray saveToBytes(Package& package, const QByteArray& secretKey, const QString& signer, QString* error)
{
    if (package.id.isEmpty())
        package.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    ++package.version;
    QMap<QString, QByteArray> entries;
    QJsonObject manifest{{QStringLiteral("format"), QStringLiteral("tangenta-ci")},
                         {QStringLiteral("version"), FormatVersion},
                         {QStringLiteral("generator"), QStringLiteral("TANGENTA %1").arg(QCoreApplication::applicationVersion())},
                         {QStringLiteral("id"), package.id},
                         {QStringLiteral("name"), package.name},
                         {QStringLiteral("level"), levelKey(package.level)},
                         {QStringLiteral("ciVersion"), package.version}};
    entries.insert(QString::fromLatin1(kManifestEntry), QJsonDocument(manifest).toJson(QJsonDocument::Indented));
    const QJsonObject body = package.toJson();
    entries.insert(QString::fromLatin1(kCiEntry), QJsonDocument(body).toJson(QJsonDocument::Indented));
    QStringList images;
    collectImages(body.value(QStringLiteral("elements")), images);
    for (const QString& key : std::as_const(images)) {
        const QByteArray bytes = imagepool::encoded(key);
        if (!bytes.isEmpty())
            entries.insert(kImagePrefix + key + QLatin1Char('.') + imagepool::suffix(key), bytes);
    }
    Signature signature;
    if (!secretKey.isEmpty()) {
        if (secretKey.size() != ed25519::SecretKeySize) {
            --package.version;
            return fail<QByteArray>(error, tr("Der private Schlüssel ist ungültig."));
        }
        signature.publicKey = secretKey.mid(32); // NaCl: der öffentliche Schlüssel steht in der zweiten Hälfte
        signature.signature = ed25519::sign(canonicalContent(entries), secretKey);
        signature.signer = signer;
        signature.signedAt = QDateTime::currentDateTimeUtc();
        const QJsonObject sig{{QStringLiteral("algorithm"), QStringLiteral("Ed25519")},
                              {QStringLiteral("publicKey"), keyToText(signature.publicKey)},
                              {QStringLiteral("signature"), QString::fromLatin1(signature.signature.toBase64())},
                              {QStringLiteral("signer"), signer},
                              {QStringLiteral("signed"), signature.signedAt.toString(Qt::ISODate)}};
        entries.insert(QString::fromLatin1(kSignatureEntry), QJsonDocument(sig).toJson(QJsonDocument::Indented));
    }

    mz_zip_archive zip;
    mz_zip_zero_struct(&zip);
    if (!mz_zip_writer_init_heap(&zip, 0, 64 * 1024)) {
        --package.version;
        return fail<QByteArray>(error, tr("ZIP-Container konnte nicht angelegt werden."));
    }
    bool ok = mz_zip_writer_add_mem(&zip, kMimetypeEntry, MimeType, sizeof(MimeType) - 1, MZ_NO_COMPRESSION);
    for (auto it = entries.cbegin(); it != entries.cend(); ++it) {
        const QByteArray name = it.key().toUtf8();
        const bool image = it.key().startsWith(kImagePrefix);
        ok = ok && mz_zip_writer_add_mem(&zip, name.constData(), it.value().constData(), size_t(it.value().size()),
                                         image ? MZ_NO_COMPRESSION : MZ_DEFAULT_COMPRESSION);
    }
    void* buffer = nullptr;
    size_t size = 0;
    ok = ok && mz_zip_writer_finalize_heap_archive(&zip, &buffer, &size);
    QByteArray result;
    if (ok)
        result = QByteArray(static_cast<const char*>(buffer), qsizetype(size));
    mz_zip_writer_end(&zip);
    if (buffer)
        mz_free(buffer);
    if (!ok) {
        --package.version;
        return fail<QByteArray>(error, tr("ZIP-Container konnte nicht geschrieben werden."));
    }
    package.signature = signature;
    package.signatureState = signature.isEmpty() ? SignatureState::Unsigned : SignatureState::Valid;
    package.fileHash = QCryptographicHash::hash(result, QCryptographicHash::Sha256);
    return result;
}

bool save(Package& package, const QString& path, const QByteArray& secretKey, const QString& signer, QString* error)
{
    const QByteArray bytes = saveToBytes(package, secretKey, signer, error);
    if (bytes.isEmpty())
        return false;
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        --package.version;
        return fail<bool>(error, file.errorString());
    }
    package.file = QFileInfo(path).absoluteFilePath();
    return true;
}

std::optional<Package> loadFromBytes(const QByteArray& data, QString* error)
{
    using Result = std::optional<Package>;
    mz_zip_archive zip;
    mz_zip_zero_struct(&zip);
    if (!mz_zip_reader_init_mem(&zip, data.constData(), size_t(data.size()), 0))
        return fail<Result>(error, tr("Die Datei ist kein gültiger Container."));
    QMap<QString, QByteArray> entries;
    const mz_uint count = mz_zip_reader_get_num_files(&zip);
    for (mz_uint i = 0; i < count; ++i) {
        char name[512];
        if (mz_zip_reader_get_filename(&zip, i, name, sizeof(name)) <= 0)
            continue;
        size_t size = 0;
        void* p = mz_zip_reader_extract_to_heap(&zip, i, &size, 0);
        if (!p)
            continue;
        entries.insert(QString::fromUtf8(name), QByteArray(static_cast<const char*>(p), qsizetype(size)));
        mz_free(p);
    }
    mz_zip_reader_end(&zip);
    if (entries.value(QString::fromLatin1(kMimetypeEntry)) != MimeType)
        return fail<Result>(error, tr("Die Datei ist kein TANGENTA-CI-Paket."));
    const QJsonObject manifest = QJsonDocument::fromJson(entries.value(QString::fromLatin1(kManifestEntry))).object();
    const int version = manifest.value(QStringLiteral("version")).toInt(0);
    if (version < 1)
        return fail<Result>(error, tr("Unbekannte Formatversion."));
    if (version > FormatVersion)
        return fail<Result>(error, tr("Das CI-Paket stammt aus einer neueren Programmversion (Format %1).").arg(version));
    QJsonParseError parseError;
    const QJsonDocument body = QJsonDocument::fromJson(entries.value(QString::fromLatin1(kCiEntry)), &parseError);
    if (parseError.error != QJsonParseError::NoError || !body.isObject())
        return fail<Result>(error, tr("ci.json fehlt oder ist beschädigt."));
    Package package = Package::fromJson(body.object());
    package.fileHash = QCryptographicHash::hash(data, QCryptographicHash::Sha256);
    // Signatur prüfen: über genau die gelesenen Bytes
    if (entries.contains(QString::fromLatin1(kSignatureEntry))) {
        const QJsonObject sig = QJsonDocument::fromJson(entries.value(QString::fromLatin1(kSignatureEntry))).object();
        package.signature.publicKey = QByteArray::fromBase64(sig.value(QStringLiteral("publicKey")).toString().toLatin1());
        package.signature.signature = QByteArray::fromBase64(sig.value(QStringLiteral("signature")).toString().toLatin1());
        package.signature.signer = sig.value(QStringLiteral("signer")).toString();
        package.signature.signedAt = QDateTime::fromString(sig.value(QStringLiteral("signed")).toString(), Qt::ISODate);
        const bool valid = sig.value(QStringLiteral("algorithm")).toString() == QLatin1String("Ed25519")
                           && ed25519::verify(canonicalContent(entries), package.signature.signature, package.signature.publicKey);
        package.signatureState = valid ? SignatureState::Valid : SignatureState::Tampered;
    }
    // Bilder in den Bildpool (Schlüssel = Inhalt)
    for (auto it = entries.cbegin(); it != entries.cend(); ++it)
        if (it.key().startsWith(kImagePrefix))
            imagepool::add(it.value(), false);
    return package;
}

std::optional<Package> load(const QString& path, QString* error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return fail<std::optional<Package>>(error, file.errorString());
    std::optional<Package> p = loadFromBytes(file.readAll(), error);
    if (p)
        p->file = QFileInfo(path).absoluteFilePath();
    return p;
}

QJsonObject manifest(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    const QByteArray data = file.readAll();
    mz_zip_archive zip;
    mz_zip_zero_struct(&zip);
    if (!mz_zip_reader_init_mem(&zip, data.constData(), size_t(data.size()), 0))
        return {};
    size_t size = 0;
    void* p = mz_zip_reader_extract_file_to_heap(&zip, kManifestEntry, &size, 0);
    QJsonObject result;
    if (p) {
        result = QJsonDocument::fromJson(QByteArray(static_cast<const char*>(p), qsizetype(size))).object();
        mz_free(p);
    }
    mz_zip_reader_end(&zip);
    return result.value(QStringLiteral("format")).toString() == QLatin1String("tangenta-ci") ? result : QJsonObject();
}

// --- Schlüssel ---------------------------------------------------------------------------------------------------

QString keyToText(const QByteArray& publicKey)
{
    return QString::fromLatin1(publicKey.toBase64());
}

QList<QByteArray> keysFromText(const QString& text)
{
    QList<QByteArray> keys;
    static const QRegularExpression separators(QStringLiteral("[,;\\s]+"));
    for (const QString& part : text.split(separators, Qt::SkipEmptyParts)) {
        const QByteArray key = QByteArray::fromBase64(part.toLatin1());
        if (key.size() == ed25519::PublicKeySize && !keys.contains(key))
            keys << key;
    }
    return keys;
}

bool saveKeyFile(const KeyFile& key, const QString& path, QString* error)
{
    const QJsonObject o{{QStringLiteral("format"), QStringLiteral("tangenta-ci-key")},
                        {QStringLiteral("publicKey"), keyToText(key.publicKey)},
                        {QStringLiteral("secretKey"), QString::fromLatin1(key.secretKey.toBase64())},
                        {QStringLiteral("signer"), key.signer}};
    QSaveFile file(path);
    const QByteArray bytes = QJsonDocument(o).toJson(QJsonDocument::Indented);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit())
        return fail<bool>(error, file.errorString());
    return true;
}

std::optional<KeyFile> loadKeyFile(const QString& path, QString* error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return fail<std::optional<KeyFile>>(error, file.errorString());
    const QJsonObject o = QJsonDocument::fromJson(file.readAll()).object();
    KeyFile k;
    k.publicKey = QByteArray::fromBase64(o.value(QStringLiteral("publicKey")).toString().toLatin1());
    k.secretKey = QByteArray::fromBase64(o.value(QStringLiteral("secretKey")).toString().toLatin1());
    k.signer = o.value(QStringLiteral("signer")).toString();
    if (o.value(QStringLiteral("format")).toString() != QLatin1String("tangenta-ci-key") || k.publicKey.size() != ed25519::PublicKeySize
        || k.secretKey.size() != ed25519::SecretKeySize || k.secretKey.mid(32) != k.publicKey)
        return fail<std::optional<KeyFile>>(error, tr("Die Datei ist kein gültiger CI-Schlüssel."));
    return k;
}

// --- Vertrauen -----------------------------------------------------------------------------------------------------

Trust trustOf(const Package& package, const QList<QByteArray>& trustedKeys)
{
    switch (package.signatureState) {
    case SignatureState::Unsigned: return Trust::Unsigned;
    case SignatureState::Tampered: return Trust::Tampered;
    case SignatureState::Valid: return trustedKeys.contains(package.signature.publicKey) ? Trust::Trusted : Trust::UnknownKey;
    }
    return Trust::Unsigned;
}

bool accept(const Package& package, const TrustPolicy& policy, const QList<QByteArray>& inherited, Trust* trustOut, QString* reason)
{
    QList<QByteArray> keys = policy.trustedKeys;
    for (const QByteArray& k : inherited)
        if (!keys.contains(k))
            keys << k;
    const Trust trust = trustOf(package, keys);
    if (trustOut)
        *trustOut = trust;
    if (trust == Trust::Tampered)
        return fail<bool>(reason, tr("Das CI-Paket «%1» wurde nach dem Signieren verändert und wird abgelehnt.").arg(package.name));
    if (policy.requireSigned && trust == Trust::Unsigned)
        return fail<bool>(reason, tr("Das CI-Paket «%1» ist nicht signiert. Die Richtlinie RequireSignedCi verlangt signierte Pakete.")
                                      .arg(package.name));
    if (policy.requireSigned && trust == Trust::UnknownKey)
        return fail<bool>(reason, tr("Das CI-Paket «%1» ist mit einem unbekannten Schlüssel (%2) signiert. Die Richtlinie "
                                     "RequireSignedCi verlangt einen vertrauenswürdigen Schlüssel.")
                                      .arg(package.name, ed25519::fingerprint(package.signature.publicKey)));
    return true;
}

QString trustText(Trust trust)
{
    switch (trust) {
    case Trust::Unsigned: return tr("nicht signiert");
    case Trust::Trusted: return tr("signiert, vertrauenswürdig");
    case Trust::UnknownKey: return tr("signiert, Schlüssel unbekannt");
    case Trust::Tampered: return tr("verändert – Signatur ungültig");
    }
    return {};
}

} // namespace vek::ci
