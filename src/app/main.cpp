#include "BundledFonts.h"
#include "DirectMlOffer.h"
#include "FontBox.h"
#include "FontInstallDialog.h"
#include "Language.h"
#include "MainWindow.h"
#include "Options.h"
#include "Perspective.h"
#include "SimpleHints.h"
#include "Splash.h"
#include "TangentaStyle.h"
#include "TemplateRefresh.h"
#include "Theme.h"
#include "UiScale.h"

#include <QUrl>
#include <QApplication>
#include <QCoreApplication>
#include <QElapsedTimer>

#include <algorithm>
#include <cstdio>
#include <QFileInfo>
#include <QFileOpenEvent>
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
                                                "--fonts-dialog", "--mcp"};
        if (a == "--help" || a == "-h" || a == "/?" || a == "--version") {
            std::fputs("TANGENTA " VEK_VERSION "\n"
                       "  tangenta [Datei …]                 Dateien oder tangenta:-Links öffnen\n"
                       "  tangenta --mcp[=PORT]              MCP-Schnittstelle einschalten\n"
                       "  tangenta --template-refresh …      Vorlagen-Werkzeug (Vorschaubild, Bericht; ohne Fenster)\n"
                       "  tangenta --template-shrink-images … Vorlagenbilder auf Druckauflösung (ohne Fenster)\n"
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
    QApplication::setOrganizationName(QStringLiteral("Tangenta"));
    QApplication::setApplicationName(QStringLiteral("Tangenta"));
    vek::applyInterfaceScale();
    QApplication app(argc, argv);
    QApplication::setStyle(new vek::TangentaStyle);
    // Farbschema (Optionen > Arbeitsbereich > Allgemein) vor dem ersten Fenster; Hell lässt Stil und Palette unberührt
    vek::theme::applySetting();
    QApplication::setApplicationDisplayName(QStringLiteral("TANGENTA"));
    QApplication::setDesktopFileName(QStringLiteral("tangenta"));
    QApplication::setApplicationVersion(QStringLiteral(VEK_VERSION));

    // Oberfläche in der gewählten Sprache (Ansicht > Sprache), sonst in der des Systems
    vek::installTranslations();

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
    vek::SplashScreen splash;
    splash.show();
    splash.setStatus(QObject::tr("Wird gestartet …"));
    vek::MainWindow window;
    // Startparameter: --mcp[=PORT] schaltet die MCP-Schnittstelle ein; übrige Argumente sind Dateien
    QStringList args;
    int mcpPort = -1;
    for (const QString& a : QApplication::arguments()) {
        if (a == QLatin1String("--mcp"))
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
    const QString initialFile = window.prepareStartup(args.size() > 1 ? args.at(1) : QString());
    if (!initialFile.isEmpty())
        splash.setStatus(QObject::tr("Öffne %1 …").arg(QFileInfo(initialFile).fileName()));
    window.show();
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
    vek::FontBox::prepareFamilies();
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
            window.applyStartup();
        });
    return QApplication::exec();
}
