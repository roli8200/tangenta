#include "ProjectDocker.h"

#include "Canvas.h"
#include "CiDialogs.h"
#include "Editor.h"
#include "Icons.h"
#include "TextDockers.h"
#include "TextTool.h"
#include "Theme.h"

#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonDocument>
#include <QLabel>
#include <QListWidget>
#include <QMimeData>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>

namespace vek {

namespace {
constexpr int KindRole = Qt::UserRole + 1;
constexpr int NameRole = Qt::UserRole + 2;
constexpr int ValueRole = Qt::UserRole + 3;

QToolButton* toolButton(const QString& iconName, const QString& text, QWidget* parent)
{
    auto* b = new QToolButton(parent);
    b->setIcon(icon(iconName));
    b->setText(text);
    b->setToolTip(text);
    b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    b->setAutoRaise(true);
    return b;
}

QLabel* heading(const QString& text, QWidget* parent)
{
    auto* l = new QLabel(text, parent);
    QFont f = l->font();
    f.setBold(true);
    l->setFont(f);
    return l;
}
} // namespace

// --- Baum der Elemente -------------------------------------------------------------------------------------------

CiElementTree::CiElementTree(QWidget* parent)
    : QTreeWidget(parent)
{
    setDragEnabled(true);
    setDragDropMode(QAbstractItemView::DragOnly);
}

QStringList CiElementTree::mimeTypes() const
{
    return {Editor::clipboardMime(), QStringLiteral("application/x-color")};
}

QMimeData* CiElementTree::mimeData(const QList<QTreeWidgetItem*>& items) const
{
    if (items.isEmpty())
        return nullptr;
    const QTreeWidgetItem* item = items.first();
    const std::optional<ci::Kind> kind = ci::kindFromKey(item->data(0, KindRole).toString());
    const QJsonObject value = item->data(0, ValueRole).toJsonObject();
    auto* mime = new QMimeData;
    if (kind == ci::Kind::Logo) {
        mime->setData(Editor::clipboardMime(), QJsonDocument(value.value(QStringLiteral("objects")).toArray()).toJson(QJsonDocument::Compact));
    } else if (kind == ci::Kind::Color) {
        if (const std::optional<Color> c = Color::fromHex(value.value(QStringLiteral("color")).toString()))
            mime->setColorData(c->toQColor());
    }
    return mime;
}

// --- Andockfenster -----------------------------------------------------------------------------------------------

ProjectDocker::ProjectDocker(Editor& editor, Canvas& canvas, QWidget* parent)
    : QWidget(parent), m_editor(editor), m_canvas(canvas)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(6);

    // Projekt
    auto* projectRow = new QHBoxLayout;
    m_projectLabel = heading(QString(), this);
    m_projectLabel->setObjectName(QStringLiteral("projectTitle"));
    m_projectLabel->setWordWrap(true);
    projectRow->addWidget(m_projectLabel, 1);
    QToolButton* newProject = toolButton(QStringLiteral("doc-new"), tr("Neues Projekt …"), this);
    newProject->setToolButtonStyle(Qt::ToolButtonIconOnly);
    QToolButton* openProject = toolButton(QStringLiteral("doc-open"), tr("Projekt öffnen …"), this);
    openProject->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_closeProject = toolButton(QStringLiteral("doc-close"), tr("Projekt schliessen"), this);
    m_closeProject->setToolButtonStyle(Qt::ToolButtonIconOnly);
    projectRow->addWidget(newProject);
    projectRow->addWidget(openProject);
    projectRow->addWidget(m_closeProject);
    layout->addLayout(projectRow);
    m_documents = new QListWidget(this);
    m_documents->setObjectName(QStringLiteral("projectDocuments"));
    m_documents->setMaximumHeight(120);
    layout->addWidget(m_documents);
    auto* docRow = new QHBoxLayout;
    m_newDocument = toolButton(QStringLiteral("doc-new"), tr("Neues Dokument"), this);
    QToolButton* folder = toolButton(QStringLiteral("script-folder"), tr("Ordner"), this);
    folder->setToolTip(tr("Projektordner im Dateimanager öffnen"));
    docRow->addWidget(m_newDocument);
    docRow->addWidget(folder);
    docRow->addStretch(1);
    layout->addLayout(docRow);

    // CI
    auto* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    layout->addWidget(line);
    m_ciLabel = new QLabel(this);
    m_ciLabel->setObjectName(QStringLiteral("ciTitle"));
    m_ciLabel->setWordWrap(true);
    m_ciLabel->setTextFormat(Qt::RichText);
    layout->addWidget(m_ciLabel);
    auto* ciRow = new QHBoxLayout;
    QToolButton* link = toolButton(QStringLiteral("text-link"), tr("Verknüpfen …"), this);
    link->setToolTip(tr("Dokument mit einem CI-Paket verknüpfen"));
    QToolButton* edit = toolButton(QStringLiteral("color-palettes"), tr("CI-Editor …"), this);
    m_check = toolButton(QStringLiteral("edit-find"), tr("Prüfen …"), this);
    m_check->setToolTip(tr("CI-Prüfung: fremde Farben und Schriften im Dokument"));
    ciRow->addWidget(link);
    ciRow->addWidget(edit);
    ciRow->addWidget(m_check);
    ciRow->addStretch(1);
    layout->addLayout(ciRow);
    m_elements = new CiElementTree(this);
    m_elements->setObjectName(QStringLiteral("ciElements"));
    m_elements->setHeaderLabels({tr("Element"), tr("Herkunft")});
    m_elements->setIconSize(QSize(20, 20));
    m_elements->header()->setStretchLastSection(true);
    layout->addWidget(m_elements, 1);
    auto* hint = new QLabel(tr("Doppelklick verwendet ein Element: Farbe füllt die Auswahl, Stil weist zu, Textvariable kommt an die "
                               "Schreibmarke, Logo auf die Seite (oder hineinziehen)."),
                            this);
    hint->setWordWrap(true);
    theme::bind(hint, [hint] { hint->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
    layout->addWidget(hint);

    connect(newProject, &QToolButton::clicked, this, &ProjectDocker::newProjectRequested);
    connect(openProject, &QToolButton::clicked, this, &ProjectDocker::openProjectRequested);
    connect(m_closeProject, &QToolButton::clicked, this, &ProjectDocker::closeProjectRequested);
    connect(m_newDocument, &QToolButton::clicked, this, &ProjectDocker::newDocumentRequested);
    connect(folder, &QToolButton::clicked, this, [this] {
        if (m_project)
            QDesktopServices::openUrl(QUrl::fromLocalFile(m_project->folder));
    });
    connect(m_documents, &QListWidget::itemDoubleClicked, this,
            [this](QListWidgetItem* item) { emit openDocumentRequested(item->data(Qt::UserRole).toString()); });
    connect(link, &QToolButton::clicked, this, &ProjectDocker::linkCiRequested);
    connect(edit, &QToolButton::clicked, this, &ProjectDocker::ciEditorRequested);
    connect(m_check, &QToolButton::clicked, this, &ProjectDocker::checkRequested);
    connect(m_elements, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem* item) { useItem(item); });
    connect(&m_editor, &Editor::documentReplaced, this, &ProjectDocker::refresh);
    connect(&m_editor, &Editor::documentChanged, this, [this] {
        // Nur neu aufbauen, wenn sich der CI-Stand geändert hat (sonst bei jedem Strich)
        const QString key = m_editor.ciLink().hash + QString::number(m_editor.ciLink().elements.size());
        if (key != property("ciKey").toString())
            refresh();
    });
    refresh();
}

void ProjectDocker::setProject(const std::optional<project::Project>& project, const ci::Resolved& projectCi)
{
    m_project = project;
    m_projectCi = projectCi;
    refresh();
}

QTreeWidgetItem* ProjectDocker::itemFor(ci::Kind kind, const QString& name) const
{
    for (int i = 0; i < m_elements->topLevelItemCount(); ++i) {
        QTreeWidgetItem* group = m_elements->topLevelItem(i);
        for (int j = 0; j < group->childCount(); ++j)
            if (group->child(j)->data(0, KindRole).toString() == ci::kindKey(kind) && group->child(j)->data(0, NameRole).toString() == name)
                return group->child(j);
    }
    return nullptr;
}

void ProjectDocker::refresh()
{
    // Projekt und seine Dokumente
    m_documents->clear();
    if (m_project) {
        m_projectLabel->setText(tr("Projekt: %1").arg(m_project->name));
        m_projectLabel->setToolTip(QDir::toNativeSeparators(m_project->folder));
        const QDir base(m_project->documentsPath());
        for (const QString& file : m_project->documentFiles()) {
            auto* item = new QListWidgetItem(icon(file.endsWith(QStringLiteral(".vte")) ? QStringLiteral("doc-template") : QStringLiteral("doc-new")),
                                             QDir::toNativeSeparators(base.relativeFilePath(file)), m_documents);
            item->setData(Qt::UserRole, file);
            item->setToolTip(QDir::toNativeSeparators(file));
        }
        if (m_documents->count() == 0) {
            auto* empty = new QListWidgetItem(tr("Noch keine Dokumente: «Neues Dokument» legt eines im Projekt an."), m_documents);
            empty->setFlags(Qt::NoItemFlags);
        }
    } else {
        m_projectLabel->setText(tr("Kein Projekt offen"));
        m_projectLabel->setToolTip({});
    }
    m_documents->setVisible(m_project.has_value());
    m_newDocument->setVisible(m_project.has_value());
    m_closeProject->setEnabled(m_project.has_value());

    // CI: das des Dokuments, sonst das des Projekts
    const ci::Link link = m_editor.ciLink();
    setProperty("ciKey", link.hash + QString::number(link.elements.size()));
    QList<ci::ResolvedElement> elements = link.elements;
    QString title;
    if (!link.isEmpty()) {
        QStringList chain;
        for (const ci::ChainEntry& c : link.chain)
            chain << c.name.toHtmlEscaped();
        title = tr("<b>CI: %1</b> (%2, Version %3)").arg(link.name.toHtmlEscaped(), ci::levelName(link.level)).arg(link.version);
        if (chain.size() > 1)
            title += QStringLiteral("<br>") + chain.join(QStringLiteral(" → "));
        if (!link.foreignColors || !link.foreignFonts)
            title += QStringLiteral("<br>") + (!link.foreignColors && !link.foreignFonts ? tr("Nur CI-Farben und CI-Schriften erlaubt")
                                                 : !link.foreignColors                   ? tr("Nur CI-Farben erlaubt")
                                                                                         : tr("Nur CI-Schriften erlaubt"));
    } else if (!m_projectCi.chain.isEmpty()) {
        elements = m_projectCi.elements;
        title = tr("<b>Projekt-CI: %1</b><br>Das Dokument ist noch nicht verknüpft.").arg(m_projectCi.chain.last().name.toHtmlEscaped());
    } else {
        title = tr("<b>Kein CI</b><br>Verknüpfen Sie das Dokument mit einem CI-Paket.");
    }
    m_ciLabel->setText(title);
    m_check->setEnabled(!link.isEmpty());

    m_elements->clear();
    for (ci::Kind kind : ci::allKinds()) {
        QTreeWidgetItem* group = nullptr;
        for (const ci::ResolvedElement& r : std::as_const(elements)) {
            if (r.element.kind != kind)
                continue;
            if (!group) {
                group = new QTreeWidgetItem(m_elements);
                group->setText(0, ci::kindPluralName(kind));
                group->setIcon(0, ciui::kindIcon(kind));
                group->setFlags(Qt::ItemIsEnabled);
                QFont f = group->font(0);
                f.setBold(true);
                group->setFont(0, f);
            }
            auto* item = new QTreeWidgetItem(group);
            item->setText(0, r.element.name);
            item->setIcon(0, ciui::elementIcon(r.element, 20));
            item->setText(1, r.originText());
            if (r.element.locked)
                item->setIcon(1, icon(QStringLiteral("lock")));
            item->setToolTip(0, QStringLiteral("%1 «%2»\n%3\n%4").arg(ci::kindName(kind), r.element.name, r.element.summary(), r.originText()));
            item->setToolTip(1, item->toolTip(0));
            item->setData(0, KindRole, ci::kindKey(kind));
            item->setData(0, NameRole, r.element.name);
            item->setData(0, ValueRole, r.element.value);
            Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;
            if (kind == ci::Kind::Logo || kind == ci::Kind::Color)
                flags |= Qt::ItemIsDragEnabled;
            item->setFlags(flags);
        }
        if (group)
            group->setExpanded(true);
    }
    m_elements->resizeColumnToContents(0);
}

void ProjectDocker::useItem(QTreeWidgetItem* item)
{
    if (!item)
        return;
    const std::optional<ci::Kind> kind = ci::kindFromKey(item->data(0, KindRole).toString());
    const QString name = item->data(0, NameRole).toString();
    const QJsonObject value = item->data(0, ValueRole).toJsonObject();
    if (!kind)
        return;
    switch (*kind) {
    case ci::Kind::Color:
        if (const std::optional<Color> c = Color::fromHex(value.value(QStringLiteral("color")).toString()))
            m_editor.setSelectionFill(Fill::solid(*c));
        break;
    case ci::Kind::Paragraph:
    case ci::Kind::Character: {
        // Beim Schreiben: auf den Absatz an der Schreibmarke bzw. die markierten Zeichen, sonst auf die gewählten Texte
        const QString kindKey = *kind == ci::Kind::Paragraph ? QStringLiteral("paragraph") : QStringLiteral("character");
        if (!applyTextStyleAtCursor(m_canvas, m_editor.styles(), kindKey, name))
            m_editor.applyStyle(kindKey, name);
        break;
    }
    case ci::Kind::Variable:
        if (m_canvas.currentTool() == &m_canvas.textTool() && m_canvas.textTool().editing())
            m_canvas.textTool().insertVariable(QStringLiteral("ci:") + name);
        else
            emit message(tr("Klicken Sie mit dem Textwerkzeug in einen Text; dann setzt ein Doppelklick die Textvariable «%1» an die "
                            "Schreibmarke.")
                             .arg(name));
        break;
    case ci::Kind::Logo:
        m_editor.insertObjects(value.value(QStringLiteral("objects")).toArray(), std::nullopt, tr("Logo einfügen"));
        break;
    case ci::Kind::Template: {
        // Pfad relativ zum Paket (beim Zusammenführen auch absolut gemerkt)
        QString path = value.value(QStringLiteral("absolute")).toString();
        if (path.isEmpty())
            path = value.value(QStringLiteral("path")).toString();
        emit templateRequested(path);
        break;
    }
    case ci::Kind::Font:
        m_editor.applyTextFormat([family = value.value(QStringLiteral("family")).toString()](CharFormat& f) { f.family = family; },
                                 tr("Schrift"));
        break;
    default:
        break;
    }
    // Weiter auf der Zeichenfläche: Tippen und Escape gehören wieder dem Schreiben bzw. dem Werkzeug
    if (*kind != ci::Kind::Template) {
        m_canvas.activateWindow();
        m_canvas.setFocus(Qt::OtherFocusReason);
    }
}

} // namespace vek
