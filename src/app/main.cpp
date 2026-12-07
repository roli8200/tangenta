#include "BundledFonts.h"
#include "FontBox.h"
#include "FontInstallDialog.h"
#include "Language.h"
#include "MainWindow.h"
#include "Options.h"
#include "Splash.h"
#include "TangentaStyle.h"
#include "UiScale.h"

#include <QUrl>
#include <QApplication>
#include <QCoreApplication>
#include <QElapsedTimer>

#include <algorithm>
#include <QFileInfo>
#include <QFileOpenEvent>
#include <QIcon>
#include <QTimer>

int main(int argc, char* argv[])
{
    // Schriften still installieren/entfernen (Setup, Deinstallation, erhöhter Hilfsprozess des Dialogs): ohne Oberfläche
    for (int i = 1; i < argc; ++i) {
        const QByteArray a(argv[i]);
        if (a == "--install-fonts" || a == "--remove-fonts" || a == "--apply-fonts") {
            QCoreApplication core(argc, argv);
            return vek::bundledfonts::runCommandLine(QCoreApplication::arguments());
        }
    }
    QApplication::setOrganizationName(QStringLiteral("Tangenta"));
    QApplication::setApplicationName(QStringLiteral("Tangenta"));
    vek::applyInterfaceScale();
    QApplication app(argc, argv);
    QApplication::setStyle(new vek::TangentaStyle);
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
    // Neue Version? Erst nach dem Start nachfragen, still und nur wenn eingeschaltet
    QTimer::singleShot(6000, &window, [&window] {
        if (vek::Options::instance().flag(QStringLiteral("ws/general/updateCheck")))
            window.checkForUpdates(false);
    });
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
            window->openFile(open->file().isEmpty() ? open->url().toString() : open->file());
            return true;
        }
    } fileOpen;
    fileOpen.window = &window;
    app.installEventFilter(&fileOpen);
#endif
    // Schriftliste im Hintergrund vorbereiten: das erste Umschalten aufs Textwerkzeug ist dann sofort bereit
    vek::FontBox::prepareFamilies();
    if (!initialFile.isEmpty())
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
