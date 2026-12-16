#include "CiDialogs.h"

#include "Canvas.h"
#include "CiSupport.h"
#include "Ed25519.h"
#include "Editor.h"
#include "Icons.h"
#include "ObjectManager.h"
#include "Serialization.h"
#include "Theme.h"

#include <QCheckBox>
#include <QComboBox>
#include <QCryptographicHash>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHash>
#include <QHeaderView>
#include <QJsonDocument>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QStandardPaths>
#include <QTreeWidget>
#include <QVBoxLayout>

namespace vek {

// --- Bausteine ---------------------------------------------------------------------------------------------------

namespace ciui {

QImage renderObjects(const QJsonArray& objects, int maxSide)
{
    static QHash<QByteArray, QImage> cache;
    const QByteArray key = QCryptographicHash::hash(QJsonDocument(objects).toJson(QJsonDocument::Compact), QCryptographicHash::Sha1)
                           + QByteArray::number(maxSide);
    if (const auto it = cache.constFind(key); it != cache.constEnd())
        return *it;
    QRectF bounds;
    for (const QJsonValue& v : objects) {
        std::unique_ptr<Node> node = serial::fromJson(v.toObject(), serial::Ids::Drop);
        if (const auto* o = node_cast<DrawObject>(node.get()))
            bounds = bounds.isNull() ? o->boundingRect() : bounds.united(o->boundingRect());
    }
    if (bounds.isEmpty())
        return {};
    // Eigene, unsichtbare Zeichenfläche auf ein Dokument in der Grösse der Objekte
    const QSizeF size(std::max(1.0, bounds.width()), std::max(1.0, bounds.height()));
    Editor ed;
    ed.setDocument(std::make_unique<Document>(size), QString());
    ed.insertObjects(objects, QPointF(size.width() / 2, size.height() / 2), QString());
    ed.document().setClean();
    Canvas canvas(ed);
    const double pxPerMm = maxSide / std::max(size.width(), size.height());
    QImage img(QSize(std::max(1, int(std::ceil(size.width() * pxPerMm))), std::max(1, int(std::ceil(size.height() * pxPerMm)))),
               QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    {
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        canvas.renderPage(p, 0, pxPerMm, QPointF(0, 0), false);
    }
    if (cache.size() > 200)
        cache.clear();
    cache.insert(key, img);
    return img;
}

QIcon kindIcon(ci::Kind kind)
{
    switch (kind) {
    case ci::Kind::Color: return icon(QStringLiteral("color-palettes"));
    case ci::Kind::Paragraph: return icon(QStringLiteral("docker-styles"));
    case ci::Kind::Character: return icon(QStringLiteral("tool-text"));
    case ci::Kind::Font: return icon(QStringLiteral("font"));
    case ci::Kind::Logo: return icon(QStringLiteral("symbol"));
    case ci::Kind::Variable: return icon(QStringLiteral("text-frame"));
    case ci::Kind::Page: return icon(QStringLiteral("page-settings"));
    case ci::Kind::Master: return icon(QStringLiteral("page-to-master"));
    case ci::Kind::Template: return icon(QStringLiteral("doc-template"));
    }
    return {};
}

QIcon elementIcon(const ci::Element& element, int size)
{
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    {
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        if (const std::optional<Color> c = element.color()) {
            p.setPen(theme::pick(QColor(90, 90, 90), QColor(170, 175, 182)));
            p.setBrush(QColor(c->r, c->g, c->b));
            p.drawRoundedRect(QRectF(1.5, 1.5, size - 3, size - 3), 2, 2);
        } else if (element.kind == ci::Kind::Logo) {
            const QImage img = renderObjects(element.value.value(QStringLiteral("objects")).toArray(), size * 2);
            if (!img.isNull()) {
                const QSizeF s = QSizeF(img.size()).scaled(QSizeF(size, size), Qt::KeepAspectRatio);
                p.drawImage(QRectF(QPointF((size - s.width()) / 2, (size - s.height()) / 2), s), img);
            }
        } else {
            p.drawPixmap(0, 0, kindIcon(element.kind).pixmap(size, size));
        }
        if (element.locked) {
            const int l = std::max(8, size / 2);
            p.drawPixmap(size - l, size - l, icon(QStringLiteral("lock")).pixmap(l, l));
        }
    }
    return QIcon(pm);
}

QString signatureText(const ci::Package& package, ci::Trust trust)
{
    QString s = ci::trustText(trust);
    if (!package.signature.isEmpty()) {
        s += QStringLiteral(" · ") + QObject::tr("Schlüssel %1").arg(ed25519::fingerprint(package.signature.publicKey));
        if (!package.signature.signer.isEmpty())
            s += QStringLiteral(" · ") + package.signature.signer;
    }
    return s;
}

} // namespace ciui

// --- Hinweisleiste -----------------------------------------------------------------------------------------------

CiNoticeBar::CiNoticeBar(QWidget* parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("ciNoticeBar"));
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(10, 5, 6, 5);
    row->setSpacing(8);
    m_icon = new QLabel(this);
    m_icon->setPixmap(icon(QStringLiteral("help-update")).pixmap(18, 18));
    row->addWidget(m_icon);
    m_text = new QLabel(this);
    m_text->setObjectName(QStringLiteral("ciNoticeText"));
    m_text->setWordWrap(true);
    row->addWidget(m_text, 1);
    m_apply = new QPushButton(icon(QStringLiteral("help-update")), tr("Übernehmen"), this);
    m_apply->setObjectName(QStringLiteral("ciNoticeApply"));
    m_details = new QPushButton(tr("Änderungen …"), this);
    m_details->setObjectName(QStringLiteral("ciNoticeDetails"));
    m_close = new QPushButton(tr("Später"), this);
    m_close->setObjectName(QStringLiteral("ciNoticeClose"));
    for (QPushButton* b : {m_apply, m_details, m_close})
        row->addWidget(b);
    connect(m_apply, &QPushButton::clicked, this, &CiNoticeBar::applyRequested);
    connect(m_details, &QPushButton::clicked, this, &CiNoticeBar::detailsRequested);
    connect(m_close, &QPushButton::clicked, this, [this] {
        hide();
        emit dismissed();
    });
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral("QFrame#ciNoticeBar { background: @{#fff6e5|#3a3020}; border-bottom: 1px solid "
                                                "@{#e6c88a|#6b5a35}; } QLabel#ciNoticeText { color: @text; }")));
    });
    hide();
}

void CiNoticeBar::showUpdate(const QStringList& changedLevels, int changes)
{
    m_icon->setPixmap(icon(QStringLiteral("help-update")).pixmap(18, 18));
    m_text->setText(tr("CI aktualisiert – übernehmen? %1: %n Änderung(en) seit dem letzten Übernehmen.", nullptr, changes)
                        .arg(changedLevels.join(QStringLiteral("; "))));
    m_apply->show();
    m_details->show();
    m_close->setText(tr("Später"));
    show();
}

void CiNoticeBar::showWarning(const QString& text)
{
    m_icon->setPixmap(icon(QStringLiteral("lock")).pixmap(18, 18));
    m_text->setText(text);
    m_apply->hide();
    m_details->hide();
    m_close->setText(tr("Schliessen"));
    show();
}

QString CiNoticeBar::text() const
{
    return m_text->text();
}

// --- Übersicht der Änderungen ------------------------------------------------------------------------------------

CiUpdateDialog::CiUpdateDialog(const QString& linkName, const QStringList& changedLevels, const QList<ci::Change>& changes, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("CI aktualisiert"));
    setMinimumSize(560, 380);
    auto* layout = new QVBoxLayout(this);
    QStringList levels;
    for (const QString& l : changedLevels)
        levels << l.toHtmlEscaped();
    m_head = new QLabel(tr("<b>Geändert: %1</b><br>Das Dokument verwendet das CI «%2». %n Änderung(en); Übernehmen setzt die Stile, Farben "
                           "und das Seitenformat des Dokuments auf den neuen Stand (ein Rückgängig-Schritt).",
                           nullptr, int(changes.size()))
                            .arg(levels.join(QStringLiteral("<br>")), linkName.toHtmlEscaped()),
                        this);
    m_head->setObjectName(QStringLiteral("ciUpdateHeader"));
    m_head->setWordWrap(true);
    layout->addWidget(m_head);
    m_list = new QTreeWidget(this);
    m_list->setObjectName(QStringLiteral("ciChanges"));
    m_list->setHeaderLabels({tr("Änderung"), tr("Element"), tr("Vorher"), tr("Nachher")});
    m_list->setRootIsDecorated(false);
    m_list->setAlternatingRowColors(true);
    for (const ci::Change& c : changes) {
        auto* item = new QTreeWidgetItem(m_list);
        switch (c.type) {
        case ci::Change::Type::Added:
            item->setText(0, tr("Neu"));
            item->setIcon(0, icon(QStringLiteral("node-add")));
            break;
        case ci::Change::Type::Changed:
            item->setText(0, tr("Geändert"));
            item->setIcon(0, icon(QStringLiteral("edit-replace")));
            break;
        case ci::Change::Type::Removed:
            item->setText(0, tr("Entfernt"));
            item->setIcon(0, icon(QStringLiteral("fx-clear")));
            break;
        }
        item->setText(1, QStringLiteral("%1 «%2»").arg(ci::kindName(c.kind), c.name));
        item->setIcon(1, ciui::kindIcon(c.kind));
        item->setText(2, c.before);
        item->setText(3, c.after);
        item->setToolTip(1, c.text());
    }
    m_list->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    layout->addWidget(m_list, 1);
    auto* buttons = new QDialogButtonBox(this);
    QPushButton* apply = buttons->addButton(tr("Übernehmen"), QDialogButtonBox::AcceptRole);
    apply->setObjectName(QStringLiteral("ciUpdateApply"));
    apply->setIcon(icon(QStringLiteral("help-update")));
    buttons->addButton(tr("Später"), QDialogButtonBox::RejectRole);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
}

// --- CI-Prüfung --------------------------------------------------------------------------------------------------

CiCheckDialog::CiCheckDialog(Editor& editor, QWidget* parent)
    : QDialog(parent), m_editor(editor)
{
    setWindowTitle(tr("CI-Prüfung"));
    setMinimumSize(600, 400);
    auto* layout = new QVBoxLayout(this);
    m_summary = new QLabel(this);
    m_summary->setObjectName(QStringLiteral("ciCheckSummary"));
    m_summary->setWordWrap(true);
    layout->addWidget(m_summary);
    m_list = new QTreeWidget(this);
    m_list->setObjectName(QStringLiteral("ciViolations"));
    m_list->setHeaderLabels({tr("Seite"), tr("Objekt"), tr("Verstoss")});
    m_list->setRootIsDecorated(false);
    m_list->setAlternatingRowColors(true);
    layout->addWidget(m_list, 1);
    auto* row = new QHBoxLayout;
    m_goTo = new QPushButton(icon(QStringLiteral("zoom-selection")), tr("Gehe zu"), this);
    m_goTo->setObjectName(QStringLiteral("ciGoTo"));
    auto* again = new QPushButton(icon(QStringLiteral("help-update")), tr("Erneut prüfen"), this);
    row->addWidget(m_goTo);
    row->addWidget(again);
    row->addStretch(1);
    m_export = new QPushButton(icon(QStringLiteral("doc-pdf")), tr("Trotzdem exportieren"), this);
    m_export->setObjectName(QStringLiteral("ciExportAnyway"));
    m_export->hide();
    auto* close = new QPushButton(tr("Schliessen"), this);
    row->addWidget(m_export);
    row->addWidget(close);
    layout->addLayout(row);
    connect(m_goTo, &QPushButton::clicked, this, [this] { goTo(m_list->indexOfTopLevelItem(m_list->currentItem())); });
    connect(m_list, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem* item) { goTo(m_list->indexOfTopLevelItem(item)); });
    connect(m_list, &QTreeWidget::currentItemChanged, this, [this] { m_goTo->setEnabled(m_list->currentItem()); });
    connect(again, &QPushButton::clicked, this, &CiCheckDialog::refresh);
    connect(m_export, &QPushButton::clicked, this, &QDialog::accept);
    connect(close, &QPushButton::clicked, this, &QDialog::reject);
    refresh();
}

void CiCheckDialog::setExportMode(bool on)
{
    m_export->setVisible(on);
    setWindowTitle(on ? tr("CI-Prüfung vor dem PDF-Export") : tr("CI-Prüfung"));
    refresh();
}

void CiCheckDialog::refresh()
{
    const ci::Link link = m_editor.ciLink();
    m_violations = m_editor.checkCi();
    m_list->clear();
    for (const ci::Violation& v : std::as_const(m_violations)) {
        auto* item = new QTreeWidgetItem(m_list);
        item->setText(0, v.page < 0 ? tr("Masterseite") : QString::number(v.page + 1));
        // Name bzw. Art in der Sprache der Oberfläche («Text», «Kurve»), wie im Objekt-Manager
        const Node* node = m_editor.document().find(v.object);
        item->setText(1, node ? displayName(*node) : v.objectName);
        item->setText(2, v.text());
        if (v.what != ci::Violation::What::Font)
            if (const std::optional<Color> c = Color::fromHex(v.value)) {
                QPixmap pm(14, 14);
                pm.fill(c->toQColor());
                item->setIcon(2, QIcon(pm));
            }
    }
    m_list->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    if (link.isEmpty())
        m_summary->setText(tr("Das Dokument ist mit keinem CI verknüpft."));
    else if (link.foreignColors && link.foreignFonts)
        m_summary->setText(tr("Das CI «%1» erlaubt fremde Farben und Schriften; es gibt nichts zu prüfen.").arg(link.name));
    else if (m_violations.isEmpty())
        m_summary->setText(tr("Alles im CI «%1»: keine fremden Farben oder Schriften.").arg(link.name));
    else
        m_summary->setText(tr("%n Verstoss/Verstösse gegen das CI «%1». «Gehe zu» zeigt das Objekt.", nullptr, int(m_violations.size()))
                               .arg(link.name));
    m_goTo->setEnabled(false);
    if (m_list->topLevelItemCount() > 0)
        m_list->setCurrentItem(m_list->topLevelItem(0));
}

void CiCheckDialog::goTo(int row)
{
    if (row < 0 || row >= m_violations.size())
        return;
    const ci::Violation v = m_violations[row];
    // Vor dem Export (modal): erst schliessen, der Export unterbleibt, das Objekt ist danach zum Korrigieren gewählt
    if (m_export->isVisible()) {
        m_exportCancelled = true;
        reject();
    }
    if (v.page >= 0)
        m_editor.setCurrentPageIndex(v.page);
    m_editor.setSelection({v.object});
    emit goToRequested(v.object, v.page);
}

// --- CI verknüpfen -----------------------------------------------------------------------------------------------

CiLinkDialog::CiLinkDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("CI verknüpfen"));
    setMinimumSize(640, 420);
    auto* layout = new QVBoxLayout(this);
    auto* note = new QLabel(tr("Wählen Sie das CI des Dokuments. Das Dokument übernimmt dessen Stile, Farben und Seitenformat und "
                               "merkt sich das Paket: Ändert es sich, fragt TANGENTA beim Öffnen, ob es die Änderungen übernehmen soll."),
                            this);
    note->setWordWrap(true);
    layout->addWidget(note);
    m_packages = new QTreeWidget(this);
    m_packages->setObjectName(QStringLiteral("ciPackages"));
    m_packages->setHeaderLabels({tr("CI"), tr("Ebene"), tr("Version"), tr("Ort")});
    m_packages->setRootIsDecorated(false);
    auto add = [this](const QString& path) {
        const QJsonObject m = ci::manifest(path);
        if (m.isEmpty())
            return static_cast<QTreeWidgetItem*>(nullptr);
        auto* item = new QTreeWidgetItem(m_packages);
        item->setIcon(0, icon(QStringLiteral("color-palettes")));
        item->setText(0, m.value(QStringLiteral("name")).toString());
        item->setText(1, ci::levelName(ci::levelFromKey(m.value(QStringLiteral("level")).toString()).value_or(ci::Level::Customer)));
        item->setText(2, QString::number(m.value(QStringLiteral("ciVersion")).toInt()));
        item->setText(3, QDir::toNativeSeparators(path));
        item->setData(0, Qt::UserRole, path);
        return item;
    };
    for (const QString& path : cisupport::globalPackages())
        add(path);
    m_packages->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    layout->addWidget(m_packages, 1);
    m_chain = new QLabel(this);
    m_chain->setObjectName(QStringLiteral("ciChainPreview"));
    m_chain->setWordWrap(true);
    m_chain->setTextFormat(Qt::RichText);
    layout->addWidget(m_chain);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_ok = buttons->button(QDialogButtonBox::Ok);
    m_ok->setText(tr("Verknüpfen"));
    QPushButton* other = buttons->addButton(tr("Andere Datei …"), QDialogButtonBox::ActionRole);
    other->setIcon(icon(QStringLiteral("doc-open")));
    connect(other, &QPushButton::clicked, this, [this, add] {
        const QString path = QFileDialog::getOpenFileName(this, tr("CI-Paket wählen"), cisupport::globalFolder(), tr("CI-Pakete (*.vci)"));
        if (path.isEmpty())
            return;
        if (QTreeWidgetItem* item = add(path))
            m_packages->setCurrentItem(item);
    });
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_packages, &QTreeWidget::currentItemChanged, this, &CiLinkDialog::showChain);
    connect(m_packages, &QTreeWidget::itemDoubleClicked, this, [this] {
        if (m_ok->isEnabled())
            accept();
    });
    layout->addWidget(buttons);
    if (m_packages->topLevelItemCount() == 0)
        m_chain->setText(tr("Im globalen CI-Ordner (%1) liegen keine CI-Pakete. Wählen Sie «Andere Datei …».")
                             .arg(QDir::toNativeSeparators(cisupport::globalFolder()).toHtmlEscaped()));
    showChain();
}

QString CiLinkDialog::selectedPath() const
{
    const QTreeWidgetItem* item = m_packages->currentItem();
    return item ? item->data(0, Qt::UserRole).toString() : QString();
}

void CiLinkDialog::selectPath(const QString& path)
{
    for (int i = 0; i < m_packages->topLevelItemCount(); ++i)
        if (QFileInfo(m_packages->topLevelItem(i)->data(0, Qt::UserRole).toString()) == QFileInfo(path)) {
            m_packages->setCurrentItem(m_packages->topLevelItem(i));
            return;
        }
}

void CiLinkDialog::showChain()
{
    const QString path = selectedPath();
    m_ok->setEnabled(false);
    if (path.isEmpty())
        return;
    const ci::Resolved r = cisupport::resolveFile(path);
    QStringList names;
    for (const ci::Package& p : r.chain)
        names << QStringLiteral("%1 <b>%2</b>").arg(ci::levelName(p.level), p.name.toHtmlEscaped());
    int locked = 0;
    for (const ci::ResolvedElement& e : r.elements)
        locked += e.element.locked ? 1 : 0;
    QString text = names.join(QStringLiteral(" → "));
    text += QStringLiteral("<br>") + tr("%1 Elemente, davon %2 gesperrt").arg(r.elements.size()).arg(locked);
    if (!r.ok())
        text += QStringLiteral("<br><span style=\"color:%1\">%2</span>").arg(theme::hex(theme::Ui::Error), r.error.toHtmlEscaped());
    m_chain->setText(text);
    m_ok->setEnabled(r.ok());
}

// --- Neues Projekt -----------------------------------------------------------------------------------------------

NewProjectDialog::NewProjectDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Neues Projekt"));
    setMinimumWidth(560);
    auto* layout = new QVBoxLayout(this);
    auto* note = new QLabel(tr("Ein Projekt ist ein Ordner mit Unterordnern für Dokumente, Bilder und Ausgaben und einem eigenen CI. "
                               "Das Projekt-CI erbt alles vom Kunden-CI; Abweichungen tragen Sie im CI-Editor ein."),
                            this);
    note->setWordWrap(true);
    layout->addWidget(note);
    auto* form = new QFormLayout;
    m_name = new QLineEdit(this);
    m_name->setObjectName(QStringLiteral("projectName"));
    m_name->setPlaceholderText(tr("z. B. Herbstkampagne 2027"));
    form->addRow(tr("Name:"), m_name);
    auto* where = new QHBoxLayout;
    m_location = new QLineEdit(QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(QStringLiteral("TANGENTA-Projekte")),
                               this);
    m_location->setObjectName(QStringLiteral("projectLocation"));
    auto* browse = new QPushButton(tr("Durchsuchen …"), this);
    where->addWidget(m_location, 1);
    where->addWidget(browse);
    form->addRow(tr("Ort:"), where);
    m_ci = new QComboBox(this);
    m_ci->setObjectName(QStringLiteral("projectCi"));
    m_ci->addItem(tr("(ohne Kunden-CI)"), QString());
    for (const QString& path : cisupport::globalPackages()) {
        const QJsonObject m = ci::manifest(path);
        m_ci->addItem(icon(QStringLiteral("color-palettes")),
                      QStringLiteral("%1 (%2)").arg(m.value(QStringLiteral("name")).toString(),
                                                    ci::levelName(ci::levelFromKey(m.value(QStringLiteral("level")).toString()).value_or(ci::Level::Customer))),
                      path);
    }
    m_ci->addItem(icon(QStringLiteral("doc-open")), tr("Andere Datei …"), QStringLiteral("?"));
    form->addRow(tr("Kunden-CI:"), m_ci);
    layout->addLayout(form);
    m_preview = new QLabel(this);
    m_preview->setWordWrap(true);
    theme::bind(m_preview, [this] { m_preview->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
    layout->addWidget(m_preview);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_ok = buttons->button(QDialogButtonBox::Ok);
    m_ok->setText(tr("Anlegen"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
    connect(browse, &QPushButton::clicked, this, [this] {
        const QString dir = QFileDialog::getExistingDirectory(this, tr("Ort des Projekts"), m_location->text());
        if (!dir.isEmpty())
            m_location->setText(QDir::toNativeSeparators(dir));
    });
    connect(m_ci, &QComboBox::activated, this, [this](int index) {
        if (m_ci->itemData(index).toString() != QLatin1String("?"))
            return;
        const QString path = QFileDialog::getOpenFileName(this, tr("Kunden-CI wählen"), cisupport::globalFolder(), tr("CI-Pakete (*.vci)"));
        if (path.isEmpty()) {
            m_ci->setCurrentIndex(0);
            return;
        }
        const QJsonObject m = ci::manifest(path);
        m_ci->insertItem(index, icon(QStringLiteral("color-palettes")), m.value(QStringLiteral("name")).toString(), path);
        m_ci->setCurrentIndex(index);
    });
    connect(m_name, &QLineEdit::textChanged, this, &NewProjectDialog::updateOk);
    connect(m_location, &QLineEdit::textChanged, this, &NewProjectDialog::updateOk);
    updateOk();
}

QString NewProjectDialog::name() const
{
    return m_name->text().trimmed();
}

QString NewProjectDialog::location() const
{
    return QDir::fromNativeSeparators(m_location->text().trimmed());
}

QString NewProjectDialog::customerCi() const
{
    const QString data = m_ci->currentData().toString();
    return data == QLatin1String("?") ? QString() : data;
}

void NewProjectDialog::updateOk()
{
    const bool ok = !name().isEmpty() && !location().isEmpty();
    m_ok->setEnabled(ok);
    m_preview->setText(ok ? tr("Ordner: %1").arg(QDir::toNativeSeparators(QDir(location()).filePath(project::safeFileName(name())))) : QString());
}

} // namespace vek
