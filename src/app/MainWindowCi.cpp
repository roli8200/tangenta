// Projekte und CI im Hauptfenster (ROKA 07.12.2026): Menüs, Andockfenster Projekt/CI, Hinweisleiste, CI-Prüfung
#include "MainWindow.h"

#include "Canvas.h"
#include "CiDialogs.h"
#include "CiEditor.h"
#include "CiSupport.h"
#include "ColorDialog.h"
#include "Icons.h"
#include "ProjectDocker.h"

#include <QAction>
#include <QDockWidget>
#include <QFileDialog>
#include <QFileInfo>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QStatusBar>

namespace vek {

QStringList MainWindow::ciChangedLevels(const ci::Link& link, const ci::Resolved& resolved)
{
    // Die geänderten CIs der Kette (z. B. das Kunden-CI), nicht nur das verknüpfte
    QStringList out;
    for (const ci::ChainChange& c : ci::chainChanges(link.chain, resolved.chainEntries()))
        out << c.text();
    if (out.isEmpty())
        out << tr("%1, Version %2").arg(link.name).arg(link.version);
    return out;
}

void MainWindow::createCiMenus(QMenu* file, QAction* before, QMenu* layout)
{
    // Datei: Projekte
    auto* newProject = new QAction(icon(QStringLiteral("doc-new")), tr("Neues &Projekt …"), this);
    newProject->setObjectName(QStringLiteral("newProject"));
    newProject->setStatusTip(tr("Projektordner mit Dokumenten, Bildern, Ausgaben und eigenem CI anlegen"));
    connect(newProject, &QAction::triggered, this, [this] {
        NewProjectDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted)
            createProject(dialog.location(), dialog.name(), dialog.customerCi());
    });
    auto* openProjectAction = new QAction(icon(QStringLiteral("doc-open")), tr("Projekt ö&ffnen …"), this);
    openProjectAction->setObjectName(QStringLiteral("openProject"));
    connect(openProjectAction, &QAction::triggered, this, [this] {
        const QString path = QFileDialog::getOpenFileName(this, tr("Projekt öffnen"), QSettings().value(QStringLiteral("files/lastProject")).toString(),
                                                          tr("TANGENTA-Projekte (project.json)"));
        if (!path.isEmpty())
            openProject(path);
    });
    for (QAction* a : {newProject, openProjectAction})
        a->setProperty("withoutDocument", true);
    file->insertActions(before, {newProject, openProjectAction});
    file->insertSeparator(before);

    // Layout › CI
    QMenu* ciMenu = layout->addMenu(icon(QStringLiteral("color-palettes")), tr("&CI"));
    ciMenu->setObjectName(QStringLiteral("menu-ci"));
    QAction* link = ciMenu->addAction(icon(QStringLiteral("text-link")), tr("CI &verknüpfen …"), this, [this] {
        CiLinkDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted && !dialog.selectedPath().isEmpty())
            linkCi(dialog.selectedPath());
    });
    link->setObjectName(QStringLiteral("linkCi"));
    QAction* update = ciMenu->addAction(icon(QStringLiteral("help-update")), tr("CI &aktualisieren"), this, [this] {
        if (checkCiUpdate().isEmpty() && m_editor.hasCi())
            statusBar()->showMessage(tr("Das CI «%1» ist aktuell.").arg(m_editor.ciLink().name), 5000);
        else if (!m_ciPending.contains(&m_editor.document()))
            return;
        else
            applyCiUpdate();
    });
    QAction* check = ciMenu->addAction(icon(QStringLiteral("edit-find")), tr("CI-&Prüfung …"), this, [this] { showCiCheck(); });
    check->setObjectName(QStringLiteral("ciCheck"));
    QAction* unlink = ciMenu->addAction(icon(QStringLiteral("text-unlink")), tr("CI-Verknüpfung &lösen"), this, [this] {
        if (QMessageBox::question(this, tr("CI-Verknüpfung lösen"),
                                  tr("Das Dokument behält Stile und Farben, aber Sperren und Aktualisierungen des CI «%1» entfallen.")
                                      .arg(m_editor.ciLink().name))
            == QMessageBox::Yes)
            m_editor.unlinkCi();
    });
    ciMenu->addSeparator();
    ciMenu->addAction(icon(QStringLiteral("color-palettes")), tr("CI-&Editor …"), this, [this] { showCiEditor(); })->setProperty("withoutDocument", true);
    ciMenu->addAction(icon(QStringLiteral("docker")), tr("Andockfenster Projekt/&CI"), this, [this] {
        m_projectDock->show();
        m_projectDock->raise();
    });
    connect(ciMenu, &QMenu::aboutToShow, this, [this, update, check, unlink] {
        const bool linked = m_editor.hasCi();
        update->setEnabled(linked);
        check->setEnabled(linked);
        unlink->setEnabled(linked);
    });
}

void MainWindow::setupCi()
{
    // Abgelehnte Änderungen (Sperre, fremde Farbe) in der Statusleiste
    connect(&m_editor, &Editor::ciRefused, this, [this](const QString& message) { statusBar()->showMessage(message, 8000); });
    // Farbwahl bietet nur CI-Farben an, wenn das CI des aktiven Dokuments fremde verbietet
    ColorDialog::setRestriction([this]() -> std::pair<QString, QList<std::pair<QString, Color>>> {
        const ci::Link link = m_editor.ciLink();
        if (link.isEmpty() || link.foreignColors)
            return {};
        return {link.name, link.namedColors()};
    });
    connect(&m_editor, &Editor::documentReplaced, this, &MainWindow::refreshCiNotice);
    connect(m_ciNotice, &CiNoticeBar::applyRequested, this, [this] { applyCiUpdate(); });
    connect(m_ciNotice, &CiNoticeBar::detailsRequested, this, [this] {
        const auto it = m_ciPending.constFind(&m_editor.document());
        if (it == m_ciPending.constEnd())
            return;
        const ci::Link link = m_editor.ciLink();
        CiUpdateDialog dialog(link.name, ciChangedLevels(link, it->second), ci::diff(link.elements, it->second.elements), this);
        if (dialog.exec() == QDialog::Accepted)
            applyCiUpdate();
    });
    connect(m_ciNotice, &CiNoticeBar::dismissed, this, [this] { m_ciPending.remove(&m_editor.document()); });

    connect(m_projectDocker, &ProjectDocker::newProjectRequested, this, [this] {
        NewProjectDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted)
            createProject(dialog.location(), dialog.name(), dialog.customerCi());
    });
    connect(m_projectDocker, &ProjectDocker::openProjectRequested, this, [this] {
        const QString path = QFileDialog::getOpenFileName(this, tr("Projekt öffnen"), QSettings().value(QStringLiteral("files/lastProject")).toString(),
                                                          tr("TANGENTA-Projekte (project.json)"));
        if (!path.isEmpty())
            openProject(path);
    });
    connect(m_projectDocker, &ProjectDocker::closeProjectRequested, this, &MainWindow::closeProject);
    // Anlegen und Öffnen fragen nach der Perspektive (wie Datei › Neu und Öffnen)
    connect(m_projectDocker, &ProjectDocker::newDocumentRequested, this, [this] { withPerspectiveQuestion([this] { newDocument(false); }); });
    connect(m_projectDocker, &ProjectDocker::openDocumentRequested, this,
            [this](const QString& path) { withPerspectiveQuestion([this, path] { openFile(path); }); });
    connect(m_projectDocker, &ProjectDocker::templateRequested, this, [this](const QString& path) {
        if (!QFileInfo::exists(path)) {
            QMessageBox::warning(this, tr("Vorlage"), tr("Die Vorlage %1 gibt es nicht.").arg(QDir::toNativeSeparators(path)));
            return;
        }
        withPerspectiveQuestion([this, path] { openFile(path); });
    });
    connect(m_projectDocker, &ProjectDocker::linkCiRequested, this, [this] {
        CiLinkDialog dialog(this);
        if (m_project && !m_project->ciPath().isEmpty())
            dialog.selectPath(m_project->ciPath());
        if (dialog.exec() == QDialog::Accepted && !dialog.selectedPath().isEmpty())
            linkCi(dialog.selectedPath());
    });
    connect(m_projectDocker, &ProjectDocker::ciEditorRequested, this, [this] {
        // Verknüpftes Paket bzw. das des Projekts bearbeiten
        QString path = cisupport::findLinkedPackage(m_editor.ciLink(), m_editor.filePath());
        if (path.isEmpty() && m_project)
            path = m_project->ciPath();
        showCiEditor(path);
    });
    connect(m_projectDocker, &ProjectDocker::checkRequested, this, &MainWindow::showCiCheck);
    connect(m_projectDocker, &ProjectDocker::message, this, [this](const QString& text) { statusBar()->showMessage(text, 8000); });
}

// --- Projekte ----------------------------------------------------------------------------------------------------

bool MainWindow::openProject(const QString& path)
{
    QString error;
    const std::optional<project::Project> p = project::load(path, &error);
    if (!p) {
        QMessageBox::warning(this, tr("Projekt öffnen"), error);
        return false;
    }
    m_project = p;
    m_projectCi = {};
    if (!p->ciPath().isEmpty()) {
        m_projectCi = cisupport::resolveFile(p->ciPath());
        if (!m_projectCi.ok())
            statusBar()->showMessage(tr("Projekt-CI: %1").arg(m_projectCi.error), 10000);
    }
    QSettings().setValue(QStringLiteral("files/lastProject"), p->file());
    m_projectDocker->setProject(m_project, m_projectCi);
    m_projectDock->show();
    m_projectDock->raise();
    statusBar()->showMessage(tr("Projekt «%1» geöffnet.").arg(p->name), 5000);
    return true;
}

bool MainWindow::createProject(const QString& location, const QString& name, const QString& customerCi)
{
    QString error;
    const std::optional<project::Project> p = project::create(location, name, customerCi, &error);
    if (!p) {
        QMessageBox::warning(this, tr("Neues Projekt"), error);
        return false;
    }
    return openProject(p->file());
}

void MainWindow::closeProject()
{
    m_project.reset();
    m_projectCi = {};
    m_projectDocker->setProject(std::nullopt);
}

void MainWindow::applyProjectCi()
{
    if (!m_project || m_projectCi.chain.isEmpty() || m_editor.hasCi())
        return;
    // Neuer Stand des Projekt-CI (es kann seit dem Öffnen im CI-Editor geändert worden sein)
    const ci::Resolved fresh = cisupport::resolveFile(m_project->ciPath());
    if (fresh.ok())
        m_projectCi = fresh;
    if (!m_projectCi.ok())
        return;
    m_editor.applyCi(m_projectCi, m_project->ciPath(), tr("Projekt-CI übernehmen"));
}

// --- CI des Dokuments --------------------------------------------------------------------------------------------

bool MainWindow::linkCi(const QString& packagePath, bool quiet)
{
    const ci::Resolved r = cisupport::resolveFile(packagePath);
    if (!r.ok()) {
        if (!quiet)
            QMessageBox::warning(this, tr("CI verknüpfen"), r.error);
        return false;
    }
    m_editor.applyCi(r, packagePath, tr("CI verknüpfen"));
    m_ciPending.remove(&m_editor.document());
    refreshCiNotice();
    if (!r.conflicts.isEmpty()) {
        QStringList lines;
        for (const ci::Conflict& c : r.conflicts)
            lines << tr("%1 «%2»: gesperrt in %3, die Abweichung in %4 gilt nicht").arg(ci::kindName(c.kind), c.name, c.lockedAt.name, c.refused.name);
        statusBar()->showMessage(lines.join(QStringLiteral("; ")), 10000);
    } else {
        statusBar()->showMessage(tr("Mit dem CI «%1» verknüpft.").arg(r.chain.last().name), 5000);
    }
    return true;
}

QList<ci::Change> MainWindow::checkCiUpdate()
{
    const Document* doc = &m_editor.document();
    m_ciPending.remove(doc);
    const ci::Link link = m_editor.ciLink();
    if (link.isEmpty()) {
        refreshCiNotice();
        return {};
    }
    const QString path = cisupport::findLinkedPackage(link, m_editor.filePath());
    if (path.isEmpty()) {
        refreshCiNotice();
        m_ciNotice->showWarning(tr("Das CI-Paket «%1» wurde nicht gefunden. Das Dokument verwendet den gespeicherten Stand (Version %2).")
                                    .arg(link.name)
                                    .arg(link.version));
        return {};
    }
    const ci::Resolved r = cisupport::resolveFile(path);
    if (!r.ok()) {
        refreshCiNotice();
        m_ciNotice->showWarning(tr("%1 Das Dokument verwendet den gespeicherten Stand.").arg(r.error));
        return {};
    }
    if (!link.differsFrom(r)) {
        refreshCiNotice();
        return {};
    }
    QList<ci::Change> changes = ci::diff(link.elements, r.elements);
    if (link.foreignColors != r.foreignColors)
        changes << ci::Change{ci::Change::Type::Changed, ci::Kind::Color, tr("Fremde Farben"), link.foreignColors ? tr("erlaubt") : tr("verboten"),
                              r.foreignColors ? tr("erlaubt") : tr("verboten")};
    if (link.foreignFonts != r.foreignFonts)
        changes << ci::Change{ci::Change::Type::Changed, ci::Kind::Font, tr("Fremde Schriften"), link.foreignFonts ? tr("erlaubt") : tr("verboten"),
                              r.foreignFonts ? tr("erlaubt") : tr("verboten")};
    if (!m_ciPending.contains(doc))
        connect(&m_editor.document(), &QObject::destroyed, this, [this, doc] { m_ciPending.remove(doc); });
    m_ciPending.insert(doc, {path, r});
    refreshCiNotice();
    return changes;
}

bool MainWindow::applyCiUpdate()
{
    const auto it = m_ciPending.constFind(&m_editor.document());
    if (it == m_ciPending.constEnd())
        return false;
    const auto [path, resolved] = *it;
    const QStringList levels = ciChangedLevels(m_editor.ciLink(), resolved);
    m_editor.applyCi(resolved, path, tr("CI aktualisieren"));
    m_ciPending.remove(&m_editor.document());
    refreshCiNotice();
    statusBar()->showMessage(tr("CI übernommen: %1").arg(levels.join(QStringLiteral("; "))), 6000);
    return true;
}

void MainWindow::refreshCiNotice()
{
    if (!m_ciNotice)
        return;
    const auto it = m_ciPending.constFind(&m_editor.document());
    if (it == m_ciPending.constEnd()) {
        m_ciNotice->hide();
        return;
    }
    const ci::Link link = m_editor.ciLink();
    int changes = int(ci::diff(link.elements, it->second.elements).size());
    changes += link.foreignColors != it->second.foreignColors ? 1 : 0;
    changes += link.foreignFonts != it->second.foreignFonts ? 1 : 0;
    m_ciNotice->showUpdate(ciChangedLevels(link, it->second), changes);
}

void MainWindow::showCiCheck()
{
    // Nicht modal: «Gehe zu» zeigt das Objekt, man korrigiert es und prüft erneut, die Liste bleibt offen
    if (!m_ciCheck) {
        m_ciCheck = new CiCheckDialog(m_editor, this);
        m_ciCheck->setAttribute(Qt::WA_DeleteOnClose);
        m_ciCheck->setModal(false);
        connect(m_ciCheck, &CiCheckDialog::goToRequested, this, [this] { m_canvas->update(); });
    } else {
        m_ciCheck->refresh();
    }
    m_ciCheck->show();
    m_ciCheck->raise();
    m_ciCheck->activateWindow();
}

bool MainWindow::confirmCiBeforeExport()
{
    if (!m_editor.hasCi() || m_editor.checkCi().isEmpty())
        return true;
    CiCheckDialog dialog(m_editor, this);
    dialog.setExportMode(true);
    const bool exportAnyway = dialog.exec() == QDialog::Accepted;
    if (dialog.exportCancelledByGoTo())
        statusBar()->showMessage(tr("Export abgebrochen: Das gewählte Objekt verstösst gegen das CI. Nach dem Korrigieren erneut exportieren."),
                                 10000);
    return exportAnyway;
}

void MainWindow::showCiEditor(const QString& path)
{
    CiEditorDialog dialog(m_editor, this);
    if (!path.isEmpty())
        dialog.openPackage(path);
    connect(&dialog, &CiEditorDialog::saved, this, [this](const QString&) {
        // Geändertes CI: das aktive Dokument und das Projekt gleich nachprüfen
        if (m_project && !m_project->ciPath().isEmpty()) {
            m_projectCi = cisupport::resolveFile(m_project->ciPath());
            m_projectDocker->setProject(m_project, m_projectCi);
        }
        checkCiUpdate();
    });
    dialog.exec();
}

} // namespace vek
