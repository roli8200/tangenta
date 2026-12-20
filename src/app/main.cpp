#include "tangenta-build.h" // VEK_BUILD_TEXT (CMakeLists.txt)
#include "BundledFonts.h"
#include "DirectMlOffer.h"
#include "FontBox.h"
#include "FontInstallDialog.h"
#include "Language.h"
#include "MainWindow.h"
#include "Options.h"
#include "Perspective.h"
#include "SingleInstance.h"
#include "SimpleHints.h"
#include "Splash.h"
#include "StartupTrace.h"
#include "TangentaStyle.h"
#include "TemplateRefresh.h"
#include "Theme.h"
#include "UiScale.h"

#include <QUrl>
#include <QApplication>
#include <QCoreApplication>
#include <QElapsedTimer>

#include <algorithm>
#include <memory>
#include <optional>
#include <cstdio>
#include <cstdlib>
#include <QDir>
#include <QFileInfo>
#include <QFileOpenEvent>
#include <QFontDatabase>
#include <QIcon>
#include <QTimer>

int main(int argc, char* argv[])
{
    // Schriften still installieren/entfernen (Setup, Deinstallation, erhöhter Hilfsprozess des Dialogs): ohne Oberfläche
    for (int i = 1; i < argc; ++i) {
        const QByteArray a(argv[i]);
        // Hilfe und unbekannte Optionen: Text ausgeben, nie ein Fenster (früher galt «--help» als Dateiname und das
        // Hauptfenster ging auf)
        static const QList<QByteArray> known = {"--install-fonts", "--remove-fonts", "--apply-fonts", "--template-refresh",
                                                "--template-shrink-images",
                                                "--fonts-dialog", "--mcp", "--startup-trace", "--screen", "--new-instance"};
        if (a == "--help" || a == "-h" || a == "/?" || a == "--version") {
            std::fputs("TANGENTA " VEK_VERSION " Build " VEK_BUILD_TEXT VEK_RELEASE_SUFFIX "\n"
                       "  tangenta [Datei …]                 Dateien oder tangenta:-Links öffnen\n"
                       "  tangenta --mcp[=PORT]              MCP-Schnittstelle einschalten\n"
                       "  tangenta --template-refresh …      Vorlagen-Werkzeug (Vorschaubild, Bericht; ohne Fenster)\n"
                       "  tangenta --template-shrink-images … Vorlagenbilder auf Druckauflösung (ohne Fenster)\n"
                       "  tangenta --startup-trace DATEI     Startzeiten messen (ohne Bildschirm) und beenden\n"
                       "  tangenta --install-fonts|--remove-fonts|--apply-fonts …   Schriften (Setup)\n",
                       stdout);
            return 0;
        }
        if (a.startsWith("--") && !known.contains(a) && !a.startsWith("--mcp=")) {
            std::fprintf(stderr, "TANGENTA: unbekannte Option %s (--help zeigt die Möglichkeiten)\n", a.constData());
            return 2;
        }
        if (a == "--install-fonts" || a == "--remove-fonts" || a == "--apply-fonts") {
            QCoreApplication core(argc, argv);
            return vek::bundledfonts::runCommandLine(QCoreApplication::arguments());
        }
        // Vorlagen-Werkzeug (ROKA 07.12.2026, TemplateRefresh.h): Vorschaubild neu, Seitenbilder, Bericht; nie ein Fenster
        if (a == "--template-refresh" || a == "--template-shrink-images") {
            vek::templaterefresh::prepareEnvironment();
            QApplication::setOrganizationName(QStringLiteral("Tangenta"));
            QApplication::setApplicationName(QStringLiteral("Tangenta"));
            QApplication tool(argc, argv);
            QApplication::setApplicationVersion(QStringLiteral(VEK_VERSION));
            return a == "--template-refresh" ? vek::templaterefresh::run(QApplication::arguments())
                                             : vek::templaterefresh::runShrinkImages(QApplication::arguments());
        }
    }
    // Startmessung (ROKA 17.12.2026): normaler Start, aber ohne Bildschirm; schreibt die Zeiten je Phase und beendet sich,
    // sobald das Hauptfenster steht und ruhig ist. Fehlt die Datei, gilt das Argument als Fehler.
    QString traceFile;
    for (int i = 1; i < argc; ++i)
        if (QByteArray(argv[i]) == "--startup-trace") {
            if (i + 1 >= argc) {
                std::fputs("TANGENTA: --startup-trace braucht eine Datei\n", stderr);
                return 2;
            }
            traceFile = QString::fromLocal8Bit(argv[i + 1]);
        }
    // «--screen» dazu: mit dem echten Bildschirm messen (Fenster erscheint kurz), so wie es der Benutzer erlebt
    bool traceOnScreen = false;
    for (int i = 1; i < argc; ++i)
        if (QByteArray(argv[i]) == "--screen")
            traceOnScreen = true;
    if (!traceFile.isEmpty()) {
        vek::startuptrace::begin(traceFile);
        if (!traceOnScreen) {
            qputenv("QT_QPA_PLATFORM", "offscreen");
            if (qEnvironmentVariableIsEmpty("QT_QPA_FONTDIR"))
                qputenv("QT_QPA_FONTDIR", "C:/Windows/Fonts");
        }
    }
    QApplication::setOrganizationName(QStringLiteral("Tangenta"));
    QApplication::setApplicationName(QStringLiteral("Tangenta"));
    vek::applyInterfaceScale();
    std::optional<vek::startuptrace::Scope> appPhase(std::in_place, "QApplication und Stil");
    QApplication app(argc, argv);
    QApplication::setStyle(new vek::TangentaStyle);
    // Farbschema (Optionen > Arbeitsbereich > Allgemein) vor dem ersten Fenster; Hell lässt Stil und Palette unberührt
    vek::theme::applySetting();
    appPhase.reset();
    // Nur ein laufendes TANGENTA (ROKA 20.12.2026): läuft schon eines, bekommt es die Dateien und dieser Start endet; sonst
    // hören wir, bis das Hauptfenster bereit ist (macOS: Finder startet das Programm ohnehin nur einmal)
    std::unique_ptr<vek::SingleInstance> single;
#ifndef Q_OS_MACOS
    if (traceFile.isEmpty()) {
        QStringList files;
        if (vek::SingleInstance::parseArguments(QApplication::arguments().mid(1), QDir::currentPath(), &files)) {
            vek::startuptrace::Scope phase("Einzelinstanz");
            single = std::make_unique<vek::SingleInstance>(vek::SingleInstance::defaultServerName());
            const auto role = single->start(files);
            if (role == vek::SingleInstance::Role::Forwarded)
                return 0;
            if (role != vek::SingleInstance::Role::Primary)
                single.reset();
        }
    }
#endif
    QApplication::setApplicationDisplayName(QStringLiteral("TANGENTA"));
    QApplication::setDesktopFileName(QStringLiteral("tangenta"));
    QApplication::setApplicationVersion(QStringLiteral(VEK_VERSION));

    // Oberfläche in der gewählten Sprache (Ansicht > Sprache), sonst in der des Systems
    {
        vek::startuptrace::Scope phase("Übersetzungen");
        vek::installTranslations();
    }

    // Kleine Grössen haben eigene, kräftigere Schnitte; das SVG deckt alles Grössere ab
    QIcon icon(QStringLiteral(":/brand/tangenta.svg"));
    for (int size : {16, 24, 32, 48, 64, 128, 256})
        icon.addFile(QStringLiteral(":/brand/tangenta-%1.png").arg(size), QSize(size, size));
    QApplication::setWindowIcon(icon);

    // Vom Setup am Ende geöffnet: nur die Auswahl der mitgelieferten Schriften
    if (QApplication::arguments().contains(QLatin1String("--fonts-dialog"))) {
        if (!vek::FontInstallDialog::available())
            return 0;
        vek::FontInstallDialog dialog;
        dialog.show();
        dialog.raise();
        dialog.activateWindow();
        return dialog.exec() == QDialog::Accepted ? 0 : 1;
    }

    // Beim Anlegen und Öffnen nach der Perspektive fragen: nur im Programm selbst (nie in Werkzeugen ohne Fenster, Tests)
    vek::perspective::setAskEnabled(true);
    // Hinweise beim ersten Arbeiten in «Einfach»: ebenso nur im Programm mit Bildschirm
    vek::SimpleHints::setEnabled(QGuiApplication::platformName() != QLatin1String("offscreen"));

    // Startbild, solange das Hauptfenster aufgebaut wird (mindestens kurz, damit es nicht nur aufblitzt)
    QElapsedTimer started;
    started.start();
    if (vek::startuptrace::active()) {
        // nur für die Messung getrennt: der erste Zugriff auf die Schriftdatenbank fällt sonst ins Startbild
        vek::startuptrace::Scope phase("Schriftdatenbank (erster Zugriff, Messung)");
        QFontDatabase::families();
    }
    std::optional<vek::startuptrace::Scope> splashPhase(std::in_place, "Startbild");
    vek::startuptrace::Steps splashSteps;
    splashSteps.next("Startbild: anlegen");
    vek::SplashScreen splash;
    splashSteps.next("Startbild: show");
    splash.show();
    splashSteps.next("Startbild: Status");
    splash.setStatus(QObject::tr("Wird gestartet …"));
    splashSteps.done();
    splashPhase.reset();
    std::optional<vek::startuptrace::Scope> windowPhase(std::in_place, "Hauptfenster aufbauen");
    vek::MainWindow window;
    windowPhase.reset();
    // Startparameter: --mcp[=PORT] schaltet die MCP-Schnittstelle ein; übrige Argumente sind Dateien
    QStringList args;
    int mcpPort = -1;
    bool skipNext = false;
    for (const QString& a : QApplication::arguments()) {
        if (skipNext)
            skipNext = false;
        else if (a == QLatin1String("--startup-trace"))
            skipNext = true; // Datei der Messung, kein Dokument
        else if (a == QLatin1String("--screen") || a == QLatin1String("--new-instance"))
            continue; // gehört zu --startup-trace bzw. keine Datei
        else if (a == QLatin1String("--mcp"))
            mcpPort = 0;
        else if (a.startsWith(QLatin1String("--mcp=")))
            mcpPort = a.mid(6).toInt();
        else if (a.startsWith(QLatin1String("file://")))
            args << QUrl(a).toLocalFile(); // Linux: Exec=tangenta %u (Dateien und tangenta:-Links)
        else
            args << a;
    }
    if (mcpPort >= 0)
        window.enableMcp(mcpPort);
    // Datei per Doppelklick im Explorer (oder «Letztes Dokument öffnen»): das Fenster zeigt von Anfang an die
    // Ladeanzeige, nie eine leere Seite (ROKA 30.11.)
    std::optional<vek::startuptrace::Scope> preparePhase(std::in_place, "Startseite vorbereiten (prepareStartup)");
    const QString initialFile = window.prepareStartup(args.size() > 1 ? args.at(1) : QString());
    if (!initialFile.isEmpty())
        splash.setStatus(QObject::tr("Öffne %1 …").arg(QFileInfo(initialFile).fileName()));
    preparePhase.reset();
    std::optional<vek::startuptrace::Scope> showPhase(std::in_place, "Hauptfenster anzeigen (show)");
    window.show();
    showPhase.reset();
    vek::startuptrace::mark("Hauptfenster sichtbar");
    const double shownMs = vek::startuptrace::elapsedMs();
    QTimer::singleShot(std::max<qint64>(0, 1200 - started.elapsed()), &splash, [&splash, &window] { splash.finish(&window); });
    // Neue Version? Erst nach dem Start: ohne Wahl beim Installieren einmal fragen, dann still und nur wenn eingeschaltet
    QTimer::singleShot(6000, &window, [&window] { window.startupUpdateCheck(); });
    // DirectML fehlt (nicht im Paket): beim ersten Rechnen mit der Grafikkarte einmal das Laden anbieten
    vek::directml::installOffer(&window);
#ifdef Q_OS_MACOS
    // Finder übergibt Dateien (Doppelklick, aufs Dock-Symbol ziehen) als Ereignis statt als Argument
    struct FileOpenFilter : QObject {
        vek::MainWindow* window = nullptr;
        bool opened = false;
        bool eventFilter(QObject* watched, QEvent* event) override
        {
            if (event->type() != QEvent::FileOpen)
                return QObject::eventFilter(watched, event);
            opened = true;
            // Dateien als Pfad, Links (tangenta:ofe|u|…) als Adresse
            const auto* open = static_cast<QFileOpenEvent*>(event);
            const QString file = open->file().isEmpty() ? open->url().toString() : open->file();
            window->withPerspectiveQuestion([this, file] { window->openFile(file); });
            return true;
        }
    } fileOpen;
    fileOpen.window = &window;
    app.installEventFilter(&fileOpen);
#endif
    // Schriftliste im Hintergrund vorbereiten: das erste Umschalten aufs Textwerkzeug ist dann sofort bereit
    {
        vek::startuptrace::Scope phase("Schriftliste im Hintergrund anstossen");
        vek::FontBox::prepareFamilies();
    }
    // Datei aus dem Explorer (Doppelklick) fragt nach der Perspektive; «Letztes Dokument öffnen» nicht
    if (!initialFile.isEmpty() && args.size() > 1)
        window.withPerspectiveQuestion([&window, &initialFile] { window.openFile(initialFile); });
    else if (!initialFile.isEmpty())
        window.openFile(initialFile);
    else
        QTimer::singleShot(0, &window, [&] {
#ifdef Q_OS_MACOS
            if (fileOpen.opened)
                return;
#endif
            vek::startuptrace::Scope phase("Startverhalten (applyStartup)");
            window.applyStartup();
        });
    // Dateien, die ein zweiter Start schickt: wie Datei > Öffnen, danach das Fenster nach vorne. Erst jetzt ausliefern, wenn
    // das Hauptfenster und die eigene Startdatei fertig sind; bei offenem Modaldialog wartet die Anfrage bis zu dessen Ende.
    if (single) {
        single->setBusyCheck([] { return QApplication::activeModalWidget() != nullptr; });
        const auto toFront = [&window] {
            QWidget* target = QApplication::activeModalWidget() ? QApplication::activeModalWidget() : &window;
            if (target->isMinimized())
                target->setWindowState(target->windowState() & ~Qt::WindowMinimized); // maximiert bleibt maximiert
            target->show();
            target->raise();
            target->activateWindow();
            // Verweigert Windows den Fokus, blinkt wenigstens die Taskleiste
            QTimer::singleShot(150, target, [target] {
                if (QApplication::activeWindow() != target && QApplication::activeWindow() != target->window())
                    QApplication::alert(target, 0);
            });
        };
        QObject::connect(single.get(), &vek::SingleInstance::waiting, &window, toFront);
        QObject::connect(single.get(), &vek::SingleInstance::requested, &window, [&window, toFront](const QStringList& files) {
            for (const QString& file : files)
                window.withPerspectiveQuestion([&window, file] { window.openFile(file); });
            toFront();
        });
        QTimer::singleShot(0, &window, [&single] { single->setReady(); });
    }
    if (vek::startuptrace::active()) {
        // Ruhe: ein Null-Zeitgeber läuft erst, wenn alle anstehenden Ereignisse (Zeichnen, verzögerte Aufgaben) erledigt
        // sind; danach 3 s beobachten, wie lange die Oberfläche höchstens blockiert (verschobene Arbeit zählt mit)
        auto* idle = new QTimer(&window);
        idle->setInterval(10);
        auto watch = std::make_shared<QElapsedTimer>();
        auto last = std::make_shared<qint64>(0);
        auto worst = std::make_shared<qint64>(0);
        auto idleMs = std::make_shared<double>(-1);
        vek::MainWindow* const host = &window;
        QTimer::singleShot(0, host, [=] {
            QTimer::singleShot(0, host, [=] {
                vek::startuptrace::mark("Leerlauf");
                *idleMs = vek::startuptrace::elapsedMs();
                watch->start();
                idle->start();
            });
        });
        QObject::connect(idle, &QTimer::timeout, &window, [=] {
            const qint64 now = watch->elapsed();
            *worst = std::max(*worst, now - *last);
            *last = now;
            if (now < 3000)
                return;
            idle->stop();
            const QString summary = QStringLiteral("Hauptfenster sichtbar: %1 ms, Leerlauf: %2 ms, längste Blockade in den 3 s danach: %3 ms")
                                        .arg(shownMs, 0, 'f', 0)
                                        .arg(*idleMs, 0, 'f', 0)
                                        .arg(*worst);
            const bool written = vek::startuptrace::finish(summary);
            std::fputs(qPrintable(summary + QLatin1Char('\n')), stdout);
            QCoreApplication::exit(written ? 0 : 1);
        });
        // Wächter: ein unerwarteter Dialog (offscreen unsichtbar) darf die Messung nicht ewig aufhalten
        QTimer::singleShot(120000, &window, [] {
            vek::startuptrace::finish(QStringLiteral("ABGEBROCHEN: nach 120 s nicht im Leerlauf (offener Dialog?)"));
            std::fflush(stdout);
            std::_Exit(3);
        });
    }
    return QApplication::exec();
}
