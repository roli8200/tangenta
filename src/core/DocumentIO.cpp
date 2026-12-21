#include "DocumentIO.h"

#include "BundledFonts.h"
#include "Busy.h"

#include "ImageObject.h"
#include "TableObject.h"
#include "Hdri3D.h"
#include "Mesh3D.h"
#include "Object3D.h"
#include "Page.h"
#include "MockupObject.h"
#include "PlacedPageObject.h"
#include "ImagePool.h"
#include "Serialization.h"
#include "TextObject.h"

#include <QCoreApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSet>
#include <QSaveFile>

#include <miniz.h>

#include <algorithm>
#include <functional>

namespace vek::io {

namespace {

const char* const kMimetypeEntry = "mimetype";
const char* const kManifestEntry = "manifest.json";
const char* const kDocumentEntry = "document.json";
const char* const kThumbnailEntry = "thumbnail.png";
const QString kImagePrefix = QStringLiteral("images/");
const QString kMeshPrefix = QStringLiteral("meshes/");

// Bilder in gespeicherten Ausgangsobjekten eines 3D-Objekts (JSON)
void collectJsonImages(const QJsonValue& v, QStringList& keys)
{
    if (v.isArray()) {
        for (const QJsonValue& c : v.toArray())
            collectJsonImages(c, keys);
    } else if (v.isObject()) {
        const QJsonObject o = v.toObject();
        if (o.value(QStringLiteral("type")).toString() == QLatin1String("image")) {
            const QString key = o.value(QStringLiteral("image")).toString();
            if (!key.isEmpty() && !keys.contains(key))
                keys << key;
        }
        for (auto it = o.begin(); it != o.end(); ++it)
            if (it->isArray() || it->isObject())
                collectJsonImages(*it, keys);
    }
}

const QString kEnvironmentPrefix = QStringLiteral("environments/");

// HDRI-Umgebungen der 3D-Objekte
void collectHdris(const Node& node, QStringList& keys)
{
    if (const auto* o = node_cast<Object3D>(&node); o && !o->scene().environment.hdri.isEmpty() && !keys.contains(o->scene().environment.hdri))
        keys << o->scene().environment.hdri;
    // Schnappschuss einer platzierten Seite (fremde Datei): was die Quelle braucht, kommt mit
    if (const auto* p = node_cast<PlacedPageObject>(&node))
        if (const std::shared_ptr<const Document> snap = p->snapshotDocument())
            collectHdris(snap->root(), keys);
    for (int i = 0; i < node.childCount(); ++i)
        collectHdris(*node.child(i), keys);
}

// Netze der 3D-Objekte
void collectMeshes(const Node& node, QStringList& keys)
{
    if (const auto* o = node_cast<Object3D>(&node))
        for (const d3::Body& b : o->scene().bodies)
            if (b.geometry.shape == d3::Shape::Mesh && !b.geometry.mesh.isEmpty() && !keys.contains(b.geometry.mesh))
                keys << b.geometry.mesh;
    if (const auto* p = node_cast<PlacedPageObject>(&node))
        if (const std::shared_ptr<const Document> snap = p->snapshotDocument())
            collectMeshes(snap->root(), keys);
    for (int i = 0; i < node.childCount(); ++i)
        collectMeshes(*node.child(i), keys);
}

// Bilder in den JSON-Texten der Etiketten-Optionen: Bildobjekte («image»), Muster und Tabellenzellen («imageKey»)
void collectOptionImages(const QJsonValue& v, QStringList& keys)
{
    if (v.isArray()) {
        for (const QJsonValue& c : v.toArray())
            collectOptionImages(c, keys);
    } else if (v.isObject()) {
        const QJsonObject o = v.toObject();
        for (auto it = o.begin(); it != o.end(); ++it) {
            if ((it.key() == QLatin1String("image") || it.key() == QLatin1String("imageKey")) && it->isString()) {
                if (!it->toString().isEmpty() && !keys.contains(it->toString()))
                    keys << it->toString();
            } else if (it->isArray() || it->isObject()) {
                collectOptionImages(*it, keys);
            }
        }
    }
}

// Schlüssel aller Bilder im Baum, jeder nur einmal
void collectImages(const Node& node, QStringList& keys, bool imageObjects = true)
{
    if (const auto* image = node_cast<ImageObject>(&node); imageObjects && image && !keys.contains(image->key()))
        keys << image->key();
    // Bitmap-Muster (Füllung, Mustertransparenz)
    if (const auto* o = node_cast<DrawObject>(&node)) {
        for (const PatternFill* p : {&o->style().fill.pattern, &o->transparency().pattern})
            if (p->kind == PatternFill::Kind::Bitmap && !p->imageKey.isEmpty() && !keys.contains(p->imageKey))
                keys << p->imageKey;
    }
    // Texturen und Bilder der Ausgangsobjekte von 3D-Objekten
    if (const auto* o3 = node_cast<Object3D>(&node)) {
        for (const d3::Body& b : o3->scene().bodies)
            for (const d3::Part& p : b.parts) {
                const d3::Texture& t = p.material.texture;
                if (t.kind != d3::Texture::Kind::Image)
                    continue;
                for (const QString& key : {t.image, t.normalMap, t.roughnessMap, t.metalMap})
                    if (!key.isEmpty() && !keys.contains(key))
                        keys << key;
            }
        collectJsonImages(o3->sources(), keys);
    }
    // Foto und Maske eines Mockups
    if (const auto* m = node_cast<MockupObject>(&node))
        for (const QString& key : {m->photoKey(), m->maskKey()})
            if (!key.isEmpty() && !keys.contains(key))
                keys << key;
    // Bilder im Schnappschuss einer platzierten Seite (damit das Dokument ohne die Quelldatei richtig aussieht)
    if (const auto* p = node_cast<PlacedPageObject>(&node))
        if (const std::shared_ptr<const Document> snap = p->snapshotDocument())
            collectImages(snap->root(), keys);
    // Bildzellen einer Tabelle
    if (const auto* table = node_cast<TableObject>(&node))
        for (const QString& key : table->imageKeys())
            if (!keys.contains(key))
                keys << key;
    // Eingebettetes Hintergrundbild (Optionen > Dokument > Hintergrund)
    if (const auto* page = node_cast<Page>(&node)) {
        const QString bg = page->options().value(QStringLiteral("doc/background/bitmap")).toString();
        if (bg.startsWith(QLatin1String("pool:")) && !keys.contains(bg.mid(5)))
            keys << bg.mid(5);
        // Bilder, die nur in den Etiketten-Optionen stehen (andere Gestaltung, Abweichung eines Etiketts)
        for (const char* option : {"doc/label/table", "doc/label/design", "doc/label/designs"}) {
            const QString text = page->options().value(QLatin1String(option)).toString();
            if (text.isEmpty())
                continue;
            const QJsonDocument parsed = QJsonDocument::fromJson(text.toUtf8());
            collectOptionImages(parsed.isArray() ? QJsonValue(parsed.array()) : QJsonValue(parsed.object()), keys);
        }
    }
    for (int i = 0; i < node.childCount(); ++i)
        collectImages(*node.child(i), keys, imageObjects);
}

QString tr(const char* text)
{
    return QCoreApplication::translate("vek::io", text);
}

template <class T>
T fail(QString* error, const QString& msg)
{
    if (error)
        *error = msg;
    return T();
}

class ZipReader {
public:
    explicit ZipReader(const QByteArray& data)
    {
        mz_zip_zero_struct(&m_zip);
        m_ok = mz_zip_reader_init_mem(&m_zip, data.constData(), static_cast<size_t>(data.size()), 0);
    }
    ~ZipReader()
    {
        if (m_ok)
            mz_zip_reader_end(&m_zip);
    }
    bool ok() const { return m_ok; }
    QStringList names()
    {
        QStringList list;
        const mz_uint count = mz_zip_reader_get_num_files(&m_zip);
        for (mz_uint i = 0; i < count; ++i) {
            char name[512];
            if (mz_zip_reader_get_filename(&m_zip, i, name, sizeof(name)) > 0)
                list << QString::fromUtf8(name);
        }
        return list;
    }
    bool read(const char* name, QByteArray& out)
    {
        size_t size = 0;
        void* p = mz_zip_reader_extract_file_to_heap(&m_zip, name, &size, 0);
        if (!p)
            return false;
        out = QByteArray(static_cast<const char*>(p), static_cast<qsizetype>(size));
        mz_free(p);
        return true;
    }

private:
    mz_zip_archive m_zip;
    bool m_ok = false;
};

// Liest einzelne Einträge direkt aus der Datei: nur das Inhaltsverzeichnis am Ende und der gewünschte Eintrag werden
// gelesen (Vorlagen-Dialog mit vielen Dateien, auch auf Netzlaufwerken)
class FileZipReader {
public:
    explicit FileZipReader(const QString& path)
        : m_file(path)
    {
        mz_zip_zero_struct(&m_zip);
        if (!m_file.open(QIODevice::ReadOnly))
            return;
        m_zip.m_pRead = [](void* opaque, mz_uint64 offset, void* buffer, size_t n) -> size_t {
            auto* file = static_cast<QFile*>(opaque);
            if (!file->seek(qint64(offset)))
                return 0;
            const qint64 got = file->read(static_cast<char*>(buffer), qint64(n));
            return got < 0 ? 0 : size_t(got);
        };
        m_zip.m_pIO_opaque = &m_file;
        m_ok = mz_zip_reader_init(&m_zip, mz_uint64(m_file.size()), 0);
    }
    ~FileZipReader()
    {
        if (m_ok)
            mz_zip_reader_end(&m_zip);
    }
    FileZipReader(const FileZipReader&) = delete;
    FileZipReader& operator=(const FileZipReader&) = delete;
    bool ok() const { return m_ok; }
    bool read(const char* name, QByteArray& out)
    {
        if (!m_ok)
            return false;
        size_t size = 0;
        void* p = mz_zip_reader_extract_file_to_heap(&m_zip, name, &size, 0);
        if (!p)
            return false;
        out = QByteArray(static_cast<const char*>(p), static_cast<qsizetype>(size));
        mz_free(p);
        return true;
    }

private:
    QFile m_file;
    mz_zip_archive m_zip;
    bool m_ok = false;
};

} // namespace

QByteArray saveToBytes(const Document& doc, QString* error, const QByteArray& thumbnailPng)
{
    QJsonObject manifest;
    manifest[QStringLiteral("format")] = QStringLiteral("vektoreditor");
    manifest[QStringLiteral("version")] = FormatVersion;
    manifest[QStringLiteral("generator")] =
        QStringLiteral("TANGENTA %1").arg(QCoreApplication::applicationVersion());
    // Vorlagen: Anzeigename und Sprache (nur wenn das Dokument sie hat, sonst bleibt das Manifest wie bisher)
    if (!doc.templateTitle().isEmpty())
        manifest[QStringLiteral("title")] = doc.templateTitle();
    if (!doc.templateLanguage().isEmpty())
        manifest[QStringLiteral("language")] = doc.templateLanguage();

    QJsonObject body;
    body[QStringLiteral("unit")] = QStringLiteral("mm");
    body[QStringLiteral("root")] = serial::toJson(doc.root());

    const QByteArray manifestBytes = QJsonDocument(manifest).toJson(QJsonDocument::Indented);
    const QByteArray bodyBytes = QJsonDocument(body).toJson(QJsonDocument::Indented);

    mz_zip_archive zip;
    mz_zip_zero_struct(&zip);
    if (!mz_zip_writer_init_heap(&zip, 0, 64 * 1024))
        return fail<QByteArray>(error, tr("ZIP-Container konnte nicht angelegt werden."));
    // mimetype unkomprimiert und zuerst: Dateityp ist ohne Entpacken erkennbar (wie ODF)
    bool ok = mz_zip_writer_add_mem(&zip, kMimetypeEntry, MimeType, sizeof(MimeType) - 1, MZ_NO_COMPRESSION)
              && mz_zip_writer_add_mem(&zip, kManifestEntry, manifestBytes.constData(),
                                       static_cast<size_t>(manifestBytes.size()), MZ_DEFAULT_COMPRESSION)
              && mz_zip_writer_add_mem(&zip, kDocumentEntry, bodyBytes.constData(),
                                       static_cast<size_t>(bodyBytes.size()), MZ_DEFAULT_COMPRESSION);
    if (!thumbnailPng.isEmpty())
        ok = ok && mz_zip_writer_add_mem(&zip, kThumbnailEntry, thumbnailPng.constData(), static_cast<size_t>(thumbnailPng.size()),
                                         MZ_NO_COMPRESSION);
    // Bilder unverändert (JPEG bleibt JPEG) und ohne erneute Kompression
    QStringList images;
    collectImages(doc.root(), images);
    for (int i = 0; i < images.size(); ++i) {
        const QString& key = images[i];
        busy::step(i, int(images.size()));
        const QByteArray bytes = imagepool::encoded(key);
        if (bytes.isEmpty())
            continue;
        const QByteArray name = (kImagePrefix + key + QLatin1Char('.') + imagepool::suffix(key)).toUtf8();
        ok = ok && mz_zip_writer_add_mem(&zip, name.constData(), bytes.constData(), static_cast<size_t>(bytes.size()),
                                         MZ_NO_COMPRESSION);
    }
    // Netze der 3D-Objekte als OBJ
    QStringList meshes;
    collectMeshes(doc.root(), meshes);
    for (const QString& key : std::as_const(meshes)) {
        const QByteArray bytes = d3::meshpool::encoded(key);
        if (bytes.isEmpty())
            continue;
        const QByteArray name = (kMeshPrefix + key + QStringLiteral(".obj")).toUtf8();
        ok = ok && mz_zip_writer_add_mem(&zip, name.constData(), bytes.constData(), static_cast<size_t>(bytes.size()),
                                         MZ_DEFAULT_COMPRESSION);
    }
    // HDRI-Umgebungen (Radiance-Dateien, schon komprimiert)
    QStringList hdris;
    collectHdris(doc.root(), hdris);
    for (const QString& key : std::as_const(hdris)) {
        const QByteArray bytes = d3::hdrpool::encoded(key);
        if (bytes.isEmpty())
            continue;
        const QByteArray name = (kEnvironmentPrefix + key + QStringLiteral(".hdr")).toUtf8();
        ok = ok && mz_zip_writer_add_mem(&zip, name.constData(), bytes.constData(), static_cast<size_t>(bytes.size()), MZ_NO_COMPRESSION);
    }
    void* buffer = nullptr;
    size_t size = 0;
    ok = ok && mz_zip_writer_finalize_heap_archive(&zip, &buffer, &size);
    QByteArray result;
    if (ok)
        result = QByteArray(static_cast<const char*>(buffer), static_cast<qsizetype>(size));
    mz_zip_writer_end(&zip);
    if (buffer)
        mz_free(buffer);
    if (!ok)
        return fail<QByteArray>(error, tr("ZIP-Container konnte nicht geschrieben werden."));
    return result;
}

namespace {

// Öffnen: Lesen der Datei bis 40 %, Bilder bis 90 %, danach der Baum (Promille an die Statusleiste)
std::unique_ptr<Document> loadFromBytes(const QByteArray& data, QString* error, int progressFrom)
{
    using Result = std::unique_ptr<Document>;
    ZipReader zip(data);
    if (!zip.ok())
        return fail<Result>(error, tr("Die Datei ist kein gültiger Container."));

    QByteArray mime;
    if (!zip.read(kMimetypeEntry, mime) || mime != MimeType)
        return fail<Result>(error, tr("Die Datei ist kein TANGENTA-Dokument."));

    QByteArray manifestBytes;
    if (!zip.read(kManifestEntry, manifestBytes))
        return fail<Result>(error, tr("manifest.json fehlt."));
    const QJsonObject manifest = QJsonDocument::fromJson(manifestBytes).object();
    const int version = manifest.value(QStringLiteral("version")).toInt(0);
    if (version < 1)
        return fail<Result>(error, tr("Unbekannte Formatversion."));
    if (version > FormatVersion)
        return fail<Result>(error, tr("Die Datei stammt aus einer neueren Programmversion (Format %1).").arg(version));

    QByteArray bodyBytes;
    if (!zip.read(kDocumentEntry, bodyBytes))
        return fail<Result>(error, tr("document.json fehlt."));
    QJsonParseError parseError;
    const QJsonObject body = QJsonDocument::fromJson(bodyBytes, &parseError).object();
    if (parseError.error != QJsonParseError::NoError)
        return fail<Result>(error, tr("document.json ist beschädigt: %1").arg(parseError.errorString()));
    if (body.value(QStringLiteral("unit")).toString() != QLatin1String("mm"))
        return fail<Result>(error, tr("Nicht unterstützte Masseinheit."));

    // Bilder zuerst in den Bildpool; der Schlüssel ergibt sich wieder aus dem Inhalt
    const QStringList entries = zip.names();
    for (qsizetype i = 0; i < entries.size(); ++i) {
        const QString& name = entries[i];
        busy::step(progressFrom + int((900 - progressFrom) * i / std::max<qsizetype>(1, entries.size())), 1000);
        QByteArray bytes;
        if (name.startsWith(kImagePrefix) && zip.read(name.toUtf8().constData(), bytes))
            imagepool::add(bytes, false); // erst dekodieren, wenn die Seite zu sehen ist
        else if (name.startsWith(kMeshPrefix) && zip.read(name.toUtf8().constData(), bytes))
            d3::meshpool::addEncoded(bytes);
        else if (name.startsWith(kEnvironmentPrefix) && zip.read(name.toUtf8().constData(), bytes))
            d3::hdrpool::add(bytes);
    }

    busy::step(900, 1000);
    QString treeError;
    // Doppelte Ids (z.B. von fremden Generatoren) eindeutig machen, Verweise auf die eigene Seite (Fehlerbericht 05.12.)
    QJsonObject rootJson = body.value(QStringLiteral("root")).toObject();
    const serial::IdRepair repaired = serial::repairDuplicateIds(rootJson);
    // Mitgelieferte, aber nicht installierte Schriften des Dokuments für TANGENTA laden (ROKA 06.12.2026), und zwar vor
    // dem Aufbau: sonst setzt der erste Satz mit einer Ersatzschrift und merkt sich «Familie Schnitt» als unbekannt
    {
        QSet<QString> families;
        const std::function<void(const QJsonValue&)> collect = [&](const QJsonValue& v) {
            if (v.isArray()) {
                for (const QJsonValue& c : v.toArray())
                    collect(c);
            } else if (v.isObject()) {
                const QJsonObject o = v.toObject();
                for (auto it = o.begin(); it != o.end(); ++it) {
                    if (it.key() == QLatin1String("font") && it.value().isString())
                        families.insert(it.value().toString()); // Läufe, Tabellen, Stile, QR-Rechnung
                    else if (it.value().isArray() || it.value().isObject())
                        collect(it.value());
                }
            }
        };
        collect(rootJson);
        families.remove(QString());
        bundledfonts::loadForDocument(families);
    }
    std::unique_ptr<Node> root = serial::fromJson(rootJson, serial::Ids::Keep, &treeError);
    if (!root)
        return fail<Result>(error, treeError);
    busy::step(970, 1000);
    std::unique_ptr<Document> doc = Document::fromTree(std::move(root), error);
    if (doc) {
        doc->setTemplateTitle(manifest.value(QStringLiteral("title")).toString().trimmed());
        doc->setTemplateLanguage(manifest.value(QStringLiteral("language")).toString().trimmed());
    }
    if (doc && repaired.renumbered > 0) {
        doc->setLoadNotice(QCoreApplication::translate("vek::io", "Die Datei enthielt %n doppelte Objektnummer(n). TANGENTA hat sie "
                                                                  "eindeutig gemacht und %1 Verweis(e) (Text am Pfad, Klone, "
                                                                  "Verbinder) auf das Objekt derselben Seite gesetzt. Bitte prüfen "
                                                                  "und speichern.",
                                                       nullptr, repaired.renumbered)
                               .arg(repaired.rewritten));
        qWarning("Laden: %d doppelte Ids neu nummeriert, %d Verweise angepasst", repaired.renumbered, repaired.rewritten);
    }
    return doc;
}

} // namespace

std::unique_ptr<Document> loadFromBytes(const QByteArray& data, QString* error)
{
    return loadFromBytes(data, error, 0);
}

bool save(const Document& doc, const QString& path, QString* error, const QByteArray& thumbnailPng)
{
    const QByteArray bytes = saveToBytes(doc, error, thumbnailPng);
    if (bytes.isEmpty())
        return false;
    // QSaveFile schreibt in eine Hilfsdatei und ersetzt erst am Ende: kein halbes Dokument bei Absturz
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit())
        return fail<bool>(error, file.errorString());
    return true;
}

QByteArray thumbnailPng(const QString& path)
{
    FileZipReader zip(path);
    QByteArray png;
    if (!zip.read(kThumbnailEntry, png))
        return {};
    return png;
}

QImage thumbnail(const QString& path)
{
    const QByteArray png = thumbnailPng(path);
    return png.isEmpty() ? QImage() : QImage::fromData(png, "PNG");
}

QStringList imageKeys(const Node& root, bool imageObjects)
{
    QStringList keys;
    collectImages(root, keys, imageObjects);
    return keys;
}

QJsonObject manifest(const QString& path)
{
    FileZipReader zip(path);
    QByteArray bytes;
    if (!zip.read(kManifestEntry, bytes))
        return {};
    return QJsonDocument::fromJson(bytes).object();
}

QSizeF firstPageSize(const QString& path)
{
    FileZipReader zip(path);
    QByteArray bytes;
    if (!zip.read(kDocumentEntry, bytes))
        return {};
    // Wurzel: erstes Kind die Masterseite, danach die Seiten
    const QJsonArray children = QJsonDocument::fromJson(bytes).object().value(QStringLiteral("root")).toObject()
                                    .value(QStringLiteral("children")).toArray();
    for (const QJsonValue& v : children) {
        const QJsonObject page = v.toObject();
        if (page.value(QStringLiteral("type")).toString() != QLatin1String("page"))
            continue;
        const QSizeF size(page.value(QStringLiteral("width")).toDouble(), page.value(QStringLiteral("height")).toDouble());
        return size.width() > 0 && size.height() > 0 ? size : QSizeF();
    }
    return {};
}

QList<QSizeF> pageSizes(const QString& path)
{
    FileZipReader zip(path);
    QByteArray bytes;
    if (!zip.read(kDocumentEntry, bytes))
        return {};
    QList<QSizeF> out;
    const QJsonArray children = QJsonDocument::fromJson(bytes).object().value(QStringLiteral("root")).toObject()
                                    .value(QStringLiteral("children")).toArray();
    for (const QJsonValue& v : children) {
        const QJsonObject page = v.toObject();
        // Seiten in anderen Sprachen (variantOf) zählen nicht: sie gehören zu ihrer Originalseite
        if (page.value(QStringLiteral("type")).toString() == QLatin1String("page") && !page.contains(QStringLiteral("variantOf")))
            out << QSizeF(page.value(QStringLiteral("width")).toDouble(), page.value(QStringLiteral("height")).toDouble());
    }
    return out;
}

std::unique_ptr<Document> load(const QString& path, QString* error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return fail<std::unique_ptr<Document>>(error, file.errorString());
    // In Stücken lesen, damit die Statusleiste bei grossen Dateien vorwärtskommt
    const qint64 size = file.size();
    QByteArray data;
    data.reserve(qsizetype(std::max<qint64>(0, size)));
    while (!file.atEnd()) {
        const QByteArray chunk = file.read(8 << 20);
        if (chunk.isEmpty())
            break;
        data += chunk;
        if (size > 0)
            busy::step(int(400 * std::min<qint64>(data.size(), size) / size), 1000);
    }
    if (file.error() != QFileDevice::NoError)
        return fail<std::unique_ptr<Document>>(error, file.errorString());
    return loadFromBytes(data, error, 400);
}

} // namespace vek::io
