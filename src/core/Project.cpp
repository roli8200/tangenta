#include "Project.h"

#include "CiPackage.h"

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>

namespace vek::project {

namespace {
QString tr(const char* text)
{
    return QCoreApplication::translate("vek::project", text);
}

template <class T>
T fail(QString* error, const QString& msg)
{
    if (error)
        *error = msg;
    return T();
}
} // namespace

QString Project::file() const
{
    return QDir(folder).filePath(QLatin1String(FileName));
}

QString Project::ciPath() const
{
    return ci.isEmpty() ? QString() : QDir::cleanPath(QDir(folder).filePath(ci));
}

QString Project::documentsPath() const
{
    return QDir::cleanPath(QDir(folder).filePath(documents));
}

QString Project::imagesPath() const
{
    return QDir::cleanPath(QDir(folder).filePath(images));
}

QString Project::outputPath() const
{
    return QDir::cleanPath(QDir(folder).filePath(output));
}

QStringList Project::documentFiles() const
{
    QStringList out;
    QDirIterator it(documentsPath(), {QStringLiteral("*.vek"), QStringLiteral("*.vte")}, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext())
        out << it.next();
    std::sort(out.begin(), out.end(), [](const QString& a, const QString& b) { return a.compare(b, Qt::CaseInsensitive) < 0; });
    return out;
}

bool Project::contains(const QString& path) const
{
    if (folder.isEmpty() || path.isEmpty())
        return false;
    const QString root = QDir::cleanPath(QFileInfo(folder).absoluteFilePath()) + QLatin1Char('/');
    return QDir::cleanPath(QFileInfo(path).absoluteFilePath()).startsWith(root, Qt::CaseInsensitive);
}

QJsonObject Project::toJson() const
{
    return QJsonObject{{QStringLiteral("format"), QStringLiteral("tangenta-project")},
                       {QStringLiteral("version"), FormatVersion},
                       {QStringLiteral("name"), name},
                       {QStringLiteral("ci"), ci},
                       {QStringLiteral("documents"), documents},
                       {QStringLiteral("images"), images},
                       {QStringLiteral("output"), output}};
}

Project Project::fromJson(const QJsonObject& json, const QString& folder)
{
    Project p;
    p.folder = folder;
    p.name = json.value(QStringLiteral("name")).toString(QFileInfo(folder).fileName());
    p.ci = json.value(QStringLiteral("ci")).toString();
    p.documents = json.value(QStringLiteral("documents")).toString(p.documents);
    p.images = json.value(QStringLiteral("images")).toString(p.images);
    p.output = json.value(QStringLiteral("output")).toString(p.output);
    return p;
}

bool save(const Project& project, QString* error)
{
    if (!QDir().mkpath(project.folder))
        return fail<bool>(error, tr("Der Ordner %1 lässt sich nicht anlegen.").arg(QDir::toNativeSeparators(project.folder)));
    QSaveFile file(project.file());
    const QByteArray bytes = QJsonDocument(project.toJson()).toJson(QJsonDocument::Indented);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit())
        return fail<bool>(error, file.errorString());
    return true;
}

std::optional<Project> load(const QString& path, QString* error)
{
    const QFileInfo info(path);
    const QString file = info.isDir() ? QDir(path).filePath(QLatin1String(FileName)) : info.absoluteFilePath();
    QFile f(file);
    if (!f.open(QIODevice::ReadOnly))
        return fail<std::optional<Project>>(error, tr("%1 lässt sich nicht öffnen: %2").arg(QDir::toNativeSeparators(file), f.errorString()));
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &parseError);
    const QJsonObject json = doc.object();
    if (parseError.error != QJsonParseError::NoError || json.value(QStringLiteral("format")).toString() != QLatin1String("tangenta-project"))
        return fail<std::optional<Project>>(error, tr("%1 ist keine TANGENTA-Projektdatei.").arg(QDir::toNativeSeparators(file)));
    if (json.value(QStringLiteral("version")).toInt() > FormatVersion)
        return fail<std::optional<Project>>(error, tr("Das Projekt stammt aus einer neueren Programmversion."));
    return Project::fromJson(json, QFileInfo(file).absolutePath());
}

std::optional<Project> findForFile(const QString& file)
{
    if (file.isEmpty())
        return std::nullopt;
    QDir dir = QFileInfo(file).absoluteDir();
    for (int level = 0; level < 5; ++level) {
        if (QFileInfo::exists(dir.filePath(QLatin1String(FileName))))
            if (std::optional<Project> p = load(dir.absolutePath()); p && p->contains(file))
                return p;
        if (!dir.cdUp())
            break;
    }
    return std::nullopt;
}

QString safeFileName(const QString& name)
{
    static const QRegularExpression bad(QStringLiteral("[\\\\/:*?\"<>|]+"));
    QString s = name.trimmed();
    s.replace(bad, QStringLiteral("-"));
    return s.isEmpty() ? QStringLiteral("Projekt") : s;
}

QString relativePath(const QString& baseDir, const QString& file)
{
    const QString rel = QDir(baseDir).relativeFilePath(QFileInfo(file).absoluteFilePath());
    // Anderes Laufwerk: relativeFilePath liefert den absoluten Pfad zurück
    return QDir::isAbsolutePath(rel) ? QDir::cleanPath(QFileInfo(file).absoluteFilePath()) : rel;
}

std::optional<Project> create(const QString& parentFolder, const QString& name, const QString& customerCi, QString* error)
{
    using Result = std::optional<Project>;
    if (name.trimmed().isEmpty())
        return fail<Result>(error, tr("Das Projekt braucht einen Namen."));
    Project p;
    p.name = name.trimmed();
    p.folder = QDir::cleanPath(QDir(parentFolder).filePath(safeFileName(p.name)));
    if (QFileInfo::exists(p.file()))
        return fail<Result>(error, tr("In %1 gibt es schon ein Projekt.").arg(QDir::toNativeSeparators(p.folder)));
    QDir dir;
    for (const QString& sub : {p.documents, p.images, p.output, QStringLiteral("CI")})
        if (!dir.mkpath(QDir(p.folder).filePath(sub)))
            return fail<Result>(error, tr("Der Ordner %1 lässt sich nicht anlegen.").arg(QDir::toNativeSeparators(QDir(p.folder).filePath(sub))));
    // Projekt-CI: hält die Abweichungen des Projekts, erbt alles Übrige vom Kunden-CI
    ci::Package package = ci::Package::create(p.name, ci::Level::Project);
    const QString ciFile = QDir(p.folder).filePath(QStringLiteral("CI/") + safeFileName(p.name) + QLatin1Char('.') + QLatin1String(ci::FileSuffix));
    if (!customerCi.isEmpty()) {
        QString loadError;
        const std::optional<ci::Package> parent = ci::load(customerCi, &loadError);
        if (!parent)
            return fail<Result>(error, loadError);
        package.parent = ci::ParentRef{parent->id, parent->name, relativePath(QFileInfo(ciFile).absolutePath(), customerCi)};
    }
    QString saveError;
    if (!ci::save(package, ciFile, {}, {}, &saveError))
        return fail<Result>(error, saveError);
    p.ci = relativePath(p.folder, ciFile);
    if (!save(p, error))
        return std::nullopt;
    return p;
}

} // namespace vek::project
