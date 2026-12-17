#include "TemplateLibrary.h"
#include "StartupTrace.h"

#include "Canvas.h"
#include "DocumentIO.h"
#include "Editor.h"
#include "Language.h"
#include "Options.h"

#include <QBuffer>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QPainter>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryFile>

#include <algorithm>

namespace vek::templates {

QString defaultGlobalFolder()
{
#if defined(Q_OS_WIN)
    QString base = qEnvironmentVariable("PROGRAMDATA");
    if (base.isEmpty())
        base = QStringLiteral("C:/ProgramData");
    return QDir::cleanPath(base + QStringLiteral("/Tangenta/Vorlagen"));
#elif defined(Q_OS_MACOS)
    return QStringLiteral("/Library/Application Support/Tangenta/Vorlagen");
#else
    // Flatpak: Vorlagen im eigenen, schreibgeschützten App-Bereich /app (das /usr der Sandbox ist die Laufzeit)
    if (QFileInfo::exists(QStringLiteral("/.flatpak-info")))
        return QStringLiteral("/app/share/tangenta/vorlagen");
    return QStringLiteral("/usr/share/tangenta/vorlagen");
#endif
}

QString defaultLocalFolder()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(QStringLiteral("TANGENTA-Vorlagen"));
}

QString resolveGlobalFolder(const QString& machine, bool priority, const QString& user, const QString& fallback)
{
    const QString m = machine.trimmed(), u = user.trimmed();
    if (priority && !m.isEmpty())
        return QDir::cleanPath(m);
    if (!u.isEmpty())
        return QDir::cleanPath(u);
    if (!m.isEmpty())
        return QDir::cleanPath(m);
    return fallback;
}

QStringList systemConfigFiles()
{
    if (const QString env = qEnvironmentVariable("VEK_SYSTEM_CONFIG"); !env.isEmpty())
        return {env};
#if defined(Q_OS_MACOS)
    // Konfigurationsprofil (MDM) vor der von Hand abgelegten Datei
    return {QStringLiteral("/Library/Managed Preferences/ch.tangenta.Tangenta.plist"),
            QStringLiteral("/Library/Preferences/ch.tangenta.Tangenta.plist")};
#elif defined(Q_OS_WIN)
    return {};
#else
    // Flatpak sieht das /etc des Rechners mit --filesystem=host-etc:ro unter /run/host/etc
    if (QFileInfo::exists(QStringLiteral("/.flatpak-info")))
        return {QStringLiteral("/run/host/etc/tangenta/tangenta.ini")};
    return {QStringLiteral("/etc/tangenta/tangenta.ini")};
#endif
}

bool readSystemConfig(const QString& file, QString* folder, bool* priority)
{
    if (!QFileInfo(file).isFile())
        return false;
    const bool plist = file.endsWith(QStringLiteral(".plist"), Qt::CaseInsensitive);
    QSettings s(file, plist ? QSettings::NativeFormat : QSettings::IniFormat);
    // ini: Abschnitt [Templates]; plist (Mac): Schlüssel auf oberster Ebene
    auto value = [&s](const QString& key, const QVariant& fallback) {
        const QString grouped = QStringLiteral("Templates/") + key;
        return s.contains(grouped) ? s.value(grouped) : s.value(key, fallback);
    };
    const QString f = value(QStringLiteral("GlobalTemplateFolder"), QString()).toString().trimmed();
    if (f.isEmpty())
        return false;
    *folder = f;
    // Wer die Datei anlegt, gibt den Ordner vor (ROKA 04.12.); HasPriority=0 macht ihn zum blossen Vorschlag
    const QString prio = value(QStringLiteral("GlobalTemplateFolderHasPriority"), 1).toString().trimmed();
    *priority = prio != QStringLiteral("0") && prio.compare(QStringLiteral("false"), Qt::CaseInsensitive) != 0;
    return true;
}

namespace {
struct MachinePolicy {
    QString folder;
    bool priority = false;
};

MachinePolicy machinePolicy()
{
    MachinePolicy p;
#ifdef Q_OS_WIN
    QSettings hklm(QStringLiteral("HKEY_LOCAL_MACHINE\\Software\\TANGENTA"), QSettings::NativeFormat);
    p.folder = hklm.value(QStringLiteral("GlobalTemplateFolder")).toString();
    p.priority = hklm.value(QStringLiteral("GlobalTemplateFolderHasPriority"), 0).toInt() == 1;
#else
    for (const QString& file : systemConfigFiles()) {
        if (readSystemConfig(file, &p.folder, &p.priority))
            break;
    }
#endif
    return p;
}

QString userChoice()
{
    QString user = Options::instance().text(QStringLiteral("global/templates/global")).trimmed();
#ifdef Q_OS_WIN
    if (user.isEmpty())
        user = QSettings(QStringLiteral("HKEY_CURRENT_USER\\Software\\TANGENTA"), QSettings::NativeFormat)
                   .value(QStringLiteral("GlobalTemplateFolder"))
                   .toString();
#endif
    return user;
}
} // namespace

QString globalFolder()
{
    const MachinePolicy p = machinePolicy();
    return resolveGlobalFolder(p.folder, p.priority, userChoice(), defaultGlobalFolder());
}

bool globalFolderLocked()
{
    const MachinePolicy p = machinePolicy();
    return p.priority && !p.folder.trimmed().isEmpty();
}

void storeUser(const QString& name, const QString& folder)
{
#ifdef Q_OS_WIN
    QSettings hkcu(QStringLiteral("HKEY_CURRENT_USER\\Software\\TANGENTA"), QSettings::NativeFormat);
    if (folder.trimmed().isEmpty())
        hkcu.remove(name);
    else
        hkcu.setValue(name, QDir::toNativeSeparators(folder.trimmed()));
#else
    Q_UNUSED(name);
    Q_UNUSED(folder);
#endif
}

void storeUserGlobalFolder(const QString& folder)
{
    storeUser(QStringLiteral("GlobalTemplateFolder"), folder);
}

void storeUserLocalFolder(const QString& folder)
{
    storeUser(QStringLiteral("LocalTemplateFolder"), folder);
}

QString localFolder()
{
    QString set = Options::instance().text(QStringLiteral("global/templates/local")).trimmed();
#ifdef Q_OS_WIN
    if (set.isEmpty())
        set = QSettings(QStringLiteral("HKEY_CURRENT_USER\\Software\\TANGENTA"), QSettings::NativeFormat)
                  .value(QStringLiteral("LocalTemplateFolder"))
                  .toString()
                  .trimmed();
#endif
    return set.isEmpty() ? defaultLocalFolder() : QDir::cleanPath(set);
}

bool writable(const QString& folder)
{
    if (!QDir().mkpath(folder))
        return false;
    QTemporaryFile probe(QDir(folder).filePath(QStringLiteral(".tangenta-probe-XXXXXX")));
    return probe.open();
}

bool isLanguageFolder(const QString& name)
{
    for (const Language& l : languages())
        if (l.code == name)
            return true;
    return false;
}

QString chooseLanguage(const QStringList& available, const QString& language)
{
    for (const QString& wanted : {language, QStringLiteral("en"), QStringLiteral("de")})
        if (!wanted.isEmpty() && available.contains(wanted))
            return wanted;
    QStringList sorted = available;
    sorted.sort();
    return sorted.value(0);
}

QString templateTitle(const QString& path)
{
    // Nur das kleine Manifest lesen, nicht das Dokument
    const QString title = io::manifest(path).value(QStringLiteral("title")).toString().trimmed();
    if (!title.isEmpty())
        return title;
    QString name = QFileInfo(path).completeBaseName();
    return name.replace(QLatin1Char('-'), QLatin1Char(' ')).replace(QLatin1Char('_'), QLatin1Char(' '));
}

namespace {

// Vorlagen unter folder; die erste Ebene darunter sind die Kategorien
void collect(const QString& folder, bool own, QList<TemplateInfo>& out)
{
    const QDir root(folder);
    QDirIterator it(folder, {QStringLiteral("*.vte")}, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString path = it.next();
        const QString rel = root.relativeFilePath(path);
        TemplateInfo t;
        t.path = path;
        t.own = own;
        t.category = rel.contains(QLatin1Char('/')) ? rel.section(QLatin1Char('/'), 0, 0) : QObject::tr("Allgemein");
        t.category.replace(QLatin1Char('-'), QLatin1Char(' '));
        t.title = templateTitle(path);
        out << t;
    }
}

} // namespace

QList<TemplateInfo> scanFolder(const QString& folder, bool own, const QString& language)
{
    QList<TemplateInfo> out;
    const QDir root(folder);
    if (folder.isEmpty() || !root.exists())
        return out;
    // Sprachordner trennen: nur einer wird gezeigt, alle anderen Unterordner sind Kategorien wie bisher
    QStringList languageFolders, categories;
    for (const QString& name : root.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
        (isLanguageFolder(name) ? languageFolders : categories) << name;
    if (const QString shown = chooseLanguage(languageFolders, language); !shown.isEmpty())
        collect(root.filePath(shown), own, out);
    for (const QString& name : std::as_const(categories)) {
        QList<TemplateInfo> part;
        collect(root.filePath(name), own, part);
        for (TemplateInfo& t : part) {
            // Kategorie ist der Unterordner von folder, nicht der von root.filePath(name)
            t.category = name;
            t.category.replace(QLatin1Char('-'), QLatin1Char(' '));
        }
        out << part;
    }
    // Vorlagen direkt im Ordner: «Allgemein»
    for (const QString& file : root.entryList({QStringLiteral("*.vte")}, QDir::Files)) {
        const QString path = root.filePath(file);
        out << TemplateInfo{path, templateTitle(path), QObject::tr("Allgemein"), own};
    }
    return out;
}

QList<TemplateInfo> scan()
{
    startuptrace::Scope startupTrace("Vorlagenbibliothek durchsuchen");
    QList<TemplateInfo> out;
    const QString global = globalFolder();
    const QString local = localFolder();
    const QString language = activeLanguage();
    out << scanFolder(global, false, language);
    if (QFileInfo(local) != QFileInfo(global))
        out << scanFolder(local, true, language);
    std::sort(out.begin(), out.end(), [](const TemplateInfo& a, const TemplateInfo& b) {
        const int c = QString::localeAwareCompare(a.category, b.category);
        return c != 0 ? c < 0 : QString::localeAwareCompare(a.title, b.title) < 0;
    });
    return out;
}

QByteArray renderThumbnail(const Canvas& canvas, int pageIndex, int maxSide)
{
    const Document& doc = canvas.editor().document();
    if (doc.pageCount() == 0)
        return {};
    const QSizeF size = doc.page(pageIndex).size();
    const double pxPerMm = maxSide / std::max(1.0, std::max(size.width(), size.height()));
    QImage img(QSize(std::max(1, int(std::ceil(size.width() * pxPerMm))), std::max(1, int(std::ceil(size.height() * pxPerMm)))),
               QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::white);
    {
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        canvas.renderPage(p, pageIndex, pxPerMm, QPointF(0, 0), true);
    }
    QByteArray png;
    QBuffer buffer(&png);
    buffer.open(QIODevice::WriteOnly);
    img.save(&buffer, "PNG");
    return png;
}

QByteArray renderThumbnail(const Editor& editor, int maxSide)
{
    // Eigene, unsichtbare Zeichenfläche auf eine Kopie des Dokuments: die offene Ansicht bleibt unberührt
    const QByteArray bytes = io::saveToBytes(editor.document());
    std::unique_ptr<Document> copy = io::loadFromBytes(bytes);
    if (!copy)
        return {};
    Editor ed;
    ed.setDocument(std::move(copy), QString());
    Canvas canvas(ed);
    return renderThumbnail(canvas, 0, maxSide);
}

QImage preview(const TemplateInfo& t, int maxSide)
{
    startuptrace::Scope startupTrace("Vorlagen-Vorschaubild");
    QImage img = io::thumbnail(t.path);
    if (img.isNull()) {
        // Ohne eingebettetes Bild: einmal rechnen und im Zwischenspeicher merken (Pfad + Änderungszeit)
        const QFileInfo info(t.path);
        const QString key = QString::fromLatin1(QCryptographicHash::hash(
            (info.absoluteFilePath() + QString::number(info.lastModified().toMSecsSinceEpoch())).toUtf8(), QCryptographicHash::Sha1).toHex());
        const QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/template-previews");
        const QString cached = cacheDir + QLatin1Char('/') + key + QStringLiteral(".png");
        if (!img.load(cached)) {
            std::unique_ptr<Document> doc = io::load(t.path);
            if (doc) {
                Editor ed;
                ed.setDocument(std::move(doc), t.path);
                Canvas canvas(ed);
                img = QImage::fromData(renderThumbnail(canvas, 0, std::max(maxSide, 480)), "PNG");
                QDir().mkpath(cacheDir);
                img.save(cached);
            }
        }
    }
    if (img.isNull())
        return img;
    return img.scaled(maxSide, maxSide, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

} // namespace vek::templates
