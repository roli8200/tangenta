#include "CollectOutput.h"

#include "Canvas.h"
#include "DocumentIO.h"
#include "Editor.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Upscale.h"
#include "Output.h"
#include "PlacedPageObject.h"
#include "Transaction.h"
#include "TextObject.h"

#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QBuffer>
#include <QHash>
#include <QSet>
#include <QStringDecoder>
#include <QTextStream>
#include <QtEndian>

#include <functional>

namespace vek::collect {

namespace {

quint16 u16(const QByteArray& d, qsizetype at)
{
    return at + 2 <= d.size() ? qFromBigEndian<quint16>(d.constData() + at) : 0;
}

quint32 u32(const QByteArray& d, qsizetype at)
{
    return at + 4 <= d.size() ? qFromBigEndian<quint32>(d.constData() + at) : 0;
}

// Namen mit den gesuchten IDs (1 Familie, 2 Schnitt, 16 typografische Familie) eines sfnt ab offset
void namesAt(const QByteArray& d, quint32 offset, QStringList& out, std::initializer_list<int> ids = {1, 16})
{
    const int tables = u16(d, offset + 4);
    for (int i = 0; i < tables; ++i) {
        const qsizetype rec = offset + 12 + i * 16;
        if (u32(d, rec) != 0x6E616D65) // 'name'
            continue;
        const quint32 base = u32(d, rec + 8);
        const int count = u16(d, base + 2);
        const quint32 strings = base + u16(d, base + 4);
        for (int k = 0; k < count; ++k) {
            const qsizetype r = base + 6 + k * 12;
            const int platform = u16(d, r), nameId = u16(d, r + 6), length = u16(d, r + 8), off = u16(d, r + 10);
            if (std::find(ids.begin(), ids.end(), nameId) == ids.end())
                continue;
            const QByteArray raw = d.mid(strings + off, length);
            QString name;
            if (platform == 3 || platform == 0) {
                QStringDecoder utf16(QStringDecoder::Utf16BE);
                name = utf16(raw);
            } else if (platform == 1) {
                name = QString::fromLatin1(raw);
            }
            name = name.trimmed();
            if (!name.isEmpty() && !out.contains(name, Qt::CaseInsensitive))
                out << name;
        }
        return;
    }
}

// Eine Schrift in einer Datei: Familie (ID 1), typografische Familie (ID 16), Schnitt (ID 2)
struct Face {
    QString path;
    QStringList family, typographic;
    bool bold = false, italic = false;
};

QList<Face> facesOf(const QString& path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    const QByteArray d = f.readAll();
    QList<quint32> offsets{0};
    if (d.startsWith("ttcf")) {
        offsets.clear();
        for (quint32 i = 0; i < std::min<quint32>(u32(d, 8), 64); ++i)
            offsets << u32(d, 12 + i * 4);
    }
    QList<Face> out;
    for (const quint32 offset : std::as_const(offsets)) {
        Face face;
        face.path = path;
        namesAt(d, offset, face.family, {1});
        namesAt(d, offset, face.typographic, {16});
        QStringList style;
        namesAt(d, offset, style, {2});
        const QString st = style.join(QLatin1Char(' ')).toLower();
        face.bold = st.contains(QLatin1String("bold"));
        face.italic = st.contains(QLatin1String("italic")) || st.contains(QLatin1String("oblique"));
        out << face;
    }
    return out;
}

QStringList fontFiles()
{
    QStringList dirs;
#ifdef Q_OS_WIN
    dirs << qEnvironmentVariable("WINDIR", QStringLiteral("C:/Windows")) + QStringLiteral("/Fonts")
         << qEnvironmentVariable("LOCALAPPDATA") + QStringLiteral("/Microsoft/Windows/Fonts");
#elif defined(Q_OS_MACOS)
    dirs << QDir::homePath() + QStringLiteral("/Library/Fonts") << QStringLiteral("/Library/Fonts") << QStringLiteral("/System/Library/Fonts");
#else
    dirs << QDir::homePath() + QStringLiteral("/.local/share/fonts") << QDir::homePath() + QStringLiteral("/.fonts")
         << QStringLiteral("/usr/share/fonts") << QStringLiteral("/usr/local/share/fonts");
#endif
    QStringList out;
    for (const QString& dir : std::as_const(dirs)) {
        QDirIterator it(dir, {QStringLiteral("*.ttf"), QStringLiteral("*.otf"), QStringLiteral("*.ttc"), QStringLiteral("*.TTF"), QStringLiteral("*.OTF"), QStringLiteral("*.TTC")},
                        QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext())
            out << it.next();
    }
    return out;
}

QList<Face> installedFaces()
{
    QList<Face> out;
    for (const QString& path : fontFiles())
        out << facesOf(path);
    return out;
}

QString unique(const QDir& dir, const QString& name)
{
    QString candidate = name;
    const QFileInfo info(name);
    for (int i = 2; QFileInfo::exists(dir.filePath(candidate)); ++i)
        candidate = QStringLiteral("%1-%2.%3").arg(info.completeBaseName()).arg(i).arg(info.suffix());
    return candidate;
}

} // namespace

QStringList familyNames(const QString& fontFile)
{
    QFile f(fontFile);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    const QByteArray d = f.readAll();
    QStringList out;
    if (d.startsWith("ttcf")) {
        const quint32 fonts = u32(d, 8);
        for (quint32 i = 0; i < std::min<quint32>(fonts, 64); ++i)
            namesAt(d, u32(d, 12 + i * 4), out);
    } else {
        namesAt(d, 0, out);
    }
    return out;
}

QHash<QString, QStringList> installedFontFiles()
{
    QStringList dirs;
#ifdef Q_OS_WIN
    dirs << qEnvironmentVariable("WINDIR", QStringLiteral("C:/Windows")) + QStringLiteral("/Fonts")
         << qEnvironmentVariable("LOCALAPPDATA") + QStringLiteral("/Microsoft/Windows/Fonts");
#elif defined(Q_OS_MACOS)
    dirs << QDir::homePath() + QStringLiteral("/Library/Fonts") << QStringLiteral("/Library/Fonts") << QStringLiteral("/System/Library/Fonts");
#else
    dirs << QDir::homePath() + QStringLiteral("/.local/share/fonts") << QDir::homePath() + QStringLiteral("/.fonts")
         << QStringLiteral("/usr/share/fonts") << QStringLiteral("/usr/local/share/fonts");
#endif
    QHash<QString, QStringList> out;
    for (const QString& dir : std::as_const(dirs)) {
        QDirIterator it(dir, {QStringLiteral("*.ttf"), QStringLiteral("*.otf"), QStringLiteral("*.ttc"), QStringLiteral("*.TTF"), QStringLiteral("*.OTF"), QStringLiteral("*.TTC")},
                        QDir::Files, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString path = it.next();
            for (const QString& family : familyNames(path))
                out[family.toLower()] << path;
        }
    }
    return out;
}

Report run(const Canvas& canvas, const QString& folder, const QString& baseNameIn, bool pdf)
{
    Report report;
    report.folder = folder;
    const QString baseName = baseNameIn.isEmpty() ? QObject::tr("Dokument") : baseNameIn;
    QDir dir(folder);
    if (!dir.exists() && !QDir().mkpath(folder)) {
        report.error = QObject::tr("Der Ordner %1 lässt sich nicht anlegen.").arg(QDir::toNativeSeparators(folder));
        return report;
    }
    const Document& doc = canvas.editor().document();
    QString error;
    const QString docName = baseName + QLatin1Char('.') + QLatin1String(io::FileSuffix);
    // Platzierte Seiten aus anderen Dateien: die Dateien in «Verknüpfte Dokumente», die Pfade der Kopien zeigen darauf
    // (auch verschachtelt: eine kopierte Quelle mit eigenen platzierten Seiten wird angepasst gespeichert)
    const QString linkFolder = QObject::tr("Verknüpfte Dokumente");
    const QString hostFile = canvas.editor().placedContext().file;
    QHash<QString, QString> copies; // Quelle (normalisiert) -> Kopie
    auto keyOf = [](const QString& path) { return QDir::cleanPath(QFileInfo(path).absoluteFilePath()).toLower(); };
    if (!hostFile.isEmpty())
        copies.insert(keyOf(hostFile), dir.filePath(docName));
    auto hasLinks = [](const Document& d) {
        for (const DrawObject* o : d.allObjects())
            if (const auto* p = node_cast<PlacedPageObject>(o); p && p->isExternal())
                return true;
        return false;
    };
    std::function<QString(const QString&)> copyLinked;
    // Pfade platzierter Seiten in d (gespeichert unter target, Quellen relativ zu source) auf die Kopien setzen
    auto relink = [&](Document& d, const QString& source, const QString& target) {
        QList<std::pair<NodeId, QString>> changes;
        for (const DrawObject* o : d.allObjects()) {
            const auto* p = node_cast<PlacedPageObject>(o);
            if (!p || !p->isExternal())
                continue;
            QString found;
            for (const QString& candidate : placed::candidatePaths(*p, source))
                if (QFileInfo(candidate).isFile() || copies.contains(keyOf(candidate))) {
                    found = candidate;
                    break;
                }
            if (found.isEmpty()) {
                const QString name = QFileInfo(p->absoluteFile().isEmpty() ? p->file() : p->absoluteFile()).fileName();
                if (!report.linksMissing.contains(name))
                    report.linksMissing << name;
                continue;
            }
            changes << std::pair{p->id(), copyLinked(found)};
        }
        if (changes.isEmpty())
            return;
        Transaction tx(d, QString());
        for (const auto& [id, copy] : std::as_const(changes))
            tx.modify<PlacedPageObject>(id, [&](PlacedPageObject& p) { p.setFile(placed::relativePath(copy, target), copy); });
        tx.commitWithoutUndo();
    };
    copyLinked = [&](const QString& source) -> QString {
        if (const auto it = copies.constFind(keyOf(source)); it != copies.constEnd())
            return *it;
        QDir linkDir(dir.filePath(linkFolder));
        linkDir.mkpath(QStringLiteral("."));
        const QString target = linkDir.filePath(unique(linkDir, QFileInfo(source).fileName()));
        copies.insert(keyOf(source), target);
        report.linkedDocuments << QFileInfo(target).fileName();
        std::unique_ptr<Document> d = io::load(source);
        if (d && hasLinks(*d)) {
            relink(*d, QFileInfo(source).absoluteFilePath(), target);
            QByteArray png;
            if (const QImage thumb = io::thumbnail(source); !thumb.isNull()) {
                QBuffer buffer(&png);
                buffer.open(QIODevice::WriteOnly);
                thumb.save(&buffer, "PNG");
            }
            io::save(*d, target, nullptr, png);
        } else {
            QFile::copy(source, target);
        }
        return target;
    };
    bool saved = false;
    if (hasLinks(doc)) {
        // Kopie des Dokuments mit den angepassten Pfaden; das offene Dokument bleibt unverändert
        if (std::unique_ptr<Document> copy = io::loadFromBytes(io::saveToBytes(doc))) {
            relink(*copy, hostFile, dir.filePath(docName));
            saved = io::save(*copy, dir.filePath(docName), &error);
        }
    } else {
        saved = io::save(doc, dir.filePath(docName), &error);
    }
    if (!saved) {
        report.error = error.isEmpty() ? QObject::tr("%1 lässt sich nicht schreiben.").arg(docName) : error;
        return report;
    }
    QList<int> pages;
    for (int i = 0; i < doc.pageCount(); ++i)
        pages << i;
    if (pdf && !output::exportPdf(canvas, dir.filePath(baseName + QStringLiteral(".pdf")), pages, &error)) {
        report.error = error;
        return report;
    }
    // Schriften: die benutzten Schnitte (fett/kursiv) je Familie der Texte
    QHash<QString, QSet<int>> families; // Familie -> Schnitte (Bit 1 fett, Bit 2 kursiv)
    for (const DrawObject* o : doc.allObjects())
        if (const auto* t = node_cast<TextObject>(o))
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs)
                    if (!r.format.family.isEmpty())
                        families[r.format.family].insert((r.format.bold ? 1 : 0) | (r.format.italic ? 2 : 0));
    if (!families.isEmpty()) {
        const QList<Face> faces = installedFaces();
        QDir fontDir(dir.filePath(QObject::tr("Schriften")));
        fontDir.mkpath(QStringLiteral("."));
        QStringList sorted = families.keys();
        sorted.sort(Qt::CaseInsensitive);
        for (const QString& family : std::as_const(sorted)) {
            // Zuerst die Schriften mit genau diesem Familiennamen (ID 1), erst sonst die typografische Familie (ID 16):
            // «Poppins» brachte sonst alle 16 Poppins-Schnitte mit (Video 67)
            QList<const Face*> candidates;
            for (const Face& f : faces)
                if (f.family.contains(family, Qt::CaseInsensitive))
                    candidates << &f;
            if (candidates.isEmpty())
                for (const Face& f : faces)
                    if (f.typographic.contains(family, Qt::CaseInsensitive))
                        candidates << &f;
            if (candidates.isEmpty()) {
                report.fontsMissing << family;
                continue;
            }
            // Davon nur die benutzten Schnitte; fehlt ein passender (z.B. künstlich fett), die normalen
            const QSet<int>& used = families[family];
            QStringList paths;
            for (const int wanted : {-1, 0}) {
                for (const Face* f : std::as_const(candidates)) {
                    const int style = (f->bold ? 1 : 0) | (f->italic ? 2 : 0);
                    if ((wanted < 0 ? used.contains(style) : style == 0) && !paths.contains(f->path))
                        paths << f->path;
                }
                if (!paths.isEmpty())
                    break;
            }
            if (paths.isEmpty())
                for (const Face* f : std::as_const(candidates))
                    if (!paths.contains(f->path))
                        paths << f->path;
            for (const QString& path : std::as_const(paths)) {
                const QString name = QFileInfo(path).fileName();
                if (!QFileInfo::exists(fontDir.filePath(name)))
                    QFile::copy(path, fontDir.filePath(name));
            }
            report.fontsCopied << family;
        }
    }
    // Bilder in Originalform, mit wirksamer Auflösung
    QSet<QString> keys;
    QStringList imageLines;
    QDir imageDir(dir.filePath(QObject::tr("Bilder")));
    for (const DrawObject* o : doc.allObjects()) {
        const auto* image = node_cast<ImageObject>(o);
        if (!image)
            continue;
        const QImage pixels = image->image();
        // wirksame Auflösung wie im Dialog «Auflösung mit KI erhöhen»: Grösse des ganzen Bildes auf der Seite (Drehen und
        // Beschneiden ändern sie nicht)
        const double dpi = upscale::effectiveDpi(pixels.size(), image->size(), image->transform());
        if (dpi > 0 && dpi < 200)
            report.lowResolution << QStringLiteral("%1 (%2 dpi)").arg(image->name().isEmpty() ? image->key().left(8) : image->name()).arg(qRound(dpi));
        if (keys.contains(image->key()))
            continue;
        keys.insert(image->key());
        imageDir.mkpath(QStringLiteral("."));
        const QString suffix = imagepool::suffix(image->key()).isEmpty() ? QStringLiteral("png") : imagepool::suffix(image->key());
        const QString name = unique(imageDir, QStringLiteral("%1.%2").arg(image->name().isEmpty() ? QObject::tr("Bild-%1").arg(keys.size()) : image->name(), suffix));
        QFile f(imageDir.filePath(name));
        if (f.open(QIODevice::WriteOnly))
            f.write(imagepool::encoded(image->key()));
        imageLines << QStringLiteral("  %1: %2 x %3 px, %4 dpi").arg(name).arg(pixels.width()).arg(pixels.height()).arg(qRound(dpi));
    }
    report.images = int(keys.size());
    // Bericht
    QFile info(dir.filePath(QObject::tr("Ausgabe-Info.txt")));
    if (info.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&info);
        out << QObject::tr("TANGENTA – Für Ausgabe gesammelt am %1").arg(QLocale().toString(QDateTime::currentDateTime(), QLocale::ShortFormat)) << "\n\n";
        out << QObject::tr("Dokument: %1").arg(docName) << "\n";
        out << QObject::tr("Seiten: %1").arg(doc.pageCount()) << "\n";
        for (int i = 0; i < doc.pageCount(); ++i)
            out << QStringLiteral("  %1: %2 x %3 mm\n").arg(i + 1).arg(doc.page(i).size().width(), 0, 'f', 1).arg(doc.page(i).size().height(), 0, 'f', 1);
        out << "\n" << QObject::tr("Schriften (Ordner «%1»):").arg(QObject::tr("Schriften")) << "\n";
        for (const QString& f : std::as_const(report.fontsCopied))
            out << "  " << f << "\n";
        for (const QString& f : std::as_const(report.fontsMissing))
            out << "  " << QObject::tr("%1 – keine Schriftdatei gefunden").arg(f) << "\n";
        out << "\n" << QObject::tr("Bilder (Ordner «%1»): %2").arg(QObject::tr("Bilder")).arg(report.images) << "\n";
        for (const QString& line : std::as_const(imageLines))
            out << line << "\n";
        if (!report.lowResolution.isEmpty()) {
            out << "\n" << QObject::tr("Achtung, geringe Auflösung für den Druck:") << "\n";
            for (const QString& l : std::as_const(report.lowResolution))
                out << "  " << l << "\n";
            out << QObject::tr("Abhilfe in TANGENTA: «Bitmaps › Auflösung mit KI erhöhen …» rechnet die Bilder hoch.") << "\n";
        }
        if (!report.linkedDocuments.isEmpty() || !report.linksMissing.isEmpty()) {
            out << "\n" << QObject::tr("Platzierte Seiten aus anderen Dokumenten (Ordner «%1»):").arg(linkFolder) << "\n";
            for (const QString& f : std::as_const(report.linkedDocuments))
                out << "  " << f << "\n";
            for (const QString& f : std::as_const(report.linksMissing))
                out << "  " << QObject::tr("%1 – Datei fehlt (im Dokument steht der zuletzt gesehene Stand)").arg(f) << "\n";
        }
        if (pdf)
            out << "\n" << QObject::tr("PDF: %1").arg(baseName + QStringLiteral(".pdf")) << "\n";
    }
    report.ok = true;
    return report;
}

} // namespace vek::collect
