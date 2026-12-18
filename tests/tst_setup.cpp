// Tests des eigenen Windows-Setups (src/setup, packaging/windows/setup-payload.h): Auswahl → MSI-Eigenschaften und
// FONTS, Platzbedarf, Manifest, Befehlszeile, Paketformat, Texte, Seiten im Probelauf (offscreen, ohne Installation).
// Bildschirmfotos aller Seiten (de, en, zh) mit VEK_SCREENSHOT_DIR=<ordner>.

#include "BundledFontIndex.h"
#include "DirectMlDownload.h"
#include "SetupEngine.h"
#include "SetupManifest.h"
#include "SetupPlan.h"
#include "SetupSystem.h"
#include "SetupTexts.h"
#include "SetupWindow.h"
#include "SetupWorker.h"
#include "setup-payload.h"

#include <miniz.h>

#include <QCheckBox>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFontDatabase>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QNetworkAccessManager>
#include <QNetworkProxy>
#include <QPainter>
#include <QPushButton>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTabWidget>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTest>
#include <QTreeWidget>

using namespace vek::setup;
namespace directml = vek::directml;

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
QString makeUiFolder(const QTemporaryDir& tmp, const QJsonObject& manifestJson = fixtureManifest())
{
    const QString ui = tmp.filePath(QStringLiteral("ui"));
    QDir().mkpath(ui + QStringLiteral("/slides"));
    QDir().mkpath(ui + QStringLiteral("/fonts"));
    QFile manifest(ui + QStringLiteral("/setup-manifest.json"));
    if (!manifest.open(QIODevice::WriteOnly))
        return {};
    manifest.write(QJsonDocument(manifestJson).toJson());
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

// Paket mit wählbaren Sprachen des Programms (UILANG, ROKA 18.12.2026): je 1 MB; de überspringt das Manifest
QJsonObject withUiLanguages(QJsonObject o)
{
    QJsonArray langs;
    for (const char* code : {"de", "en", "fr", "it", "es", "pt", "zh"})
        langs.append(QJsonObject{{QStringLiteral("code"), QLatin1String(code)}, {QStringLiteral("bytes"), 1e6}});
    o.insert(QStringLiteral("uiLanguages"), langs);
    return o;
}

// Kleiner HTTP-Server nur auf 127.0.0.1 (Tests laden nie aus dem Internet): liefert «file», mit Bereichen (206,
// Content-Range) oder wie ein Server ohne Bereiche (immer 200 und die ganze Datei); merkt sich die Range-Kopfzeilen
class FakeHttp : public QObject {
public:
    QByteArray file;
    bool ranges = true;
    QList<QByteArray> requests; // Range-Kopfzeile je Anfrage (leer = ohne)
    qint64 served = 0;

    FakeHttp()
    {
        connect(&m_server, &QTcpServer::newConnection, this, [this] {
            while (QTcpSocket* socket = m_server.nextPendingConnection()) {
                connect(socket, &QTcpSocket::readyRead, this, [this, socket] { handle(socket); });
                connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
            }
        });
    }
    bool listen() { return m_server.listen(QHostAddress::LocalHost); }
    QString url() const { return QStringLiteral("http://127.0.0.1:%1/microsoft.ai.directml.nupkg").arg(m_server.serverPort()); }

private:
    QTcpServer m_server;
    QHash<QTcpSocket*, QByteArray> m_buffers;

    void handle(QTcpSocket* socket)
    {
        QByteArray& buffer = m_buffers[socket];
        buffer += socket->readAll();
        const qsizetype end = buffer.indexOf("\r\n\r\n");
        if (end < 0)
            return;
        const QByteArray head = buffer.left(end);
        m_buffers.remove(socket);
        QByteArray range;
        for (const QByteArray& line : head.split('\n'))
            if (line.trimmed().toLower().startsWith("range:"))
                range = line.trimmed().mid(6).trimmed();
        requests << range;
        qint64 first = 0, last = file.size() - 1;
        const bool partial = ranges && range.startsWith("bytes=");
        if (partial) {
            const QByteArray spec = range.mid(6);
            const qsizetype dash = spec.indexOf('-');
            if (dash == 0) {
                first = std::max<qint64>(0, file.size() - spec.mid(1).toLongLong());
            } else {
                first = spec.left(dash).toLongLong();
                if (dash + 1 < spec.size())
                    last = std::min<qint64>(last, spec.mid(dash + 1).toLongLong());
            }
        }
        const QByteArray body = file.mid(first, last - first + 1);
        QByteArray response = partial ? "HTTP/1.1 206 Partial Content\r\n" : "HTTP/1.1 200 OK\r\n";
        if (partial)
            response += "Content-Range: bytes " + QByteArray::number(first) + '-' + QByteArray::number(last) + '/' + QByteArray::number(file.size()) + "\r\n";
        response += "Content-Length: " + QByteArray::number(body.size()) + "\r\nContent-Type: application/octet-stream\r\nConnection: close\r\n\r\n";
        socket->write(response);
        socket->write(body);
        served += body.size();
        socket->disconnectFromHost();
    }
};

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
        // Ältere Version: Aktualisieren mit Lizenz (Wahl «nach neuen Versionen suchen» gespeichert, sonst kommen die
        // Optionen dazu: updateCheckAndDirectMlPages)
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.94;update1");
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
    // --- Automatisch nach neuen Versionen suchen und DirectML (ROKA 16.12.2026): Plan, MSI-Eigenschaften, Befehlszeile ---
    void updateCheckAndDirectMlPlan()
    {
        const Manifest m = Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson());
        // Neu, ohne Grafikkarte: Update-Prüfung ja (Vorgabe), DirectML nicht
        SetupPlan plan(m);
        plan.setUiLanguage(QStringLiteral("de"));
        plan.setInstalled({});
        QVERIFY(plan.updateCheck);
        QVERIFY(!plan.directMlAvailable());
        QVERIFY(!plan.directMl);
        QCOMPARE(msiProp(plan, QStringLiteral("UPDATECHECK")), QStringLiteral("1"));
        QCOMPARE(msiProp(plan, QStringLiteral("DIRECTML")), QStringLiteral("0")); // nie die Custom Action des MSI
        QVERIFY(!Job::fromPlan(plan).directMl);
        // Mit Grafikkarte: DirectML vorgewählt; das Setup lädt selbst, das MSI bekommt DIRECTML=0
        InstalledState gpu;
        gpu.gpu = true;
        plan.setInstalled(gpu);
        QVERIFY(plan.directMlAvailable());
        QVERIFY(plan.directMl);
        QCOMPARE(msiProp(plan, QStringLiteral("DIRECTML")), QStringLiteral("0"));
        const Job back = Job::fromJson(QJsonDocument::fromJson(message(Job::fromPlan(plan).toJson())).object());
        QVERIFY(back.directMl);
        // Befehlszeile, auch klein geschrieben
        QStringList errors;
        QVERIFY2(plan.applyCommandLine({QStringLiteral("/quiet"), QStringLiteral("UPDATECHECK=0"), QStringLiteral("directml=0")}, &errors),
                 qPrintable(errors.join(QLatin1Char('\n'))));
        QVERIFY(!plan.updateCheck);
        QVERIFY(!plan.directMl);
        QCOMPARE(msiProp(plan, QStringLiteral("UPDATECHECK")), QStringLiteral("0"));
        QVERIFY(!Job::fromPlan(plan).directMl);
        QVERIFY(plan.applyCommandLine({QStringLiteral("UpdateCheck=1"), QStringLiteral("DIRECTML=1")}));
        QVERIFY(plan.updateCheck);
        QVERIFY(plan.directMl);
        QCOMPARE(msiProp(plan, QStringLiteral("UPDATECHECK")), QStringLiteral("1"));
        // «Zurücksetzen» bzw. typisch: DirectML wieder dabei
        plan.directMl = false;
        plan.reset();
        QVERIFY(plan.directMl);
        // Entfernen: nichts laden, keine Wahl ans MSI
        plan.action = Action::Uninstall;
        QVERIFY(!Job::fromPlan(plan).directMl);
        QCOMPARE(msiProp(plan, QStringLiteral("UPDATECHECK")), QStringLiteral("<fehlt>"));
        // Offline-Setup: lädt nichts aus dem Internet, auch nicht DirectML
        QJsonObject offline = fixtureManifest();
        offline.insert(QStringLiteral("variant"), QStringLiteral("offline"));
        SetupPlan off(Manifest::fromJson(QJsonDocument(offline).toJson()));
        off.setInstalled(gpu);
        QVERIFY(!off.directMlAvailable());
        QVERIFY(!off.directMl);
        // Aktualisieren: die bisherige Wahl; nie gefragt (bis 0.95): Vorgabe ja
        InstalledState s;
        s.installed = true;
        s.version = QStringLiteral("0.94");
        s.productCode = QStringLiteral("{11111111-1111-1111-1111-111111111111}");
        s.folder = QStringLiteral("D:\\TANGENTA");
        s.updateCheck = 0;
        SetupPlan up(m);
        up.setInstalled(s);
        QCOMPARE(up.action, Action::Upgrade);
        QVERIFY(!up.updateCheck);
        QCOMPARE(msiProp(up, QStringLiteral("UPDATECHECK")), QStringLiteral("0"));
        s.updateCheck = -1;
        SetupPlan never(m);
        never.setInstalled(s);
        QVERIFY(never.updateCheck);
        // Erkennen im Probelauf: gespeicherte Wahl (update0/update1) und Grafikkarte
        const auto restore = qScopeGuard([] {
            qunsetenv("TANGENTA_SETUP_FAKE_INSTALLED");
            qunsetenv("TANGENTA_SETUP_FAKE_GPU");
        });
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.94;update0");
        qputenv("TANGENTA_SETUP_FAKE_GPU", "1");
        InstalledState detected = sys::detect(m);
        QCOMPARE(detected.updateCheck, 0);
        QVERIFY(detected.gpu);
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.94;update1");
        QCOMPARE(sys::detect(m).updateCheck, 1);
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.94");
        qunsetenv("TANGENTA_SETUP_FAKE_GPU");
        detected = sys::detect(m);
        QCOMPARE(detected.updateCheck, -1);
        QVERIFY(!detected.gpu);
    }

    // Seiten: Option «Automatisch nach neuen Versionen suchen» mit Satz zum Datenschutz, DirectML in Zusammenfassung und
    // Register «Modelle», Laden im Probelauf; Aktualisieren ohne gespeicherte Wahl zeigt die Optionen einmal
    void updateCheckAndDirectMlPages()
    {
        setLanguage(QStringLiteral("de"));
        const Manifest m = Manifest::load(m_ui + QStringLiteral("/setup-manifest.json"));
        SetupWindow::Options options;
        options.uiFolder = m_ui;
        options.dryRun = true;
        options.dryRunMs = 400;
        {
            SetupPlan plan(m);
            plan.setUiLanguage(QStringLiteral("de"));
            InstalledState gpu;
            gpu.gpu = true;
            plan.setInstalled(gpu);
            SetupWindow w(plan, options);
            w.show();
            QVERIFY(QTest::qWaitForWindowExposed(&w));
            w.licenseCheck()->setChecked(true);
            w.next();
            QCOMPARE(w.page(), SetupWindow::Type);
            auto* parts = w.findChild<QLabel*>(QStringLiteral("typicalParts"));
            QVERIFY(parts);
            QVERIFY2(parts->text().contains(QStringLiteral("DirectML für die Grafikkarte")), qPrintable(parts->text()));
            QVERIFY(parts->text().contains(QStringLiteral("nuget.org")));
            w.chooseTypical(false);
            w.next();
            QCOMPARE(w.page(), SetupWindow::Custom);
            auto* dml = w.findChild<QCheckBox*>(QStringLiteral("directMl"));
            QVERIFY(dml);
            QVERIFY(dml->isVisible());
            QVERIFY(dml->isChecked());
            QVERIFY2(dml->text().contains(QStringLiteral("nuget.org")) && dml->text().contains(QStringLiteral("Microsoft")), qPrintable(dml->text()));
            auto* dmlNote = w.findChild<QLabel*>(QStringLiteral("directMlNote"));
            QVERIFY(dmlNote && dmlNote->isVisible());
            QVERIFY(dmlNote->text().contains(QStringLiteral("nicht quelloffen")));
            QTest::mouseClick(dml, Qt::LeftButton, {}, QPoint(8, dml->height() / 2));
            QVERIFY(!w.plan().directMl);
            QTest::mouseClick(dml, Qt::LeftButton, {}, QPoint(8, dml->height() / 2));
            QVERIFY(w.plan().directMl);
            // Zurücksetzen: Haken folgt dem Plan
            dml->setChecked(false);
            QTest::mouseClick(w.findChild<QPushButton*>(QStringLiteral("resetButton")), Qt::LeftButton);
            QVERIFY(dml->isChecked());
            QVERIFY(w.plan().directMl);
            w.next();
            QCOMPARE(w.page(), SetupWindow::Folder);
            auto* update = w.findChild<QCheckBox*>(QStringLiteral("updateCheck"));
            QVERIFY(update);
            QVERIFY(update->isVisible());
            QVERIFY(update->isChecked());
            QCOMPARE(update->text(), QStringLiteral("Automatisch nach neuen Versionen suchen"));
            auto* updateNote = w.findChild<QLabel*>(QStringLiteral("updateCheckNote"));
            QVERIFY(updateNote && updateNote->isVisible());
            QVERIFY2(updateNote->text().contains(QStringLiteral("nur die Programmversion an api.github.com")), qPrintable(updateNote->text()));
            QTest::mouseClick(update, Qt::LeftButton, {}, QPoint(8, update->height() / 2));
            QVERIFY(!w.plan().updateCheck);
            QCOMPARE(msiProp(w.plan(), QStringLiteral("UPDATECHECK")), QStringLiteral("0"));
            w.folderEdit()->setText(QDir::toNativeSeparators(m_tmp.filePath(QStringLiteral("ZielDml"))));
            QSignalSpy done(&w, &SetupWindow::installationFinished);
            QStringList statuses;
            w.next();
            QCOMPARE(w.page(), SetupWindow::Progress);
            connect(w.engine(), &Engine::status, this, [&statuses](const QString& kind, const QString& detail) { statuses << kind + QLatin1Char(':') + detail; });
            QVERIFY(done.wait(10000));
            QCOMPARE(done.first().first().toInt(), 0);
            QVERIFY2(statuses.contains(QStringLiteral("download:DirectML")), qPrintable(statuses.join(QLatin1Char(' '))));
        }
        // Ohne Grafikkarte: kein DirectML-Haken, keine Zeile in der Zusammenfassung
        {
            SetupPlan plan(m);
            plan.setUiLanguage(QStringLiteral("de"));
            plan.setInstalled({});
            SetupWindow w(plan, options);
            w.show();
            w.licenseCheck()->setChecked(true);
            w.next();
            QVERIFY(!w.findChild<QLabel*>(QStringLiteral("typicalParts"))->text().contains(QStringLiteral("DirectML")));
            w.chooseTypical(false);
            w.next();
            QVERIFY(!w.findChild<QCheckBox*>(QStringLiteral("directMl"))->isVisible());
        }
        // Aktualisieren von einer Fassung ohne gespeicherte Wahl: einmal die Seite mit den Optionen
        const auto restore = qScopeGuard([] { qunsetenv("TANGENTA_SETUP_FAKE_INSTALLED"); });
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
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Weiter"));
            w.next();
            QCOMPARE(w.page(), SetupWindow::Folder);
            QVERIFY(w.findChild<QCheckBox*>(QStringLiteral("updateCheck"))->isChecked());
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Installieren"));
        }
        // mit gespeicherter Wahl: wie bisher direkt installieren, die Wahl bleibt
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.94;update0");
        {
            SetupPlan plan(m);
            plan.setInstalled(sys::detect(m));
            QVERIFY(!plan.updateCheck);
            SetupWindow w(plan, options);
            w.show();
            w.next();
            w.licenseCheck()->setChecked(true);
            QCOMPARE(w.nextButton()->text(), QStringLiteral("Installieren"));
        }
    }

    // DirectML aus dem NuGet-Paket über einen lokalen Server (nie ein echter Download): Teilabruf nur von Verzeichnis,
    // DLL und Lizenz; Server ohne Bereiche: das ganze Paket; falsche Prüfsumme und Abbruch legen nichts ab
    void directMlRangeDownload()
    {
        // Paket wie Microsoft.AI.DirectML: die gesuchte DLL gepackt, eine grosse andere (ungepackt), die Lizenz
        QByteArray dll(400000, Qt::Uninitialized);
        quint32 x = 4711;
        for (char& c : dll) {
            x = x * 1103515245u + 12345u;
            c = char((x >> 16) % 11);
        }
        QByteArray other(3000000, Qt::Uninitialized);
        for (char& c : other) {
            x = x * 1103515245u + 12345u;
            c = char(x >> 24);
        }
        const QByteArray license = "MICROSOFT SOFTWARE LICENSE TERMS (Probe)\n";
        mz_zip_archive zip{};
        QVERIFY(mz_zip_writer_init_heap(&zip, 0, 0));
        QVERIFY(mz_zip_writer_add_mem(&zip, "bin/arm64-win/DirectML.dll", other.constData(), size_t(other.size()), MZ_NO_COMPRESSION));
        QVERIFY(mz_zip_writer_add_mem(&zip, "bin/x64-win/DirectML.dll", dll.constData(), size_t(dll.size()), MZ_BEST_COMPRESSION));
        QVERIFY(mz_zip_writer_add_mem(&zip, "LICENSE.txt", license.constData(), size_t(license.size()), MZ_BEST_COMPRESSION));
        for (int i = 0; i < 40; ++i) {
            const QByteArray name = QByteArray("include/padding-") + QByteArray::number(i) + ".h";
            QVERIFY(mz_zip_writer_add_mem(&zip, name.constData(), "x", 1, MZ_NO_COMPRESSION));
        }
        void* buffer = nullptr;
        size_t size = 0;
        QVERIFY(mz_zip_writer_finalize_heap_archive(&zip, &buffer, &size));
        FakeHttp server;
        server.file = QByteArray(static_cast<const char*>(buffer), qsizetype(size));
        mz_zip_writer_end(&zip);
        mz_free(buffer);
        QVERIFY(server.listen());

        directml::Source source;
        source.version = QStringLiteral("1.15.4");
        source.url = server.url();
        source.packageBytes = server.file.size();
        source.entry = QStringLiteral("bin/x64-win/DirectML.dll");
        source.sha256 = QCryptographicHash::hash(dll, QCryptographicHash::Sha256).toHex();
        source.bytes = dll.size();
        source.packed = dll.size() / 2;
        source.licenseEntry = QStringLiteral("LICENSE.txt");
        source.licenseSha256 = QCryptographicHash::hash(license, QCryptographicHash::Sha256).toHex();
        source.licenseBytes = license.size();
        source.licenseFile = QStringLiteral("DirectML-LICENSE.txt");
        // Die festen Angaben (packaging/third-party-downloads.json → directml-source.h)
        const directml::Source fixed = directml::source();
        QVERIFY(fixed.url.startsWith(QStringLiteral("https://api.nuget.org/")));
        QCOMPARE(fixed.entry, QStringLiteral("bin/x64-win/DirectML.dll"));
        QCOMPARE(fixed.sha256.size(), 64);
        QVERIFY(fixed.packed > 0 && fixed.packed < fixed.bytes && fixed.bytes < fixed.packageBytes);

        QNetworkAccessManager net;
        net.setProxy(QNetworkProxy::NoProxy);
        QTemporaryDir dir;
        QString error;
        QStringList log;
        qint64 lastDone = 0, lastTotal = 0;
        const auto progress = [&lastDone, &lastTotal](qint64 done, qint64 total) {
            lastDone = done;
            lastTotal = total;
        };
        // 1. Teilabruf: nur Ende, DLL und Lizenz, weit weniger als das Paket
        QVERIFY2(directml::fetch(&net, dir.path(), source, progress, {}, &error, &log), qPrintable(error + QLatin1Char('|') + log.join(QLatin1Char('|'))));
        QVERIFY2(log.join(QLatin1Char('|')).contains(QStringLiteral("Teilabruf")), qPrintable(log.join(QLatin1Char('|'))));
        QVERIFY(directml::present(dir.path(), source));
        QFile placed(dir.filePath(QStringLiteral("DirectML.dll")));
        QVERIFY(placed.open(QIODevice::ReadOnly));
        QCOMPARE(placed.readAll(), dll);
        placed.close();
        QFile lic(dir.filePath(QStringLiteral("DirectML-LICENSE.txt")));
        QVERIFY(lic.open(QIODevice::ReadOnly));
        QCOMPARE(lic.readAll(), license);
        lic.close();
        QVERIFY(!QFileInfo::exists(dir.filePath(QStringLiteral("DirectML.dll.part"))));
        QVERIFY(server.requests.size() >= 3);
        for (const QByteArray& range : std::as_const(server.requests))
            QVERIFY2(range.startsWith("bytes="), range.constData());
        QVERIFY2(server.served < server.file.size() / 2, qPrintable(QString::number(server.served)));
        QVERIFY(lastTotal > 0 && lastDone <= lastTotal);

        // 2. Server ohne Bereiche: Abbruch nach dem Kopf, dann das ganze Paket
        QTemporaryDir dir2;
        server.ranges = false;
        server.requests.clear();
        log.clear();
        QVERIFY2(directml::fetch(&net, dir2.path(), source, {}, {}, &error, &log), qPrintable(error));
        QVERIFY2(log.join(QLatin1Char('|')).contains(QStringLiteral("ganzes Paket")), qPrintable(log.join(QLatin1Char('|'))));
        QVERIFY(directml::present(dir2.path(), source));
        QVERIFY(!QFileInfo::exists(dir2.filePath(QStringLiteral("DirectML.nupkg.part"))));
        QCOMPARE(server.requests.size(), 2);
        QVERIFY(server.requests.at(0).startsWith("bytes="));
        QVERIFY(server.requests.at(1).isEmpty());

        // 3. Falsche Prüfsumme: nichts abgelegt; eine veränderte Datei gilt nicht als vorhanden
        server.ranges = true;
        QTemporaryDir dir3;
        directml::Source wrong = source;
        wrong.sha256 = QByteArray(64, 'a');
        error.clear();
        QVERIFY(!directml::fetch(&net, dir3.path(), wrong, {}, {}, &error));
        QVERIFY2(error.contains(QStringLiteral("Prüfsumme")), qPrintable(error));
        QVERIFY(!QFileInfo::exists(dir3.filePath(QStringLiteral("DirectML.dll"))));
        QVERIFY(!directml::present(dir.path(), wrong));

        // 4. Abgebrochen: nichts abgelegt
        QTemporaryDir dir4;
        error.clear();
        QVERIFY(!directml::fetch(&net, dir4.path(), source, {}, [] { return true; }, &error));
        QCOMPARE(error, QStringLiteral("abgebrochen"));
        QVERIFY(!QFileInfo::exists(dir4.filePath(QStringLiteral("DirectML.dll"))));

        // 5. Kein Server: Fehler, kein Absturz
        directml::Source gone = source;
        gone.url = QStringLiteral("http://127.0.0.1:1/nichts.nupkg");
        QTemporaryDir dir5;
        error.clear();
        QVERIFY(!directml::fetch(&net, dir5.path(), gone, {}, {}, &error));
        QVERIFY(!error.isEmpty());
    }

    // --- Sprachen des Programms wählbar (UILANG, ROKA 18.12.2026): Plan, Befehlszeile, Aktualisieren, Register ---
    void uiLanguagePlan()
    {
        const Manifest m = Manifest::fromJson(QJsonDocument(withUiLanguages(fixtureManifest())).toJson());
        QCOMPARE(m.uiLanguageCodes(), (QStringList{QStringLiteral("en"), QStringLiteral("fr"), QStringLiteral("it"), QStringLiteral("es"),
                                                   QStringLiteral("pt"), QStringLiteral("zh")}));
        const qint64 mb = 1024 * 1024;
        // Typisch: alle Sprachen des Programms, Vorlagen in der Sprache von Windows
        SetupPlan plan(m);
        plan.setUiLanguage(QStringLiteral("fr"));
        QCOMPARE(msiProp(plan, QStringLiteral("UILANG")), QStringLiteral("All"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("en")); // fr-Vorlagen fehlen im Testpaket
        QCOMPARE(plan.programBytes(), 300 * mb + qint64(6e6));
        // Angepasst: nur Französisch dazu (Biel), Vorlagen unabhängig davon
        plan.typical = false;
        plan.uiLangs = {QStringLiteral("fr")};
        plan.templateLangs = {QStringLiteral("de"), QStringLiteral("en")};
        QCOMPARE(msiProp(plan, QStringLiteral("UILANG")), QStringLiteral("fr"));
        QCOMPARE(msiProp(plan, QStringLiteral("TEMPLATELANG")), QStringLiteral("All"));
        QCOMPARE(plan.programBytes(), 300 * mb + qint64(1e6));
        plan.uiLangs = {QStringLiteral("zh"), QStringLiteral("en")};
        QCOMPARE(msiProp(plan, QStringLiteral("UILANG")), QStringLiteral("en,zh")); // Paketreihenfolge
        plan.uiLangs.clear();
        QCOMPARE(msiProp(plan, QStringLiteral("UILANG")), QStringLiteral("de")); // nur Deutsch, das immer dabei ist
        // Pakete ohne wählbare Sprachen: keine Eigenschaft
        SetupPlan old(Manifest::fromJson(QJsonDocument(fixtureManifest()).toJson()));
        QCOMPARE(msiProp(old, QStringLiteral("UILANG")), QStringLiteral("<fehlt>"));
        QCOMPARE(old.programBytes(), 300 * mb);

        // Befehlszeile: UiLang=… wie TemplateLang=…
        SetupPlan cmd(m);
        cmd.setUiLanguage(QStringLiteral("de"));
        QStringList errors;
        QVERIFY(cmd.applyCommandLine({QStringLiteral("UiLang=de,fr"), QStringLiteral("TemplateLang=de,en")}, &errors));
        QCOMPARE(msiProp(cmd, QStringLiteral("UILANG")), QStringLiteral("fr"));
        QCOMPARE(msiProp(cmd, QStringLiteral("TEMPLATELANG")), QStringLiteral("All"));
        QVERIFY(cmd.applyCommandLine({QStringLiteral("UILANG=\"All\"")}, &errors));
        QCOMPARE(msiProp(cmd, QStringLiteral("UILANG")), QStringLiteral("All"));
        QVERIFY(cmd.applyCommandLine({QStringLiteral("uilang=None")}, &errors));
        QCOMPARE(msiProp(cmd, QStringLiteral("UILANG")), QStringLiteral("de"));
        QVERIFY(cmd.applyCommandLine({QStringLiteral("UiLang=IT;es")}, &errors));
        QCOMPARE(msiProp(cmd, QStringLiteral("UILANG")), QStringLiteral("it,es"));
        QVERIFY(cmd.applyCommandLine({QStringLiteral("UiLang=")}, &errors)); // leer: bleibt
        QCOMPARE(msiProp(cmd, QStringLiteral("UILANG")), QStringLiteral("it,es"));
        QVERIFY(errors.isEmpty());
        QVERIFY(!cmd.applyCommandLine({QStringLiteral("UiLang=nl")}, &errors));
        QVERIFY(errors.join(QLatin1Char(' ')).contains(QStringLiteral("nl")));
        QCOMPARE(cmd.extraProperties.value(QStringLiteral("UiLang"), QStringLiteral("-")), QStringLiteral("-")); // nicht doppelt ans MSI
        QCOMPARE(cmd.msiCommandLine().count(QStringLiteral("UILANG=")), 1);

        // Aktualisieren und Ändern: die bisherige Auswahl (Registry UiLanguages); fehlt sie (bis 0.96): alle
        InstalledState s;
        s.installed = true;
        s.version = QStringLiteral("0.95");
        s.folder = QStringLiteral("C:\\Program Files\\TANGENTA");
        s.uiLangs = QStringLiteral("fr,it");
        SetupPlan up(m);
        up.setUiLanguage(QStringLiteral("de"));
        up.setInstalled(s);
        QCOMPARE(up.action, Action::Upgrade);
        QCOMPARE(msiProp(up, QStringLiteral("UILANG")), QStringLiteral("fr,it"));
        s.sameVersion = true;
        s.uiLangs = QStringLiteral("de");
        SetupPlan mod(m);
        mod.setInstalled(s);
        QCOMPARE(mod.action, Action::Modify);
        QCOMPARE(msiProp(mod, QStringLiteral("UILANG")), QStringLiteral("de"));
        s.uiLangs.clear();
        SetupPlan older(m);
        older.setInstalled(s);
        QCOMPARE(msiProp(older, QStringLiteral("UILANG")), QStringLiteral("All"));
    }

    void uiLanguageTab()
    {
        QTemporaryDir tmp;
        const QString ui = makeUiFolder(tmp, withUiLanguages(fixtureManifest()));
        QVERIFY(!ui.isEmpty());
        setLanguage(QStringLiteral("de"));
        SetupPlan plan(Manifest::load(ui + QStringLiteral("/setup-manifest.json")));
        plan.setUiLanguage(QStringLiteral("de"));
        plan.setInstalled({});
        SetupWindow::Options options;
        options.uiFolder = ui;
        options.dryRun = true;
        SetupWindow w(plan, options);
        w.show();
        QVERIFY(QTest::qWaitForWindowExposed(&w));
        QTest::mouseClick(w.licenseCheck(), Qt::LeftButton, {}, QPoint(8, w.licenseCheck()->height() / 2));
        QTest::mouseClick(w.nextButton(), Qt::LeftButton);
        w.chooseTypical(false);
        QTest::mouseClick(w.nextButton(), Qt::LeftButton);
        QCOMPARE(w.page(), SetupWindow::Custom);
        QCOMPARE(w.tabs()->tabText(2), QStringLiteral("Sprachen und Vorlagen"));
        w.tabs()->setCurrentIndex(2);
        // Deutsch immer dabei (nicht abwählbar), die übrigen wie typisch angehakt
        auto* german = w.findChild<QCheckBox*>(QStringLiteral("uiLang-de"));
        QVERIFY(german);
        QVERIFY(german->isChecked());
        QVERIFY(!german->isEnabled());
        for (const QString& code : plan.manifest().uiLanguageCodes()) {
            auto* check = w.findChild<QCheckBox*>(QStringLiteral("uiLang-") + code);
            QVERIFY2(check && check->isChecked() && check->isVisible(), qPrintable(code));
        }
        QVERIFY(w.findChild<QLabel*>(QStringLiteral("languagesHint")));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("UILANG")), QStringLiteral("All"));
        // Chinesisch und Portugiesisch abwählen: Vorlagen bleiben, wie sie sind
        for (const char* code : {"zh", "pt"}) {
            auto* check = w.findChild<QCheckBox*>(QStringLiteral("uiLang-") + QLatin1String(code));
            QTest::mouseClick(check, Qt::LeftButton, {}, QPoint(8, check->height() / 2));
            QVERIFY(!check->isChecked());
        }
        QCOMPARE(msiProp(w.plan(), QStringLiteral("UILANG")), QStringLiteral("en,fr,it,es"));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("TEMPLATELANG")), QStringLiteral("de"));
        // Französische Vorlagen gibt es im Testpaket nicht; Englisch dazu ändert die Sprachen des Programms nicht
        auto* en = w.findChild<QCheckBox*>(QStringLiteral("templateLang-en"));
        QTest::mouseClick(en, Qt::LeftButton, {}, QPoint(8, en->height() / 2));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("TEMPLATELANG")), QStringLiteral("All"));
        QCOMPARE(msiProp(w.plan(), QStringLiteral("UILANG")), QStringLiteral("en,fr,it,es"));
        const QString shots = qEnvironmentVariable("VEK_SCREENSHOT_DIR");
        if (!shots.isEmpty())
            w.grab().save(shots + QStringLiteral("/tst-setup-uilang.png"));
        // Zurücksetzen: wieder alle
        QTest::mouseClick(w.findChild<QPushButton*>(QStringLiteral("resetButton")), Qt::LeftButton);
        QCOMPARE(msiProp(w.plan(), QStringLiteral("UILANG")), QStringLiteral("All"));
        QVERIFY(w.findChild<QCheckBox*>(QStringLiteral("uiLang-zh"))->isChecked());
    }

    // --- Baunummer (4. Feld der Dateiversion) und DirectML im Offline-Setup (ROKA 18.12.2026) ---
    void buildNumberAndDirectMl()
    {
        const auto restore = qScopeGuard([] {
            qunsetenv("TANGENTA_SETUP_FAKE_INSTALLED");
            qunsetenv("TANGENTA_SETUP_FAKE_GPU");
        });
        QJsonObject o = fixtureManifest();
        o.insert(QStringLiteral("build"), 8400);
        const Manifest m = Manifest::fromJson(QJsonDocument(o).toJson());
        QCOMPARE(m.build, 8400);
        const auto actionFor = [&m](const char* fake) {
            qputenv("TANGENTA_SETUP_FAKE_INSTALLED", fake);
            SetupPlan plan(m);
            plan.setInstalled(sys::detect(m));
            return plan.action;
        };
        QCOMPARE(actionFor("0.95;build=8300"), Action::Upgrade); // neuer Bau derselben Version: Aktualisieren
        QCOMPARE(actionFor("0.95;build=8400"), Action::Modify);
        QCOMPARE(actionFor("0.95"), Action::Modify); // Baunummer unbekannt (bis 0.96): ProductCode entscheidet
        QCOMPARE(actionFor("0.94;build=9000"), Action::Upgrade);

        // Offline-Setup mit DirectML: mit Grafikkarte typisch dabei
        QJsonObject off = fixtureManifest();
        off.insert(QStringLiteral("variant"), QStringLiteral("offline"));
        off.insert(QStringLiteral("directMl"), true);
        const Manifest mo = Manifest::fromJson(QJsonDocument(off).toJson());
        QVERIFY(mo.offline() && mo.directMlEmbedded);
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "");
        qputenv("TANGENTA_SETUP_FAKE_GPU", "1");
        SetupPlan fresh(mo);
        fresh.setInstalled(sys::detect(mo));
        QVERIFY(fresh.directMlAvailable());
        QVERIFY(fresh.directMl);
        Job j = Job::fromPlan(fresh);
        QVERIFY(j.directMl && !j.removeDirectMl);
        QCOMPARE(msiProp(fresh, QStringLiteral("DIRECTML")), QStringLiteral("0")); // das Setup legt sie selbst ab
        // Älteres Offline-Setup ohne DirectML im Paket: nicht angeboten
        off.remove(QStringLiteral("directMl"));
        const Manifest oldOffline = Manifest::fromJson(QJsonDocument(off).toJson());
        SetupPlan older(oldOffline);
        older.setInstalled(sys::detect(oldOffline));
        QVERIFY(!older.directMlAvailable());
        QVERIFY(!older.directMl);

        // Aktualisieren ohne erkannte Grafikkarte, DirectML.dll liegt schon da: bleibt (VM-Test 18.12.)
        qputenv("TANGENTA_SETUP_FAKE_GPU", "0");
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.94;directml");
        SetupPlan up(mo);
        up.setInstalled(sys::detect(mo));
        QCOMPARE(up.action, Action::Upgrade);
        QVERIFY(!up.directMlAvailable());
        QVERIFY(up.directMlOffered());
        QVERIFY(up.directMl);
        up.reset();
        QVERIFY(up.directMl);
        j = Job::fromPlan(up);
        QVERIFY(j.directMl && !j.removeDirectMl);
        // Abgewählt (Haken oder DIRECTML=0): entfernen
        QVERIFY(up.applyCommandLine({QStringLiteral("DIRECTML=0")}));
        j = Job::fromPlan(up);
        QVERIFY(!j.directMl && j.removeDirectMl);
        const Job back = Job::fromJson(QJsonDocument::fromJson(message(j.toJson())).object());
        QVERIFY(back.removeDirectMl && !back.directMl);
        // Neu installieren: nichts zu entfernen
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "");
        SetupPlan none(mo);
        none.setInstalled(sys::detect(mo));
        none.directMl = false;
        QVERIFY(!Job::fromPlan(none).removeDirectMl);
    }

    // --- «--uninstall /passive», «--repair /passive», «--uninstall /quiet»: nur Plan und Aktion (VM-Test 18.12.2026) ---
    void maintenanceSwitchesPassiveQuiet()
    {
        const auto restore = qScopeGuard([] { qunsetenv("TANGENTA_SETUP_FAKE_INSTALLED"); });
        const Manifest m = Manifest::load(m_ui + QStringLiteral("/setup-manifest.json"));
        QCOMPARE(SetupPlan::maintenanceSwitch({QStringLiteral("--uninstall"), QStringLiteral("/passive")}), QStringLiteral("uninstall"));
        QCOMPARE(SetupPlan::maintenanceSwitch({QStringLiteral("/X")}), QStringLiteral("uninstall"));
        QCOMPARE(SetupPlan::maintenanceSwitch({QStringLiteral("/repair"), QStringLiteral("/quiet")}), QStringLiteral("repair"));
        QCOMPARE(SetupPlan::maintenanceSwitch({QStringLiteral("/quiet")}), QString());
        // Fenster mit /passive: die Wahl gilt, bevor die Installation startet (nichts läuft: Probelauf, keine Ereignisschleife)
        const auto passive = [this, &m](const char* fake, const QStringList& args) {
            qputenv("TANGENTA_SETUP_FAKE_INSTALLED", fake);
            SetupPlan plan(m);
            plan.setUiLanguage(QStringLiteral("de"));
            plan.setInstalled(sys::detect(m));
            SetupWindow::Options options;
            options.uiFolder = m_ui;
            options.dryRun = true;
            options.passive = true;
            options.preselect = SetupPlan::maintenanceSwitch(args);
            SetupWindow w(plan, options);
            return std::make_pair(w.plan().action, msiProp(w.plan(), QStringLiteral("REMOVE")) + QLatin1Char('|') + msiProp(w.plan(), QStringLiteral("REINSTALLMODE")));
        };
        auto r = passive("0.95", {QStringLiteral("--uninstall"), QStringLiteral("/passive")});
        QCOMPARE(r.first, Action::Uninstall);
        QCOMPARE(r.second, QStringLiteral("ALL|<fehlt>"));
        r = passive("0.95", {QStringLiteral("--repair"), QStringLiteral("/passive")});
        QCOMPARE(r.first, Action::Repair);
        QCOMPARE(r.second, QStringLiteral("<fehlt>|vemus"));
        r = passive("0.94", {QStringLiteral("--repair"), QStringLiteral("/passive")}); // andere Version: Aktualisieren
        QCOMPARE(r.first, Action::Upgrade);
        r = passive("0.95", {QStringLiteral("/passive")}); // ohne Schalter: Ändern wie bisher
        QCOMPARE(r.first, Action::Modify);
        // Still (/quiet, SetupWorker::runQuiet): dieselbe Wahl
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "0.95");
        SetupPlan quiet(m);
        quiet.setInstalled(sys::detect(m));
        QVERIFY(quiet.applyMaintenance(SetupPlan::maintenanceSwitch({QStringLiteral("--uninstall"), QStringLiteral("/quiet")})));
        QCOMPARE(quiet.action, Action::Uninstall);
        QCOMPARE(Job::fromPlan(quiet).properties.value(0).first, QStringLiteral("REMOVE"));
        qputenv("TANGENTA_SETUP_FAKE_INSTALLED", "");
        SetupPlan nothing(m);
        nothing.setInstalled(sys::detect(m));
        QVERIFY(!nothing.applyMaintenance(QStringLiteral("uninstall"))); // nichts installiert: nichts zu tun
        QCOMPARE(nothing.action, Action::Install);
    }

    // Baunummer im Kopf des Setups (ROKA 18.12.2026): «Version 0.95 · Build 673»
    void buildNumberInHeader()
    {
        QJsonObject o = fixtureManifest();
        o.insert(QStringLiteral("build"), 673);
        QTemporaryDir tmp;
        const QString ui = makeUiFolder(tmp, o);
        setLanguage(QStringLiteral("de"));
        SetupPlan plan(Manifest::load(ui + QStringLiteral("/setup-manifest.json")));
        plan.setInstalled({});
        SetupWindow::Options options;
        options.uiFolder = ui;
        options.dryRun = true;
        SetupWindow w(plan, options);
        bool found = false;
        for (QLabel* label : w.findChildren<QLabel*>())
            found = found || label->text() == QStringLiteral("Version 0.95 · Build 673");
        QVERIFY(found);
    }
};

QTEST_MAIN(TestSetup)
#include "tst_setup.moc"
