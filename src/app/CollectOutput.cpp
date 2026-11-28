#include "CollectOutput.h"

#include "Canvas.h"
#include "DocumentIO.h"
#include "Editor.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Output.h"
#include "TextObject.h"

#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QSet>
#include <QStringDecoder>
#include <QTextStream>
#include <QtEndian>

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

// Namen (ID 1 Familie, 16 typografische Familie) eines sfnt ab offset
void namesAt(const QByteArray& d, quint32 offset, QStringList& out)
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
            if (nameId != 1 && nameId != 16)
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
    if (!io::save(doc, dir.filePath(baseName + QStringLiteral(".tng")), &error)) {
        report.error = error;
        return report;
    }
    QList<int> pages;
    for (int i = 0; i < doc.pageCount(); ++i)
        pages << i;
    if (pdf && !output::exportPdf(canvas, dir.filePath(baseName + QStringLiteral(".pdf")), pages, &error)) {
        report.error = error;
        return report;
    }
    // Schriften: alle Familien der Texte
    QSet<QString> families;
    for (const DrawObject* o : doc.allObjects())
        if (const auto* t = node_cast<TextObject>(o))
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs)
                    if (!r.format.family.isEmpty())
                        families.insert(r.format.family);
    if (!families.isEmpty()) {
        const QHash<QString, QStringList> files = installedFontFiles();
        QDir fontDir(dir.filePath(QObject::tr("Schriften")));
        fontDir.mkpath(QStringLiteral("."));
        QStringList sorted(families.begin(), families.end());
        sorted.sort(Qt::CaseInsensitive);
        for (const QString& family : std::as_const(sorted)) {
            const QStringList paths = files.value(family.toLower());
            if (paths.isEmpty()) {
                report.fontsMissing << family;
                continue;
            }
            for (const QString& path : paths) {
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
        const double widthMm = image->boundingRect().width();
        const double dpi = widthMm > 0 ? pixels.width() / (widthMm / 25.4) : 0.0;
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
        out << QObject::tr("Dokument: %1").arg(baseName + QStringLiteral(".tng")) << "\n";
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
        }
        if (pdf)
            out << "\n" << QObject::tr("PDF: %1").arg(baseName + QStringLiteral(".pdf")) << "\n";
    }
    report.ok = true;
    return report;
}

} // namespace vek::collect
