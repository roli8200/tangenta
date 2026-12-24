#include "CiEditor.h"

#include "CiDialogs.h"
#include "CiSupport.h"
#include "ColorDialog.h"
#include "DocumentIO.h"
#include "Ed25519.h"
#include "Editor.h"
#include "FontBox.h"
#include "Icons.h"
#include "ImagePool.h"
#include "ImageObject.h"
#include "Project.h"
#include "Serialization.h"
#include "StyleDialog.h"
#include "TemplateLibrary.h"
#include "Theme.h"

#include <QCoreApplication>
#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QCloseEvent>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QJsonArray>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QSplitter>
#include <QStandardPaths>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>

namespace vek {

namespace {

constexpr int KindRole = Qt::UserRole + 1;
constexpr int NameRole = Qt::UserRole + 2;
constexpr int OwnRole = Qt::UserRole + 3;

enum Column { ColName = 0, ColValue, ColOrigin, ColLock };

// Seite mit Satzspiegel als kleines Bild (weisses Papier, auch im dunklen Schema)
QImage pagePreview(const ci::PageSetup& p, int maxSide)
{
    const double scale = (maxSide - 8) / std::max(p.width, p.height);
    const QSizeF size(p.width * scale, p.height * scale);
    QImage img(maxSide, maxSide, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    QPainter painter(&img);
    painter.setRenderHint(QPainter::Antialiasing);
    const QRectF page(QPointF((maxSide - size.width()) / 2, (maxSide - size.height()) / 2), size);
    painter.setPen(QPen(QColor(150, 150, 150), 1));
    painter.setBrush(Qt::white);
    painter.drawRect(page);
    const QRectF type = page.adjusted(p.inner * scale, p.top * scale, -p.outer * scale, -p.bottom * scale);
    if (p.baseline > 0) {
        painter.setPen(QPen(QColor(168, 191, 240), 0.6));
        const double top = (p.baselineTop > 0 ? p.baselineTop : p.top) * scale;
        for (double y = page.top() + top; y < type.bottom(); y += p.baseline * scale)
            painter.drawLine(QPointF(type.left(), y), QPointF(type.right(), y));
    }
    painter.setPen(QPen(QColor(0, 128, 0), 1, Qt::DashLine));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(type);
    if (p.columns > 1) {
        const double col = (type.width() - (p.columns - 1) * p.gutter * scale) / p.columns;
        for (int i = 1; i < p.columns; ++i) {
            const double x = type.left() + i * col + (i - 1) * p.gutter * scale;
            painter.drawLine(QPointF(x, type.top()), QPointF(x, type.bottom()));
            painter.drawLine(QPointF(x + p.gutter * scale, type.top()), QPointF(x + p.gutter * scale, type.bottom()));
        }
    }
    return img;
}

// Schriftprobe eines Stils bzw. einer Schrift auf weissem Grund
QImage textPreview(const CharFormat& f, const QString& sample, int width)
{
    QImage img(width, 120, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::white);
    QPainter painter(&img);
    painter.setRenderHint(QPainter::TextAntialiasing);
    QFont font(TextObject::resolvedFamily(f.family));
    font.setBold(f.bold);
    font.setItalic(f.italic);
    font.setUnderline(f.underline);
    // So gross wie der Stil, aber nie breiter als die Vorschau (sonst «Titel – Schriftpr…»)
    int pixels = std::clamp(int(f.sizePt * 1.4), 10, 54);
    for (; pixels > 8; --pixels) {
        font.setPixelSize(pixels);
        if (QFontMetrics(font).horizontalAdvance(sample) <= width - 20)
            break;
    }
    font.setPixelSize(pixels);
    painter.setFont(font);
    painter.setPen(f.color ? f.color->toQColor() : QColor(20, 20, 20));
    painter.drawText(img.rect().adjusted(10, 6, -10, -6), Qt::AlignLeft | Qt::AlignVCenter, sample);
    return img;
}

} // namespace

// --- Register mit Elementen --------------------------------------------------------------------------------------

class CiElementPage : public QWidget {
    Q_DECLARE_TR_FUNCTIONS(vek::CiElementPage) // ohne Q_OBJECT sonst unter «QWidget» übersetzt (blieb deutsch)

public:
    CiElementPage(CiEditorDialog* owner, QList<ci::Kind> kinds, const QString& hint)
        : QWidget(owner), m_owner(owner), m_kinds(std::move(kinds))
    {
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(10, 10, 10, 10);
        auto* note = new QLabel(hint, this);
        note->setWordWrap(true);
        theme::bind(note, [note] { note->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
        layout->addWidget(note);
        auto* split = new QSplitter(this);
        m_list = new QTreeWidget(split);
        m_list->setObjectName(QStringLiteral("ciList-") + ci::kindKey(m_kinds.first()));
        m_list->setHeaderLabels({tr("Name"), tr("Wert"), tr("Herkunft"), tr("Sperre")});
        m_list->setRootIsDecorated(false);
        m_list->setIconSize(QSize(22, 22));
        m_list->setAlternatingRowColors(true);
        m_list->header()->setSectionResizeMode(ColName, QHeaderView::ResizeToContents);
        m_list->header()->setSectionResizeMode(ColValue, QHeaderView::Stretch);
        m_list->header()->setSectionResizeMode(ColOrigin, QHeaderView::ResizeToContents);
        m_list->header()->setSectionResizeMode(ColLock, QHeaderView::ResizeToContents);
        auto* side = new QWidget(split);
        auto* sideLayout = new QVBoxLayout(side);
        sideLayout->setContentsMargins(8, 0, 0, 0);
        m_preview = new QLabel(side);
        m_preview->setObjectName(QStringLiteral("ciPreview"));
        m_preview->setMinimumSize(260, 200);
        m_preview->setAlignment(Qt::AlignCenter);
        m_preview->setFrameShape(QFrame::StyledPanel);
        sideLayout->addWidget(m_preview);
        m_details = new QLabel(side);
        m_details->setWordWrap(true);
        m_details->setTextInteractionFlags(Qt::TextSelectableByMouse);
        m_details->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        sideLayout->addWidget(m_details, 1);
        split->setStretchFactor(0, 3);
        split->setStretchFactor(1, 2);
        layout->addWidget(split, 1);

        auto* row = new QHBoxLayout;
        m_new = new QPushButton(icon(QStringLiteral("node-add")), tr("Neu …"), this);
        if (m_kinds.size() > 1 || m_kinds.first() == ci::Kind::Logo) {
            auto* menu = new QMenu(m_new);
            if (m_kinds.first() == ci::Kind::Logo) {
                menu->addAction(icon(QStringLiteral("tool-pick")), tr("Logo aus der Auswahl im Dokument …"), this, [this] { createLogo(false); });
                menu->addAction(icon(QStringLiteral("doc-import")), tr("Logo aus einer Bilddatei …"), this, [this] { createLogo(true); });
            } else {
                for (ci::Kind k : std::as_const(m_kinds))
                    menu->addAction(ciui::kindIcon(k), ci::kindName(k) + QStringLiteral(" …"), this, [this, k] { create(k); });
            }
            m_new->setMenu(menu);
        } else {
            connect(m_new, &QPushButton::clicked, this, [this] { create(m_kinds.first()); });
        }
        m_edit = new QPushButton(icon(QStringLiteral("edit-replace")), tr("Bearbeiten …"), this);
        m_override = new QPushButton(icon(QStringLiteral("edit-duplicate")), tr("Übersteuern"), this);
        m_override->setToolTip(tr("Geerbtes Element in dieses CI übernehmen und hier ändern"));
        m_remove = new QPushButton(icon(QStringLiteral("edit-delete")), tr("Entfernen"), this);
        for (QPushButton* b : {m_new, m_edit, m_override, m_remove})
            row->addWidget(b);
        row->addStretch(1);
        layout->addLayout(row);

        connect(m_edit, &QPushButton::clicked, this, [this] { editCurrent(); });
        connect(m_override, &QPushButton::clicked, this, [this] { overrideCurrent(); });
        connect(m_remove, &QPushButton::clicked, this, [this] { removeCurrent(); });
        connect(m_list, &QTreeWidget::itemDoubleClicked, this, [this] {
            if (m_edit->isEnabled())
                editCurrent();
        });
        connect(m_list, &QTreeWidget::currentItemChanged, this, [this] { updateSelection(); });
        connect(m_list, &QTreeWidget::itemChanged, this, [this](QTreeWidgetItem* item, int column) {
            if (column != ColLock || m_filling || !item->data(0, OwnRole).toBool())
                return;
            if (ci::Element* e = m_owner->m_package.find(kindOf(item), item->data(0, NameRole).toString())) {
                e->locked = item->checkState(ColLock) == Qt::Checked;
                m_owner->markDirty();
                // Neu aufbauen erst nach dem Signal (die Zeile ist gerade noch in Bearbeitung)
                QMetaObject::invokeMethod(this, [this] { refresh(); }, Qt::QueuedConnection);
            }
        });
    }

    QTreeWidget* list() const { return m_list; }
    const QList<ci::Kind>& kinds() const { return m_kinds; }

    void refresh()
    {
        const QString keepName = currentName();
        const QString keepKind = m_list->currentItem() ? m_list->currentItem()->data(0, KindRole).toString() : QString();
        m_filling = true;
        m_list->clear();
        const ci::Package& pkg = m_owner->m_package;
        const ci::Resolved& parent = m_owner->m_parent;
        const QColor muted = theme::color(theme::Ui::MutedText);
        for (ci::Kind kind : std::as_const(m_kinds)) {
            // Eigene Elemente
            for (const ci::Element& e : pkg.elements) {
                if (e.kind != kind)
                    continue;
                auto* item = new QTreeWidgetItem(m_list);
                fillItem(item, e, true);
                QString origin = tr("dieses CI");
                if (const ci::ResolvedElement* up = parent.find(kind, e.name)) {
                    if (up->element.locked) {
                        origin = tr("gesperrt in %1 – wird nicht übernommen").arg(up->origin.name);
                        item->setForeground(ColOrigin, theme::color(theme::Ui::Error));
                        item->setIcon(ColOrigin, icon(QStringLiteral("lock")));
                    } else {
                        origin = tr("dieses CI (übersteuert %1 %2)").arg(ci::levelName(up->origin.level), up->origin.name);
                    }
                }
                item->setText(ColOrigin, origin);
                item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
                item->setCheckState(ColLock, e.locked ? Qt::Checked : Qt::Unchecked);
                item->setToolTip(ColLock, tr("Gesperrt: darunter nicht übersteuerbar, im Dokument nicht änderbar"));
            }
            // Geerbte, hier nicht übersteuerte Elemente
            for (const ci::ResolvedElement& r : parent.elements) {
                if (r.element.kind != kind || pkg.find(kind, r.element.name))
                    continue;
                auto* item = new QTreeWidgetItem(m_list);
                fillItem(item, r.element, false);
                item->setText(ColOrigin, r.originText());
                for (int c = 0; c < 4; ++c)
                    item->setForeground(c, muted);
                if (r.element.locked)
                    item->setIcon(ColLock, icon(QStringLiteral("lock")));
            }
        }
        for (int i = 0; i < m_list->topLevelItemCount(); ++i) {
            QTreeWidgetItem* item = m_list->topLevelItem(i);
            if (item->data(0, NameRole).toString() == keepName && item->data(0, KindRole).toString() == keepKind)
                m_list->setCurrentItem(item);
        }
        if (!m_list->currentItem() && m_list->topLevelItemCount() > 0)
            m_list->setCurrentItem(m_list->topLevelItem(0));
        m_filling = false;
        updateSelection();
    }

    void select(ci::Kind kind, const QString& name)
    {
        for (int i = 0; i < m_list->topLevelItemCount(); ++i) {
            QTreeWidgetItem* item = m_list->topLevelItem(i);
            if (item->data(0, NameRole).toString() == name && item->data(0, KindRole).toString() == ci::kindKey(kind))
                m_list->setCurrentItem(item);
        }
    }

private:
    static ci::Kind kindOf(const QTreeWidgetItem* item) { return ci::kindFromKey(item->data(0, KindRole).toString()).value_or(ci::Kind::Color); }
    QString currentName() const { return m_list->currentItem() ? m_list->currentItem()->data(0, NameRole).toString() : QString(); }

    void fillItem(QTreeWidgetItem* item, const ci::Element& e, bool own)
    {
        item->setText(ColName, e.name);
        item->setIcon(ColName, ciui::elementIcon(e, 22));
        item->setText(ColValue, e.summary());
        item->setData(0, KindRole, ci::kindKey(e.kind));
        item->setData(0, NameRole, e.name);
        item->setData(0, OwnRole, own);
        if (m_kinds.size() > 1)
            item->setToolTip(ColName, ci::kindName(e.kind));
    }

    // Element zur Zeile: eigenes oder geerbtes
    std::optional<ci::Element> elementOf(const QTreeWidgetItem* item) const
    {
        if (!item)
            return std::nullopt;
        const ci::Kind kind = kindOf(item);
        const QString name = item->data(0, NameRole).toString();
        if (const ci::Element* own = m_owner->m_package.find(kind, name))
            return *own;
        if (const ci::ResolvedElement* r = m_owner->m_parent.find(kind, name))
            return r->element;
        return std::nullopt;
    }

    void updateSelection()
    {
        const QTreeWidgetItem* item = m_list->currentItem();
        const bool own = item && item->data(0, OwnRole).toBool();
        const std::optional<ci::Element> e = elementOf(item);
        const ci::ResolvedElement* up = item ? m_owner->m_parent.find(kindOf(item), item->data(0, NameRole).toString()) : nullptr;
        m_edit->setEnabled(own);
        m_remove->setEnabled(own);
        m_override->setEnabled(item && !own && up && !up->element.locked);
        m_override->setToolTip(up && up->element.locked && !own ? Editor::ciLockedText(up->origin.name)
                                                                : tr("Geerbtes Element in dieses CI übernehmen und hier ändern"));
        showPreview(e ? std::optional(m_owner->effectiveElement(*e)) : std::nullopt);
    }

    void showPreview(const std::optional<ci::Element>& e)
    {
        m_preview->setPixmap({});
        m_preview->setText({});
        m_details->clear();
        if (!e) {
            m_preview->setText(tr("Kein Element gewählt"));
            return;
        }
        const int w = std::max(240, m_preview->width() - 12);
        QImage img;
        switch (e->kind) {
        case ci::Kind::Color:
            if (const std::optional<Color> c = e->color()) {
                img = QImage(w, 150, QImage::Format_ARGB32_Premultiplied);
                img.fill(c->toQColor());
                m_details->setText(tr("<b>%1</b><br>%2<br>RGB %3, %4, %5").arg(e->name.toHtmlEscaped(), c->toHex()).arg(c->r).arg(c->g).arg(c->b));
            }
            break;
        case ci::Kind::Paragraph:
        case ci::Kind::Character: {
            const CharFormat f = e->kind == ci::Kind::Paragraph ? e->paragraphStyle().chars : e->characterStyle().chars;
            img = textPreview(f, e->name + QStringLiteral(" – ") + tr("Schriftprobe"), w);
            m_details->setText(tr("<b>%1</b> (%2)<br>%3").arg(e->name.toHtmlEscaped(), ci::kindName(e->kind), e->summary().toHtmlEscaped()));
            break;
        }
        case ci::Kind::Font:
            img = textPreview(CharFormat(e->family(), 22), QStringLiteral("AaBbCc ÄÖÜ 0123 – ") + e->family(), w);
            m_details->setText(tr("<b>%1</b><br>Schrift: %2").arg(e->name.toHtmlEscaped(), e->family().toHtmlEscaped()));
            break;
        case ci::Kind::Logo:
            img = ciui::renderObjects(e->value.value(QStringLiteral("objects")).toArray(), w - 24);
            m_details->setText(QStringLiteral("<b>%1</b><br>%2").arg(e->name.toHtmlEscaped(), e->summary()));
            break;
        case ci::Kind::Variable:
            m_preview->setText(e->text());
            m_preview->setWordWrap(true);
            m_details->setText(tr("<b>%1</b><br>Im Text als Variable «ci:%1»").arg(e->name.toHtmlEscaped()));
            return;
        case ci::Kind::Page:
            img = pagePreview(ci::PageSetup::fromJson(e->value), std::min(w, 220));
            m_details->setText(QStringLiteral("<b>%1</b><br>%2").arg(e->name.toHtmlEscaped(), e->summary().toHtmlEscaped()));
            break;
        case ci::Kind::Master: {
            QJsonArray all;
            for (const QJsonValue& l : e->value.value(QStringLiteral("layers")).toArray())
                for (const QJsonValue& o : l.toObject().value(QStringLiteral("objects")).toArray())
                    all << o;
            img = ciui::renderObjects(all, w - 24);
            m_details->setText(QStringLiteral("<b>%1</b><br>%2").arg(e->name.toHtmlEscaped(), e->summary()));
            break;
        }
        case ci::Kind::Template: {
            QString path = e->value.value(QStringLiteral("path")).toString();
            if (QDir::isRelativePath(path) && !m_owner->m_path.isEmpty())
                path = QDir(QFileInfo(m_owner->m_path).absolutePath()).filePath(path);
            img = io::thumbnail(path).scaled(w, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            m_details->setText(QStringLiteral("<b>%1</b><br>%2").arg(e->name.toHtmlEscaped(), QDir::toNativeSeparators(path).toHtmlEscaped()));
            break;
        }
        }
        if (!img.isNull() && (e->kind == ci::Kind::Logo || e->kind == ci::Kind::Master)) {
            // Auf Papier wie im Dokument (auch im dunklen Schema)
            QImage paper(img.width() + 24, img.height() + 24, QImage::Format_ARGB32_Premultiplied);
            paper.fill(Qt::white);
            QPainter painter(&paper);
            painter.drawImage(12, 12, img);
            painter.end();
            img = paper;
        }
        if (!img.isNull())
            m_preview->setPixmap(QPixmap::fromImage(img));
        else
            m_preview->setText(tr("Keine Vorschau"));
    }

    // --- Anlegen und Bearbeiten ---------------------------------------------------------------------------------
    void create(ci::Kind kind)
    {
        if (kind == ci::Kind::Logo) {
            createLogo(false);
            return;
        }
        if (std::optional<ci::Element> e = edit(kind, std::nullopt))
            commit(*e, QString());
    }

    void createLogo(bool fromFile)
    {
        QJsonArray objects;
        if (fromFile) {
            const QString path = QFileDialog::getOpenFileName(this, tr("Logo aus einer Bilddatei"), QString(),
                                                              tr("Bilder (*.png *.jpg *.jpeg *.svg *.webp *.tif *.tiff)"));
            if (path.isEmpty())
                return;
            QFile file(path);
            if (!file.open(QIODevice::ReadOnly))
                return;
            const QString key = imagepool::add(file.readAll());
            const QImage image = imagepool::image(key);
            if (key.isEmpty() || image.isNull()) {
                QMessageBox::warning(this, tr("Logo"), tr("%1 ist kein lesbares Bild.").arg(QDir::toNativeSeparators(path)));
                return;
            }
            // 40 mm an der langen Seite
            const double scale = 40.0 / std::max(image.width(), image.height());
            ImageObject obj(key, QSizeF(image.width() * scale, image.height() * scale));
            objects << serial::toJson(obj, serial::Ids::Drop);
        } else {
            for (const DrawObject* o : m_owner->m_editor.selectedObjects())
                objects << serial::toJson(*o, serial::Ids::Drop);
            ci::linkColors(objects, m_owner->ciColors()); // Farben des CI als Verweise: das Logo folgt ihnen
            if (objects.isEmpty()) {
                QMessageBox::information(this, tr("Logo"), tr("Wählen Sie zuerst im Dokument die Objekte des Logos aus."));
                return;
            }
        }
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("Neues Logo"), tr("Name bzw. Rolle (z. B. «Hauptlogo farbig»):"), QLineEdit::Normal,
                                                   tr("Hauptlogo"), &ok)
                                 .trimmed();
        if (!ok || name.isEmpty())
            return;
        commit(ci::Element{ci::Kind::Logo, name, false, QJsonObject{{QStringLiteral("objects"), objects}}}, QString());
    }

    void editCurrent()
    {
        const QTreeWidgetItem* item = m_list->currentItem();
        if (!item || !item->data(0, OwnRole).toBool())
            return;
        const std::optional<ci::Element> current = elementOf(item);
        if (!current)
            return;
        if (std::optional<ci::Element> e = edit(current->kind, current))
            commit(*e, current->name);
    }

    void overrideCurrent()
    {
        const std::optional<ci::Element> e = elementOf(m_list->currentItem());
        if (!e)
            return;
        ci::Element copy = *e;
        copy.locked = false;
        copy.value.remove(QStringLiteral("absolute"));
        m_owner->m_package.put(copy);
        m_owner->markDirty();
        refresh();
        select(copy.kind, copy.name);
        editCurrent();
    }

    void removeCurrent()
    {
        const QTreeWidgetItem* item = m_list->currentItem();
        if (!item || !item->data(0, OwnRole).toBool())
            return;
        m_owner->m_package.remove(kindOf(item), item->data(0, NameRole).toString());
        m_owner->markDirty();
        refresh();
    }

    void commit(ci::Element e, const QString& previousName)
    {
        if (const ci::Element* old = m_owner->m_package.find(e.kind, previousName.isEmpty() ? e.name : previousName))
            e.locked = old->locked;
        if (!previousName.isEmpty() && previousName != e.name)
            m_owner->m_package.remove(e.kind, previousName);
        m_owner->m_package.put(e);
        m_owner->markDirty();
        refresh();
        select(e.kind, e.name);
    }

    std::optional<QString> askName(const QString& title, const QString& label, const QString& current)
    {
        bool ok = false;
        const QString name = QInputDialog::getText(this, title, label, QLineEdit::Normal, current, &ok).trimmed();
        if (!ok || name.isEmpty())
            return std::nullopt;
        return name;
    }

    std::optional<ci::Element> edit(ci::Kind kind, const std::optional<ci::Element>& current)
    {
        switch (kind) {
        case ci::Kind::Color: {
            const std::optional<QString> name = askName(tr("Farbe"), tr("Name bzw. Rolle (z. B. «Hausrot»):"), current ? current->name : QString());
            if (!name)
                return std::nullopt;
            const ColorDialog::Unrestricted unrestricted;
            const std::optional<Color> c = ColorDialog::getColor(this, tr("CI-Farbe «%1»").arg(*name),
                                                                 current && current->color() ? *current->color() : Color(200, 16, 46));
            if (!c)
                return std::nullopt;
            return ci::Element::makeColor(*name, *c);
        }
        case ci::Kind::Paragraph:
        case ci::Kind::Character: {
            const bool para = kind == ci::Kind::Paragraph;
            // Stile des CI im Hilfsdokument, damit «Ausgehend von» sie anbietet
            StyleSheet sheet;
            for (const ci::ResolvedElement& r : m_owner->m_parent.elements) {
                if (r.element.kind == ci::Kind::Paragraph)
                    sheet.paragraphs << r.element.paragraphStyle();
                else if (r.element.kind == ci::Kind::Character)
                    sheet.characters << r.element.characterStyle();
            }
            for (const ci::Element& e : m_owner->m_package.elements) {
                auto put = [](auto& list, const auto& item) {
                    for (auto& s : list)
                        if (s.name == item.name) {
                            s = item;
                            return;
                        }
                    list << item;
                };
                if (e.kind == ci::Kind::Paragraph)
                    put(sheet.paragraphs, e.paragraphStyle());
                else if (e.kind == ci::Kind::Character)
                    put(sheet.characters, e.characterStyle());
            }
            for (const auto& [colorName, color] : m_owner->ciColors())
                sheet.colors << ColorStyle{colorName, color};
            m_owner->m_scratch->setStyles(sheet, QString());
            CharFormat chars(QStringLiteral("Arial"), para ? 11.0 : 11.0);
            if (!QFontDatabase::hasFamily(chars.family) && !QFontDatabase::families().isEmpty())
                chars.family = QApplication::font().family();
            TextParagraph paragraph;
            if (current) {
                if (para) {
                    chars = current->paragraphStyle().chars;
                    paragraph = current->paragraphStyle().paragraph;
                } else {
                    chars = current->characterStyle().chars;
                }
            }
            const ColorDialog::Unrestricted unrestricted;
            StyleDialog dialog(*m_owner->m_scratch, para ? QStringLiteral("paragraph") : QStringLiteral("character"),
                               current ? current->name : QString(), chars, paragraph, this);
            if (dialog.exec() != QDialog::Accepted)
                return std::nullopt;
            if (para)
                return ci::Element::makeParagraph(ParagraphStyle{dialog.name(), dialog.chars(), dialog.paragraph(), dialog.nextStyle()});
            return ci::Element::makeCharacter(CharacterStyle{dialog.name(), dialog.chars()});
        }
        case ci::Kind::Font: {
            QDialog dialog(this);
            dialog.setObjectName(QStringLiteral("ciFontDialog"));
            dialog.setWindowTitle(tr("CI-Schrift"));
            auto* form = new QFormLayout(&dialog);
            auto* role = new QLineEdit(current ? current->name : QString(), &dialog);
            role->setPlaceholderText(tr("z. B. Hausschrift, Auszeichnung"));
            auto* family = new FontBox(*m_owner->m_scratch, &dialog);
            family->rebuild();
            if (current)
                family->setCurrentFamily(current->family());
            form->addRow(tr("Rolle:"), role);
            form->addRow(tr("Schrift:"), family);
            auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
            QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
            QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            form->addRow(buttons);
            if (dialog.exec() != QDialog::Accepted || family->currentFamily().isEmpty())
                return std::nullopt;
            const QString r = role->text().trimmed().isEmpty() ? family->currentFamily() : role->text().trimmed();
            return ci::Element::makeFont(r, family->currentFamily());
        }
        case ci::Kind::Logo: {
            const std::optional<QString> name = askName(tr("Logo"), tr("Name bzw. Rolle:"), current ? current->name : QString());
            if (!name || !current)
                return std::nullopt;
            ci::Element e = *current;
            e.name = *name;
            // Mit Auswahl im Dokument: Objekte ersetzen?
            if (!m_owner->m_editor.selectedObjects().isEmpty()
                && QMessageBox::question(this, tr("Logo"), tr("Das Logo durch die Auswahl im Dokument ersetzen?")) == QMessageBox::Yes) {
                QJsonArray objects;
                for (const DrawObject* o : m_owner->m_editor.selectedObjects())
                    objects << serial::toJson(*o, serial::Ids::Drop);
                ci::linkColors(objects, m_owner->ciColors());
                e.value[QStringLiteral("objects")] = objects;
            }
            return e;
        }
        case ci::Kind::Variable: {
            QDialog dialog(this);
            dialog.setObjectName(QStringLiteral("ciVariableDialog"));
            dialog.setWindowTitle(tr("Textvariable"));
            dialog.setMinimumWidth(460);
            auto* form = new QFormLayout(&dialog);
            auto* name = new QLineEdit(current ? current->name : QString(), &dialog);
            name->setPlaceholderText(tr("z. B. Impressum, Absender, Slogan"));
            auto* text = new QPlainTextEdit(current ? current->text() : QString(), &dialog);
            text->setMinimumHeight(120);
            form->addRow(tr("Name:"), name);
            form->addRow(tr("Text:"), text);
            auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
            QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
            QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            form->addRow(buttons);
            if (dialog.exec() != QDialog::Accepted || name->text().trimmed().isEmpty())
                return std::nullopt;
            return ci::Element::makeVariable(name->text().trimmed(), text->toPlainText());
        }
        case ci::Kind::Page: {
            const ci::PageSetup p = current ? ci::PageSetup::fromJson(current->value) : ci::PageSetup{};
            QDialog dialog(this);
            dialog.setObjectName(QStringLiteral("ciPageDialog"));
            dialog.setWindowTitle(tr("Seite und Satzspiegel"));
            auto* form = new QFormLayout(&dialog);
            auto* name = new QLineEdit(current ? current->name : tr("Seite"), &dialog);
            auto mm = [&dialog](double v, double max = 2000) {
                auto* s = new QDoubleSpinBox(&dialog);
                s->setRange(0, max);
                s->setDecimals(1);
                s->setSuffix(QStringLiteral(" mm"));
                s->setValue(v);
                return s;
            };
            auto* width = mm(p.width), *height = mm(p.height);
            width->setMinimum(1);
            height->setMinimum(1);
            auto* top = mm(p.top), *bottom = mm(p.bottom), *inner = mm(p.inner), *outer = mm(p.outer);
            auto* columns = new QSpinBox(&dialog);
            columns->setRange(1, 12);
            columns->setValue(p.columns);
            auto* gutter = mm(p.gutter, 100), *baseline = mm(p.baseline, 100), *baselineTop = mm(p.baselineTop), *grid = mm(p.grid, 100);
            form->addRow(tr("Name:"), name);
            form->addRow(tr("Breite:"), width);
            form->addRow(tr("Höhe:"), height);
            form->addRow(tr("Rand oben:"), top);
            form->addRow(tr("Rand unten:"), bottom);
            form->addRow(tr("Rand innen (links):"), inner);
            form->addRow(tr("Rand aussen (rechts):"), outer);
            form->addRow(tr("Spalten:"), columns);
            form->addRow(tr("Spaltenabstand:"), gutter);
            form->addRow(tr("Grundlinienraster:"), baseline);
            form->addRow(tr("Erste Grundlinie:"), baselineTop);
            form->addRow(tr("Dokumentraster:"), grid);
            auto* note = new QLabel(tr("0 = keine Angabe. Ränder werden im Dokument zu Hilfslinien (Satzspiegel)."), &dialog);
            theme::bind(note, [note] { note->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
            form->addRow(note);
            auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
            QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
            QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            form->addRow(buttons);
            if (dialog.exec() != QDialog::Accepted || name->text().trimmed().isEmpty())
                return std::nullopt;
            ci::PageSetup n;
            n.width = width->value();
            n.height = height->value();
            n.top = top->value();
            n.bottom = bottom->value();
            n.inner = inner->value();
            n.outer = outer->value();
            n.columns = columns->value();
            n.gutter = gutter->value();
            n.baseline = baseline->value();
            n.baselineTop = baselineTop->value();
            n.grid = grid->value();
            return ci::Element{ci::Kind::Page, name->text().trimmed(), false, n.toJson()};
        }
        case ci::Kind::Master: {
            const QList<ci::Element> taken = CiEditorDialog::captureFromDocument(m_owner->m_editor, CiEditorDialog::MasterPage);
            if (taken.isEmpty()) {
                QMessageBox::information(this, tr("Masterseite"), tr("Die Masterseite des aktuellen Dokuments ist leer."));
                return std::nullopt;
            }
            const std::optional<QString> name = askName(tr("Masterseite"), tr("Name:"), current ? current->name : tr("Masterseite"));
            if (!name)
                return std::nullopt;
            ci::Element e = taken.first();
            e.name = *name;
            return e;
        }
        case ci::Kind::Template: {
            const QString file = QFileDialog::getOpenFileName(this, tr("Vorlage wählen"), templates::globalFolder(), tr("Vorlagen (*.vte)"));
            if (file.isEmpty())
                return std::nullopt;
            const QString title = templates::templateTitle(file);
            const std::optional<QString> name = askName(tr("Vorlage"), tr("Name:"), current ? current->name : title);
            if (!name)
                return std::nullopt;
            const QString stored = m_owner->m_path.isEmpty() ? QDir::cleanPath(file) : project::relativePath(QFileInfo(m_owner->m_path).absolutePath(), file);
            return ci::Element{ci::Kind::Template, *name, false, QJsonObject{{QStringLiteral("path"), stored}, {QStringLiteral("title"), title}}};
        }
        }
        return std::nullopt;
    }

    CiEditorDialog* m_owner;
    QList<ci::Kind> m_kinds;
    QTreeWidget* m_list = nullptr;
    QLabel* m_preview = nullptr;
    QLabel* m_details = nullptr;
    QPushButton* m_new = nullptr;
    QPushButton* m_edit = nullptr;
    QPushButton* m_override = nullptr;
    QPushButton* m_remove = nullptr;
    bool m_filling = false;
};

// --- Dialog ------------------------------------------------------------------------------------------------------

CiEditorDialog::CiEditorDialog(Editor& editor, QWidget* parent)
    : QDialog(parent), m_editor(editor), m_scratch(std::make_unique<Editor>())
{
    setWindowTitle(tr("CI-Editor"));
    setObjectName(QStringLiteral("ciEditor"));
    setMinimumSize(980, 680);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Leiste
    m_toolbar = new QToolBar(this);
    m_toolbar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    m_toolbar->setIconSize(QSize(24, 24));
    m_toolbar->addAction(icon(QStringLiteral("doc-new")), tr("Neu"), this, [this] {
        if (maybeSave())
            newPackage();
    });
    m_toolbar->addAction(icon(QStringLiteral("doc-open")), tr("Öffnen …"), this, [this] {
        if (!maybeSave())
            return;
        const QString path = QFileDialog::getOpenFileName(this, tr("CI-Paket öffnen"), cisupport::globalFolder(), tr("CI-Pakete (*.vci)"));
        if (!path.isEmpty())
            openPackage(path);
    });
    m_toolbar->addAction(icon(QStringLiteral("doc-save")), tr("Speichern"), this, [this] { savePackage(m_path); });
    m_toolbar->addAction(icon(QStringLiteral("doc-save-as")), tr("Speichern unter …"), this, [this] { savePackage(QStringLiteral("?")); });
    m_toolbar->addSeparator();
    QAction* take = m_toolbar->addAction(icon(QStringLiteral("doc-import")), tr("Aus aktuellem Dokument übernehmen …"), this, [this] {
        const Document& doc = m_editor.document();
        const StyleSheet sheet = doc.styles();
        QDialog dialog(this);
        dialog.setObjectName(QStringLiteral("ciTakeOverDialog"));
        dialog.setWindowTitle(tr("Aus aktuellem Dokument übernehmen"));
        auto* v = new QVBoxLayout(&dialog);
        v->addWidget(new QLabel(tr("Was soll aus dem Dokument ins CI kommen? Gleichnamige Elemente werden ersetzt."), &dialog));
        const int colors = int(sheet.colors.size() + doc.paletteColors().size());
        auto* cColors = new QCheckBox(tr("Farben (Farbstile und Dokumentpalette, %1)").arg(colors), &dialog);
        auto* cStyles = new QCheckBox(tr("Absatz- und Zeichenstile (%1)").arg(sheet.paragraphs.size() + sheet.characters.size()), &dialog);
        auto* cFonts = new QCheckBox(tr("Schriften der Stile"), &dialog);
        auto* cPage = new QCheckBox(tr("Seitenformat, Satzspiegel und Raster"), &dialog);
        auto* cMaster = new QCheckBox(tr("Masterseite"), &dialog);
        const int selected = int(m_editor.selectedObjects().size());
        auto* cLogo = new QCheckBox(tr("Auswahl als Logo (%n Objekt(e))", nullptr, selected), &dialog);
        auto* logoName = new QLineEdit(tr("Hauptlogo"), &dialog);
        cColors->setChecked(colors > 0);
        cStyles->setChecked(!sheet.paragraphs.isEmpty() || !sheet.characters.isEmpty());
        cFonts->setChecked(cStyles->isChecked());
        cPage->setChecked(true);
        cLogo->setEnabled(selected > 0);
        logoName->setEnabled(selected > 0);
        for (QWidget* w : {static_cast<QWidget*>(cColors), static_cast<QWidget*>(cStyles), static_cast<QWidget*>(cFonts), static_cast<QWidget*>(cPage),
                           static_cast<QWidget*>(cMaster), static_cast<QWidget*>(cLogo), static_cast<QWidget*>(logoName)})
            v->addWidget(w);
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
        buttons->button(QDialogButtonBox::Ok)->setText(tr("Übernehmen"));
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        v->addWidget(buttons);
        if (dialog.exec() != QDialog::Accepted)
            return;
        int what = 0;
        what |= cColors->isChecked() ? Colors : 0;
        what |= cStyles->isChecked() ? Styles : 0;
        what |= cFonts->isChecked() ? Fonts : 0;
        what |= cPage->isChecked() ? PageSetup : 0;
        what |= cMaster->isChecked() ? MasterPage : 0;
        what |= cLogo->isChecked() ? SelectionAsLogo : 0;
        takeOverFromDocument(what, logoName->text().trimmed());
    });
    take->setObjectName(QStringLiteral("ciTakeOver"));
    m_toolbar->addSeparator();
    m_toolbar->addAction(icon(QStringLiteral("lock")), tr("Signiert speichern …"), this, &CiEditorDialog::signAndSave);
    m_toolbar->addAction(icon(QStringLiteral("unlock")), tr("Schlüsselpaar erzeugen …"), this, &CiEditorDialog::generateKeyPair);
    layout->addWidget(m_toolbar);

    // Kopf
    auto* head = new QFrame(this);
    head->setObjectName(QStringLiteral("ciHeader"));
    auto* headRow = new QHBoxLayout(head);
    headRow->setContentsMargins(16, 12, 16, 12);
    headRow->setSpacing(14);
    m_badge = new QLabel(head);
    m_badge->setObjectName(QStringLiteral("ciBadge"));
    m_badge->setAlignment(Qt::AlignCenter);
    m_badge->setMinimumWidth(96);
    headRow->addWidget(m_badge);
    auto* titles = new QVBoxLayout;
    titles->setSpacing(2);
    m_title = new QLabel(head);
    m_title->setObjectName(QStringLiteral("ciTitle"));
    QFont tf = m_title->font();
    tf.setPointSizeF(tf.pointSizeF() * 1.5);
    tf.setBold(true);
    m_title->setFont(tf);
    m_subtitle = new QLabel(head);
    m_subtitle->setObjectName(QStringLiteral("ciSubtitle"));
    m_subtitle->setTextFormat(Qt::RichText);
    titles->addWidget(m_title);
    titles->addWidget(m_subtitle);
    headRow->addLayout(titles, 1);
    layout->addWidget(head);
    theme::bind(this, [head, this] {
        head->setStyleSheet(theme::css(QStringLiteral("QFrame#ciHeader { background: @panel; border-bottom: 1px solid @barBorder; }"
                                                      "QLabel#ciTitle { color: @text; } QLabel#ciSubtitle { color: @mutedText; }"
                                                      "QLabel#ciBadge { color: #ffffff; border-radius: 10px; padding: 4px 10px; font-weight: bold; }")));
        updateHeader();
        refreshPages();
    });

    // Register
    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName(QStringLiteral("ciTabs"));
    m_tabs->setDocumentMode(true);
    m_tabs->setIconSize(QSize(20, 20));
    layout->addWidget(m_tabs, 1);
    buildGeneralTab();
    auto page = [this](QList<ci::Kind> kinds, const QString& title, const QString& iconName, const QString& hint) {
        auto* p = new CiElementPage(this, kinds, hint);
        m_pages << p;
        m_tabs->addTab(p, icon(iconName), title);
    };
    page({ci::Kind::Color}, tr("Farben"), QStringLiteral("color-palettes"),
         tr("Farben mit Namen bzw. Rolle («Hausrot»). Im Dokument werden sie zu Farbstilen und stehen vorne in der Dokumentpalette."));
    page({ci::Kind::Paragraph, ci::Kind::Character}, tr("Stile"), QStringLiteral("docker-styles"),
         tr("Absatz- und Zeichenstile. Gleichnamige Stile im Dokument werden ersetzt; gesperrte lassen sich dort nicht ändern."));
    page({ci::Kind::Font}, tr("Schriften"), QStringLiteral("font"),
         tr("Erlaubte Schriften. Verbietet das CI fremde Schriften, bietet die Schriftliste nur diese und die Schriften der Stile an."));
    page({ci::Kind::Logo}, tr("Logos"), QStringLiteral("symbol"),
         tr("Logos als Vektorobjekte oder Bilder. Im Andockfenster Projekt/CI lassen sie sich auf die Seite ziehen."));
    page({ci::Kind::Variable}, tr("Textvariablen"), QStringLiteral("text-frame"),
         tr("Feste Texte wie Impressum oder Absender. Im Text stehen sie als Variable und folgen jeder Änderung des CI."));
    page({ci::Kind::Page, ci::Kind::Master, ci::Kind::Template}, tr("Seite"), QStringLiteral("page-settings"),
         tr("Seitenformat mit Satzspiegel und Raster, Masterseite und Vorlagen. Das Seitenformat der tiefsten Ebene gilt fürs Dokument."));

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    buttons->setContentsMargins(12, 8, 12, 12);
    connect(buttons, &QDialogButtonBox::rejected, this, &CiEditorDialog::reject);
    layout->addWidget(buttons);

    newPackage();
}

CiEditorDialog::~CiEditorDialog() = default;

void CiEditorDialog::buildGeneralTab()
{
    auto* page = new QWidget(this);
    auto* outer = new QHBoxLayout(page);
    outer->setContentsMargins(14, 14, 14, 14);
    outer->setSpacing(18);
    auto* left = new QVBoxLayout;
    auto* right = new QVBoxLayout;
    outer->addLayout(left, 1);
    outer->addLayout(right, 1);

    auto* identity = new QGroupBox(tr("CI"), page);
    auto* form = new QFormLayout(identity);
    m_name = new QLineEdit(identity);
    m_name->setObjectName(QStringLiteral("ciName"));
    m_name->setPlaceholderText(tr("z. B. Muster AG"));
    m_level = new QComboBox(identity);
    m_level->setObjectName(QStringLiteral("ciLevel"));
    for (ci::Level l : {ci::Level::Customer, ci::Level::Project, ci::Level::Publication})
        m_level->addItem(ci::levelName(l), int(l));
    m_description = new QPlainTextEdit(identity);
    m_description->setMaximumHeight(70);
    m_id = new QLabel(identity);
    m_id->setTextInteractionFlags(Qt::TextSelectableByMouse);
    theme::bind(m_id, [this] { m_id->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
    form->addRow(tr("Name:"), m_name);
    form->addRow(tr("Ebene:"), m_level);
    form->addRow(tr("Beschreibung:"), m_description);
    form->addRow(tr("Kennung:"), m_id);
    left->addWidget(identity);

    auto* parentBox = new QGroupBox(tr("Übergeordnetes CI"), page);
    auto* pv = new QVBoxLayout(parentBox);
    m_parentLabel = new QLabel(parentBox);
    m_parentLabel->setObjectName(QStringLiteral("ciParent"));
    m_parentLabel->setWordWrap(true);
    m_parentLabel->setTextFormat(Qt::RichText);
    pv->addWidget(m_parentLabel);
    auto* pr = new QHBoxLayout;
    auto* chooseParentButton = new QPushButton(icon(QStringLiteral("doc-open")), tr("Wählen …"), parentBox);
    m_clearParent = new QPushButton(icon(QStringLiteral("fx-clear")), tr("Kein übergeordnetes CI"), parentBox);
    pr->addWidget(chooseParentButton);
    pr->addWidget(m_clearParent);
    pr->addStretch(1);
    pv->addLayout(pr);
    left->addWidget(parentBox);

    auto* rules = new QGroupBox(tr("Regeln für Dokumente"), page);
    auto* rv = new QVBoxLayout(rules);
    m_foreignColors = new QCheckBox(tr("CI-fremde Farben erlaubt"), rules);
    m_foreignColors->setObjectName(QStringLiteral("ciForeignColors"));
    m_foreignFonts = new QCheckBox(tr("CI-fremde Schriften erlaubt"), rules);
    m_foreignFonts->setObjectName(QStringLiteral("ciForeignFonts"));
    rv->addWidget(m_foreignColors);
    rv->addWidget(m_foreignFonts);
    auto* baseRow = new QHBoxLayout;
    baseRow->addWidget(new QLabel(tr("Grundstil für neuen Text:"), rules));
    m_baseStyle = new QComboBox(rules);
    m_baseStyle->setObjectName(QStringLiteral("ciBaseStyle"));
    m_baseStyle->setToolTip(tr("Absatzstil, den neuer Text in Dokumenten mit diesem CI bekommt (Schrift, Grösse, Farbe)"));
    baseRow->addWidget(m_baseStyle, 1);
    rv->addLayout(baseRow);
    auto* rulesNote = new QLabel(tr("Verboten heisst: Farbwahl und Schriftliste bieten nur CI-Werte an, und die CI-Prüfung meldet alles "
                                    "andere. Verbietet eine Ebene darüber, gilt das Verbot auch hier."),
                                 rules);
    rulesNote->setWordWrap(true);
    theme::bind(rulesNote, [rulesNote] { rulesNote->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
    rv->addWidget(rulesNote);
    left->addWidget(rules);
    left->addStretch(1);

    auto* sig = new QGroupBox(tr("Signatur"), page);
    auto* sv = new QVBoxLayout(sig);
    m_signature = new QLabel(sig);
    m_signature->setObjectName(QStringLiteral("ciSignature"));
    m_signature->setWordWrap(true);
    m_signature->setTextFormat(Qt::RichText);
    sv->addWidget(m_signature);
    auto* sigNote = new QLabel(tr("Intake signiert das Paket mit dem privaten Schlüssel (Datei .vcikey, nur bei Intake). TANGENTA lehnt "
                                  "signierte Pakete ab, die danach verändert wurden. Den öffentlichen Schlüssel trägt die IT als "
                                  "TrustedCiKeys ein; mit RequireSignedCi = 1 gelten nur noch signierte Pakete mit bekanntem Schlüssel."),
                               sig);
    sigNote->setWordWrap(true);
    theme::bind(sigNote, [sigNote] { sigNote->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
    sv->addWidget(sigNote);
    auto* sr = new QHBoxLayout;
    auto* signButton = new QPushButton(icon(QStringLiteral("lock")), tr("Signiert speichern …"), sig);
    auto* keyButton = new QPushButton(icon(QStringLiteral("unlock")), tr("Schlüsselpaar erzeugen …"), sig);
    sr->addWidget(signButton);
    sr->addWidget(keyButton);
    sr->addStretch(1);
    sv->addLayout(sr);
    right->addWidget(sig);

    auto* trust = new QGroupBox(tr("Vertrauenswürdige Schlüssel für die Ebenen darunter"), page);
    auto* tv = new QVBoxLayout(trust);
    m_trusted = new QListWidget(trust);
    m_trusted->setObjectName(QStringLiteral("ciTrustedKeys"));
    m_trusted->setMaximumHeight(110);
    tv->addWidget(m_trusted);
    auto* tr2 = new QHBoxLayout;
    auto* addKey = new QPushButton(icon(QStringLiteral("node-add")), tr("Schlüssel hinzufügen …"), trust);
    auto* removeKey = new QPushButton(icon(QStringLiteral("edit-delete")), tr("Entfernen"), trust);
    tr2->addWidget(addKey);
    tr2->addWidget(removeKey);
    tr2->addStretch(1);
    tv->addLayout(tr2);
    auto* trustNote = new QLabel(tr("Pakete darunter (z. B. das Projekt-CI einer Agentur), die mit einem dieser Schlüssel signiert sind, "
                                    "gelten als vertrauenswürdig."),
                                 trust);
    trustNote->setWordWrap(true);
    theme::bind(trustNote, [trustNote] { trustNote->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
    tv->addWidget(trustNote);
    right->addWidget(trust);
    right->addStretch(1);

    m_tabs->addTab(page, icon(QStringLiteral("options")), tr("Allgemein"));

    connect(m_name, &QLineEdit::textEdited, this, [this](const QString& t) {
        m_package.name = t.trimmed();
        markDirty();
    });
    connect(m_level, &QComboBox::activated, this, [this] {
        m_package.level = ci::Level(m_level->currentData().toInt());
        markDirty();
    });
    connect(m_description, &QPlainTextEdit::textChanged, this, [this] {
        if (m_syncing)
            return;
        m_package.description = m_description->toPlainText();
        markDirty();
    });
    connect(m_foreignColors, &QCheckBox::toggled, this, [this](bool on) {
        if (m_syncing)
            return;
        m_package.foreignColors = on;
        markDirty();
    });
    connect(m_foreignFonts, &QCheckBox::toggled, this, [this](bool on) {
        if (m_syncing)
            return;
        m_package.foreignFonts = on;
        markDirty();
    });
    connect(m_baseStyle, &QComboBox::activated, this, [this] {
        m_package.baseStyle = m_baseStyle->currentData().toString();
        markDirty();
    });
    connect(chooseParentButton, &QPushButton::clicked, this, &CiEditorDialog::chooseParent);
    connect(m_clearParent, &QPushButton::clicked, this, [this] {
        m_package.parent = {};
        m_parent = {};
        markDirty();
        reload();
    });
    connect(signButton, &QPushButton::clicked, this, &CiEditorDialog::signAndSave);
    connect(keyButton, &QPushButton::clicked, this, &CiEditorDialog::generateKeyPair);
    connect(addKey, &QPushButton::clicked, this, &CiEditorDialog::addTrustedKey);
    connect(removeKey, &QPushButton::clicked, this, [this] {
        const int row = m_trusted->currentRow();
        if (row < 0 || row >= m_package.trustedKeys.size())
            return;
        m_package.trustedKeys.removeAt(row);
        markDirty();
        syncGeneral();
    });
}

QTreeWidget* CiEditorDialog::list(ci::Kind kind) const
{
    for (CiElementPage* p : m_pages)
        if (p->kinds().contains(kind))
            return p->list();
    return nullptr;
}

void CiEditorDialog::newPackage(ci::Level level)
{
    m_package = ci::Package::create(tr("Neues CI"), level);
    m_parent = {};
    m_path.clear();
    m_dirty = false;
    reload();
}

bool CiEditorDialog::openPackage(const QString& path)
{
    QString error;
    std::optional<ci::Package> p = ci::load(path, &error);
    if (!p) {
        QMessageBox::warning(this, tr("CI-Paket öffnen"), tr("%1\n\n%2").arg(QDir::toNativeSeparators(path), error));
        return false;
    }
    m_package = *p;
    m_path = QFileInfo(path).absoluteFilePath();
    m_parent = {};
    if (!m_package.parent.isEmpty()) {
        QString parentError;
        if (const std::optional<ci::Package> parent = ci::findParent(m_package.parent, m_path, {cisupport::globalFolder()}, &parentError))
            m_parent = ci::resolvePackage(*parent, {cisupport::globalFolder()}, cisupport::trustPolicy());
        else
            m_parent.error = parentError;
    }
    m_dirty = false;
    reload();
    return true;
}

bool CiEditorDialog::setParentPackage(const QString& path)
{
    QString error;
    const std::optional<ci::Package> parent = ci::load(path, &error);
    if (!parent) {
        QMessageBox::warning(this, tr("Übergeordnetes CI"), error);
        return false;
    }
    const ci::Resolved chain = ci::resolvePackage(*parent, {cisupport::globalFolder()}, cisupport::trustPolicy());
    for (const ci::Package& p : chain.chain)
        if (p.id == m_package.id) {
            QMessageBox::warning(this, tr("Übergeordnetes CI"), tr("«%1» stammt selbst von diesem CI ab; das ergäbe einen Zyklus.").arg(parent->name));
            return false;
        }
    const QString base = m_path.isEmpty() ? QFileInfo(path).absolutePath() : QFileInfo(m_path).absolutePath();
    m_package.parent = ci::ParentRef{parent->id, parent->name, project::relativePath(base, path)};
    // Ohne eigenen Ort: absolut merken, beim Speichern wird relativ gerechnet
    if (m_path.isEmpty())
        m_package.parent.path = QFileInfo(path).absoluteFilePath();
    m_parent = chain;
    if (m_package.level == ci::Level::Customer && parent->level != ci::Level::Publication)
        m_package.level = ci::Level(std::min(int(parent->level) + 1, int(ci::Level::Publication)));
    markDirty();
    reload();
    return true;
}

void CiEditorDialog::chooseParent()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Übergeordnetes CI wählen"), cisupport::globalFolder(), tr("CI-Pakete (*.vci)"));
    if (!path.isEmpty())
        setParentPackage(path);
}

void CiEditorDialog::reload()
{
    syncGeneral();
    refreshPages();
    updateHeader();
}

void CiEditorDialog::syncGeneral()
{
    m_syncing = true;
    if (m_name->text() != m_package.name)
        m_name->setText(m_package.name);
    m_level->setCurrentIndex(std::max(0, m_level->findData(int(m_package.level))));
    if (m_description->toPlainText() != m_package.description)
        m_description->setPlainText(m_package.description);
    m_id->setText(m_package.id);
    if (m_package.parent.isEmpty()) {
        m_parentLabel->setText(tr("Keines: dieses CI steht zuoberst (Kunde)."));
    } else {
        QStringList chain;
        for (const ci::Package& p : m_parent.chain)
            chain << QStringLiteral("%1 <b>%2</b>").arg(ci::levelName(p.level), p.name.toHtmlEscaped());
        QString text = chain.isEmpty() ? m_package.parent.name.toHtmlEscaped() : chain.join(QStringLiteral(" → "));
        text += QStringLiteral("<br><small>%1</small>").arg(QDir::toNativeSeparators(m_package.parent.path).toHtmlEscaped());
        if (!m_parent.ok())
            text += QStringLiteral("<br><span style=\"color:%1\">%2</span>").arg(theme::hex(theme::Ui::Error), m_parent.error.toHtmlEscaped());
        m_parentLabel->setText(text);
    }
    m_clearParent->setEnabled(!m_package.parent.isEmpty());
    // Verbot einer Ebene darüber gilt auch hier
    const bool parentForbidsColors = !m_parent.chain.isEmpty() && !m_parent.foreignColors;
    const bool parentForbidsFonts = !m_parent.chain.isEmpty() && !m_parent.foreignFonts;
    m_foreignColors->setChecked(m_package.foreignColors && !parentForbidsColors);
    m_foreignColors->setEnabled(!parentForbidsColors);
    m_foreignColors->setToolTip(parentForbidsColors ? tr("Verboten durch ein übergeordnetes CI") : QString());
    m_foreignFonts->setChecked(m_package.foreignFonts && !parentForbidsFonts);
    m_foreignFonts->setEnabled(!parentForbidsFonts);
    m_foreignFonts->setToolTip(parentForbidsFonts ? tr("Verboten durch ein übergeordnetes CI") : QString());
    // Grundstil: Absatzstile der ganzen Kette; «automatisch» = von oben bzw. «Grundtext», «Standard» …
    m_baseStyle->clear();
    m_baseStyle->addItem(tr("(automatisch)"), QString());
    for (const ci::ResolvedElement& r : ci::merge(chainWithPackage()).elements)
        if (r.element.kind == ci::Kind::Paragraph)
            m_baseStyle->addItem(r.element.name, r.element.name);
    if (!m_package.baseStyle.isEmpty() && m_baseStyle->findData(m_package.baseStyle) < 0)
        m_baseStyle->addItem(m_package.baseStyle, m_package.baseStyle);
    m_baseStyle->setCurrentIndex(std::max(0, m_baseStyle->findData(m_package.baseStyle)));
    // Signatur
    const QList<QByteArray> keys = cisupport::trustPolicy().trustedKeys;
    QString sigText;
    switch (m_package.signatureState) {
    case ci::SignatureState::Unsigned:
        sigText = tr("Nicht signiert.");
        break;
    case ci::SignatureState::Tampered:
        sigText = QStringLiteral("<span style=\"color:%1\">%2</span>").arg(theme::hex(theme::Ui::Error), tr("Verändert – die Signatur ist ungültig."));
        break;
    case ci::SignatureState::Valid:
        sigText = tr("Signiert von %1 am %2.<br>Schlüssel %3 – %4")
                      .arg(m_package.signature.signer.isEmpty() ? tr("(ohne Namen)") : m_package.signature.signer.toHtmlEscaped(),
                           QLocale().toString(m_package.signature.signedAt.toLocalTime(), QLocale::ShortFormat),
                           ed25519::fingerprint(m_package.signature.publicKey),
                           ci::trustText(ci::trustOf(m_package, keys)));
        break;
    }
    if (m_dirty && m_package.signatureState == ci::SignatureState::Valid)
        sigText += QStringLiteral("<br>") + tr("Geändert: beim nächsten Speichern ohne Schlüssel entfällt die Signatur.");
    m_signature->setText(sigText);
    m_trusted->clear();
    for (const QByteArray& k : std::as_const(m_package.trustedKeys)) {
        auto* item = new QListWidgetItem(icon(QStringLiteral("lock")), ed25519::fingerprint(k), m_trusted);
        item->setToolTip(ci::keyToText(k));
    }
    m_syncing = false;
}

void CiEditorDialog::updateHeader()
{
    m_badge->setText(ci::levelName(m_package.level));
    // Farbe je Ebene: Kunde blau, Projekt grün, Publikation violett (weisse Schrift, in beiden Schemen kräftig genug)
    static const QColor badge[] = {QColor(0x2a, 0x5f, 0xb0), QColor(0x1e, 0x7b, 0x5a), QColor(0x6d, 0x3f, 0x9e)};
    m_badge->setStyleSheet(QStringLiteral("background: %1;").arg(badge[std::clamp(int(m_package.level), 0, 2)].name()));
    m_title->setText(m_package.name.isEmpty() ? tr("(ohne Namen)") : m_package.name);
    QStringList parts;
    parts << (m_path.isEmpty() ? tr("noch nicht gespeichert") : QDir::toNativeSeparators(QFileInfo(m_path).fileName()).toHtmlEscaped());
    parts << tr("Version %1").arg(m_package.version);
    parts << ci::trustText(ci::trustOf(m_package, cisupport::trustPolicy().trustedKeys));
    if (!m_package.parent.isEmpty())
        parts << tr("erbt von %1").arg((m_parent.chain.isEmpty() ? m_package.parent.name : m_parent.chain.last().name).toHtmlEscaped());
    int locked = 0;
    for (const ci::Element& e : std::as_const(m_package.elements))
        locked += e.locked ? 1 : 0;
    parts << tr("%1 eigene Elemente, %2 gesperrt").arg(m_package.elements.size()).arg(locked);
    if (m_dirty)
        parts << QStringLiteral("<b>%1</b>").arg(tr("geändert"));
    m_subtitle->setText(parts.join(QStringLiteral(" · ")));
    setWindowTitle(tr("CI-Editor – %1").arg(m_package.name));
}

void CiEditorDialog::refreshPages()
{
    for (CiElementPage* p : std::as_const(m_pages))
        p->refresh();
}

void CiEditorDialog::markDirty()
{
    m_dirty = true;
    updateHeader();
}

bool CiEditorDialog::maybeSave()
{
    if (!m_dirty)
        return true;
    const auto answer = QMessageBox::question(this, tr("CI-Editor"), tr("Das CI «%1» wurde geändert. Speichern?").arg(m_package.name),
                                              QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    if (answer == QMessageBox::Cancel)
        return false;
    return answer == QMessageBox::Discard || savePackage(m_path);
}

void CiEditorDialog::reject()
{
    if (maybeSave())
        QDialog::reject();
}

bool CiEditorDialog::savePackage(const QString& requested, const QString& keyFile)
{
    QString path = requested;
    if (path.isEmpty() || path == QLatin1String("?")) {
        const QString suggestion = m_path.isEmpty() ? QDir(cisupport::globalFolder()).filePath(project::safeFileName(m_package.name) + QStringLiteral(".vci"))
                                                    : m_path;
        path = QFileDialog::getSaveFileName(this, tr("CI-Paket speichern"), suggestion, tr("CI-Pakete (*.vci)"));
        if (path.isEmpty())
            return false;
        if (QFileInfo(path).suffix().isEmpty())
            path += QStringLiteral(".vci");
    }
    QByteArray secret;
    QString signer;
    if (!keyFile.isEmpty()) {
        QString error;
        const std::optional<ci::KeyFile> key = ci::loadKeyFile(keyFile, &error);
        if (!key) {
            QMessageBox::warning(this, tr("Signieren"), error);
            return false;
        }
        secret = key->secretKey;
        signer = key->signer;
    }
    // Verweis auf das übergeordnete CI relativ zum neuen Ort
    if (!m_package.parent.isEmpty() && !m_parent.chain.isEmpty() && !m_parent.chain.last().file.isEmpty())
        m_package.parent.path = project::relativePath(QFileInfo(path).absolutePath(), m_parent.chain.last().file);
    QDir().mkpath(QFileInfo(path).absolutePath());
    QString error;
    if (!ci::save(m_package, path, secret, signer, &error)) {
        QMessageBox::warning(this, tr("CI-Paket speichern"), tr("%1\n\n%2").arg(QDir::toNativeSeparators(path), error));
        return false;
    }
    m_path = QFileInfo(path).absoluteFilePath();
    m_dirty = false;
    reload();
    emit saved(m_path);
    return true;
}

void CiEditorDialog::signAndSave()
{
    const QString key = QFileDialog::getOpenFileName(this, tr("Privaten Schlüssel wählen"), QString(), tr("CI-Schlüssel (*.vcikey)"));
    if (!key.isEmpty())
        savePackage(m_path.isEmpty() ? QStringLiteral("?") : m_path, key);
}

void CiEditorDialog::generateKeyPair()
{
    bool ok = false;
    const QString signer = QInputDialog::getText(this, tr("Schlüsselpaar erzeugen"), tr("Name in der Signatur (z. B. «Intake Muster AG»):"),
                                                 QLineEdit::Normal, QString(), &ok)
                               .trimmed();
    if (!ok)
        return;
    QString path = QFileDialog::getSaveFileName(this, tr("Privaten Schlüssel speichern"),
                                                QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
                                                    .filePath(project::safeFileName(signer.isEmpty() ? tr("CI-Schluessel") : signer) + QStringLiteral(".vcikey")),
                                                tr("CI-Schlüssel (*.vcikey)"));
    if (path.isEmpty())
        return;
    if (QFileInfo(path).suffix().isEmpty())
        path += QStringLiteral(".vcikey");
    const ed25519::KeyPair pair = ed25519::generate();
    QString error;
    if (!ci::saveKeyFile(ci::KeyFile{pair.publicKey, pair.secretKey, signer}, path, &error)) {
        QMessageBox::warning(this, tr("Schlüsselpaar erzeugen"), error);
        return;
    }
    QApplication::clipboard()->setText(ci::keyToText(pair.publicKey));
    QMessageBox::information(this, tr("Schlüsselpaar erzeugt"),
                             tr("Der private Schlüssel liegt in %1. Geben Sie ihn nicht weiter und legen Sie ihn nie ins CI-Paket.\n\n"
                                "Öffentlicher Schlüssel (in der Zwischenablage) für die IT (TrustedCiKeys) bzw. für das übergeordnete CI:\n%2\n\n"
                                "Fingerabdruck: %3")
                                 .arg(QDir::toNativeSeparators(path), ci::keyToText(pair.publicKey), ed25519::fingerprint(pair.publicKey)));
}

void CiEditorDialog::addTrustedKey()
{
    bool ok = false;
    const QString text = QInputDialog::getMultiLineText(this, tr("Vertrauenswürdiger Schlüssel"),
                                                        tr("Öffentlicher Schlüssel (Base64, wie ihn «Schlüsselpaar erzeugen» ausgibt):"), QString(), &ok);
    if (!ok)
        return;
    const QList<QByteArray> keys = ci::keysFromText(text);
    if (keys.isEmpty()) {
        QMessageBox::warning(this, tr("Vertrauenswürdiger Schlüssel"), tr("Das ist kein gültiger öffentlicher Schlüssel."));
        return;
    }
    for (const QByteArray& k : keys)
        if (!m_package.trustedKeys.contains(k))
            m_package.trustedKeys << k;
    markDirty();
    syncGeneral();
}

QList<ci::Element> CiEditorDialog::captureFromDocument(const Editor& editor, int what, const QString& logoName)
{
    QList<ci::Element> out;
    const Document& doc = editor.document();
    const StyleSheet sheet = doc.styles();
    // Farben, auf die Stile und Logos verweisen sollen: die Farbstile des Dokuments, mit «Farben» auch die Palette
    QList<std::pair<QString, Color>> colorRefs;
    for (const ColorStyle& c : sheet.colors)
        colorRefs << std::pair{c.name, c.color};
    if (what & Colors)
        for (const Color& c : doc.paletteColors())
            if (std::none_of(colorRefs.begin(), colorRefs.end(), [&c](const auto& r) { return r.second == c; }))
                colorRefs << std::pair{c.toHex(), c};
    if (what & Colors) {
        for (const ColorStyle& c : sheet.colors)
            out << ci::Element::makeColor(c.name, c.color);
        for (const Color& c : doc.paletteColors()) {
            bool named = false;
            for (const ColorStyle& s : sheet.colors)
                named = named || s.color == c;
            if (!named)
                out << ci::Element::makeColor(c.toHex(), c);
        }
    }
    if (what & Styles) {
        for (ParagraphStyle s : sheet.paragraphs) {
            ci::linkColor(s.chars, colorRefs); // Titel in «Hausrot»: Verweis statt Wert
            out << ci::Element::makeParagraph(s);
        }
        for (CharacterStyle s : sheet.characters) {
            ci::linkColor(s.chars, colorRefs);
            out << ci::Element::makeCharacter(s);
        }
    }
    if (what & Fonts) {
        QStringList families;
        for (const ParagraphStyle& s : sheet.paragraphs)
            if (!families.contains(s.chars.family))
                families << s.chars.family;
        for (const CharacterStyle& s : sheet.characters)
            if (!families.contains(s.chars.family))
                families << s.chars.family;
        for (const QString& f : std::as_const(families))
            out << ci::Element::makeFont(f, f);
    }
    if (what & PageSetup) {
        ci::PageSetup p;
        const QSizeF size = editor.currentPage().size();
        p.width = size.width();
        p.height = size.height();
        // Satzspiegel aus den Hilfslinien der Voreinstellung (Masterseite)
        double left = 0, right = 0, top = 0, bottom = 0;
        QList<double> xs;
        for (const Guide& g : doc.masterPage().guides()) {
            if (!g.preset)
                continue;
            if (g.isVertical()) {
                const double x = g.anchor.x();
                xs << x;
                if (x > 0 && x < size.width() / 2 && (left == 0 || x < left))
                    left = x;
                if (x > size.width() / 2 && x < size.width() && (right == 0 || size.width() - x < right))
                    right = size.width() - x;
            } else if (g.isHorizontal()) {
                const double y = g.anchor.y();
                if (y > 0 && y < size.height() / 2 && (top == 0 || y < top))
                    top = y;
                if (y > size.height() / 2 && y < size.height() && (bottom == 0 || size.height() - y < bottom))
                    bottom = size.height() - y;
            }
        }
        p.inner = left;
        p.outer = right;
        p.top = top;
        p.bottom = bottom;
        const QJsonObject o = doc.masterPage().options();
        p.columns = std::max(1, o.value(QStringLiteral("doc/guides/custom/columns")).toInt(1));
        p.gutter = o.value(QStringLiteral("doc/guides/custom/gutter")).toDouble();
        if (p.columns > 1 && int(xs.size()) < 2 + 2 * (p.columns - 1))
            p.columns = 1; // Spalten ohne Hilfslinien: nicht übernehmen
        if (p.columns == 1)
            p.gutter = 0;
        if (o.contains(QStringLiteral("doc/grid/baseline/step")) || o.value(QStringLiteral("doc/grid/baseline/show")).toBool()) {
            p.baseline = o.value(QStringLiteral("doc/grid/baseline/step")).toDouble(5.0);
            p.baselineTop = o.value(QStringLiteral("doc/grid/baseline/top")).toDouble(15.0);
        }
        if (o.value(QStringLiteral("doc/grid/mode")).toInt() == 1)
            p.grid = o.value(QStringLiteral("doc/grid/h")).toDouble();
        out << ci::Element{ci::Kind::Page, QObject::tr("Seite"), false, p.toJson()};
    }
    if (what & MasterPage) {
        QJsonArray layers;
        const Page& master = doc.masterPage();
        for (int i = 0; i < master.childCount(); ++i) {
            const auto* layer = node_cast<Layer>(master.child(i));
            if (!layer || layer->name().startsWith(QStringLiteral("CI: ")) || layer->name() == Editor::desktopLayerName())
                continue;
            QJsonArray objects;
            for (int j = 0; j < layer->childCount(); ++j)
                objects << serial::toJson(*layer->child(j), serial::Ids::Drop);
            ci::linkColors(objects, colorRefs);
            if (!objects.isEmpty())
                layers << QJsonObject{{QStringLiteral("name"), layer->name()}, {QStringLiteral("objects"), objects}};
        }
        if (!layers.isEmpty())
            out << ci::Element{ci::Kind::Master, QObject::tr("Masterseite"), false, QJsonObject{{QStringLiteral("layers"), layers}}};
    }
    if ((what & SelectionAsLogo) && !editor.selectedObjects().isEmpty()) {
        QJsonArray objects;
        for (const DrawObject* o : editor.selectedObjects())
            objects << serial::toJson(*o, serial::Ids::Drop);
        ci::linkColors(objects, colorRefs);
        out << ci::Element{ci::Kind::Logo, logoName.isEmpty() ? QObject::tr("Logo") : logoName, false,
                           QJsonObject{{QStringLiteral("objects"), objects}}};
    }
    return out;
}

QList<std::pair<QString, Color>> CiEditorDialog::ciColors() const
{
    QList<std::pair<QString, Color>> out;
    for (const ci::ResolvedElement& r : ci::merge(chainWithPackage()).elements)
        if (const std::optional<Color> c = r.element.color())
            out << std::pair{r.element.name, *c};
    return out;
}

QList<ci::Package> CiEditorDialog::chainWithPackage() const
{
    QList<ci::Package> chain = m_parent.chain;
    chain << m_package;
    return chain;
}

ci::Element CiEditorDialog::effectiveElement(const ci::Element& element) const
{
    // Wie im Dokument: Farbverweise mit den Farben der ganzen Kette aufgelöst
    const ci::Resolved r = ci::merge(chainWithPackage());
    if (const ci::ResolvedElement* e = r.find(element.kind, element.name); e && e->element.locked == element.locked)
        return e->element;
    QList<ci::ResolvedElement> one{ci::ResolvedElement{element, {}, {}}};
    for (const ci::ResolvedElement& c : r.elements)
        if (c.element.kind == ci::Kind::Color)
            one << c;
    ci::resolveColorReferences(one);
    return one.first().element;
}

void CiEditorDialog::takeOverFromDocument(int what, const QString& logoName)
{
    const QList<ci::Element> taken = captureFromDocument(m_editor, what, logoName);
    for (ci::Element e : taken) {
        if (const ci::Element* old = m_package.find(e.kind, e.name))
            e.locked = old->locked;
        m_package.put(e);
    }
    if (!taken.isEmpty())
        markDirty();
    reload();
}

} // namespace vek
