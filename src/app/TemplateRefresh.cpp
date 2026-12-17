#include "TemplateRefresh.h"
#include "ResourcePacks.h"

#include "BundledFonts.h"
#include "Canvas.h"
#include "DocumentIO.h"
#include "Editor.h"
#include "FontMatch.h"
#include "ImageShrink.h"
#include "Page.h"
#include "PrintCheck.h"
#include "QrBill.h"
#include "TableObject.h"
#include "TemplateFields.h"
#include "TemplateLibrary.h"
#include "TextObject.h"
#include "Transaction.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QJsonArray>
#include <QJsonDocument>
#include <QScopeGuard>
#include <QSet>
#include <QTranslator>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>

namespace vek::templaterefresh {

namespace {

// Seitenbilder: längere Seite in Pixel
constexpr int kPageSide = 800;
// Vorschaubild in der Datei (wie beim Speichern als Vorlage)
constexpr int kThumbnailSide = 480;
// Ab diesem Verhältnis zur Referenz gilt ein Text als deutlich breiter bzw. höher
constexpr double kNotable = 1.10;

void message(const QString& text)
{
    std::fprintf(stderr, "%s\n", text.toLocal8Bit().constData());
    std::fflush(stderr);
}

QString shortText(const QString& text)
{
    QString t = text.simplified();
    t.remove(QChar(TextObject::kPageNumberField)).remove(QChar(TextObject::kPageCountField));
    return t.size() > 60 ? t.left(59) + QChar(0x2026) : t;
}

QJsonArray rectJson(const QRectF& r)
{
    auto mm = [](double v) { return std::round(v * 100.0) / 100.0; };
    return {mm(r.x()), mm(r.y()), mm(r.width()), mm(r.height())};
}

double ratio(double value, double reference)
{
    return reference > 0.05 ? std::round(value / reference * 1000.0) / 1000.0 : 1.0;
}

// Alle Zeichenobjekte einer Seite (auch in Gruppen und SuperClip-Inhalten), ohne ausgeblendete Ebenen
void forEachObject(const Node& node, const std::function<void(const DrawObject&)>& fn)
{
    for (int i = 0; i < node.childCount(); ++i) {
        const Node* child = node.child(i);
        if (const auto* layer = node_cast<Layer>(child); layer && !layer->visible())
            continue;
        if (const auto* o = node_cast<DrawObject>(child))
            fn(*o);
        forEachObject(*child, fn);
    }
}

// Seiten mit Nummer (1-basiert), die Masterseite als 0
QList<std::pair<int, const Page*>> pages(const Document& doc)
{
    QList<std::pair<int, const Page*>> out{{0, &doc.masterPage()}};
    for (int i = 0; i < doc.pageCount(); ++i)
        out.append({i + 1, &doc.page(i)});
    return out;
}

QJsonObject objectJson(int page, const DrawObject& o, const QString& text)
{
    QJsonObject e;
    e[QStringLiteral("page")] = page;
    e[QStringLiteral("id")] = QString::number(o.id());
    e[QStringLiteral("name")] = o.name();
    e[QStringLiteral("text")] = shortText(text);
    return e;
}

QString tableText(const TableObject& table, int row, int column)
{
    return table.displayText(row, column);
}

QString cellName(int row, int column)
{
    QString letters;
    for (int c = column + 1; c > 0; c = (c - 1) / 26)
        letters.prepend(QChar(u'A' + (c - 1) % 26));
    return letters + QString::number(row + 1);
}

// Schriften des Benutzers (Windows: ohne Administratorrechte installiert) kennt die Schriftdatenbank ohne Fenster nicht
void loadUserFonts()
{
#ifdef Q_OS_WIN
    static bool done = false;
    if (done)
        return;
    done = true;
    const QString dir = qEnvironmentVariable("LOCALAPPDATA") + QStringLiteral("/Microsoft/Windows/Fonts");
    QDirIterator it(dir, {QStringLiteral("*.ttf"), QStringLiteral("*.otf"), QStringLiteral("*.ttc")}, QDir::Files);
    int count = 0;
    while (it.hasNext())
        count += QFontDatabase::addApplicationFont(it.next()) >= 0 ? 1 : 0;
    if (count > 0)
        fontmatch::familiesChanged();
#endif
}

struct Arguments {
    QStringList files;
    QString pages, report, compare, fonts;
    bool save = true;
    QString error;
};

Arguments parse(const QStringList& args)
{
    Arguments a;
    const int start = int(args.indexOf(QStringLiteral("--template-refresh")));
    for (int i = start + 1; i < args.size(); ++i) {
        const QString& arg = args.at(i);
        auto value = [&](QString& target) {
            if (i + 1 >= args.size() || args.at(i + 1).startsWith(QLatin1String("--")))
                a.error = QStringLiteral("%1 braucht einen Wert").arg(arg);
            else
                target = args.at(++i);
        };
        if (arg == QLatin1String("--pages"))
            value(a.pages);
        else if (arg == QLatin1String("--report"))
            value(a.report);
        else if (arg == QLatin1String("--compare"))
            value(a.compare);
        else if (arg == QLatin1String("--fonts"))
            value(a.fonts);
        else if (arg == QLatin1String("--no-save"))
            a.save = false;
        else if (arg.startsWith(QLatin1String("--")))
            a.error = QStringLiteral("Unbekannte Angabe %1").arg(arg);
        else
            a.files << arg;
    }
    if (a.error.isEmpty() && a.files.isEmpty())
        a.error = QStringLiteral("Keine Datei angegeben");
    return a;
}

// Kopie mit gefüllten Datumsfeldern, wie sie der Benutzer nach dem Öffnen der Vorlage sieht
std::unique_ptr<Document> shownCopy(const Document& doc)
{
    std::unique_ptr<Document> copy = io::loadFromBytes(io::saveToBytes(doc));
    if (copy)
        templatefields::fillDocument(*copy, QDateTime::currentDateTime());
    return copy;
}

} // namespace

void prepareEnvironment()
{
    // Nie ein Fenster: auch wenn der Aufrufer die Plattform nicht setzt
    qputenv("QT_QPA_PLATFORM", "offscreen");
#ifdef Q_OS_WIN
    // Ohne Fenster liest Qt die Schriften aus diesem Ordner (sonst nur die eigenen)
    if (qEnvironmentVariableIsEmpty("QT_QPA_FONTDIR")) {
        const QString windows = qEnvironmentVariable("WINDIR", QStringLiteral("C:/Windows"));
        qputenv("QT_QPA_FONTDIR", QDir::fromNativeSeparators(windows + QStringLiteral("/Fonts")).toLocal8Bit());
    }
#endif
}

bool loadTranslation(QTranslator& translator, const QString& language)
{
    const QString code = language.section(QLatin1Char('-'), 0, 0).toLower();
    if (code.isEmpty() || code == QLatin1String("de"))
        return false;
    resourcepacks::ensureLanguage(code);
    return translator.load(QStringLiteral(":/i18n/tangenta_") + code);
}

QStringList missingFonts(const Document& doc)
{
    QSet<QString> used;
    for (const DrawObject* o : doc.allObjects()) {
        if (const auto* t = node_cast<TextObject>(o)) {
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs)
                    if (!r.text.isEmpty())
                        used.insert(r.format.family);
        } else if (const auto* table = node_cast<TableObject>(o))
            used.insert(table->textFormat().family);
    }
    QSet<QString> known;
    for (const QString& f : QFontDatabase::families())
        known.insert(f.toLower());
    QStringList out;
    // «Montserrat SemiBold» setzt TANGENTA mit «Montserrat» in der Stärke 600: nur fehlend, wenn auch die Familie fehlt
    for (const QString& family : std::as_const(used))
        if (!family.isEmpty() && !known.contains(family.toLower()) && !known.contains(TextObject::resolvedFamily(family).toLower()))
            out << family;
    out.sort(Qt::CaseInsensitive);
    return out;
}

QJsonArray keepAnchors(Document& doc, const Document& reference)
{
    // Wie Transaction::modify beim Tippen: Grafiktext, dessen erster Absatz zentriert bzw. rechtsbündig ist, behält
    // Mitte bzw. rechte Kante. Nur Texte, die noch genau wie in der Referenz liegen (sonst schon nachgeführt)
    QList<std::pair<NodeId, QTransform>> moves;
    QJsonArray out;
    for (const DrawObject* o : doc.allObjects()) {
        const auto* t = node_cast<TextObject>(o);
        const auto* r = reference.findAs<TextObject>(o->id());
        if (!t || !r || t->kind() != TextObject::Kind::Artistic || t->onPath() || t->hasEnvelope() || t->paragraphs().isEmpty()
            || r->kind() != TextObject::Kind::Artistic || t->transform() != r->transform())
            continue;
        const double k = TextObject::anchorFactor(t->paragraphs().first().align);
        if (k == 0.0)
            continue;
        const QRectF before = r->frameRect(), after = t->frameRect();
        const double dx = (before.left() + k * before.width()) - (after.left() + k * after.width());
        if (std::abs(dx) < 0.01)
            continue;
        moves.append({o->id(), QTransform::fromTranslate(dx, 0) * t->transform()});
        out << QJsonObject{{QStringLiteral("id"), QString::number(o->id())}, {QStringLiteral("name"), o->name()},
                           {QStringLiteral("dx"), std::round(dx * 100.0) / 100.0}};
    }
    if (moves.isEmpty())
        return out;
    Transaction tx(doc, QStringLiteral("Anker"));
    for (const auto& [id, transform] : std::as_const(moves))
        tx.modify<TextObject>(id, [&transform](TextObject& t) { t.setTransform(transform); });
    tx.commitWithoutUndo();
    return out;
}

QJsonObject check(const Document& doc, const Document* reference)
{
    QJsonArray overflow, outside, compare;
    const double bleed = doc.masterPage().options().value(QStringLiteral("doc/page/bleed")).toDouble();
    const QSizeF firstSize = doc.pageCount() > 0 ? doc.page(0).size() : QSizeF();
    for (const auto& [number, page] : pages(doc)) {
        const QSizeF size = number == 0 ? firstSize : page->size();
        const QRectF trim(QPointF(0, 0), size);
        const QRectF withBleed = trim.adjusted(-bleed, -bleed, bleed, bleed);
        forEachObject(*page, [&, number = number](const DrawObject& o) {
            if (const auto* table = node_cast<TableObject>(&o)) {
                for (const auto& [row, column] : table->overflowingCells()) {
                    QJsonObject e = objectJson(number, o, tableText(*table, row, column));
                    e[QStringLiteral("cell")] = cellName(row, column);
                    overflow << e;
                }
                return;
            }
            const auto* text = node_cast<TextObject>(&o);
            if (!text || text->isEmpty())
                return;
            // Überlauf: einmal je Kette (alle Rahmen melden ihn)
            if (text->overflows() && !text->isFollower())
                overflow << objectJson(number, o, text->plainText());
            const QRectF ink = text->path().boundingRect();
            if (!ink.isEmpty() && !trim.adjusted(-0.2, -0.2, 0.2, 0.2).contains(ink)) {
                const bool beyondBleed = !withBleed.adjusted(-0.2, -0.2, 0.2, 0.2).contains(ink);
                bool inReference = false;
                if (reference)
                    if (const auto* r = reference->findAs<TextObject>(o.id()))
                        inReference = !trim.adjusted(-0.2, -0.2, 0.2, 0.2).contains(r->path().boundingRect());
                // Im Anschnitt ist nur auffällig, was die Referenz nicht schon so hatte
                if (beyondBleed || (reference && !inReference)) {
                    QJsonObject e = objectJson(number, o, text->plainText());
                    e[QStringLiteral("bounds")] = rectJson(ink);
                    e[QStringLiteral("beyondBleed")] = beyondBleed;
                    if (reference)
                        e[QStringLiteral("inReference")] = inReference;
                    outside << e;
                }
            }
            if (!reference)
                return;
            const auto* r = reference->findAs<TextObject>(o.id());
            if (!r)
                return;
            const QRectF refInk = r->path().boundingRect();
            QJsonObject e = objectJson(number, o, text->plainText());
            const double w = ratio(ink.width(), refInk.width()), h = ratio(ink.height(), refInk.height());
            e[QStringLiteral("reference")] = shortText(r->plainText());
            e[QStringLiteral("width")] = w;
            e[QStringLiteral("height")] = h;
            e[QStringLiteral("kind")] = text->kind() == TextObject::Kind::Paragraph ? QStringLiteral("paragraph") : QStringLiteral("artistic");
            if (text->kind() == TextObject::Kind::Paragraph && text->frameSize().height() > 0) {
                // Wie voll ist der Rahmen? (unterster Glyphenrand / Rahmenhöhe)
                const double used = text->localPath().boundingRect().bottom() / text->frameSize().height();
                e[QStringLiteral("fill")] = std::round(used * 100.0) / 100.0;
            }
            // Grafiktext: die Breite zählt; Mengentext: die Höhe (der Rahmen ist fest)
            const bool notable = text->kind() == TextObject::Kind::Artistic ? w > kNotable : h > kNotable;
            e[QStringLiteral("notable")] = notable;
            compare << e;
        });
    }
    // Auffälligste zuerst
    QList<QJsonValue> sorted(compare.begin(), compare.end());
    std::stable_sort(sorted.begin(), sorted.end(), [](const QJsonValue& a, const QJsonValue& b) {
        const QJsonObject x = a.toObject(), y = b.toObject();
        if (x.value(QStringLiteral("notable")).toBool() != y.value(QStringLiteral("notable")).toBool())
            return x.value(QStringLiteral("notable")).toBool();
        return std::max(x.value(QStringLiteral("width")).toDouble(), x.value(QStringLiteral("height")).toDouble())
               > std::max(y.value(QStringLiteral("width")).toDouble(), y.value(QStringLiteral("height")).toDouble());
    });
    QJsonObject out;
    out[QStringLiteral("overflow")] = overflow;
    out[QStringLiteral("outside")] = outside;
    if (reference) {
        QJsonArray list;
        int notable = 0;
        for (const QJsonValue& v : std::as_const(sorted)) {
            list << v;
            notable += v.toObject().value(QStringLiteral("notable")).toBool() ? 1 : 0;
        }
        out[QStringLiteral("compare")] = list;
        out[QStringLiteral("notable")] = notable;
    }
    return out;
}

int run(const QStringList& args)
{
    const Arguments a = parse(args);
    if (!a.error.isEmpty()) {
        message(QStringLiteral("--template-refresh: %1").arg(a.error));
        message(QStringLiteral("Aufruf: tangenta --template-refresh <datei.vte> [weitere] [--pages <ordner>] [--report <bericht.json>] "
                               "[--compare <referenz.vte>] [--fonts <ordner>] [--no-save]"));
        return 2;
    }
    // Mitgelieferte Schriften: io::load lädt die fehlenden Familien eines Dokuments aus diesem Ordner
    if (!a.fonts.isEmpty()) {
        if (!QFileInfo::exists(QDir(a.fonts).filePath(QStringLiteral("fonts-index.json")))) {
            message(QStringLiteral("--fonts: %1 enthält keine fonts-index.json").arg(a.fonts));
            return 2;
        }
        qputenv("TANGENTA_FONTS_DIR", QDir::cleanPath(a.fonts).toUtf8());
    }
    if (!a.pages.isEmpty() && !QDir().mkpath(a.pages)) {
        message(QStringLiteral("--pages: Ordner %1 lässt sich nicht anlegen").arg(a.pages));
        return 2;
    }
    // Ohne Benutzerdaten rechnen, auch wenn der Aufrufer (Tests im selben Prozess) Angaben gesetzt hat
    const qrbill::Creditor creditor = qrbill::optionsCreditor();
    const bool available = qrbill::optionsAvailable();
    qrbill::setOptionsCreditor({});
    qrbill::setOptionsAvailable(false);
    const auto restore = qScopeGuard([creditor, available] {
        qrbill::setOptionsCreditor(creditor);
        qrbill::setOptionsAvailable(available);
    });
    int exitCode = 0;
    std::unique_ptr<Document> reference, referenceShown;
    if (!a.compare.isEmpty()) {
        QString error;
        reference = io::load(a.compare, &error);
        if (!reference) {
            message(QStringLiteral("Referenz %1: %2").arg(a.compare, error));
            return 1;
        }
        referenceShown = shownCopy(*reference);
    }
    QJsonArray files;
    for (const QString& path : a.files) {
        QJsonObject entry;
        entry[QStringLiteral("file")] = QDir::fromNativeSeparators(path);
        QString error;
        std::unique_ptr<Document> doc = io::load(path, &error);
        if (!doc) {
            entry[QStringLiteral("error")] = error;
            entry[QStringLiteral("ok")] = false;
            files << entry;
            message(QStringLiteral("%1: %2").arg(path, error));
            exitCode = 1;
            continue;
        }
        entry[QStringLiteral("title")] = doc->templateTitle();
        entry[QStringLiteral("language")] = doc->templateLanguage();
        // Texte, die TANGENTA selbst setzt (z. B. Muster der QR-Rechnung), in der Sprache der Vorlage; die Kopie zum
        // Rechnen entsteht erst danach und zeichnet damit neu. Der Übersetzer gilt nur für diese Datei.
        QTranslator translator;
        if (loadTranslation(translator, doc->templateLanguage()))
            QCoreApplication::installTranslator(&translator);
        entry[QStringLiteral("pages")] = doc->pageCount();
        QStringList missing = missingFonts(*doc);
        if (!missing.isEmpty()) {
            loadUserFonts();
            missing = missingFonts(*doc);
        }
        entry[QStringLiteral("missingFonts")] = QJsonArray::fromStringList(missing);
        for (const QString& family : std::as_const(missing))
            message(QStringLiteral("%1: Schrift fehlt: %2").arg(QFileInfo(path).fileName(), family));

        // Zentrierter bzw. rechtsbündiger Grafiktext steht wieder an Mitte bzw. rechter Kante der Referenz
        if (reference)
            entry[QStringLiteral("anchored")] = keepAnchors(*doc, *reference);
        std::unique_ptr<Document> shown = shownCopy(*doc);
        if (!shown) {
            entry[QStringLiteral("error")] = QStringLiteral("Kopie zum Rechnen fehlgeschlagen");
            entry[QStringLiteral("ok")] = false;
            files << entry;
            exitCode = 1;
            continue;
        }
        Editor editor;
        editor.setDocument(std::move(shown), path);
        Canvas canvas(editor);
        const QJsonObject report = check(editor.document(), referenceShown.get());
        for (auto it = report.begin(); it != report.end(); ++it)
            entry[it.key()] = it.value();
        if (!a.pages.isEmpty()) {
            QJsonArray written;
            const QString base = QFileInfo(path).completeBaseName();
            for (int i = 0; i < editor.document().pageCount(); ++i) {
                const QString file = QDir(a.pages).filePath(QStringLiteral("%1-s%2.png").arg(base).arg(i + 1));
                QFile out(file);
                if (out.open(QIODevice::WriteOnly) && out.write(templates::renderThumbnail(canvas, i, kPageSide)) > 0)
                    written << QDir::fromNativeSeparators(file);
                else
                    message(QStringLiteral("%1: %2").arg(file, out.errorString()));
            }
            entry[QStringLiteral("pageImages")] = written;
        }
        bool ok = true;
        if (a.save) {
            const QByteArray thumbnail = templates::renderThumbnail(canvas, 0, kThumbnailSide);
            if (!io::save(*doc, path, &error, thumbnail)) {
                entry[QStringLiteral("error")] = error;
                message(QStringLiteral("%1: %2").arg(path, error));
                exitCode = 1;
                ok = false;
            }
        }
        entry[QStringLiteral("saved")] = a.save && ok;
        entry[QStringLiteral("ok")] = ok;
        files << entry;
    }
    QJsonObject result;
    result[QStringLiteral("files")] = files;
    if (!a.compare.isEmpty())
        result[QStringLiteral("reference")] = QDir::fromNativeSeparators(a.compare);
    const QByteArray json = QJsonDocument(result).toJson(QJsonDocument::Indented);
    if (a.report.isEmpty()) {
        std::fwrite(json.constData(), 1, size_t(json.size()), stdout);
        std::fflush(stdout);
    } else {
        QFile out(a.report);
        if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate) || out.write(json) != json.size()) {
            message(QStringLiteral("--report: %1").arg(out.errorString()));
            return 1;
        }
    }
    return exitCode;
}

namespace {

// Druckprüfung: Bilder unter der Druckauflösung (wie «Bild unter 300 dpi» im Dialog)
int lowResolutionCount(const Canvas& canvas)
{
    printcheck::Settings settings;
    settings.ci = false;
    settings.preflight = false;
    const QList<printcheck::Finding> findings = printcheck::run(canvas, settings);
    return int(std::count_if(findings.begin(), findings.end(),
                             [](const printcheck::Finding& f) { return f.kind == printcheck::Kind::LowResolution; }));
}

// Seitenbilder einer Kopie (Datumsfelder gefüllt wie beim Öffnen) und die Druckprüfung dazu; -1 bei Fehler
int checkCopy(const Document& doc, const QString& path, const QString& pagesDir, const QString& suffix, QJsonArray& written)
{
    std::unique_ptr<Document> shown = shownCopy(doc);
    if (!shown)
        return -1;
    Editor editor;
    editor.setDocument(std::move(shown), path);
    Canvas canvas(editor);
    if (!pagesDir.isEmpty()) {
        const QString base = QFileInfo(path).completeBaseName();
        for (int i = 0; i < editor.document().pageCount(); ++i) {
            const QString file = QDir(pagesDir).filePath(QStringLiteral("%1-s%2-%3.png").arg(base).arg(i + 1).arg(suffix));
            QFile out(file);
            if (out.open(QIODevice::WriteOnly) && out.write(templates::renderThumbnail(canvas, i, kPageSide)) > 0)
                written << QDir::fromNativeSeparators(file);
        }
    }
    return lowResolutionCount(canvas);
}

} // namespace

int runShrinkImages(const QStringList& args)
{
    QStringList inputs;
    QString report, pagesDir;
    imageshrink::Settings settings;
    bool save = true;
    QString error;
    const int start = int(args.indexOf(QStringLiteral("--template-shrink-images")));
    for (int i = start + 1; i < args.size() && error.isEmpty(); ++i) {
        const QString& arg = args.at(i);
        const bool hasValue = i + 1 < args.size() && !args.at(i + 1).startsWith(QLatin1String("--"));
        if (arg == QLatin1String("--dpi") && hasValue) {
            bool ok = false;
            settings.dpi = args.at(++i).toDouble(&ok);
            if (!ok || settings.dpi < 72.0 || settings.dpi > 2400.0)
                error = QStringLiteral("--dpi braucht eine Zahl zwischen 72 und 2400");
        } else if (arg == QLatin1String("--report") && hasValue)
            report = args.at(++i);
        else if (arg == QLatin1String("--pages") && hasValue)
            pagesDir = args.at(++i);
        else if (arg == QLatin1String("--no-save"))
            save = false;
        else if (arg.startsWith(QLatin1String("--")))
            error = QStringLiteral("Unbekannte oder unvollständige Angabe %1").arg(arg);
        else
            inputs << arg;
    }
    QStringList files;
    for (const QString& input : std::as_const(inputs)) {
        if (QFileInfo(input).isDir()) {
            QStringList found;
            QDirIterator it(input, {QStringLiteral("*.vte")}, QDir::Files, QDirIterator::Subdirectories);
            while (it.hasNext())
                found << it.next();
            found.sort();
            files << found;
        } else
            files << input;
    }
    if (error.isEmpty() && files.isEmpty())
        error = QStringLiteral("Keine Vorlage angegeben");
    if (!error.isEmpty()) {
        message(QStringLiteral("--template-shrink-images: %1").arg(error));
        message(QStringLiteral("Aufruf: tangenta --template-shrink-images <ordner|datei.vte> [weitere] [--dpi 300] "
                               "[--report <bericht.json>] [--pages <ordner>] [--no-save]"));
        return 2;
    }
    if (!pagesDir.isEmpty() && !QDir().mkpath(pagesDir)) {
        message(QStringLiteral("--pages: Ordner %1 lässt sich nicht anlegen").arg(pagesDir));
        return 2;
    }
    // Wie run: ohne Benutzerdaten rechnen
    const qrbill::Creditor creditor = qrbill::optionsCreditor();
    const bool available = qrbill::optionsAvailable();
    qrbill::setOptionsCreditor({});
    qrbill::setOptionsAvailable(false);
    const auto restore = qScopeGuard([creditor, available] {
        qrbill::setOptionsCreditor(creditor);
        qrbill::setOptionsAvailable(available);
    });

    int exitCode = 0;
    qint64 totalBefore = 0, totalAfter = 0;
    int lowBeforeTotal = 0, lowAfterTotal = 0;
    QHash<QString, QString> unique; // Bild im Pool -> Ergebnis (dieselben Fotos in allen Sprachen)
    QJsonArray entries;
    for (const QString& path : std::as_const(files)) {
        QJsonObject entry;
        entry[QStringLiteral("file")] = QDir::fromNativeSeparators(path);
        const qint64 before = QFileInfo(path).size();
        std::unique_ptr<Document> doc = io::load(path, &error);
        if (!doc) {
            entry[QStringLiteral("error")] = error;
            entries << entry;
            message(QStringLiteral("%1: %2").arg(path, error));
            exitCode = 1;
            continue;
        }
        QTranslator translator;
        if (loadTranslation(translator, doc->templateLanguage()))
            QCoreApplication::installTranslator(&translator);
        if (!missingFonts(*doc).isEmpty())
            loadUserFonts(); // Seitenbilder wie bei --template-refresh
        QJsonArray pageImages;
        const int lowBefore =checkCopy(*doc, path, pagesDir, QStringLiteral("vor"), pageImages);
        const QList<imageshrink::Entry> result = imageshrink::shrink(*doc, settings);
        QJsonArray images;
        bool changed = false;
        for (const imageshrink::Entry& e : result) {
            changed = changed || !e.newKey.isEmpty();
            unique.insert(e.oldKey, e.action);
            QJsonObject i;
            i[QStringLiteral("key")] = e.oldKey.left(12);
            i[QStringLiteral("action")] = e.action;
            i[QStringLiteral("uses")] = e.uses;
            i[QStringLiteral("dpi")] = std::round(e.dpi);
            i[QStringLiteral("pixels")] = QStringLiteral("%1x%2").arg(e.oldPixels.width()).arg(e.oldPixels.height());
            i[QStringLiteral("format")] = e.oldFormat;
            i[QStringLiteral("bytes")] = double(e.oldBytes);
            if (!e.newKey.isEmpty()) {
                i[QStringLiteral("newDpi")] = std::round(e.newDpi);
                i[QStringLiteral("newPixels")] = QStringLiteral("%1x%2").arg(e.newPixels.width()).arg(e.newPixels.height());
                i[QStringLiteral("newFormat")] = e.newFormat;
                i[QStringLiteral("newBytes")] = double(e.newBytes);
            }
            images << i;
        }
        const int lowAfter = checkCopy(*doc, path, pagesDir, QStringLiteral("nach"), pageImages);
        entry[QStringLiteral("images")] = images;
        entry[QStringLiteral("lowBefore")] = lowBefore;
        entry[QStringLiteral("lowAfter")] = lowAfter;
        if (!pageImages.isEmpty())
            entry[QStringLiteral("pageImages")] = pageImages;
        lowBeforeTotal += std::max(0, lowBefore);
        lowAfterTotal += std::max(0, lowAfter);
        if (lowAfter > lowBefore)
            message(QStringLiteral("%1: Druckprüfung meldet nachher mehr Bilder unter %2 dpi (%3 statt %4)")
                        .arg(path).arg(settings.dpi).arg(lowAfter).arg(lowBefore));
        // Vorschaubild und Manifest bleiben; gespeichert wird nur, wenn sich ein Bild geändert hat
        if (save && changed && !io::save(*doc, path, &error, io::thumbnailPng(path))) {
            entry[QStringLiteral("error")] = error;
            message(QStringLiteral("%1: %2").arg(path, error));
            exitCode = 1;
        }
        const qint64 after = QFileInfo(path).size();
        entry[QStringLiteral("bytesBefore")] = double(before);
        entry[QStringLiteral("bytesAfter")] = double(after);
        totalBefore += before;
        totalAfter += after;
        entries << entry;
    }
    QHash<QString, int> actions;
    for (const QString& action : std::as_const(unique))
        ++actions[action];
    QJsonObject summary;
    for (auto it = actions.cbegin(); it != actions.cend(); ++it)
        summary[it.key()] = it.value();
    QJsonObject result;
    result[QStringLiteral("files")] = entries;
    result[QStringLiteral("dpi")] = settings.dpi;
    result[QStringLiteral("bytesBefore")] = double(totalBefore);
    result[QStringLiteral("bytesAfter")] = double(totalAfter);
    result[QStringLiteral("lowBefore")] = lowBeforeTotal;
    result[QStringLiteral("lowAfter")] = lowAfterTotal;
    result[QStringLiteral("uniqueImages")] = summary;
    QStringList parts;
    for (auto it = actions.cbegin(); it != actions.cend(); ++it)
        parts << QStringLiteral("%1 %2").arg(it.key()).arg(it.value());
    parts.sort();
    message(QStringLiteral("%1 Vorlagen: %2 MB -> %3 MB; Bilder: %4; unter %5 dpi vorher %6, nachher %7")
                .arg(files.size())
                .arg(totalBefore / 1e6, 0, 'f', 1)
                .arg(totalAfter / 1e6, 0, 'f', 1)
                .arg(parts.join(QStringLiteral(", ")))
                .arg(settings.dpi)
                .arg(lowBeforeTotal)
                .arg(lowAfterTotal));
    const QByteArray json = QJsonDocument(result).toJson(QJsonDocument::Indented);
    if (report.isEmpty()) {
        std::fwrite(json.constData(), 1, size_t(json.size()), stdout);
        std::fflush(stdout);
    } else {
        QFile out(report);
        if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate) || out.write(json) != json.size()) {
            message(QStringLiteral("--report: %1").arg(out.errorString()));
            return 1;
        }
    }
    return exitCode;
}

} // namespace vek::templaterefresh
