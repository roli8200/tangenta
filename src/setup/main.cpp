// tangenta-setup.exe: Oberfläche und erhöhter Teil des eigenen Windows-Setups (ROKA 14.12.2026).
// Wird vom Stub (packaging/windows/setup-stub.cpp) aus dem Paket entpackt und gestartet:
//   tangenta-setup --package <setup.exe> --ui <ordner> [Schalter] [EIGENSCHAFT=Wert …]   Oberfläche (als Benutzer)
//   tangenta-setup --worker <pipe> --package <datei> --payload <ordner>                  erhöhter Teil
//   tangenta-setup --worker-quiet --package <datei> --payload <ordner> [Schalter] [EIGENSCHAFT=Wert …]
// Werkzeuge und Prüfung (ohne Installation):
//   tangenta-setup --ui <ordner> --dry-run [--dry-run-ms N] [--fake-installed 0.94[;legacy]] [--lang de]
//   tangenta-setup --ui <ordner> --dry-run --screenshots <ordner> [--lang de]          alle Seiten als PNG (offscreen)
//   tangenta-setup --font-table <schriftordner> <fonts-approved.json> <ziel.json>       Schriften für das Paket
// Schalter: --lang xx | /lang LCID, --passive | /passive, --modify, --repair, --uninstall
// Eigenschaften des Setups selbst (gehen nicht ans MSI): KEEPSETUP=0|1 (Setup-Kopie für «Ändern» behalten, Vorgabe 1),
// SETUPURL=https://… (Herkunft des Setups, wenn «Ändern» ohne Kopie es laden muss)

#include "BundledFontIndex.h"
#include "SetupPlan.h"
#include "SetupSystem.h"
#include "SetupTexts.h"
#include "SetupWindow.h"
#include "SetupWorker.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFontDatabase>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QStyleFactory>

#include <cstring>

using namespace vek::setup;

namespace {

QString valueAfter(const QStringList& args, std::initializer_list<const char*> names)
{
    for (qsizetype i = 0; i + 1 < args.size(); ++i)
        for (const char* n : names)
            if (args.at(i).compare(QLatin1String(n), Qt::CaseInsensitive) == 0)
                return args.at(i + 1);
    return {};
}

bool hasArg(const QStringList& args, std::initializer_list<const char*> names)
{
    for (const QString& a : args)
        for (const char* n : names)
            if (a.compare(QLatin1String(n), Qt::CaseInsensitive) == 0)
                return true;
    return false;
}

bool rawHas(int argc, char** argv, const char* name)
{
    for (int i = 1; i < argc; ++i)
        if (std::strcmp(argv[i], name) == 0)
            return true;
    return false;
}

QString languageFromLcid(const QString& value)
{
    static const QHash<int, QString> lcids = {{1031, QStringLiteral("de")}, {2055, QStringLiteral("de")}, {1033, QStringLiteral("en")},
                                              {1036, QStringLiteral("fr")}, {4108, QStringLiteral("fr")}, {1040, QStringLiteral("it")},
                                              {2064, QStringLiteral("it")}, {3082, QStringLiteral("es")}, {1034, QStringLiteral("es")},
                                              {2070, QStringLiteral("pt")}, {1046, QStringLiteral("pt")}, {2052, QStringLiteral("zh")},
                                              {4100, QStringLiteral("zh")}};
    bool numeric = false;
    const int lcid = value.toInt(&numeric);
    return numeric ? lcids.value(lcid) : value.left(2).toLower();
}

// Schnitte mit Gruppe und Kategorie für tools\package-windows.ps1 (gleiche Gruppierung wie im Programm)
int writeFontTable(const QStringList& args)
{
    const qsizetype i = args.indexOf(QStringLiteral("--font-table"));
    if (i < 0 || i + 3 >= args.size())
        return 2;
    const QString folder = args.at(i + 1), approved = args.at(i + 2), target = args.at(i + 3);
    QJsonArray out;
    const QStringList recommended = vek::bundledfonts::recommended();
    for (const auto& family : vek::bundledfonts::families(folder, approved)) {
        for (const auto& face : family.faces) {
            out << QJsonObject{{QStringLiteral("group"), family.name},
                               {QStringLiteral("category"), family.category},
                               {QStringLiteral("license"), family.license},
                               {QStringLiteral("recommended"), recommended.contains(family.name, Qt::CaseInsensitive)},
                               {QStringLiteral("family"), face.family},
                               {QStringLiteral("style"), face.style},
                               {QStringLiteral("fullname"), face.fullName},
                               {QStringLiteral("kind"), face.kind},
                               {QStringLiteral("file"), face.file},
                               {QStringLiteral("bytes"), double(face.bytes)}};
        }
    }
    QFile file(target);
    if (!file.open(QIODevice::WriteOnly))
        return 1;
    file.write(QJsonDocument(out).toJson(QJsonDocument::Indented));
    return 0;
}

} // namespace

int main(int argc, char* argv[])
{
    if (rawHas(argc, argv, "--font-table")) {
        QCoreApplication app(argc, argv);
        return writeFontTable(QCoreApplication::arguments());
    }
    if (rawHas(argc, argv, "--worker") || rawHas(argc, argv, "--worker-quiet")) {
        QCoreApplication app(argc, argv);
        const QStringList args = QCoreApplication::arguments();
        Worker worker(valueAfter(args, {"--payload"}), valueAfter(args, {"--package"}));
        if (hasArg(args, {"--worker-quiet"}))
            return worker.runQuiet(args);
        return worker.runWithPipe(valueAfter(args, {"--worker"}));
    }

    QApplication app(argc, argv);
    const QStringList args = QApplication::arguments();
    QString lang = languageFromLcid(valueAfter(args, {"--lang", "/lang"}));
    const bool explicitLanguage = !lang.isEmpty() && languages().contains(lang);
    if (!explicitLanguage)
        lang = pickLanguage(sys::uiLanguages());
    setLanguage(lang);
    SetupWindow::applyAppearance(lang);
    QApplication::setWindowIcon(QIcon(QStringLiteral(":/setup/logo@2x.png")));

    const bool dryRun = hasArg(args, {"--dry-run"});
    QString ui = valueAfter(args, {"--ui"});
    if (ui.isEmpty())
        ui = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("ui"));
    QString error;
    const Manifest manifest = Manifest::load(QDir(ui).filePath(QStringLiteral("setup-manifest.json")), &error);
    if (manifest.version.isEmpty()) {
        if (!hasArg(args, {"--screenshots"}))
            QMessageBox::critical(nullptr, QStringLiteral("TANGENTA"), text("error.package").arg(error));
        return 1603;
    }
    if (dryRun) {
        const QString fake = valueAfter(args, {"--fake-installed"});
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", fake.toUtf8());
    }
    SetupPlan plan(manifest);
    // Vorlagen der typischen Installation: Sprache von Windows (bzw. die gewählte Setup-Sprache), sonst en, dann de
    plan.setUiLanguage(SetupPlan::typicalTemplateLanguage(explicitLanguage ? QStringList{lang} : sys::uiLanguages(), manifest.templateLanguages()));
    plan.setInstalled(sys::detect(manifest));
    plan.applyInteractiveDefaults();
    bool properties = false;
    for (const QString& a : args)
        properties = properties || (a.contains(QLatin1Char('=')) && !a.startsWith(QLatin1Char('-')) && !a.startsWith(QLatin1Char('/')));
    if (properties)
        plan.applyCommandLine(args);

    SetupWindow::Options options;
    options.uiFolder = ui;
    options.package = dryRun ? QString() : valueAfter(args, {"--package"});
    options.dryRun = dryRun || options.package.isEmpty();
    options.dryRunMs = valueAfter(args, {"--dry-run-ms"}).isEmpty() ? 9000 : valueAfter(args, {"--dry-run-ms"}).toInt();
    options.passive = hasArg(args, {"--passive", "/passive"});
    if (hasArg(args, {"--uninstall", "/uninstall"}))
        options.preselect = QStringLiteral("uninstall");
    else if (hasArg(args, {"--repair", "/repair"}))
        options.preselect = QStringLiteral("repair");
    else if (hasArg(args, {"--modify", "/modify"}))
        options.preselect = QStringLiteral("modify");

    SetupWindow window(plan, options);
    const QString shots = valueAfter(args, {"--screenshots"});
    if (!shots.isEmpty()) {
        window.show();
        const QStringList files = window.saveScreenshots(shots, lang + QLatin1Char('-'));
        return files.isEmpty() ? 1 : 0;
    }
    window.show();
    app.exec();
    return window.result().code;
}
