#include "ImagePool.h"

#include "ImageCodecs.h"
#include "RawImage.h"

#include <QBuffer>
#include <QCache>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QHash>
#include <QImageReader>
#include <QImageWriter>
#include <QMutex>
#include <QMutexLocker>
#include <QSaveFile>
#include <QSet>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QThreadPool>
#include <QThread>
#include <QTimer>

#include <algorithm>
#include <atomic>
#include <memory>

namespace vek::imagepool {

namespace {

// Vorgaben: ein 24-MP-Foto in 16 Bit braucht dekodiert 192 MB (+ 96 MB Anzeige)
constexpr qint64 kDecodedBudget = 384LL * 1024 * 1024;
// Dateien braucht es nur zum Speichern und für Rückgängig: was darüber liegt, kommt auf die Platte
constexpr qint64 kEncodedBudget = 64LL * 1024 * 1024;
constexpr int kGraceMs = 3000; // eben Gebrauchtes (sichtbar, gerade bearbeitet) bleibt
// Das volle Bild (für Effekte, nahes Zoomen) wird so lange nach dem letzten Gebrauch verworfen;
// am Bildschirm reicht dann die kleinere Stufe. Neu lesen dauert bei 24 MP rund eine halbe Sekunde.
constexpr int kFullIdleMs = 10000;
// Kacheln im Speicher (KB) und Zwischenspeicher auf der Platte
constexpr int kTileBudgetKb = 128 * 1024;
constexpr qint64 kDiskCacheBytes = 2LL * 1024 * 1024 * 1024;

std::atomic<int> g_decodes{0};
std::atomic<int> g_diskHits{0};

struct Entry {
    QByteArray encoded;      // Datei; leer, wenn auf die Platte ausgelagert
    QString spillFile;       // ausgelagerte Datei
    QString suffix;
    int bits = 8;
    bool cheapDecode = true; // Qt liest das Format schnell wieder (nicht Rohdaten, PSD …)
    QSize size;
    int dpmX = 0;
    QImage pixels;           // 8 Bit: ARGB32 (deckend: vormultipliziert = Anzeige), sonst RGBA64; null = verworfen
    QImage display;          // ARGB32 vormultipliziert, volle Grösse; null = noch nicht berechnet
    QHash<int, QImage> levels; // kleinere Anzeigen: Stufe n = Grösse / 2^n
    QSet<int> exported;      // Kacheln dieser Stufen sind (in dieser Sitzung) auf die Platte geschrieben
    qint64 used = 0;         // letzter Gebrauch (ms seit Start)
    qint64 fullUsed = 0;     // letzter Gebrauch des vollen Bildes (pixels oder display)
};

struct Pool {
    QMutex mutex;
    QHash<QString, Entry> entries;
    QElapsedTimer clock;
    std::unique_ptr<QTemporaryDir> spillDir;
    qint64 decodedBudget = kDecodedBudget;
    qint64 encodedBudget = kEncodedBudget;
    int graceMs = kGraceMs;
    int fullIdleMs = kFullIdleMs;
    bool trimPending = false;
    QCache<QString, QImage> tiles; // Kosten in KB
    QString cacheDir;
    bool cacheDirChecked = false;
    bool pruned = false;
    Pool()
    {
        clock.start();
        tiles.setMaxCost(kTileBudgetKb);
        // Qt liest höchstens 256 MB je Bild: ein 69-MP-Bild (z.B. nach «Bitmap neu aufbauen» auf 1533 dpi) liess sich
        // dann nicht wieder lesen, und jeder Bildeffekt bekam ein leeres Bild (Prüfstand 27.11.). Grosse Fotos zulassen.
        QImageReader::setAllocationLimit(4096);
    }
};

Pool& pool()
{
    static Pool p;
    return p;
}

// Bits je Kanal eines Bildformats
int bitsOf(QImage::Format format)
{
    switch (format) {
    case QImage::Format_RGBX64:
    case QImage::Format_RGBA64:
    case QImage::Format_RGBA64_Premultiplied:
    case QImage::Format_Grayscale16:
        return 16;
    case QImage::Format_RGBX16FPx4:
    case QImage::Format_RGBA16FPx4:
    case QImage::Format_RGBA16FPx4_Premultiplied:
        return 16;
    case QImage::Format_RGBX32FPx4:
    case QImage::Format_RGBA32FPx4:
    case QImage::Format_RGBA32FPx4_Premultiplied:
        return 32;
    case QImage::Format_BGR30:
    case QImage::Format_A2BGR30_Premultiplied:
    case QImage::Format_RGB30:
    case QImage::Format_A2RGB30_Premultiplied:
        return 10;
    default:
        return 8;
    }
}

int bitsOf(const QImage& image)
{
    return bitsOf(image.format());
}

// Datei lesen wie beim Import; format = Endung, cheap = Qt liest es (schnell nachzuladen)
QImage decodeBytes(const QByteArray& encoded, QString* formatOut = nullptr, bool* cheap = nullptr)
{
    pool(); // setzt die Lesegrenze für grosse Bilder
    QBuffer buffer;
    buffer.setData(encoded);
    buffer.open(QIODevice::ReadOnly);
    QImageReader reader(&buffer);
    reader.setAutoTransform(true); // Ausrichtung aus EXIF wie in jedem Bildbetrachter
    QString format = QString::fromLatin1(reader.format()).toLower();
    // Photoshop und PCX lesen wir selbst (Qt kann sie unter Windows gar nicht)
    QString ownSuffix;
    QImage image = codecs::decode(encoded, &ownSuffix);
    bool own = !image.isNull();
    if (own)
        format = ownSuffix;
    // Rohdateien sehen für Qt oft wie TIFF aus (dann käme nur das kleine Vorschaubild) oder
    // werden von einem Zusatzmodul anders entwickelt: zuerst LibRaw fragen
    const bool ordinary = format == QLatin1String("jpeg") || format == QLatin1String("png") || format == QLatin1String("gif")
                          || format == QLatin1String("bmp") || format == QLatin1String("webp") || format == QLatin1String("svg");
    if (!ordinary && image.isNull()) {
        QString rawSuffix;
        image = raw::decode(encoded, &rawSuffix);
        if (!image.isNull()) {
            format = rawSuffix;
            own = true;
        }
    }
    if (image.isNull())
        image = reader.read();
    if (formatOut)
        *formatOut = format;
    if (cheap)
        *cheap = !own;
    return image;
}

bool allOpaque(const QImage& argb32)
{
    for (int y = 0; y < argb32.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(argb32.constScanLine(y));
        for (int x = 0; x < argb32.width(); ++x)
            if (qAlpha(line[x]) != 255)
                return false;
    }
    return true;
}

// Dekodiertes Bild in der Speicherform des Eintrags ablegen
void setPixels(Entry& e, const QImage& image)
{
    e.display = QImage();
    if (e.bits > 8) {
        e.pixels = image.convertToFormat(QImage::Format_RGBA64);
        return;
    }
    if (!image.hasAlphaChannel()) {
        // deckend: vormultipliziert ist dasselbe, Bild und Anzeige teilen sich die Daten
        e.pixels = image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        e.display = e.pixels;
        return;
    }
    QImage straight = image.convertToFormat(QImage::Format_ARGB32);
    if (allOpaque(straight)) {
        straight.reinterpretAsFormat(QImage::Format_ARGB32_Premultiplied);
        e.pixels = straight;
        e.display = e.pixels;
        return;
    }
    e.pixels = straight;
}

QByteArray encodedBytes(const Entry& e)
{
    if (!e.encoded.isEmpty() || e.spillFile.isEmpty())
        return e.encoded;
    QFile file(e.spillFile);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

void ensurePixels(Entry& e)
{
    if (!e.pixels.isNull())
        return;
    const QImage decoded = decodeBytes(encodedBytes(e));
    if (decoded.isNull())
        return;
    ++g_decodes;
    // beim Öffnen nur aus dem Dateikopf gelesen: jetzt genau
    e.size = decoded.size();
    if (e.dpmX <= 0)
        e.dpmX = decoded.dotsPerMeterX();
    setPixels(e, decoded);
}

void ensureDisplay(Entry& e)
{
    if (!e.display.isNull())
        return;
    ensurePixels(e);
    if (e.pixels.isNull())
        return;
    e.display = e.bits > 8 ? ditherTo8Bit(e.pixels) : e.pixels.convertToFormat(QImage::Format_ARGB32_Premultiplied);
}

qint64 decodedBytes(const Entry& e)
{
    qint64 n = e.pixels.sizeInBytes();
    if (!e.display.isNull() && e.display.constBits() != e.pixels.constBits())
        n += e.display.sizeInBytes();
    for (const QImage& level : e.levels)
        n += level.sizeInBytes();
    return n;
}

void dropFull(Entry& e)
{
    if (e.cheapDecode)
        e.pixels = QImage();
    e.display = QImage();
}

int levelOf(const QSize& size, const QSize& needed)
{
    int level = 0;
    if (needed.width() > 0 && needed.height() > 0) {
        while (level < 12 && (size.width() >> (level + 1)) >= needed.width() && (size.height() >> (level + 1)) >= needed.height())
            ++level;
    }
    return level;
}

QSize sizeOfLevel(const QSize& size, int level)
{
    return level <= 0 ? size : QSize(std::max(1, size.width() >> level), std::max(1, size.height() >> level));
}

bool isLarge(const QImage& image)
{
    return std::max(image.width(), image.height()) > kTiledSide;
}

// --- Zwischenspeicher auf der Platte: Dateien nach Inhalt (Schlüssel), Stufe und Kachel benannt ---

QString diskCacheDir(Pool& p)
{
    if (!p.cacheDirChecked) {
        p.cacheDirChecked = true;
        QString base = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
        if (base.isEmpty())
            base = QDir::tempPath() + QStringLiteral("/tangenta-cache");
        const QString dir = base + QStringLiteral("/bildstufen");
        if (QDir().mkpath(dir))
            p.cacheDir = dir;
    }
    return p.cacheDir;
}

QString cachePath(const QString& dir, const QString& key, int level, int column = -1, int row = -1)
{
    if (dir.isEmpty())
        return {};
    return column < 0 ? QStringLiteral("%1/%2-%3.png").arg(dir, key).arg(level)
                      : QStringLiteral("%1/%2-%3-%4-%5.png").arg(dir, key).arg(level).arg(column).arg(row);
}

QImage readCached(const QString& path, const QSize& expected)
{
    if (path.isEmpty() || !QFile::exists(path))
        return {};
    QImage image;
    if (!image.load(path, "png") || image.size() != expected)
        return {};
    ++g_diskHits;
    return image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
}

void writePng(const QString& path, const QImage& image)
{
    QSaveFile file(path); // erst ganz geschrieben, dann umbenannt: Lesende sehen nie eine halbe Datei
    if (!file.open(QIODevice::WriteOnly))
        return;
    QImageWriter writer(&file, "png");
    writer.setQuality(80); // zlib-Stufe 1: schnell
    writer.setCompression(11);
    if (writer.write(image))
        file.commit();
    else
        file.cancelWriting();
}

// Ältestes löschen, bis der Zwischenspeicher unter der Grenze liegt (einmal je Sitzung, im Hintergrund)
void pruneDiskCache(Pool& p, const QString& dir)
{
    if (p.pruned || dir.isEmpty())
        return;
    p.pruned = true;
    QThreadPool::globalInstance()->start([dir] {
        const QFileInfoList files = QDir(dir).entryInfoList({QStringLiteral("*.png")}, QDir::Files, QDir::Time | QDir::Reversed);
        qint64 total = 0;
        for (const QFileInfo& f : files)
            total += f.size();
        for (const QFileInfo& f : files) {
            if (total <= kDiskCacheBytes)
                break;
            total -= f.size();
            QFile::remove(f.filePath());
        }
    });
}

void writeCachedLater(Pool& p, const QString& path, const QImage& image)
{
    if (path.isEmpty())
        return;
    pruneDiskCache(p, diskCacheDir(p));
    QThreadPool::globalInstance()->start([path, image] { writePng(path, image); });
}

// Alle Kacheln einer Stufe im Hintergrund auf die Platte (vorhandene bleiben)
void exportTiles(Pool& p, const QString& key, int level, const QImage& source)
{
    const QString dir = diskCacheDir(p);
    if (dir.isEmpty())
        return;
    pruneDiskCache(p, dir);
    QThreadPool::globalInstance()->start([dir, key, level, source] {
        const QRect bounds(QPoint(0, 0), source.size());
        for (int row = 0; row * kTileSide < source.height(); ++row) {
            for (int column = 0; column * kTileSide < source.width(); ++column) {
                const QString path = cachePath(dir, key, level, column, row);
                if (QFile::exists(path))
                    continue;
                const QRect area = QRect(column * kTileSide, row * kTileSide, kTileSide, kTileSide).intersected(bounds);
                writePng(path, source.copy(area.adjusted(-1, -1, 1, 1).intersected(bounds)));
            }
        }
    });
}

// Anzeige in Stufe level (Sperre gehalten): 0 = volle Anzeige; sonst aus dem Speicher, von der Platte
// oder aus dem vollen Bild verkleinert
QImage levelImage(Pool& p, Entry& e, const QString& key, int level)
{
    if (level <= 0) {
        ensureDisplay(e);
        e.fullUsed = e.used;
        return e.display;
    }
    if (const auto it = e.levels.constFind(level); it != e.levels.constEnd()) {
        if (isLarge(*it))
            e.fullUsed = e.used; // grosse Stufe: nur so lange halten wie ein volles Bild
        return *it;
    }
    const QSize small = sizeOfLevel(e.size, level);
    const bool whole = std::max(small.width(), small.height()) <= kTiledSide; // grosse Stufen liegen als Kacheln auf der Platte
    const QString path = whole ? cachePath(diskCacheDir(p), key, level) : QString();
    QImage result = readCached(path, small);
    if (result.isNull()) {
        // aus dem vollen Bild verkleinern, vormultipliziert (sonst färben durchsichtige Ränder ab)
        QImage source;
        if (e.bits > 8) {
            ensurePixels(e);
            source = e.pixels.convertToFormat(QImage::Format_RGBA64_Premultiplied);
        } else {
            ensureDisplay(e);
            source = e.display;
        }
        e.fullUsed = e.used;
        if (source.isNull())
            return {};
        result = source.scaled(sizeOfLevel(e.size, level), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        result = e.bits > 8 ? ditherTo8Bit(result) : result.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        if (whole)
            writeCachedLater(p, path, result);
    }
    // Nur die Stufen nahe der gezeigten behalten (beim Zoomen entstehen sonst alle)
    for (auto old = e.levels.begin(); old != e.levels.end();)
        old = std::abs(old.key() - level) > 1 ? e.levels.erase(old) : std::next(old);
    e.levels.insert(level, result);
    return result;
}

// Über der Grenze: länger nicht Gebrauchtes verwerfen (dekodiert) bzw. auf die Platte legen (Datei).
// keep wird gerade gebraucht und bleibt.
void trim(Pool& p, const QString& keep, bool spill)
{
    const qint64 now = p.clock.elapsed();
    auto idle = [&](const QString& key, const Entry& e) { return key != keep && now - e.used >= p.graceMs; };
    // Volles Bild länger nicht gebraucht (am Bildschirm genügt eine kleinere Stufe): verwerfen
    for (Entry& e : p.entries) {
        if (now - e.fullUsed < p.fullIdleMs)
            continue;
        if (e.cheapDecode && (!e.pixels.isNull() || !e.display.isNull()))
            dropFull(e);
        for (auto it = e.levels.begin(); it != e.levels.end();)
            it = isLarge(*it) ? e.levels.erase(it) : std::next(it); // die Kacheln genügen
    }
    qint64 total = 0;
    for (const Entry& e : std::as_const(p.entries))
        total += decodedBytes(e);
    while (total > p.decodedBudget) {
        Entry* oldest = nullptr;
        for (auto it = p.entries.begin(); it != p.entries.end(); ++it) {
            const Entry& e = it.value();
            // Rohdaten neu zu entwickeln dauert Sekunden: deren Bild bleibt, nur die Anzeige geht
            const bool canDrop = e.cheapDecode ? decodedBytes(e) > 0
                                               : !e.levels.isEmpty() || (!e.display.isNull() && e.display.constBits() != e.pixels.constBits());
            if (canDrop && idle(it.key(), e) && (!oldest || e.used < oldest->used))
                oldest = &it.value();
        }
        if (!oldest)
            break;
        total -= decodedBytes(*oldest);
        dropFull(*oldest);
        oldest->levels.clear();
        total += decodedBytes(*oldest);
    }
    // Immer noch zu viel (viele Bilder kurz nacheinander, z.B. PDF eines 52-seitigen Kalenders): volle Bilder auch
    // innerhalb der Schonfrist verwerfen, ausser dem gerade gebrauchten; die kleinen Anzeigestufen bleiben
    while (total > p.decodedBudget) {
        Entry* oldest = nullptr;
        for (auto it = p.entries.begin(); it != p.entries.end(); ++it) {
            const Entry& e = it.value();
            if (it.key() != keep && e.cheapDecode && (!e.pixels.isNull() || !e.display.isNull())
                && (!oldest || e.fullUsed < oldest->fullUsed))
                oldest = &it.value();
        }
        if (!oldest)
            break;
        total -= decodedBytes(*oldest);
        dropFull(*oldest);
        total += decodedBytes(*oldest);
    }
    if (!spill)
        return;
    qint64 inMemory = 0;
    for (const Entry& e : std::as_const(p.entries))
        inMemory += e.encoded.size();
    while (inMemory > p.encodedBudget) {
        Entry* oldest = nullptr;
        QString oldestKey;
        for (auto it = p.entries.begin(); it != p.entries.end(); ++it) {
            if (!it->encoded.isEmpty() && idle(it.key(), it.value()) && (!oldest || it->used < oldest->used)) {
                oldest = &it.value();
                oldestKey = it.key();
            }
        }
        if (!oldest)
            break;
        if (!p.spillDir) {
            p.spillDir = std::make_unique<QTemporaryDir>(QDir::tempPath() + QStringLiteral("/tangenta-bilder-XXXXXX"));
            if (!p.spillDir->isValid()) {
                p.spillDir.reset();
                break;
            }
        }
        const QString path = p.spillDir->filePath(oldestKey);
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly) || file.write(oldest->encoded) != oldest->encoded.size()) {
            file.remove();
            break; // Platte voll oder gesperrt: dann eben im Speicher lassen
        }
        file.close();
        inMemory -= oldest->encoded.size();
        oldest->spillFile = path;
        oldest->encoded = QByteArray();
    }
}

// Später noch einmal aufräumen (sonst bliebe ein volles Bild liegen, wenn danach nichts mehr gezeichnet wird).
// Nur im Hauptfaden, dort läuft die Ereignisschleife.
void scheduleTrim(Pool& p)
{
    QCoreApplication* app = QCoreApplication::instance();
    if (p.trimPending || !app || QThread::currentThread() != app->thread())
        return;
    p.trimPending = true;
    QTimer::singleShot(p.fullIdleMs + 500, app, [] {
        Pool& p = pool();
        QMutexLocker lock(&p.mutex);
        p.trimPending = false;
        trim(p, QString(), true);
        for (const Entry& e : std::as_const(p.entries)) {
            const bool large = std::any_of(e.levels.cbegin(), e.levels.cend(), [](const QImage& l) { return isLarge(l); });
            if (large || (e.cheapDecode && (!e.pixels.isNull() || !e.display.isNull()))) {
                scheduleTrim(p);
                break;
            }
        }
    });
}

Entry* touch(Pool& p, const QString& key)
{
    const auto it = p.entries.find(key);
    if (it == p.entries.end())
        return nullptr;
    it->used = p.clock.elapsed();
    return &it.value();
}

// Eintrag ohne dekodiertes Bild (Grösse aus dem Dateikopf)
QString insertLazy(Pool& p, const QString& key, Entry entry)
{
    entry.used = p.clock.elapsed();
    p.entries.insert(key, std::move(entry));
    trim(p, key, true);
    return key;
}

QString insert(Pool& p, const QString& key, Entry entry, const QImage& decoded)
{
    entry.size = decoded.size();
    entry.dpmX = decoded.dotsPerMeterX();
    entry.used = entry.fullUsed = p.clock.elapsed();
    setPixels(entry, decoded);
    p.entries.insert(key, std::move(entry));
    trim(p, key, true);
    scheduleTrim(p);
    return key;
}

} // namespace

QString add(const QByteArray& encoded, bool decodeNow)
{
    const QString key = QString::fromLatin1(QCryptographicHash::hash(encoded, QCryptographicHash::Sha1).toHex());
    Pool& p = pool();
    {
        QMutexLocker lock(&p.mutex);
        if (touch(p, key))
            return key;
    }
    if (!decodeNow) {
        // Nur der Dateikopf: Grösse (nach der EXIF-Ausrichtung) und Bildformat. Nur für Formate, die Qt selbst
        // liest (Rohdaten, PSD, PCX und Unbekanntes gehen den vollen Weg)
        QBuffer buffer;
        buffer.setData(encoded);
        buffer.open(QIODevice::ReadOnly);
        QImageReader reader(&buffer);
        reader.setAutoTransform(true);
        const QString format = QString::fromLatin1(reader.format()).toLower();
        const bool ordinary = format == QLatin1String("jpeg") || format == QLatin1String("png") || format == QLatin1String("gif")
                              || format == QLatin1String("bmp") || format == QLatin1String("webp");
        QSize size = reader.size();
        if (ordinary && size.isValid()) {
            if (reader.transformation() & QImageIOHandler::TransformationRotate90)
                size.transpose();
            Entry e;
            e.encoded = encoded;
            e.suffix = format == QLatin1String("jpeg") ? QStringLiteral("jpg") : format;
            e.bits = reader.imageFormat() == QImage::Format_Invalid ? 8 : bitsOf(reader.imageFormat());
            e.size = size;
            QMutexLocker lock(&p.mutex);
            if (touch(p, key))
                return key;
            return insertLazy(p, key, std::move(e));
        }
    }
    // ausserhalb der Sperre: Rohdaten zu entwickeln dauert Sekunden
    QString format;
    bool cheap = true;
    const QImage image = decodeBytes(encoded, &format, &cheap);
    if (image.isNull())
        return {};
    QMutexLocker lock(&p.mutex);
    if (touch(p, key))
        return key;
    Entry e;
    e.encoded = encoded;
    e.suffix = format == QLatin1String("jpeg") ? QStringLiteral("jpg") : format;
    e.bits = bitsOf(image);
    e.cheapDecode = cheap;
    return insert(p, key, std::move(e), image);
}

QString addImage(const QImage& image, int maxBits)
{
    if (image.isNull())
        return {};
    // 8 Bit bleiben 8 Bit, alles Feinere steht (wenn erlaubt) als 16-Bit-PNG in der Datei
    const bool deep = bitsOf(image) > 8 && maxBits > 8;
    QImage stored;
    if (deep) {
        stored = image.convertToFormat(QImage::Format_RGBA64);
    } else if (!image.hasAlphaChannel()) {
        stored = image.convertToFormat(QImage::Format_RGB32);
    } else {
        stored = image.convertToFormat(QImage::Format_ARGB32);
        if (allOpaque(stored))
            stored = stored.convertToFormat(QImage::Format_RGB32); // PNG ohne Alphakanal: kleiner
    }
    // Nach jedem Bildeffekt: ein Foto aus der Kamera (24 Megapixel, 16 Bit je Kanal) stand mit der üblichen
    // Kompression rund 15 s im PNG-Schreiben und 2 s im Wiederlesen derselben Datei, die Oberfläche so lange
    // still (Prüfstand 27.11.). Darum schwach komprimieren (zlib-Stufe 1: kaum grösser, ein Vielfaches schneller)
    // und das Bild direkt übernehmen. Der Schlüssel bleibt der SHA-1 der Datei (so findet ihn auch das Laden).
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    QImageWriter writer(&buffer, "png");
    writer.setQuality(80); // Qt bildet 0..100 auf zlib 9..0 ab: 80 -> 1
    writer.setCompression(11); // ebenso, falls Qt diese Einstellung nimmt: 11 -> 1
    if (!writer.write(stored))
        return {};
    buffer.close();
    const QString key = QString::fromLatin1(QCryptographicHash::hash(bytes, QCryptographicHash::Sha1).toHex());
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    if (touch(p, key))
        return key;
    Entry e;
    e.encoded = bytes;
    e.suffix = QStringLiteral("png");
    e.bits = deep ? 16 : 8;
    return insert(p, key, std::move(e), stored);
}

QStringList importSuffixes()
{
    QStringList list;
    for (const QByteArray& f : QImageReader::supportedImageFormats())
        list << QString::fromLatin1(f).toLower();
    for (const QString& s : raw::suffixes() + codecs::readSuffixes()) {
        if (!list.contains(s))
            list << s;
    }
    return list;
}

bool contains(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    return p.entries.contains(key);
}

QImage image(const QString& key)
{
    Pool& p = pool();
    QImage pixels;
    {
        QMutexLocker lock(&p.mutex);
        Entry* e = touch(p, key);
        if (!e)
            return QImage();
        ensurePixels(*e);
        e->fullUsed = e->used;
        pixels = e->pixels;
        trim(p, key, false);
        scheduleTrim(p);
    }
    // 8-Bit-Quellen: die 16-Bit-Fassung nur für den Aufrufer (vormultipliziert nur, wenn deckend: verlustfrei)
    return pixels.format() == QImage::Format_RGBA64 ? pixels : pixels.convertToFormat(QImage::Format_RGBA64);
}

QSize size(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    const auto it = p.entries.constFind(key);
    return it == p.entries.constEnd() ? QSize() : it->size;
}

int dotsPerMeterX(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    const auto it = p.entries.constFind(key);
    return it == p.entries.constEnd() ? 0 : it->dpmX;
}

QImage ditherTo8Bit(const QImage& image)
{
    // Bayer-Matrix 8 x 8: Schwellen 0..63, gleichmässig über die Fläche verteilt
    static constexpr int bayer[8][8] = {{0, 32, 8, 40, 2, 34, 10, 42},  {48, 16, 56, 24, 50, 18, 58, 26},
                                        {12, 44, 4, 36, 14, 46, 6, 38}, {60, 28, 52, 20, 62, 30, 54, 22},
                                        {3, 35, 11, 43, 1, 33, 9, 41},  {51, 19, 59, 27, 49, 17, 57, 25},
                                        {15, 47, 7, 39, 13, 45, 5, 37}, {63, 31, 55, 23, 61, 29, 53, 21}};
    const QImage src = image.convertToFormat(QImage::Format_RGBA64_Premultiplied);
    QImage out(src.size(), QImage::Format_ARGB32_Premultiplied);
    out.setDotsPerMeterX(src.dotsPerMeterX());
    out.setDotsPerMeterY(src.dotsPerMeterY());
    for (int y = 0; y < src.height(); ++y) {
        const auto* in = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        auto* line = reinterpret_cast<QRgb*>(out.scanLine(y));
        for (int x = 0; x < src.width(); ++x) {
            // Wert / 257 liegt zwischen zwei 8-Bit-Stufen; die Schwelle entscheidet, welche.
            // Genau auf einer Stufe (8-Bit-Quelle) bleibt er unverändert.
            const double t = (bayer[y & 7][x & 7] + 0.5) / 64.0;
            auto q = [t](quint16 v) { return std::min(255, int(v / 257.0 + t)); };
            const int a = q(in[x].alpha());
            line[x] = qRgba(std::min(a, q(in[x].red())), std::min(a, q(in[x].green())), std::min(a, q(in[x].blue())), a);
        }
    }
    return out;
}

QImage displayImage(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    Entry* e = touch(p, key);
    if (!e)
        return QImage();
    ensureDisplay(*e);
    e->fullUsed = e->used;
    const QImage display = e->display;
    trim(p, key, false);
    scheduleTrim(p);
    return display;
}

QImage displayImage(const QString& key, const QSize& needed)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    Entry* e = touch(p, key);
    if (!e)
        return QImage();
    const int level = levelOf(e->size, needed);
    static const bool debug = qEnvironmentVariableIsSet("VEK_POOL_DEBUG");
    if (debug)
        qInfo("displayImage %s %dx%d gebraucht %dx%d -> Stufe %d%s", qPrintable(key.left(8)), e->size.width(), e->size.height(),
              needed.width(), needed.height(), level, e->levels.contains(level) ? " (im Speicher)" : "");
    if (level == 0) {
        lock.unlock();
        return displayImage(key);
    }
    const QImage shown = levelImage(p, *e, key, level);
    if (debug)
        qInfo("  -> %dx%d, Mitte %08x", shown.width(), shown.height(), shown.isNull() ? 0u : shown.pixel(shown.width() / 2, shown.height() / 2));
    trim(p, key, false);
    scheduleTrim(p);
    return shown;
}

int levelFor(const QString& key, const QSize& needed)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    const auto it = p.entries.constFind(key);
    return it == p.entries.constEnd() ? 0 : levelOf(it->size, needed);
}

QSize levelSize(const QString& key, int level)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    const auto it = p.entries.constFind(key);
    return it == p.entries.constEnd() ? QSize() : sizeOfLevel(it->size, level);
}

Tile tile(const QString& key, int level, int column, int row)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    Entry* e = touch(p, key);
    if (!e)
        return {};
    const QRect bounds(QPoint(0, 0), sizeOfLevel(e->size, level));
    const QRect area = QRect(column * kTileSide, row * kTileSide, kTileSide, kTileSide).intersected(bounds);
    if (area.isEmpty())
        return {};
    const QRect withBorder = area.adjusted(-1, -1, 1, 1).intersected(bounds);
    Tile t;
    t.area = area;
    t.source = area.translated(-withBorder.topLeft());
    const QString name = QStringLiteral("%1-%2-%3-%4").arg(key).arg(level).arg(column).arg(row);
    if (const QImage* hit = p.tiles.object(name)) {
        t.image = *hit;
        return t;
    }
    QImage image = readCached(cachePath(diskCacheDir(p), key, level, column, row), withBorder.size());
    if (image.isNull()) {
        const QImage source = levelImage(p, *e, key, level);
        if (source.isNull() || source.size() != bounds.size())
            return {};
        image = source.copy(withBorder);
        if (!e->exported.contains(level)) {
            e->exported.insert(level);
            exportTiles(p, key, level, source);
        }
    }
    p.tiles.insert(name, new QImage(image), int(std::max<qint64>(1, image.sizeInBytes() / 1024)));
    t.image = image;
    trim(p, key, false);
    scheduleTrim(p);
    return t;
}

int sourceBits(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    const auto it = p.entries.constFind(key);
    return it == p.entries.constEnd() ? 0 : it->bits;
}

QByteArray encoded(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    const Entry* e = touch(p, key);
    return e ? encodedBytes(*e) : QByteArray();
}

QString suffix(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    const auto it = p.entries.constFind(key);
    return it == p.entries.constEnd() ? QString() : it->suffix;
}

void setLimits(qint64 decodedBytes, qint64 encodedBytes, int graceMs, int fullIdleMs)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    p.decodedBudget = decodedBytes >= 0 ? decodedBytes : kDecodedBudget;
    p.encodedBudget = encodedBytes >= 0 ? encodedBytes : kEncodedBudget;
    p.graceMs = graceMs >= 0 ? graceMs : kGraceMs;
    p.fullIdleMs = fullIdleMs >= 0 ? fullIdleMs : kFullIdleMs;
    if (decodedBytes == 0)
        p.tiles.clear();
    trim(p, QString(), true);
}

Stats stats()
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    Stats s;
    for (const Entry& e : std::as_const(p.entries)) {
        s.decodedBytes += decodedBytes(e);
        s.encodedBytes += e.encoded.size();
        s.entries += 1;
        s.spilled += e.spillFile.isEmpty() ? 0 : 1;
    }
    s.tileBytes = qint64(p.tiles.totalCost()) * 1024;
    s.decodes = g_decodes;
    s.diskHits = g_diskHits;
    return s;
}

} // namespace vek::imagepool
