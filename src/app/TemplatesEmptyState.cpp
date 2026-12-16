// Leerer Zustand ohne Vorlagen (ROKA 15.12.2026): Grund, Ordner wählen, Vorlagen mit dem Setup installieren
#include "TemplatesEmptyState.h"

#include "Icons.h"
#include "Language.h"
#include "Options.h"
#include "SimpleRegisters.h"
#include "TemplateLibrary.h"
#include "Theme.h"
#include "UpdateCheck.h"

#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QLabel>
#include <QProcess>
#include <QPushButton>
#include <QSettings>
#include <QVBoxLayout>

namespace vek {

namespace {

std::function<QString(QWidget*, const QString&)>& folderChooser()
{
    static std::function<QString(QWidget*, const QString&)> chooser;
    return chooser;
}

std::function<bool(const QString&, const QStringList&)>& launcher()
{
    static std::function<bool(const QString&, const QStringList&)> launch;
    return launch;
}

std::function<void(const QUrl&)>& urlOpener()
{
    static std::function<void(const QUrl&)> open;
    return open;
}

} // namespace

TemplatesEmptyState::TemplatesEmptyState(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("templatesEmpty"));
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(12, 18, 12, 12);
    box->setSpacing(8);
    auto* picture = new QLabel(this);
    picture->setObjectName(QStringLiteral("templatesEmptyIcon"));
    picture->setPixmap(icon(QStringLiteral("doc-template")).pixmap(48, 48));
    picture->setAlignment(Qt::AlignHCenter);
    box->addWidget(picture);
    auto* title = new QLabel(tr("Keine Vorlagen gefunden"), this);
    title->setObjectName(QStringLiteral("templatesEmptyTitle"));
    title->setAlignment(Qt::AlignHCenter);
    title->setWordWrap(true);
    QFont f = title->font();
    f.setPointSizeF(f.pointSizeF() * 1.2);
    f.setBold(true);
    title->setFont(f);
    box->addWidget(title);
    m_reason = new QLabel(this);
    m_reason->setObjectName(QStringLiteral("templatesEmptyReason"));
    m_reason->setAlignment(Qt::AlignHCenter);
    m_reason->setWordWrap(true);
    m_reason->setTextInteractionFlags(Qt::TextSelectableByMouse);
    box->addWidget(m_reason);
    box->addSpacing(4);
    // Grosse Knöpfe wie in der Seitenleiste (Titel und Beschreibung umbrechen in schmalen Breiten)
    m_choose = simple::bigButton(tr("Ordner wählen …"), tr("Ein Ordner mit Vorlagen, zum Beispiel auf einem Netzlaufwerk"),
                                 icon(QStringLiteral("doc-open")), this);
    m_choose->setObjectName(QStringLiteral("templatesChooseFolder"));
    connect(m_choose, &QPushButton::clicked, this, &TemplatesEmptyState::chooseFolder);
    box->addWidget(m_choose);
#ifdef Q_OS_WIN
    m_setup = simple::bigButton(tr("Vorlagen mit dem Setup installieren …"), QStringLiteral(" "), icon(QStringLiteral("help-update")), this);
    m_setup->setObjectName(QStringLiteral("templatesRunSetup"));
    connect(m_setup, &QPushButton::clicked, this, &TemplatesEmptyState::runSetup);
    box->addWidget(m_setup);
#endif
    box->addStretch(1);
    theme::bind(this, [this, title] {
        setStyleSheet(simple::registerStyleSheet());
        title->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Text)));
        m_reason->setStyleSheet(theme::hintStyle());
    });
    refresh();
}

namespace {

// Pfad umbrechbar machen: nach Trennzeichen eine Umbruchstelle (Zeichen der Breite null), lange Teile alle 16 Zeichen
QString breakablePath(const QString& path)
{
    QString out;
    int run = 0;
    for (const QChar c : path) {
        out += c;
        ++run;
        if (c == QLatin1Char('\\') || c == QLatin1Char('/') || c == QLatin1Char('.') || c == QLatin1Char('_') || c == QLatin1Char('-')
            || run >= 16) {
            out += QChar(0x200B);
            run = 0;
        }
    }
    return out;
}

} // namespace

void TemplatesEmptyState::refresh()
{
    const QString folder = QDir::toNativeSeparators(templates::globalFolder());
    m_reason->setText(tr("Die Vorlagen installiert das Setup von TANGENTA. Gesucht wurde im Ordner %1.").arg(breakablePath(folder)));
    const bool locked = templates::globalFolderLocked();
    m_choose->setEnabled(!locked);
    m_choose->setToolTip(locked ? tr("Den Vorlagenordner gibt die IT vor (Gruppenrichtlinie).")
                                : tr("Ordner mit Vorlagen wählen, zum Beispiel ein Netzlaufwerk (wie Extras › Optionen › Global › Vorlagen)"));
    if (m_setup) {
        const bool installed = !setupModifyCommand().isEmpty();
        const QString text = installed ? tr("Öffnet das installierte Setup («Ändern»): dort die Vorlagen wählen")
                                       : tr("Lädt das Setup von tangenta.ch: es bringt die Vorlagen mit");
        if (auto* d = m_setup->findChild<QLabel*>(QStringLiteral("simpleBigButtonText")))
            d->setText(text);
        m_setup->setToolTip(text);
    }
}

QString TemplatesEmptyState::setupModifyCommand()
{
#ifdef Q_OS_WIN
    // Das Setup (Burn) steht sichtbar in «Programme und Features», das MSI darunter verborgen: das Setup zuerst
    QString msi;
    const QString key = QStringLiteral("\\Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall");
    for (const QString& root : {QStringLiteral("HKEY_CURRENT_USER"), QStringLiteral("HKEY_LOCAL_MACHINE")})
        for (const QSettings::Format format : {QSettings::Registry64Format, QSettings::Registry32Format}) {
            QSettings s(root + key, format);
            for (const QString& group : s.childGroups()) {
                s.beginGroup(group);
                const QString name = s.value(QStringLiteral("DisplayName")).toString();
                const QString modify = s.value(QStringLiteral("ModifyPath")).toString().trimmed();
                const bool hidden = s.value(QStringLiteral("SystemComponent")).toInt() == 1;
                s.endGroup();
                if (!name.startsWith(QLatin1String("TANGENTA"), Qt::CaseInsensitive) || modify.isEmpty())
                    continue;
                if (!hidden && !modify.contains(QLatin1String("msiexec"), Qt::CaseInsensitive))
                    return modify;
                if (msi.isEmpty())
                    msi = modify;
            }
        }
    return msi;
#else
    return {};
#endif
}

void TemplatesEmptyState::setFolderChooser(std::function<QString(QWidget*, const QString&)> chooser)
{
    folderChooser() = std::move(chooser);
}

void TemplatesEmptyState::setLauncher(std::function<bool(const QString&, const QStringList&)> launch, std::function<void(const QUrl&)> openUrl)
{
    launcher() = std::move(launch);
    urlOpener() = std::move(openUrl);
}

void TemplatesEmptyState::chooseFolder()
{
    const QString start = templates::globalFolder();
    const QString folder = folderChooser() ? folderChooser()(this, start)
                                           : QFileDialog::getExistingDirectory(this, tr("Ordner mit Vorlagen wählen"), start);
    if (folder.isEmpty())
        return;
    // Wie Extras › Optionen › Global › Vorlagen (Options::apply legt die Wahl auch unter HKCU ab)
    Options::instance().set(QStringLiteral("global/templates/global"), QDir::cleanPath(folder));
    refresh();
    emit folderChanged();
}

void TemplatesEmptyState::runSetup()
{
    const QString command = setupModifyCommand();
    if (!command.isEmpty()) {
        QStringList parts = QProcess::splitCommand(command);
        if (!parts.isEmpty()) {
            const QString program = parts.takeFirst();
            const bool started = launcher() ? launcher()(program, parts) : QProcess::startDetached(program, parts);
            if (started)
                return;
        }
    }
    const QUrl page(update::downloadPage(activeLanguage()));
    if (urlOpener())
        urlOpener()(page);
    else
        QDesktopServices::openUrl(page);
}

} // namespace vek
