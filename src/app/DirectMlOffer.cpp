#include "DirectMlOffer.h"

#include "DirectMlDownload.h"
#include "Matting.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QLocale>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkProxyFactory>
#include <QPointer>
#include <QProgressDialog>
#include <QSettings>

namespace vek::directml {

namespace {
QString megabytes(qint64 bytes)
{
    return QLocale().toString(double(bytes) / (1024.0 * 1024.0), 'f', 1) + QStringLiteral(" MB");
}
} // namespace

bool offer(QWidget* parent)
{
    QSettings settings;
    if (settings.value(QStringLiteral("ai/directMlOffered")).toBool())
        return false;
    // Gefragt ist gefragt (auch bei «Nein» oder Abbruch); nur wenn das Laden scheitert, fragt TANGENTA beim nächsten
    // Programmlauf wieder (Matting meldet es höchstens einmal je Lauf)
    settings.setValue(QStringLiteral("ai/directMlOffered"), true);
    const Source s = source();
    const QString folder = matting::directMlDirectory();
    QMessageBox box(QMessageBox::Question, QCoreApplication::translate("vek::directml", "Grafikkarte für KI-Modelle"),
                    QCoreApplication::translate("vek::directml", "DirectML für die Grafikkarte laden?"), QMessageBox::Yes | QMessageBox::No,
                    parent);
    box.setObjectName(QStringLiteral("directMlOffer"));
    box.setInformativeText(QCoreApplication::translate("vek::directml",
                                                   "Damit rechnen die KI-Modelle auf der Grafikkarte schneller. TANGENTA lädt dazu "
                                                   "DirectML %1 von Microsoft aus dem Paket auf nuget.org (%2, Lizenz von Microsoft, "
                                                   "nicht quelloffen), prüft die Prüfsumme und legt es in %3 ab. Ohne DirectML "
                                                   "rechnen die Modelle mit WebGPU oder auf dem Prozessor.")
                               .arg(s.version, megabytes(s.packed), QDir::toNativeSeparators(folder)));
    box.setDefaultButton(QMessageBox::Yes);
    if (box.exec() != QMessageBox::Yes)
        return false;
    QProgressDialog progress(QCoreApplication::translate("vek::directml", "DirectML wird geladen …"),
                             QCoreApplication::translate("vek::directml", "Abbrechen"), 0, 1000, parent);
    progress.setObjectName(QStringLiteral("directMlProgress"));
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(0);
    progress.setValue(0);
    QNetworkProxyFactory::setUseSystemConfiguration(true);
    QNetworkAccessManager net;
    QString error;
    const bool ok = fetch(&net, folder, s,
                          [&progress](qint64 done, qint64 total) {
                              if (total > 0)
                                  progress.setValue(int(std::min<qint64>(1000, done * 1000 / total)));
                          },
                          [&progress] { return progress.wasCanceled(); }, &error);
    progress.reset();
    if (!ok) {
        if (error != QLatin1String("abgebrochen"))
            QSettings().remove(QStringLiteral("ai/directMlOffered"));
        if (!error.isEmpty() && error != QLatin1String("abgebrochen"))
            QMessageBox::warning(parent, QCoreApplication::translate("vek::directml", "Grafikkarte für KI-Modelle"),
                                 QCoreApplication::translate("vek::directml", "DirectML wurde nicht geladen: %1").arg(error));
        return false;
    }
    QString why;
    if (matting::activateDirectMl(&why))
        QMessageBox::information(parent, QCoreApplication::translate("vek::directml", "Grafikkarte für KI-Modelle"),
                                 QCoreApplication::translate("vek::directml", "DirectML ist eingerichtet. Die KI-Modelle rechnen jetzt auf "
                                                                          "der Grafikkarte, soweit sie dafür reicht."));
    else
        QMessageBox::information(parent, QCoreApplication::translate("vek::directml", "Grafikkarte für KI-Modelle"), why);
    return true;
}

void installOffer(QWidget* window)
{
#ifdef Q_OS_WIN
    QPointer<QWidget> target(window);
    matting::setDirectMlMissingHandler([target] {
        // aus dem Faden der Rechnung: in der Oberfläche fragen, wenn sie frei ist
        QMetaObject::invokeMethod(
            qApp,
            [target] {
                if (target)
                    offer(target);
            },
            Qt::QueuedConnection);
    });
#else
    Q_UNUSED(window)
#endif
}

} // namespace vek::directml
