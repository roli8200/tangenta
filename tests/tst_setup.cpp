// Tests des eigenen Windows-Setups (src/setup, packaging/windows/setup-payload.h): Auswahl → MSI-Eigenschaften und
// FONTS, Platzbedarf, Manifest, Befehlszeile, Paketformat, Texte, Seiten im Probelauf (offscreen, ohne Installation).
// Bildschirmfotos aller Seiten (de, en, zh) mit VEK_SCREENSHOT_DIR=<ordner>.

#include "BundledFontIndex.h"
#include "SetupEngine.h"
#include "SetupManifest.h"
#include "SetupPlan.h"
#include "SetupSystem.h"
#include "SetupTexts.h"
#include "SetupWindow.h"
#include "SetupWorker.h"
#include "setup-payload.h"

#include <QCheckBox>
#include <QDir>
#include <QFile>
#include <QFontDatabase>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTest>
#include <QTreeWidget>

using namespace vek::setup;

namespace {

// Paket-Inhalt wie aus tools/package-windows.ps1, klein
QJsonObject fixtureManifest()
{
    const auto model = [](const char* id, const char* file, const char* group, double bytes, bool always) {
        return QJsonObject{{QStringLiteral("id"), QLatin1String(id)}, {QStringLiteral("file"), QLatin1String(file)},
                           {QStringLiteral("name"), QLatin1String(id)}, {QStringLiteral("group"), QLatin1String(group)},
                           {QStringLiteral("url"), always ? QString() : QStringLiteral("https://example.invalid/%1").arg(QLatin1String(file))},
                           {QStringLiteral("sha256"), QString(64, QLatin1Char('a'))}, {QStringLiteral("license"), QStringLiteral("MIT")},
                           {QStringLiteral("bytes"), bytes}, {QStringLiteral("always"), always}};
    };
    const auto font = [](const char* family, const char* category, double bytes, const char* preview = "") {
        return QJsonObject{{QStringLiteral("family"), QLatin1String(family)}, {QStringLiteral("category"), QLatin1String(category)},
                           {QStringLiteral("license"), QStringLiteral("OFL")}, {QStringLiteral("bytes"), bytes},
                           {QStringLiteral("faces"), 2}, {QStringLiteral("preview"), QLatin1String(preview)}};
    };
    const auto tpl = [](const char* lang, const char* cat, const char* folder, double bytes) {
        return QJsonObject{{QStringLiteral("lang"), QLatin1String(lang)}, {QStringLiteral("category"), QLatin1String(cat)},
                           {QStringLiteral("folder"), QLatin1String(folder)}, {QStringLiteral("count"), 3}, {QStringLiteral("bytes"), bytes}};
    };
    return {{QStringLiteral("version"), QStringLiteral("0.95")},
            {QStringLiteral("upgradeCode"), QStringLiteral("{6F1A0C0E-6B9C-4E1D-9C59-3A7E5B2D8A41}")},
            {QStringLiteral("variant"), QStringLiteral("online")},
            {QStringLiteral("msi"), QStringLiteral("TANGENTA.msi")},
            {QStringLiteral("manufacturer"), QStringLiteral("Roland Käser (InterSoft Networks)")},
            {QStringLiteral("programBytes"), 300.0 * 1024 * 1024},
            {QStringLiteral("models"), QJsonArray{model("lineArtModel", "lineart.onnx", "Drawing", 17e6, false),
                                                  model("defaultModel", "BiRefNet.onnx", "Matting", 224e6, false),
                                                  model("upscaleModel", "RealESRGAN_x4plus.onnx", "Upscale", 33e6, false),
                                                  model("styleEncoderModel", "adain-encoder.onnx", "Style", 14e6, true)}},
            {QStringLiteral("fonts"), QJsonArray{font("Inter", "san", 2e6, "fonts/Inter.ttf"), font("Open Sans", "san", 1e6),
                                                 font("Lora", "ser", 1.5e6), font("Merriweather", "ser", 1e6),
                                                 font("Caveat", "hand", 0.5e6), font("Fira Code", "tech", 1e6)}},
            {QStringLiteral("templates"), QJsonArray{tpl("de", "Flyers", "Flyer", 20e6), tpl("de", "Cards", "Karten", 10e6),
                                                     tpl("de", "Business-Cards", "Visitenkarten", 5e6), tpl("en", "Flyers", "Flyers", 18e6),
                                                     tpl("en", "Cards", "Cards", 9e6), tpl("en", "Business-Cards", "Business-Cards", 4e6)}},
            {QStringLiteral("slides"), QJsonArray{QJsonObject{{QStringLiteral("image"), QStringLiteral("slides/1.png")}, {QStringLiteral("caption"), QStringLiteral("main")}},
                                                  QJsonObject{{QStringLiteral("image"), QStringLiteral("slides/2.png")}, {QStringLiteral("caption"), QStringLiteral("ai")}}}}};
}

// ui-Ordner: Manifest, Lizenz, Bilder, eine Schriftprobe (Inter aus dem Setup, keine Windows-Schrift)
QString makeUiFolder(const QTemporaryDir& tmp)
{
    const QString ui = tmp.filePath(QStringLiteral("ui"));
    QDir().mkpath(ui + QStringLiteral("/slides"));
    QDir().mkpath(ui + QStringLiteral("/fonts"));
    QFile manifest(ui + QStringLiteral("/setup-manifest.json"));
    if (!manifest.open(QIODevice::WriteOnly))
        return {};
    manifest.write(QJsonDocument(fixtureManifest()).toJson());
    manifest.close();
    QFile::copy(QStringLiteral(VEK_SOURCE_DIR "/LICENSE"), ui + QStringLiteral("/LICENSE.txt"));
    QFile::copy(QStringLiteral(VEK_SOURCE_DIR "/packaging/windows/setup-ui/Inter-600.ttf"), ui + QStringLiteral("/fonts/Inter.ttf"));
    for (int i = 1; i <= 2; ++i) {
        QImage img(1392, 600, QImage::Format_RGB32);
        img.fill(i == 1 ? QColor(240, 120, 70) : QColor(60, 90, 140));
        QPainter p(&img);
        p.fillRect(200, 100, 900, 400, Qt::white);
        p.end();
        img.save(ui + QStringLiteral("/slides/%1.png").arg(i));
    }
    return ui;
}

QString msiProp(const SetupPlan& plan, const QString& key)
{
    for (const auto& p : plan.msiProperties())
        if (p.first == key)
            return p.second;
    return QStringLiteral("<fehlt>");
}

} // namespace

class TestSetup : public QObject {
    Q_OBJECT
    QTemporaryDir m_tmp;
    QString m_ui;

private slots:
    void initTestCase()
    {
        qunsetenv("TANGENTA_SETUP_FAKE_INSTALLED");
        setLanguage(QStringLiteral("de"));
        SetupWindow::applyAppearance(QStringLiteral("de"));
        QVERIFY(m_tmp.isValid());
        m_ui = makeUiFolder(m_tmp);
        QVERIFY(!m_ui.isEmpty());
    }

    void cleanupTestCase()
    {
        QFontDatabase::removeAllApplicationFonts();
        m_tmp.remove();
    }

    // Geladene Schriftproben freigeben, sonst bleiben die Zwischenordner gesperrt
    void cleanup() { setLanguage(QStringLiteral("de")); }

    void manifestReading()
    {
        QString error;
        const Manifest m = Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(m.version, QStringLiteral("0.95"));
        QCOMPARE(m.models.size(), 4);
        QCOMPARE(m.fonts.size(), 6);
        QVERIFY(!m.offline());
        QCOMPARE(m.templateLanguages(), (QStringList{QStringLiteral("de"), QStringLiteral("en")}));
        QCOMPARE(m.templateCategories(), (QStringList{QStringLiteral("Business-Cards"), QStringLiteral("Cards"), QStringLiteral("Flyers")}));
        QCOMPARE(m.modelGroups(), (QStringList{QStringLiteral("Drawing"), QStringLiteral("Matting"), QStringLiteral("Upscale"), QStringLiteral("Style")}));
        QVERIFY(m.model(QStringLiteral("BIREFNET.onnx")));
        QVERIFY(m.font(QStringLiteral("open sans")));
        QVERIFY(m.model(QStringLiteral("adain-encoder.onnx"))->always);
        QVERIFY(Manifest::fromJson("kein json", &error).version.isEmpty());
        QVERIFY(!error.isEmpty());
    }

    void fontSpecs()
    {
        using namespace vek::bundledfonts;
        QList<Family> all;
        for (const auto& [name, cat] : QList<QPair<const char*, const char*>>{{"Inter", "san"}, {"Open Sans", "san"}, {"Lora", "ser"},
                                                                              {"Merriweather", "ser"}, {"Caveat", "hand"}, {"Fira Code", "tech"}}) {
            Family f;
            f.name = QLatin1String(name);
            f.category = QLatin1String(cat);
            Face face;
            face.family = f.name + (f.name == QLatin1String("Inter") ? QStringLiteral(" Black") : QString());
            f.faces << face;
            all << f;
        }
        QCOMPARE(familiesForSpec(all, QStringLiteral("All"), false).size(), 6);
        QCOMPARE(familiesForSpec(all, QStringLiteral("None"), true).size(), 0);
        QCOMPARE(familiesForSpec(all, QString(), true).size(), 6);
        QCOMPARE(familiesForSpec(all, QStringLiteral("Default"), false).size(), 0);
        QCOMPARE(familiesForSpec(all, QStringLiteral("Sans"), false), (QStringList{QStringLiteral("Inter"), QStringLiteral("Open Sans")}));
        // Familiennamen (gross/klein egal), Windows-Familie eines Schnitts, Strichpunkt, Anführungszeichen
        QCOMPARE(familiesForSpec(all, QStringLiteral("serif; \"caveat\", inter black"), false),
                 (QStringList{QStringLiteral("Inter"), QStringLiteral("Lora"), QStringLiteral("Merriweather"), QStringLiteral("Caveat")}));
        QStringList unknown;
        familiesForSpec(all, QStringLiteral("Sans,Comic Neue"), false, &unknown);
        QCOMPARE(unknown, QStringList{QStringLiteral("Comic Neue")});
        // Empfohlen: Liste aus packaging/fonts/fonts-recommended.json (Ressource)
        QVERIFY(recommended().contains(QStringLiteral("Inter")));
        QVERIFY(recommended().size() >= 25);
        QCOMPARE(familiesForSpec(all, QStringLiteral("Recommended"), false),
                 (QStringList{QStringLiteral("Inter"), QStringLiteral("Open Sans"), QStringLiteral("Lora"), QStringLiteral("Merriweather"),
                              QStringLiteral("Caveat"), QStringLiteral("Fira Code")}));
        // @Datei: eine Angabe je Zeile
        QTemporaryDir tmp;
        QFile list(tmp.filePath(QStringLiteral("fonts.txt")));
        QVERIFY(list.open(QIODevice::WriteOnly));
        list.write("Lora\nFira Code\n");
        list.close();
        QCOMPARE(familiesForSpec(all, QLatin1Char('@') + list.fileName(), false), (QStringList{QStringLiteral("Lora"), QStringLiteral("Fira Code")}));
        // Kürzeste Angabe
        QCOMPARE(specFor(all, {QStringLiteral("Inter"), QStringLiteral("Open Sans"), QStringLiteral("Lora")}), QStringLiteral("Sans,Lora"));
        QCOMPARE(specFor(all, familiesForSpec(all, QStringLiteral("All"), false)), QStringLiteral("All"));
        QCOMPARE(specFor(all, {}), QStringLiteral("None"));
        QCOMPARE(specFor(all, {QStringLiteral("caveat")}), QStringLiteral("Script"));
    }

    void typicalPlan()
    {
        const Manifest m = Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson());
        SetupPlan plan(m);
        plan.setUiLanguage(QStringLiteral("de"));
        plan.folder = QStringLiteral("C:\\Program Files\\TANGENTA");
        QVERIFY(plan.typical);
        QCOMPARE(plan.selectedModelFiles(), (QStringList{QStringLiteral("lineart.onnx"), QStringLiteral("BiRefNet.onnx"), QStringLiteral("RealESRGAN_x4plus.onnx")}));
        QCOMPARE(plan.fonts.size(), 6);
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("All"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("de"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATECATS")), QStringLiteral("All"));
        QCOMPARE(msiProp(plan, QStringLiteral("ARPSYSTEMCOMPONENT")), QStringLiteral("1"));
        QCOMPARE(msiProp(plan, QStringLiteral("REBOOT")), QStringLiteral("ReallySuppress"));
        QCOMPARE(msiProp(plan, QStringLiteral("INSTALLFOLDER")), QStringLiteral("C:\\Program Files\\TANGENTA"));
        QCOMPARE(msiProp(plan, QStringLiteral("DESKTOPSHORTCUT")), QStringLiteral("0"));
        QVERIFY(plan.msiCommandLine().contains(QStringLiteral("INSTALLFOLDER=\"C:\\Program Files\\TANGENTA\"")));
        QCOMPARE(SetupPlan::quoteProperty(QStringLiteral("a\"b")), QStringLiteral("\"a\"\"b\""));
        // Vorlagen: Sprache von Windows, sonst Englisch, dann Deutsch
        QCOMPARE(SetupPlan::typicalTemplateLanguage({QStringLiteral("fr-CH"), QStringLiteral("de-CH")}, {QStringLiteral("de"), QStringLiteral("en")}), QStringLiteral("de"));
        QCOMPARE(SetupPlan::typicalTemplateLanguage({QStringLiteral("es-ES")}, {QStringLiteral("de"), QStringLiteral("en")}), QStringLiteral("en"));
        QCOMPARE(SetupPlan::typicalTemplateLanguage({QStringLiteral("zh-CN")}, {QStringLiteral("de")}), QStringLiteral("de"));
        plan.setUiLanguage(QStringLiteral("zh"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("en"));
    }

    void customSelection()
    {
        SetupPlan plan(Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson()));
        plan.setUiLanguage(QStringLiteral("de"));
        plan.typical = false;
        plan.selectAllFonts(false);
        plan.selectFonts({QStringLiteral("inter"), QStringLiteral("Open Sans"), QStringLiteral("Lora"), QStringLiteral("gibt es nicht")}, true);
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("Sans,Lora"));
        plan.selectRecommendedFonts();
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("All")); // alle Probefamilien sind empfohlen
        plan.selectAllFonts(false);
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("None"));
        plan.templateLangs = {QStringLiteral("de"), QStringLiteral("en")};
        plan.templateCats = {QStringLiteral("Cards"), QStringLiteral("Flyers")};
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("All"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATECATS")), QStringLiteral("Cards,Flyers"));
        plan.templateLangs.clear();
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("None"));
        plan.selectAllModels(false);
        QVERIFY(plan.selectedModelFiles().isEmpty());
        plan.models.insert(QStringLiteral("BiRefNet.onnx"));
        QCOMPARE(plan.selectedModelFiles(), QStringList{QStringLiteral("BiRefNet.onnx")});
        plan.associate = false;
        plan.desktopShortcut = true;
        QCOMPARE(msiProp(plan, QStringLiteral("ASSOCIATE")), QStringLiteral("0"));
        QCOMPARE(msiProp(plan, QStringLiteral("DESKTOPSHORTCUT")), QStringLiteral("1"));
    }

    void spaceCalculation()
    {
        SetupPlan plan(Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson()));
        plan.setUiLanguage(QStringLiteral("de"));
        const qint64 mb = 1024 * 1024;
        QCOMPARE(plan.programBytes(), 300 * mb);
        QCOMPARE(plan.fontBytes(), qint64(7e6));
        QCOMPARE(plan.templateBytes(), qint64(35e6));                            // nur de
        QCOMPARE(plan.modelBytes(), qint64(17e6 + 224e6 + 33e6 + 14e6));          // AdaIN immer dabei
        QCOMPARE(plan.downloadBytes(), qint64(17e6 + 224e6 + 33e6));
        QCOMPARE(plan.totalBytes(), plan.programBytes() + plan.fontBytes() + plan.templateBytes() + plan.modelBytes());
        plan.folder = QStringLiteral("C:\\Program Files\\TANGENTA");
        auto needs = plan.needs(QStringLiteral("C:/"));
        QCOMPARE(needs.size(), 1);
        QCOMPARE(needs.at(0).first, QStringLiteral("C:/"));
        QCOMPARE(needs.at(0).second, plan.totalBytes());
        // Zielordner auf D: Programm und Modelle dort, Schriften und Vorlagen auf dem Systemlaufwerk
        plan.folder = QStringLiteral("d:\\Apps\\TANGENTA");
        needs = plan.needs(QStringLiteral("C:/"));
        QCOMPARE(needs.size(), 2);
        QCOMPARE(needs.at(0), (QPair<QString, qint64>{QStringLiteral("D:/"), plan.programBytes() + plan.modelBytes()}));
        QCOMPARE(needs.at(1), (QPair<QString, qint64>{QStringLiteral("C:/"), plan.fontBytes() + plan.templateBytes()}));
        // Platz einer Vorlagensprache/-kategorie
        QCOMPARE(plan.templateBytes(QStringLiteral("en"), QString()), qint64(31e6));
        QCOMPARE(plan.templateBytes(QString(), QStringLiteral("Flyers")), qint64(38e6));
        QCOMPARE(formatBytes(plan.totalBytes()).right(2), QStringLiteral("MB"));
        QVERIFY(formatBytes(qint64(3) << 30).endsWith(QLatin1String("GB")));
        // Zahlen in der Sprache des Setups: Dezimalkomma im Deutschen, keine Tausendertrennzeichen
        const qint64 oneHalf = qint64(1.5 * 1024 * 1024);
        const QList<QPair<QString, QString>> expected = {{QStringLiteral("de"), QStringLiteral("1,5 MB")}, {QStringLiteral("en"), QStringLiteral("1.5 MB")},
                                                         {QStringLiteral("fr"), QStringLiteral("1,5 Mo")}, {QStringLiteral("it"), QStringLiteral("1,5 MB")},
                                                         {QStringLiteral("es"), QStringLiteral("1,5 MB")}, {QStringLiteral("pt"), QStringLiteral("1,5 MB")},
                                                         {QStringLiteral("zh"), QStringLiteral("1.5 MB")}};
        for (const auto& [lang, text] : expected) {
            setLanguage(lang);
            QCOMPARE(formatBytes(oneHalf), text);
            QVERIFY2(!formatBytes(1001 * 1024).contains(QLatin1Char('.')) || lang == QLatin1String("en") || lang == QLatin1String("zh"), qPrintable(lang));
            QCOMPARE(formatBytes(1001 * 1024).left(1), QStringLiteral("1"));
            QVERIFY(formatBytes(1001 * 1024).size() <= 7); // 1,0 MB statt 1.001 KB
        }
        setLanguage(QStringLiteral("de"));
        QCOMPARE(formatBytes(qint64(425.88 * 1024 * 1024 * 1024)), QStringLiteral("425,9 GB"));
        QCOMPARE(formatBytes(qint64(2.5 * 1024 * 1024 * 1024)), QStringLiteral("2,50 GB"));
        QCOMPARE(formatBytes(qint64(1331) * 1024 * 1024 * 1024), QStringLiteral("1,30 TB"));
        QCOMPARE(formatBytes(700 * 1024), QStringLiteral("700 KB"));
        QCOMPARE(sys::compareVersions(QStringLiteral("0.95"), QStringLiteral("0.94.1")), 1);
        QCOMPARE(sys::compareVersions(QStringLiteral("0.95"), QStringLiteral("0.95.0")), 0);
        QCOMPARE(sys::compareVersions(QStringLiteral("0.9"), QStringLiteral("0.10")), -1);
        // Löschaufträge für den Setup-Zwischenspeicher fallen weg, alles andere bleibt (auch Umbenennungen dorthin)
        const QStringList ops{QStringLiteral("\\??\\C:\\ProgramData\\TANGENTA-Setup\\TANGENTA-0.95-x64-setup.exe"), QString(),
                              QStringLiteral("\\??\\C:\\Temp\\a.tmp"), QString(),
                              QStringLiteral("\\??\\c:\\programdata\\tangenta-setup"), QString(),
                              QStringLiteral("\\??\\C:\\ProgramData\\TANGENTA-Setup-alt\\x.exe"), QString(),
                              QStringLiteral("\\??\\C:\\x.new"), QStringLiteral("!\\??\\C:\\ProgramData\\TANGENTA-Setup\\x")};
        const QStringList kept = sys::withoutPendingDeletes(ops, QStringLiteral("C:/ProgramData/TANGENTA-Setup"));
        QCOMPARE(kept.size(), 6);
        QCOMPARE(kept.at(0), QStringLiteral("\\??\\C:\\Temp\\a.tmp"));
        QCOMPARE(kept.at(2), QStringLiteral("\\??\\C:\\ProgramData\\TANGENTA-Setup-alt\\x.exe"));
        QCOMPARE(kept.at(4), QStringLiteral("\\??\\C:\\x.new"));
    }

    void commandLine()
    {
        SetupPlan plan(Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson()));
        plan.setUiLanguage(QStringLiteral("de"));
        QStringList errors;
        QVERIFY2(plan.applyCommandLine({QStringLiteral("/quiet"), QStringLiteral("InstallFolder=D:\\Programme\\TANGENTA"), QStringLiteral("DesktopShortcut=1"),
                                        QStringLiteral("InstallDrawingModels=0"), QStringLiteral("InstallUpscaleModels=0"), QStringLiteral("FONTS=Sans,Lora"),
                                        QStringLiteral("TemplateLang=de,en"), QStringLiteral("TEMPLATECATS=Flyers"), QStringLiteral("PERSPECTIVE=Simple"),
                                        QStringLiteral("ASSOCIATE=0")},
                                       &errors),
                 qPrintable(errors.join(QLatin1Char('\n'))));
        QCOMPARE(plan.folder, QStringLiteral("D:\\Programme\\TANGENTA"));
        QVERIFY(plan.desktopShortcut);
        QVERIFY(!plan.associate);
        QCOMPARE(plan.selectedModelFiles(), QStringList{QStringLiteral("BiRefNet.onnx")});
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("Sans,Lora"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("All"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATECATS")), QStringLiteral("Flyers"));
        QCOMPARE(msiProp(plan, QStringLiteral("PERSPECTIVE")), QStringLiteral("Simple")); // anderer Zweig: unverändert ans MSI
        // MODELS wie beim MSI
        QVERIFY(plan.applyCommandLine({QStringLiteral("MODELS=Drawing,Upscale")}));
        QCOMPARE(plan.selectedModelFiles(), (QStringList{QStringLiteral("lineart.onnx"), QStringLiteral("RealESRGAN_x4plus.onnx")}));
        QVERIFY(plan.applyCommandLine({QStringLiteral("MODELS=None")}));
        QVERIFY(plan.selectedModelFiles().isEmpty());
        // Fehler: vom Setup gesetzte Eigenschaften, unbekannte Familien und Modellgruppen
        errors.clear();
        QVERIFY(!plan.applyCommandLine({QStringLiteral("REMOVE=ALL")}, &errors));
        QVERIFY(!plan.applyCommandLine({QStringLiteral("FONTS=Comic Neue")}, &errors));
        QVERIFY(!plan.applyCommandLine({QStringLiteral("InstallWeatherModels=1")}, &errors));
        QVERIFY(errors.size() >= 3);
        // FONTS=All / None / Recommended
        QVERIFY(plan.applyCommandLine({QStringLiteral("FONTS=None")}));
        QVERIFY(plan.fonts.isEmpty());
        QVERIFY(plan.applyCommandLine({QStringLiteral("FONTS=All")}));
        QCOMPARE(plan.fonts.size(), 6);
        // Setup-Kopie (Sache des Setups, geht nicht ans MSI) und Herkunft des Setups für «Ändern» ohne Kopie
        QVERIFY(plan.keepSetup);
        QVERIFY(plan.applyCommandLine({QStringLiteral("KEEPSETUP=0"), QStringLiteral("SETUPURL=https://example.org/v0.95/TANGENTA-0.95-x64-setup.exe")}));
        QVERIFY(!plan.keepSetup);
        QCOMPARE(plan.setupUrl, QStringLiteral("https://example.org/v0.95/TANGENTA-0.95-x64-setup.exe"));
        QCOMPARE(msiProp(plan, QStringLiteral("KEEPSETUP")), QStringLiteral("<fehlt>"));
        QCOMPARE(msiProp(plan, QStringLiteral("SETUPURL")), QStringLiteral("<fehlt>"));
        QVERIFY(plan.applyCommandLine({QStringLiteral("KeepSetup=1")}));
        QVERIFY(plan.keepSetup);
        errors.clear();
        QVERIFY(!plan.applyCommandLine({QStringLiteral("SETUPURL=C:\\Setups\\TANGENTA.exe")}, &errors));
        QCOMPARE(errors.size(), 1);
    }

    void upgradeAndModify()
    {
        SetupPlan plan(Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson()));
        plan.setUiLanguage(QStringLiteral("de"));
        InstalledState s;
        s.installed = true;
        s.version = QStringLiteral("0.94");
        s.productCode = QStringLiteral("{11111111-1111-1111-1111-111111111111}");
        s.folder = QStringLiteral("D:\\TANGENTA");
        s.fonts = QStringLiteral("Serif,Caveat");
        s.templateLangs = QStringLiteral("en");
        s.models = {QStringLiteral("lineart.onnx"), QStringLiteral("BiRefNet.onnx")};
        plan.setInstalled(s);
        QCOMPARE(plan.action, Action::Upgrade);
        QCOMPARE(plan.folder, QStringLiteral("D:\\TANGENTA"));
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("Serif,Script")); // Caveat ist die ganze Gruppe
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("en"));
        // Still ohne FONTS bzw. mit Default: bisherige Auswahl bleibt
        QVERIFY(plan.applyCommandLine({QStringLiteral("FONTS=Default")}));
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("Serif,Script"));
        // Neue Modelle laden nur, was fehlt
        QCOMPARE(plan.downloadBytes(), qint64(33e6));
        // Gleiche Version: Ändern; abgewählte Modelle werden entfernt
        s.version = QStringLiteral("0.95");
        s.sameVersion = true;
        plan.setInstalled(s);
        QCOMPARE(plan.action, Action::Modify);
        QCOMPARE(plan.selectedModelFiles(), (QStringList{QStringLiteral("lineart.onnx"), QStringLiteral("BiRefNet.onnx")}));
        plan.models.remove(QStringLiteral("BiRefNet.onnx"));
        QCOMPARE(plan.removedModelFiles(), QStringList{QStringLiteral("BiRefNet.onnx")});
        QCOMPARE(msiProp(plan, QStringLiteral("REINSTALL")), QStringLiteral("ALL"));
        QCOMPARE(msiProp(plan, QStringLiteral("REINSTALLMODE")), QStringLiteral("vomus"));
        QCOMPARE(msiProp(plan, QStringLiteral("INSTALLFOLDER")), QStringLiteral("<fehlt>")); // Ordner bleibt
        plan.action = Action::Repair;
        QCOMPARE(msiProp(plan, QStringLiteral("REINSTALLMODE")), QStringLiteral("vemus"));
        plan.action = Action::Uninstall;
        QCOMPARE(msiProp(plan, QStringLiteral("REMOVE")), QStringLiteral("ALL"));
        QCOMPARE(msiProp(plan, QStringLiteral("FONTS")), QStringLiteral("<fehlt>"));
        // Auftrag an den erhöhten Teil: hin und zurück
        plan.action = Action::Modify;
        const Job job = Job::fromPlan(plan);
        const Job back = Job::fromJson(QJsonDocument::fromJson(message(job.toJson())).object());
        QCOMPARE(back.action, Action::Modify);
        QCOMPARE(back.properties, job.properties);
        QCOMPARE(back.models, job.models);
        QCOMPARE(back.removeModels, QStringList{QStringLiteral("BiRefNet.onnx")});
        QCOMPARE(back.folder, QStringLiteral("D:\\TANGENTA"));
        QCOMPARE(back.productCode, s.productCode);
        QCOMPARE(back.msiBytes, job.msiBytes);
        QVERIFY(back.keepSetup);
        // Ohne Setup-Kopie installiert: «Ändern» übernimmt das; wieder anhaken legt die Kopie ab (Platz auf C:)
        s.setupKept = false;
        plan.setInstalled(s);
        QVERIFY(!plan.keepSetup);
        plan.setupBytes = 450LL << 20;
        QCOMPARE(plan.setupCopyBytes(), qint64(0));
        plan.keepSetup = true;
        QCOMPARE(plan.setupCopyBytes(), 450LL << 20);
        plan.folder = QStringLiteral("D:\\TANGENTA");
        QCOMPARE(plan.needs(QStringLiteral("C:/")).at(1).second, plan.fontBytes() + plan.templateBytes() + (450LL << 20));
        s.setupKept = true; // schon da: kein zusätzlicher Platz
        plan.setInstalled(s);
        plan.setupBytes = 450LL << 20;
        QCOMPARE(plan.setupCopyBytes(), qint64(0));
        plan.keepSetup = false;
        plan.setupUrl = QStringLiteral("http://localhost:8765/TANGENTA-0.95-x64-setup.exe");
        const Job without = Job::fromJson(QJsonDocument::fromJson(message(Job::fromPlan(plan).toJson())).object());
        QVERIFY(!without.keepSetup);
        QCOMPARE(without.setupUrl, plan.setupUrl);
        // Neu installieren: Vorgabe Kopie behalten; mit Oberfläche Desktop-Verknüpfung an, still aus
        SetupPlan fresh(Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson()));
        fresh.setInstalled({});
        QVERIFY(fresh.keepSetup);
        QVERIFY(!fresh.desktopShortcut);
        fresh.applyInteractiveDefaults();
        QVERIFY(fresh.desktopShortcut);
        QVERIFY(fresh.applyCommandLine({QStringLiteral("DesktopShortcut=0")}));
        QVERIFY(!fresh.desktopShortcut);
        // Installiert ohne Verknüpfung: beim Ändern bleibt sie aus
        s.desktopShortcut = false;
        plan.setInstalled(s);
        plan.applyInteractiveDefaults();
        QVERIFY(!plan.desktopShortcut);
        // Grösse in «Apps»: der ganze Umfang, auch beim Ändern
        QCOMPARE(Job::fromPlan(plan).totalBytes, plan.totalBytes());
        fresh.setupBytes = 450LL << 20;
        QCOMPARE(fresh.setupCopyBytes(), 450LL << 20);
        fresh.action = Action::Repair;
        QCOMPARE(fresh.setupCopyBytes(), qint64(0));
    }

    // Eintrag in «Apps» mit und ohne Setup-Kopie; Name und Herkunft des Setups
    void appsEntryAndSetupSource()
    {
        Manifest m = Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson());
        QCOMPARE(m.setupFileName(), QStringLiteral("TANGENTA-0.95-x64-setup.exe"));
        QCOMPARE(m.setupDownloadUrl(), QStringLiteral("https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x64-setup.exe"));
        m.variant = QStringLiteral("offline");
        QCOMPARE(m.setupFileName(), QStringLiteral("TANGENTA-0.95-x64-setup-offline.exe"));
        QJsonObject o = fixtureManifest();
        o.insert(QStringLiteral("setupFile"), QStringLiteral("TANGENTA-0.95-x64-setup.exe"));
        o.insert(QStringLiteral("setupUrl"), QStringLiteral("https://example.org/TANGENTA-0.95-x64-setup.exe"));
        m = Manifest::fromJson(QJsonDocument(o).toJson());
        QCOMPARE(m.setupDownloadUrl(), QStringLiteral("https://example.org/TANGENTA-0.95-x64-setup.exe"));

        Worker::AppsInfo info;
        info.version = QStringLiteral("0.95");
        info.folder = QStringLiteral("C:\\Program Files\\TANGENTA");
        info.cache = QStringLiteral("C:\\ProgramData\\TANGENTA-Setup");
        info.productCode = QStringLiteral("{AAAAAAAA-BBBB-CCCC-DDDD-EEEEEEEEEEEE}");
        info.setupFile = QStringLiteral("TANGENTA-0.95-x64-setup.exe");
        info.setupSha256 = QString(64, QLatin1Char('a'));
        info.setupBytes = 471468872;
        info.setupUrl = m.setupDownloadUrl();
        info.estimatedBytes = qint64(1) << 30;
        info.date = QStringLiteral("20261215");
        const auto valueOf = [](const QList<QPair<QString, QVariant>>& entry, const char* key) {
            for (const auto& [k, v] : entry)
                if (k == QLatin1String(key))
                    return v;
            return QVariant();
        };
        const QString cached = QStringLiteral("C:\\ProgramData\\TANGENTA-Setup\\TANGENTA-0.95-x64-setup.exe");
        const QString helper = QStringLiteral("\"C:\\ProgramData\\TANGENTA-Setup\\tangenta-setup-helper.exe\" --modify");
        // Mit Kopie: Entfernen über das Setup, Ändern über das Hilfsprogramm (startet die Kopie)
        auto entry = Worker::appsEntry(info);
        QCOMPARE(valueOf(entry, "UninstallString").toString(), QLatin1Char('"') + cached + QStringLiteral("\" --uninstall"));
        QCOMPARE(valueOf(entry, "QuietUninstallString").toString(), QLatin1Char('"') + cached + QStringLiteral("\" --uninstall --quiet"));
        QCOMPARE(valueOf(entry, "ModifyPath").toString(), helper);
        QCOMPARE(valueOf(entry, "KeepSetup").toInt(), 1);
        QCOMPARE(valueOf(entry, "NoRepair").toInt(), 1);
        QCOMPARE(valueOf(entry, "EstimatedSize").toInt(), 1 << 20);
        QCOMPARE(valueOf(entry, "SetupSha256").toString(), info.setupSha256);
        QCOMPARE(valueOf(entry, "SetupBytes").toString(), QStringLiteral("471468872"));
        QCOMPARE(valueOf(entry, "SetupUrl").toString(), QStringLiteral("https://example.org/TANGENTA-0.95-x64-setup.exe"));
        QCOMPARE(valueOf(entry, "DisplayIcon").toString(), QStringLiteral("C:\\Program Files\\TANGENTA\\tangenta.exe,0"));
        // Ohne Kopie: Windows Installer entfernt selbst, Ändern weiterhin über das Hilfsprogramm
        info.keep = false;
        entry = Worker::appsEntry(info);
        QCOMPARE(valueOf(entry, "UninstallString").toString(), QStringLiteral("MsiExec.exe /X{AAAAAAAA-BBBB-CCCC-DDDD-EEEEEEEEEEEE}"));
        QCOMPARE(valueOf(entry, "QuietUninstallString").toString(), QStringLiteral("MsiExec.exe /X{AAAAAAAA-BBBB-CCCC-DDDD-EEEEEEEEEEEE} /qn"));
        QCOMPARE(valueOf(entry, "ModifyPath").toString(), helper);
        QCOMPARE(valueOf(entry, "KeepSetup").toInt(), 0);
        // Nie ein kaputter Eintrag: ohne Produktcode bleibt das Setup zuständig
        info.productCode.clear();
        entry = Worker::appsEntry(info);
        QVERIFY(valueOf(entry, "UninstallString").toString().contains(QLatin1String("--uninstall")));
    }

    void payloadFormat()
    {
        std::vector<tgsetup::Entry> entries;
        tgsetup::Entry a;
        a.name = "tangenta-setup.exe";
        a.offset = 0;
        a.stored = 10;
        a.size = 30;
        a.method = 1;
        a.sha256 = std::string(64, 'b');
        a.groups = "ui";
        tgsetup::Entry b = a;
        b.name = "ui/slides/01 Bild ä.jpg";
        b.offset = 10;
        b.stored = b.size = 5;
        b.method = 0;
        b.groups = "all";
        entries = {a, b};
        std::vector<tgsetup::Entry> parsed;
        QVERIFY(tgsetup::parseIndex(tgsetup::formatIndex(entries), parsed));
        QCOMPARE(int(parsed.size()), 2);
        QCOMPARE(QString::fromStdString(parsed[1].name), QStringLiteral("ui/slides/01 Bild ä.jpg"));
        QCOMPARE(parsed[0].size, uint64_t(30));
        QCOMPARE(parsed[1].groups, std::string("all"));
        // Gefährliche Namen
        for (const char* bad : {"../x", "a/../b", "/x", "C:/x", "a\\b", "", "a//b", "./a"})
            QVERIFY2(!tgsetup::safeName(bad), bad);
        QVERIFY(tgsetup::safeName("platforms/qwindows.dll"));
        // Index mit gefährlichem Namen oder roh mit falscher Länge wird abgelehnt
        b.name = "../evil.dll";
        QVERIFY(!tgsetup::parseIndex(tgsetup::formatIndex({a, b}), parsed));
        b.name = "ok.bin";
        b.stored = 4;
        QVERIFY(!tgsetup::parseIndex(tgsetup::formatIndex({a, b}), parsed));
        // Trailer, auch mit Füllbytes dahinter (Ausrichtung vor der Signatur)
        tgsetup::Trailer t;
        t.indexOffset = 123456789012ull;
        t.indexSize = 4321;
        t.payloadStart = 316928;
        std::string blob = std::string(100, 'x') + tgsetup::encodeTrailer(t) + std::string(5, '\0');
        tgsetup::Trailer found;
        QVERIFY(tgsetup::findTrailer(blob.data(), blob.size(), found));
        QCOMPARE(found.indexOffset, t.indexOffset);
        QCOMPARE(found.indexSize, t.indexSize);
        QCOMPARE(found.payloadStart, t.payloadStart);
        QVERIFY(!tgsetup::findTrailer("TGSETUP", 7, found));
    }

    void textsComplete()
    {
        // Jeder Text in allen sieben Sprachen, gleiche Platzhalter
        static const QRegularExpression placeholder(QStringLiteral("%\\d"));
        for (const QString& key : keys()) {
            QSet<QString> reference;
            for (auto it = placeholder.globalMatch(textIn(key, QStringLiteral("de"))); it.hasNext();)
                reference.insert(it.next().captured());
            for (const QString& lang : languages()) {
                const QString t = textIn(key, lang);
                QVERIFY2(!t.isEmpty() && t != key, qPrintable(key + QLatin1Char('/') + lang));
                QSet<QString> found;
                for (auto it = placeholder.globalMatch(t); it.hasNext();)
                    found.insert(it.next().captured());
                QVERIFY2(found == reference, qPrintable(key + QLatin1Char('/') + lang));
            }
        }
        QCOMPARE(pickLanguage({QStringLiteral("fr-CH"), QStringLiteral("de-CH")}), QStringLiteral("fr"));
        QCOMPARE(pickLanguage({QStringLiteral("nl-NL")}), QStringLiteral("en"));
        setLanguage(QStringLiteral("zh"));
        QCOMPARE(text("tab.fonts"), QStringLiteral("字体"));
        setLanguage(QStringLiteral("de"));
        QCOMPARE(text("tab.models"), QStringLiteral("Modelle"));
        QCOMPARE(text("tab.fonts"), QStringLiteral("Fonts"));
        QCOMPARE(text("tab.templates"), QStringLiteral("Vorlagen"));
        QCOMPARE(text("gibt.es.nicht"), QStringLiteral("gibt.es.nicht"));
    }

    // Ganzer Ablauf mit Klicks im Probelauf: Lizenz, angepasst, Register, Zielordner, Installation, Abschluss
    void dryRunCustomFlow()
    {
        const QString ui = m_ui;
        setLanguage(QStringLiteral("de"));
        SetupPlan plan(Manifest::load(ui + QStringLiteral("/setup-manifest.json")));
        plan.setUiLanguage(QStringLiteral("de"));
        plan.setInstalled({});
        SetupWindow::Options options;
        options.uiFolder = ui;
        options.dryRun = true;
        options.dryRunMs = 400;
        SetupWindow w(plan, options);
        w.show();
        QVERIFY(QTest::qWaitForWindowExposed(&w));
        QCOMPARE(w.page(), SetupWindow::License);
        QVERIFY(!w.nextButton()->isEnabled()); // erst nach dem Haken
        QTest::mouseClick(w.licenseCheck(), Qt::LeftButton, {}, QPoint(8, w.licenseCheck()->height() / 2));
        QVERIFY(w.licenseCheck()->isChecked());
        QVERIFY(w.nextButton()->isEnabled());
        QTest::mouseClick(w.nextButton(), Qt::LeftButton);
        QCOMPARE(w.page(), SetupWindow::Type);
        w.chooseTypical(false);
        QTest::mouseClick(w.nextButton(), Qt::LeftButton);
        QCOMPARE(w.page(), SetupWindow::Custom);
        QCOMPARE(w.tabs()->tabText(0), QStringLiteral("Modelle"));
        QCOMPARE(w.tabs()->tabText(1), QStringLiteral("Fonts"));
        QCOMPARE(w.tabs()->tabText(2), QStringLiteral("Vorlagen"));
        // Modelle: AdaIN immer dabei (nicht abwählbar), Upscale abwählen
        QCOMPARE(w.modelTree()->topLevelItemCount(), 4);
        QVERIFY(!(w.modelTree()->topLevelItem(3)->flags() & Qt::ItemIsUserCheckable));
        w.modelTree()->topLevelItem(2)->setCheckState(0, Qt::Unchecked);
        QCOMPARE(w.plan().selectedModelFiles(), (QStringList{QStringLiteral("lineart.onnx"), QStringLiteral("BiRefNet.onnx")}));
        // Fonts: Familie in eigener Schrift, Suche, Kategorie abwählen
        w.tabs()->setCurrentIndex(1);
        QTreeWidgetItem* sans = w.fontTree()->topLevelItem(0);
        QCOMPARE(sans->childCount(), 2);
        QCOMPARE(sans->child(0)->text(0), QStringLiteral("Inter"));
        QVERIFY(!sans->child(0)->font(0).family().isEmpty());
        QCOMPARE(sans->child(0)->font(0).family(), QStringLiteral("Inter"));
        QVERIFY(sans->child(0)->toolTip(0).contains(QStringLiteral("OFL")));
        QTest::keyClicks(w.fontSearch(), QStringLiteral("lor"));
        int visible = 0;
        for (int i = 0; i < w.fontTree()->topLevelItemCount(); ++i)
            for (int j = 0; j < w.fontTree()->topLevelItem(i)->childCount(); ++j)
                visible += w.fontTree()->topLevelItem(i)->child(j)->isHidden() ? 0 : 1;
        QCOMPARE(visible, 1);
        w.fontSearch()->clear();
        sans->setCheckState(0, Qt::Unchecked);
        QCOMPARE(msiProp(w.plan(), QStringLiteral("FONTS")), QStringLiteral("Serif,Script,Mono"));
        // Vorlagen: zusätzlich Englisch, nur zwei Kategorien
        w.tabs()->setCurrentIndex(2);
        auto* en = w.findChild<QCheckBox*>(QStringLiteral("templateLang-en"));
        QVERIFY(en);
        QTest::mouseClick(en, Qt::LeftButton, {}, QPoint(8, en->height() / 2));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("TEMPLATELANG")), QStringLiteral("All"));
        // Kategorien stehen nach dem angezeigten Namen (Flyer, Karten, Visitenkarten); Visitenkarten abwählen
        QCOMPARE(w.templateTree()->topLevelItem(0)->text(0), QStringLiteral("Flyer"));
        for (int i = 0; i < w.templateTree()->topLevelItemCount(); ++i)
            if (w.templateTree()->topLevelItem(i)->data(0, Qt::UserRole).toString() == QLatin1String("Business-Cards"))
                w.templateTree()->topLevelItem(i)->setCheckState(0, Qt::Unchecked);
        QCOMPARE(msiProp(w.plan(), QStringLiteral("TEMPLATECATS")), QStringLiteral("Cards,Flyers"));
        QVERIFY(w.spaceLabel()->text().contains(QStringLiteral("benötigt")));
        // Zurücksetzen: wieder typisch
        QTest::mouseClick(w.findChild<QPushButton*>(QStringLiteral("resetButton")), Qt::LeftButton);
        QCOMPARE(msiProp(w.plan(), QStringLiteral("FONTS")), QStringLiteral("All"));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("TEMPLATELANG")), QStringLiteral("de"));
        w.fontTree()->topLevelItem(0)->setCheckState(0, Qt::Unchecked); // Liste neu aufgebaut: frisch holen
        // Zielordner und Optionen
        QTest::mouseClick(w.nextButton(), Qt::LeftButton);
        QCOMPARE(w.page(), SetupWindow::Folder);
        QCOMPARE(w.nextButton()->text(), QStringLiteral("Installieren"));
        w.folderEdit()->setText(QStringLiteral("relativ\\ordner"));
        QVERIFY(!w.nextButton()->isEnabled());
        w.folderEdit()->setText(QDir::toNativeSeparators(m_tmp.filePath(QStringLiteral("Ziel"))));
        QVERIFY(w.nextButton()->isEnabled());
        auto* desktop = w.findChild<QCheckBox*>(QStringLiteral("desktopShortcut"));
        QTest::mouseClick(desktop, Qt::LeftButton, {}, QPoint(8, desktop->height() / 2));
        QVERIFY(w.plan().desktopShortcut);
        // Installieren (Probelauf): Fortschritt, aktuelle Datei, Abschluss
        QSignalSpy done(&w, &SetupWindow::installationFinished);
        QStringList statuses;
        QTest::mouseClick(w.nextButton(), Qt::LeftButton);
        QCOMPARE(w.page(), SetupWindow::Progress);
        QVERIFY(w.engine());
        connect(w.engine(), &Engine::status, this, [&statuses](const QString& kind, const QString& detail) { statuses << kind + QLatin1Char(':') + detail; });
        QVERIFY(done.wait(10000));
        QCOMPARE(done.first().first().toInt(), 0);
        QCOMPARE(w.page(), SetupWindow::Finish);
        QVERIFY(statuses.contains(QStringLiteral("install:tangenta.exe")));
        QVERIFY(statuses.contains(QStringLiteral("download:defaultModel"))); // Name des Modells (hier die Kennung)
        QVERIFY(w.findChild<QLabel*>(QStringLiteral("percent"))->text().startsWith(QStringLiteral("100")));
        QVERIFY(w.findChild<QCheckBox*>(QStringLiteral("launch"))->isVisible());
        QCOMPARE(w.nextButton()->text(), QStringLiteral("Fertig stellen"));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("FONTS")), QStringLiteral("Serif,Script,Mono"));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("DESKTOPSHORTCUT")), QStringLiteral("1"));
    }

    void dryRunCancelRollsBack()
    {
        const QString ui = m_ui;
        setLanguage(QStringLiteral("en"));
        const auto restore = qScopeGuard([] { setLanguage(QStringLiteral("de")); });
        SetupPlan plan(Manifest::load(ui + QStringLiteral("/setup-manifest.json")));
        plan.setInstalled({});
        SetupWindow::Options options;
        options.uiFolder = ui;
        options.dryRun = true;
        options.dryRunMs = 3000;
        SetupWindow w(plan, options);
        w.show();
        w.licenseCheck()->setChecked(true);
        w.next();
        w.next();
        QCOMPARE(w.page(), SetupWindow::Folder);
        QSignalSpy done(&w, &SetupWindow::installationFinished);
        w.next();
        QTRY_VERIFY_WITH_TIMEOUT(w.statusLabel()->text().startsWith(QStringLiteral("Installing")), 5000);
        w.engine()->cancel();
        QVERIFY(done.wait(10000));
        QCOMPARE(done.first().first().toInt(), 1602);
        QVERIFY(w.result().cancelled);
        QCOMPARE(w.page(), SetupWindow::Finish);
        QVERIFY(!w.findChild<QCheckBox*>(QStringLiteral("launch"))->isVisible());
    }

    void maintenancePages()
    {
        const QString ui = m_ui;
        setLanguage(QStringLiteral("de"));
        const auto cleanup = qScopeGuard([] { qunsetenv("TANGENTA_SETUP_FAKE_INSTALLED"); });
        const Manifest m = Manifest::load(ui + QStringLiteral("/setup-manifest.json"));
        SetupWindow::Options options;
        options.uiFolder = ui;
        options.dryRun = true;
        options.dryRunMs = 300;
        // Gleiche Version: Ändern (Register), Reparieren, Entfernen
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.95");
        {
            SetupPlan plan(m);
            plan.setInstalled(sys::detect(m));
            QCOMPARE(plan.action, Action::Modify);
            SetupWindow w(plan, options);
            w.show();
            QCOMPARE(w.page(), SetupWindow::Maintenance);
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Weiter"));
            w.next();
            QCOMPARE(w.page(), SetupWindow::Custom);
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Weiter"));
            // installiert war «Recommended»: alle Probefamilien
            QCOMPARE(msiProp(w.plan(), QStringLiteral("FONTS")), QStringLiteral("All"));
            // dann die Optionen: Ordner fest, Setup-Kopie wie installiert (ja)
            w.next();
            QCOMPARE(w.page(), SetupWindow::Folder);
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Übernehmen"));
            QVERIFY(w.findChild<QLineEdit*>(QStringLiteral("folderEdit"))->isReadOnly());
            QVERIFY(!w.findChild<QPushButton*>(QStringLiteral("browse"))->isVisible());
            QVERIFY(w.keepSetupCheck()->isChecked());
            w.back();
            w.back();
            w.chooseMaintenance(Action::Uninstall);
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Entfernen"));
            QSignalSpy done(&w, &SetupWindow::installationFinished);
            w.next();
            QVERIFY(done.wait(10000));
            QVERIFY(!w.findChild<QCheckBox*>(QStringLiteral("launch"))->isVisible());
        }
        // Gleiche Version ohne Setup-Kopie: Haken aus; anhaken legt sie beim Übernehmen wieder ab
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.95;nocopy");
        {
            SetupPlan plan(m);
            plan.setInstalled(sys::detect(m));
            QVERIFY(!plan.keepSetup);
            SetupWindow w(plan, options);
            w.show();
            w.next();
            w.next();
            QCOMPARE(w.page(), SetupWindow::Folder);
            QVERIFY(!w.keepSetupCheck()->isChecked());
            w.keepSetupCheck()->setChecked(true);
            QVERIFY(w.plan().keepSetup);
            QVERIFY(w.plan().setupCopyBytes() > 0);
            QVERIFY(Job::fromPlan(w.plan()).keepSetup);
        }
        // Neu: Optionen mit der Kopie (Vorgabe an) und ihrer Grösse
        qunsetenv("TANGENTA_SETUP_FAKE_INSTALLED");
        {
            SetupPlan plan(m);
            plan.setInstalled(sys::detect(m));
            SetupWindow w(plan, options);
            w.show();
            w.goTo(SetupWindow::Folder);
            QCheckBox* keep = w.keepSetupCheck();
            QVERIFY(keep->isChecked());
            QVERIFY2(keep->text().startsWith(QStringLiteral("Setup-Dateien für spätere Änderungen behalten (")), qPrintable(keep->text()));
            QVERIFY2(keep->text().endsWith(QLatin1String(" MB)")) || keep->text().endsWith(QLatin1String(" KB)")), qPrintable(keep->text()));
            QVERIFY(!w.findChild<QLineEdit*>(QStringLiteral("folderEdit"))->isReadOnly());
            keep->setChecked(false);
            QVERIFY(!w.plan().keepSetup);
            QVERIFY(!Job::fromPlan(w.plan()).keepSetup);
        }
        // Ältere Version: Aktualisieren mit Lizenz
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.94");
        {
            SetupPlan plan(m);
            plan.setInstalled(sys::detect(m));
            SetupWindow w(plan, options);
            w.show();
            QCOMPARE(w.plan().action, Action::Upgrade);
            w.next();
            QCOMPARE(w.page(), SetupWindow::License);
            w.licenseCheck()->setChecked(true);
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Installieren"));
        }
        // Neuere Version: nichts zu tun
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "1.2");
        {
            SetupPlan plan(m);
            plan.setInstalled(sys::detect(m));
            SetupWindow w(plan, options);
            w.show();
            QCOMPARE(w.page(), SetupWindow::Maintenance);
            QVERIFY(!w.nextButton()->isEnabled());
        }
    }

    // Bildschirmfotos aller Seiten (de, en, zh); ohne VEK_SCREENSHOT_DIR in einen Zwischenordner
    void screenshots()
    {
        const QString ui = m_ui;
        const QString target = qEnvironmentVariable("VEK_SCREENSHOT_DIR", m_tmp.filePath(QStringLiteral("shots")));
        const auto restore = qScopeGuard([] {
            setLanguage(QStringLiteral("de"));
            SetupWindow::applyAppearance(QStringLiteral("de"));
        });
        for (const QString& lang : {QStringLiteral("de"), QStringLiteral("en"), QStringLiteral("zh")}) {
            setLanguage(lang);
            SetupWindow::applyAppearance(lang);
            SetupPlan plan(Manifest::load(ui + QStringLiteral("/setup-manifest.json")));
            plan.setUiLanguage(lang);
            plan.setInstalled({});
            SetupWindow::Options options;
            options.uiFolder = ui;
            options.dryRun = true;
            options.dryRunMs = 1500;
            SetupWindow w(plan, options);
            w.show();
            const QStringList files = w.saveScreenshots(target, QStringLiteral("tst-") + lang + QLatin1Char('-'));
            QCOMPARE(files.size(), 8);
            for (const QString& f : files)
                QVERIFY(QImage(f).width() >= 760);
        }
    }
};

QTEST_MAIN(TestSetup)
#include "tst_setup.moc"
