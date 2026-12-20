#include "OptionsDialog.h"
#include "MainWindow.h"

#include "CiSupport.h"
#include "Perspective.h"
#include "TemplateLibrary.h"
#include "TemplateSearch.h"
#include "Icons.h"
#include "Render3DQueue.h"
#include "AiDevice.h"
#include "Matting.h"
#include <QGuiApplication>
#include <QClipboard>
#include "ExternalMcp.h"
#include <QDir>
#include <QStandardPaths>

#include "ColorDialog.h"
#include "DimensionObject.h"
#include "Editor.h"
#include "ExpressionSpinBox.h"
#include "LabelWidgets.h"
#include "BaselineGrid.h"
#include "Options.h"
#include "PrintDialog.h"
#include "ImagePool.h"
#include "Language.h"
#include "Ai.h"
#include "ClaudeCode.h"
#include "ImageSearch.h"
#include "WebSearch.h"
#include "Labels.h"
#include "CustomToolbars.h"
#include "RectangleObject.h"
#include "Theme.h"

#include <QButtonGroup>
#include <QImageReader>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QDockWidget>
#include <QEventLoop>
#include <QInputDialog>
#include <QMimeData>
#include <QToolBar>
#include <QFileDialog>
#include <QGroupBox>
#include <QFile>
#include <QPainter>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeySequenceEdit>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPointer>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QSlider>
#include <QSplitter>
#include <QStackedWidget>
#include <QTabBar>
#include <QTabWidget>
#include <QShortcut>
#include <QKeyEvent>
#include <QRegularExpression>
#include <QTableWidget>
#include <QTreeWidget>
#include <QVBoxLayout>

#include <cmath>

namespace vek {

namespace {

// Ordnerfelder (Vorlagen, CI-Pakete): so breit wie die Seite statt der 220 px eines kurzen Textfelds
void widenFolderField(QBoxLayout* row, QWidget* field)
{
    if (!row || !field)
        return;
    field->setMaximumWidth(QWIDGETSIZE_MAX);
    field->setMinimumWidth(360);
    row->setStretchFactor(field, 1);
    if (row->count() > 0 && row->itemAt(row->count() - 1)->spacerItem())
        row->setStretch(row->count() - 1, 0);
}

// Erst beim Aufruf übersetzen: eine globale Konstante entstünde vor dem Laden der Übersetzung
QString laterHint()
{
    return QObject::tr("Folgt in einer späteren Version von TANGENTA");
}

struct PageSize {
    const char* name;
    QSizeF size;
};
const PageSize kPageSizes[] = {{"A3", QSizeF(297, 420)}, {"A4", QSizeF(210, 297)}, {"A5", QSizeF(148, 210)},
                               {"A6", QSizeF(105, 148)}, {"Letter", QSizeF(215.9, 279.4)},
                               {"Legal", QSizeF(215.9, 355.6)}};

QString plain(QString text)
{
    text.remove(QLatin1Char('&'));
    const int tab = text.indexOf(QLatin1Char('\t'));
    if (tab >= 0)
        text.truncate(tab);
    return text.trimmed();
}

// Alle Befehle aus den Menüs: Menüname -> Aktionen (mit Untermenüs, ohne Trennlinien)
void collectActions(QMenu* menu, const QString& path, QList<std::pair<QString, QAction*>>& out)
{
    for (QAction* a : menu->actions()) {
        if (a->isSeparator())
            continue;
        if (a->menu())
            collectActions(a->menu(), path + QLatin1Char('/') + plain(a->text()), out);
        else
            out << std::pair{path + QLatin1Char('/') + plain(a->text()), a};
    }
}

// Dezente Hervorhebung eines Bedienelements bei der Suche (liegt als Kind über dem Element, ohne Mausfang)
class SearchMark : public QWidget {
public:
    explicit SearchMark(QWidget* host) : QWidget(host)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setObjectName(QStringLiteral("optionsSearchMark"));
        host->installEventFilter(this);
        place();
        show();
        raise();
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (watched == parentWidget() && event->type() == QEvent::Resize)
            place();
        return QWidget::eventFilter(watched, event);
    }
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QColor fill = theme::color(theme::Ui::Accent);
        fill.setAlpha(qobject_cast<QAbstractItemView*>(parentWidget()) ? 22 : 60); // Listen nur ganz zart
        QColor line = theme::color(theme::Ui::Accent);
        line.setAlpha(170);
        p.setBrush(fill);
        p.setPen(line);
        p.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 3, 3);
    }

private:
    void place()
    {
        // Gruppenrahmen: nur die Titelzeile
        const int h = qobject_cast<QGroupBox*>(parentWidget()) ? parentWidget()->fontMetrics().height() + 4 : parentWidget()->height();
        setGeometry(0, 0, parentWidget()->width(), h);
    }
};

// Befehlsliste: Einträge lassen sich auf eine eigene Symbolleiste ziehen
class CommandList : public QListWidget {
public:
    using QListWidget::QListWidget;

protected:
    QStringList mimeTypes() const override { return {QString::fromLatin1(CustomToolbars::kMime)}; }
    QMimeData* mimeData(const QList<QListWidgetItem*>& items) const override
    {
        if (items.isEmpty())
            return nullptr;
        auto* a = reinterpret_cast<QAction*>(items.first()->data(Qt::UserRole + 1).value<quintptr>());
        return a ? CustomToolbars::mimeFor(a) : nullptr;
    }
    Qt::DropActions supportedDropActions() const override { return Qt::CopyAction; }
};

} // namespace

OptionsDialog::OptionsDialog(Editor& editor, QMainWindow* window, QWidget* parent)
    : QDialog(parent), m_editor(editor), m_window(window)
{
    setWindowTitle(tr("Optionen"));
    resize(980, 660);
    auto* outer = new QVBoxLayout(this);
    auto* split = new QSplitter(this);
    // Links: Suchfeld, Trefferzahl und Baum (ROKA 20.12.2026)
    auto* left = new QWidget(split);
    auto* leftLayout = new QVBoxLayout(left);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(4);
    m_search = new QLineEdit(left);
    m_search->setObjectName(QStringLiteral("optionsSearch"));
    m_search->setPlaceholderText(tr("Optionen suchen"));
    m_search->setClearButtonEnabled(true);
    m_search->setAccessibleName(tr("Optionen suchen"));
    m_search->setToolTip(tr("Seiten und Einstellungen suchen (%1)").arg(QKeySequence(Qt::CTRL | Qt::Key_F).toString(QKeySequence::NativeText)));
    m_search->addAction(icon(QStringLiteral("edit-find")), QLineEdit::LeadingPosition);
    m_search->installEventFilter(this);
    m_searchInfo = new QLabel(left);
    m_searchInfo->setObjectName(QStringLiteral("optionsSearchInfo"));
    m_searchInfo->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Hint)));
    m_searchInfo->hide();
    m_tree = new QTreeWidget(left);
    m_tree->setHeaderHidden(true);
    m_tree->setMinimumWidth(230);
    leftLayout->addWidget(m_search);
    leftLayout->addWidget(m_searchInfo);
    leftLayout->addWidget(m_tree, 1);
    m_stack = new QStackedWidget(split);
    split->setStretchFactor(1, 1);
    outer->addWidget(split, 1);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::Help, this);
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    buttons->button(QDialogButtonBox::Help)->setText(tr("Hilfe"));
    connect(buttons, &QDialogButtonBox::accepted, this, &OptionsDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &OptionsDialog::reject);
    connect(buttons, &QDialogButtonBox::helpRequested, this, [this] {
        // wie F1 und «?»: Hilfe zur gezeigten Seite
        if (auto* main = qobject_cast<MainWindow*>(m_window)) {
            main->showHelp(MainWindow::windowHelpTopic(this));
            return;
        }
        QMessageBox::information(this, tr("Hilfe"),
                                 tr("Die Einstellungen entsprechen dem Dialog Optionen. "
                                    "Ausgegraute Felder gehören zu Funktionen, die TANGENTA noch nicht hat."));
    });
    outer->addWidget(buttons);

    // Hilfslinien als Arbeitskopie: erst die globalen, dann die der Seite
    const int global = int(m_editor.document().masterPage().guides().size());
    const QList<Guide> all = m_editor.guides();
    for (int i = 0; i < all.size(); ++i)
        m_guides << std::pair{all[i], i >= global};

    buildWorkspace();
    buildText();
    buildTools();
    buildCustomization();
    buildDocument();
    buildGlobal();

    m_pageLayout->addStretch(1);
    m_tree->expandAll();
    connect(m_tree, &QTreeWidget::currentItemChanged, this, [this](QTreeWidgetItem* item) {
        if (item)
            m_stack->setCurrentIndex(item->data(0, Qt::UserRole).toInt());
    });
    buildSearchIndex();
    connect(m_search, &QLineEdit::textChanged, this, [this] { applySearch(); });
    auto* find = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_F), this);
    find->setContext(Qt::WindowShortcut);
    connect(find, &QShortcut::activated, this, [this] {
        m_search->setFocus();
        m_search->selectAll();
    });
    selectPage(tr("Arbeitsbereich"));
}

// --- Bausteine --------------------------------------------------------------------------------

QWidget* OptionsDialog::page(const QString& path, const QString& title)
{
    // Baumeintrag (Eltern werden bei Bedarf angelegt, ohne eigene Seite: zeigen die erste Unterseite)
    // "|" im Namen steht für einen Schrägstrich, der zum Namen gehört ("Freihand|Bezier")
    QStringList parts = path.split(QLatin1Char('/'));
    for (QString& part : parts)
        part.replace(QLatin1Char('|'), QLatin1Char('/'));
    if (m_pageLayout)
        m_pageLayout->addStretch(1); // vorige Seite nach oben schieben
    QTreeWidgetItem* parent = nullptr;
    QString sofar;
    for (int i = 0; i < parts.size(); ++i) {
        sofar += (i ? QStringLiteral("/") : QString()) + parts[i];
        QTreeWidgetItem* item = m_items.value(sofar);
        if (!item) {
            item = parent ? new QTreeWidgetItem(parent, {parts[i]}) : new QTreeWidgetItem(m_tree, {parts[i]});
            item->setData(0, Qt::UserRole, -1);
            m_items.insert(sofar, item);
        }
        parent = item;
    }
    auto* scroll = new QScrollArea(m_stack);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    m_pageWidget = new QWidget(scroll);
    scroll->setWidget(m_pageWidget);
    m_pageLayout = new QVBoxLayout(m_pageWidget);
    auto* heading = new QLabel(title, m_pageWidget);
    heading->setStyleSheet(QStringLiteral("color: %1; font-size: 13pt;").arg(theme::hex(theme::Ui::Heading)));
    m_pageLayout->addWidget(heading);
    m_layout = m_pageLayout;
    const int index = m_stack->addWidget(scroll);
    parent->setData(0, Qt::UserRole, index);
    m_pageItems.insert(index, parent);
    // Elternknoten ohne eigene Seite zeigen diese Seite
    for (QTreeWidgetItem* up = parent->parent(); up && up->data(0, Qt::UserRole).toInt() < 0; up = up->parent())
        up->setData(0, Qt::UserRole, index);
    m_laterMark.clear();
    return m_pageWidget;
}

void OptionsDialog::group(const QString& title)
{
    auto* box = new QGroupBox(title, m_pageWidget);
    auto* l = new QVBoxLayout(box);
    m_pageLayout->addWidget(box);
    m_layout = l;
}

void OptionsDialog::endGroup()
{
    m_layout = m_pageLayout;
}

QBoxLayout* OptionsDialog::row()
{
    auto* r = new QHBoxLayout;
    m_layout->addLayout(r);
    return r;
}

QVariant OptionsDialog::current(const QString& key) const
{
    return m_pending.contains(key) ? m_pending.value(key) : Options::instance().value(key);
}

void OptionsDialog::setPending(const QString& key, const QVariant& value)
{
    m_pending.insert(key, value);
}

QCheckBox* OptionsDialog::check(const QString& key, const QString& text)
{
    auto* box = new QCheckBox(text, m_pageWidget);
    box->setChecked(current(key).toBool());
    connect(box, &QCheckBox::toggled, this, [this, key](bool on) { setPending(key, on); });
    m_layout->addWidget(box);
    m_fields.insert(key, box);
    m_laterMark << box;
    return box;
}

QDoubleSpinBox* OptionsDialog::number(const QString& key, const QString& label, double min, double max, int decimals,
                                      const QString& suffix)
{
    QBoxLayout* r = row();
    auto* l = new QLabel(label, m_pageWidget);
    l->setMinimumWidth(170);
    r->addWidget(l);
    auto* spin = new ExpressionSpinBox(m_pageWidget);
    spin->setRange(min, max);
    spin->setDecimals(decimals);
    spin->setSuffix(suffix);
    spin->setValue(current(key).toDouble());
    const bool integer = Options::instance().defaultValue(key).typeId() == QMetaType::Int;
    connect(spin, &QDoubleSpinBox::valueChanged, this, [this, key, integer](double v) {
        setPending(key, integer ? QVariant(int(std::lround(v))) : QVariant(v));
    });
    r->addWidget(spin);
    r->addStretch(1);
    m_fields.insert(key, spin);
    m_laterMark << l << spin;
    return spin;
}

QComboBox* OptionsDialog::choice(const QString& key, const QString& label, const QStringList& items)
{
    QBoxLayout* r = row();
    auto* l = new QLabel(label, m_pageWidget);
    l->setMinimumWidth(170);
    r->addWidget(l);
    auto* combo = new QComboBox(m_pageWidget);
    combo->addItems(items);
    if (!items.isEmpty())
        combo->setCurrentIndex(std::clamp(current(key).toInt(), 0, int(items.size()) - 1));
    connect(combo, &QComboBox::currentIndexChanged, this, [this, key](int i) { setPending(key, i); });
    r->addWidget(combo);
    r->addStretch(1);
    m_fields.insert(key, combo);
    m_laterMark << l << combo;
    return combo;
}

void OptionsDialog::radios(const QString& key, const QString& label, const QStringList& items, bool vertical)
{
    if (!label.isEmpty()) {
        auto* l = new QLabel(label, m_pageWidget);
        m_layout->addWidget(l);
        m_laterMark << l;
    }
    auto* holder = new QWidget(m_pageWidget);
    QBoxLayout* l = vertical ? static_cast<QBoxLayout*>(new QVBoxLayout(holder)) : new QHBoxLayout(holder);
    l->setContentsMargins(12, 0, 0, 0);
    auto* group = new QButtonGroup(holder);
    for (int i = 0; i < items.size(); ++i) {
        auto* b = new QRadioButton(items[i], holder);
        group->addButton(b, i);
        l->addWidget(b);
    }
    if (!vertical)
        l->addStretch(1);
    if (QAbstractButton* b = group->button(current(key).toInt()))
        b->setChecked(true);
    connect(group, &QButtonGroup::idClicked, this, [this, key](int id) { setPending(key, id); });
    m_layout->addWidget(holder);
    m_fields.insert(key, holder);
    m_laterMark << holder;
}

void OptionsDialog::colorField(const QString& key, const QString& label)
{
    QBoxLayout* r = row();
    auto* l = new QLabel(label, m_pageWidget);
    l->setMinimumWidth(170);
    r->addWidget(l);
    auto* b = new QPushButton(m_pageWidget);
    b->setFixedSize(48, 22);
    auto paint = [b](const QColor& c) { b->setStyleSheet(QStringLiteral("background:%1; border:1px solid #555;").arg(c.name())); };
    paint(QColor(current(key).toString()));
    connect(b, &QPushButton::clicked, this, [this, key, paint] {
        const QColor now(current(key).toString());
        if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Farbe"), Color::fromQColor(now))) {
            setPending(key, c->toQColor().name());
            paint(c->toQColor());
        }
    });
    r->addWidget(b);
    r->addStretch(1);
    m_fields.insert(key, b);
    m_laterMark << l << b;
}

QBoxLayout* OptionsDialog::textField(const QString& key, const QString& label)
{
    QBoxLayout* r = row();
    auto* l = new QLabel(label, m_pageWidget);
    l->setMinimumWidth(170);
    r->addWidget(l);
    auto* edit = new QLineEdit(current(key).toString(), m_pageWidget);
    edit->setMaximumWidth(220);
    connect(edit, &QLineEdit::textChanged, this, [this, key](const QString& t) { setPending(key, t); });
    r->addWidget(edit);
    r->addStretch(1);
    m_fields.insert(key, edit);
    m_laterMark << l << edit;
    return r;
}

void OptionsDialog::slider(const QString& key, const QString& label, int min, int max, const QString& unit)
{
    QBoxLayout* r = row();
    auto* l = new QLabel(label, m_pageWidget);
    l->setMinimumWidth(170);
    r->addWidget(l);
    auto* s = new QSlider(Qt::Horizontal, m_pageWidget);
    s->setRange(min, max);
    s->setFixedWidth(160);
    auto* v = new QLabel(m_pageWidget);
    const double factor = Options::instance().defaultValue(key).typeId() == QMetaType::Double && max <= 1000 && min >= 0
                                  && Options::instance().defaultValue(key).toDouble() < 10.0
                              ? 100.0
                              : 1.0; // Sekunden mit zwei Stellen
    s->setValue(int(std::lround(current(key).toDouble() * factor)));
    auto show = [v, factor, unit](int x) { v->setText(QString::number(x / factor, 'f', factor > 1 ? 2 : 0) + unit); };
    show(s->value());
    connect(s, &QSlider::valueChanged, this, [this, key, factor, show](int x) {
        show(x);
        setPending(key, factor > 1 ? QVariant(x / factor) : QVariant(x));
    });
    r->addWidget(s);
    r->addWidget(v);
    r->addStretch(1);
    m_fields.insert(key, s);
    m_laterMark << l << s << v;
}

QListWidget* OptionsDialog::checkList(const QString& key, const QList<std::pair<QString, QString>>& items, bool inverted)
{
    auto* list = new QListWidget(m_pageWidget);
    list->setMaximumHeight(200);
    const QStringList on = current(key).toString().split(QLatin1Char(','), Qt::SkipEmptyParts);
    for (const auto& [id, text] : items) {
        auto* item = new QListWidgetItem(text, list);
        item->setData(Qt::UserRole, id);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(on.contains(id) != inverted ? Qt::Checked : Qt::Unchecked);
    }
    connect(list, &QListWidget::itemChanged, this, [this, key, list, inverted] {
        QStringList ids;
        for (int i = 0; i < list->count(); ++i) {
            if ((list->item(i)->checkState() == Qt::Checked) != inverted)
                ids << list->item(i)->data(Qt::UserRole).toString();
        }
        setPending(key, ids.join(QLatin1Char(',')));
    });
    m_layout->addWidget(list);
    m_fields.insert(key, list);
    m_laterMark << list;
    return list;
}

void OptionsDialog::note(const QString& text)
{
    auto* l = new QLabel(text, m_pageWidget);
    l->setWordWrap(true);
    l->setStyleSheet(QStringLiteral("color: %1;").arg(theme::isDark() ? theme::hex(theme::Ui::Note) : QStringLiteral("#444")));
    m_layout->addWidget(l);
}

QWidget* OptionsDialog::button(const QString& text, std::function<void()> onClick)
{
    auto* b = new QPushButton(text, m_pageWidget);
    if (onClick)
        connect(b, &QPushButton::clicked, this, std::move(onClick));
    QBoxLayout* r = row();
    r->addWidget(b);
    r->addStretch(1);
    m_laterMark << b;
    return b;
}

void OptionsDialog::later(QWidget* w)
{
    w->setEnabled(false);
    w->setToolTip(laterHint());
}

void OptionsDialog::markLaterStart()
{
    m_laterMark.clear();
}

void OptionsDialog::laterRest()
{
    for (QWidget* w : std::as_const(m_laterMark))
        later(w);
    m_laterMark.clear();
}

// --- Arbeitsbereich ---------------------------------------------------------------------------

void OptionsDialog::buildWorkspace()
{
    const QString ws = tr("Arbeitsbereich");
    page(ws + tr("/Allgemein"), tr("Allgemein"));
    group(tr("Erste Schritte"));
    choice(QStringLiteral("ws/general/startup"), tr("Beim Starten von TANGENTA:"),
           {tr("Begrüssungsbildschirm"), tr("Nichts"), tr("Neues Dokument"), tr("Neues Dokument aus Vorlage"),
            tr("Dokument öffnen"), tr("Letztes bearbeitetes Dokument öffnen")});
    check(QStringLiteral("ws/general/newDocDialog"), tr("Dialogfeld 'Neue Dokumente' anzeigen"));
    check(QStringLiteral("ws/general/updateCheck"), tr("Beim Start nach neuen Versionen suchen"));
    if (auto* box = qobject_cast<QCheckBox*>(field(QStringLiteral("ws/general/updateCheck"))))
        box->setToolTip(tr("Fragt nach dem Start bei GitHub (api.github.com) die neueste Veröffentlichung ab und meldet "
                           "eine neuere Version. Gesendet wird nur die Programmversion."));
    note(tr("«Begrüssungsbildschirm» und «Nichts» starten ohne Dokument mit der Startseite (Neu, Öffnen, zuletzt "
            "geöffnete Dateien)."));
    endGroup();
    // Perspektiven (ROKA 14.12.2026): Einfach / Fortgeschritten, Frage beim Anlegen und Öffnen
    group(tr("Perspektive"));
    choice(QStringLiteral("ws/general/startPerspective"), tr("Perspektive beim Start:"),
           {tr("Einfach"), tr("Fortgeschritten"), tr("Zuletzt verwendet"), perspective::displayName(Perspective::Illustrator),
            perspective::displayName(Perspective::InDesign)});
    field(QStringLiteral("ws/general/startPerspective"))->setObjectName(QStringLiteral("startPerspective"));
    check(QStringLiteral("ws/general/askPerspective"), tr("Beim Anlegen und Öffnen nach der Perspektive fragen"));
    field(QStringLiteral("ws/general/askPerspective"))->setObjectName(QStringLiteral("askPerspective"));
    note(tr("«Einfach» zeigt Vorlagen, Formen, Text und Fotos mit wenigen Klicks, «Fortgeschritten» alle Werkzeuge, Menüs "
            "und Andockfenster. Wechseln: oben rechts neben den Menüs oder unter Fenster › Perspektive."));
    // Für Umsteiger (ROKA 15.12.2026)
    note(tr("Für Umsteiger: «%1» und «%2» haben alle Befehle von «Fortgeschritten», ordnen Leisten und Andockfenster wie "
            "im Vorbild an und übernehmen dessen Tastenkürzel.")
             .arg(perspective::displayName(Perspective::Illustrator), perspective::displayName(Perspective::InDesign)));
    endGroup();
    group(tr("Anzahl der Rückgängig-Schritte"));
    number(QStringLiteral("ws/general/undo"), tr("Normal:"), 1, 99999, 0);
    markLaterStart();
    number(QStringLiteral("ws/general/undoBitmap"), tr("Bitmapeffekte:"), 1, 99, 0);
    laterRest();
    endGroup();
    group(tr("Benutzeroberfläche"));
    {
        // Sprache steht in QSettings "ui/language" (wie Ansicht > Sprache), nicht unter options/
        QBoxLayout* r = row();
        auto* l = new QLabel(tr("Sprache (Language):"), m_pageWidget);
        l->setMinimumWidth(170);
        r->addWidget(l);
        auto* combo = new QComboBox(m_pageWidget);
        combo->setObjectName(QStringLiteral("language"));
        combo->addItem(tr("Wie das System"), QString());
        for (const Language& language : installedLanguages()) // nur installierte Sprachpakete
            combo->addItem(language.name, language.code);
        combo->setCurrentIndex(std::max(0, combo->findData(languageSetting())));
        r->addWidget(combo);
        r->addStretch(1);
        m_appliers << [combo] { setLanguageSetting(combo->currentData().toString()); };
    }
    note(tr("Die Sprache gilt ab dem nächsten Start."));
    // Farbschema der Oberfläche; gilt sofort mit OK (Seite und Zeichnung behalten ihre Farben)
    choice(QString::fromLatin1(theme::SettingKey), tr("Farbschema:"), {tr("Wie System"), tr("Hell"), tr("Dunkel")});
    field(QString::fromLatin1(theme::SettingKey))->setObjectName(QStringLiteral("colorScheme"));
    m_appliers << [] { theme::applySetting(); };
    check(QStringLiteral("ws/general/centerDialogs"), tr("Dialogfelder beim Anzeigen zentrieren"));
    markLaterStart();
    check(QStringLiteral("ws/general/dockerTitles"), tr("Titel in verschiebbaren Andockfenstern anzeigen"));
    check(QStringLiteral("ws/general/autoPopup"), tr("Popup-Menüs mit einem Eintrag automatisch ausführen"));
    check(QStringLiteral("ws/general/sounds"), tr("Klänge aktivieren"));
    laterRest();
    endGroup();

    page(ws + tr("/Anzeige"), tr("Anzeige"));
    markLaterStart();
    check(QStringLiteral("ws/display/proof"), tr("Farben standardmässig überprüfen"));
    group(tr("Sonstige Steuerelemente"));
    check(QStringLiteral("ws/display/interruptRedraw"), tr("Neuaufbau unterbrechen"));
    check(QStringLiteral("ws/display/manualRefresh"), tr("Manuell aktualisieren"));
    check(QStringLiteral("ws/display/offscreen"), tr("Offscreen-Bild verwenden"));
    check(QStringLiteral("ws/display/autopan"), tr("Ausschnitt automatisch verschieben"));
    laterRest();
    check(QStringLiteral("ws/display/tooltips"), tr("Kurzinfos anzeigen"));
    markLaterStart();
    check(QStringLiteral("ws/display/nodeTracking"), tr("Knotenverfolgung anzeigen"));
    check(QStringLiteral("ws/display/postscript"), tr("PostScript-Füllungen in erweiterter Ansicht anzeigen"));
    check(QStringLiteral("ws/display/antialiasBitmaps"), tr("Antialias-Bitmaps in erweiterter Ansicht"));
    check(QStringLiteral("ws/display/hideCurveBox"), tr("Begrenzungsrahmen für Kurven-Hilfsmittel ausblenden"));
    check(QStringLiteral("ws/display/highlightOutline"), tr("Umriss für ausgewählte Objekte markieren"));
    laterRest();
    endGroup();
    group(tr("Ganzseitenvorschau"));
    markLaterStart();
    radios(QStringLiteral("ws/display/fullPreview"), QString(), {tr("Entwurfsansicht"), tr("Erweiterte Ansicht")}, false);
    laterRest();
    check(QStringLiteral("doc/page/showBorder"), tr("Seitenrand anzeigen"));
    endGroup();
    markLaterStart();
    number(QStringLiteral("ws/display/gradientSteps"), tr("Farbverlaufsstreifen in Vorschau:"), 2, 999, 0);
    laterRest();
    choice(QStringLiteral("ws/display/wheel"), tr("Standardaktion für Mausrädchen:"), {tr("Zoom"), tr("Bildlauf")});

    page(ws + tr("/Bearbeiten"), tr("Bearbeiten"));
    group(tr("Allgemein"));
    number(QStringLiteral("ws/edit/angleStep"), tr("Winkelschrittweite:"), 1, 90, 1, tr(" Grad"));
    markLaterStart();
    number(QStringLiteral("ws/edit/precision"), tr("Zeichenpräzision:"), 0, 10, 0, tr(" Dezimalstellen"));
    number(QStringLiteral("ws/edit/extrudeFacet"), tr("Min. Extrusionsfacettengrösse:"), 0.01, 100, 2, QStringLiteral(" mm"));
    choice(QStringLiteral("ws/edit/nodeSize"), tr("Knotengrösse:"), {tr("Klein"), tr("Mittel"), tr("Gross")});
    check(QStringLiteral("ws/edit/saveFacet"), tr("Facettengrösse mit Dokument speichern"));
    laterRest();
    check(QStringLiteral("ws/edit/dblClickBitmap"), tr("Doppelklicken, um Bitmaps zu bearbeiten"));
    markLaterStart();
    check(QStringLiteral("ws/edit/curveDirection"), tr("Kurvenrichtung beim Bearbeiten anzeigen"));
    laterRest();
    endGroup();
    group(tr("SuperClip-Rahmen"));
    radios(QStringLiteral("ws/edit/superclipCenter"), tr("Neuen SuperClip-Rahmeninhalt automatisch zentrieren:"),
           {tr("Wenn Inhalt ganz ausserhalb des Rahmens liegt"), tr("Immer"), tr("Nie")});
    endGroup();

    page(ws + tr("/An Objekten ausrichten"), tr("An Objekten ausrichten"));
    check(QStringLiteral("ws/snap/enabled"), tr("An Objekten ausrichten aktivieren (Alt+Z)"));
    number(QStringLiteral("ws/snap/radius"), tr("Ausrichtungsradius:"), 1, 50, 0, tr(" Pixel"));
    check(QStringLiteral("ws/snap/markers"), tr("Ausrichtungs-Positionsmarkierungen anzeigen"));
    check(QStringLiteral("ws/snap/screentip"), tr("Bildschirmtipp"));
    check(QStringLiteral("ws/snap/page"), tr("An Seite ausrichten"));
    QListWidget* modes = checkList(QStringLiteral("ws/snap/modes"),
                                   {{QStringLiteral("node"), tr("Knoten")}, {QStringLiteral("intersection"), tr("Schnittpunkt")},
                                    {QStringLiteral("midpoint"), tr("Mittelpunkt")}, {QStringLiteral("quadrant"), tr("Quadrant")},
                                    {QStringLiteral("tangent"), tr("Tangente")}, {QStringLiteral("perpendicular"), tr("Senkrecht")},
                                    {QStringLiteral("edge"), tr("Rand")}, {QStringLiteral("center"), tr("Mitte")},
                                    {QStringLiteral("baseline"), tr("Textbasislinie")}});
    for (int i = 0; i < modes->count(); ++i) {
        const QString id = modes->item(i)->data(Qt::UserRole).toString();
        if (id != QLatin1String("node") && id != QLatin1String("edge") && id != QLatin1String("center")) {
            modes->item(i)->setFlags(modes->item(i)->flags() & ~Qt::ItemIsEnabled);
            modes->item(i)->setToolTip(laterHint());
        }
    }
    {
        QBoxLayout* r = row();
        auto* all = new QPushButton(tr("Alle auswählen"), m_pageWidget);
        auto* none = new QPushButton(tr("Auswahl aufheben"), m_pageWidget);
        connect(all, &QPushButton::clicked, this, [modes] {
            for (int i = 0; i < modes->count(); ++i)
                modes->item(i)->setCheckState(Qt::Checked);
        });
        connect(none, &QPushButton::clicked, this, [modes] {
            for (int i = 0; i < modes->count(); ++i)
                modes->item(i)->setCheckState(Qt::Unchecked);
        });
        r->addWidget(all);
        r->addWidget(none);
        r->addStretch(1);
    }

    page(ws + tr("/Dynamische Hilfslinien"), tr("Dynamische Hilfslinien"));
    check(QStringLiteral("ws/dynguides/enabled"), tr("Dynamische Hilfslinien aktivieren (Alt+Umschalt+D)"));
    check(QStringLiteral("ws/dynguides/snapToMarks"), tr("An Ausrichtungsmarken ausrichten"));
    check(QStringLiteral("ws/dynguides/angleTip"), tr("Winkel-Bildschirmtipp"));
    number(QStringLiteral("ws/dynguides/distance"), tr("Abstand zwischen Ausrichtungsmarken:"), 0.1, 100, 1, QStringLiteral(" mm"));
    check(QStringLiteral("ws/dynguides/distanceTip"), tr("Abstand-Bildschirmtipp"));
    {
        QList<std::pair<QString, QString>> angles;
        for (const QString& a : current(QStringLiteral("ws/dynguides/angleList")).toString().split(QLatin1Char(',')))
            angles << std::pair{a, a + QStringLiteral("°")};
        checkList(QStringLiteral("ws/dynguides/angles"), angles);
    }
    markLaterStart();
    check(QStringLiteral("ws/dynguides/extendSegment"), tr("An Segment verlängern"));
    laterRest();
    note(tr("Dynamische Hilfslinien sind temporäre Hilfslinien, die aus den Ausrichtungspunkten von Objekten "
            "gezogen werden können."));

    page(ws + tr("/Ausrichtungshilfslinien"), tr("Ausrichtungshilfslinien"));
    check(QStringLiteral("ws/alignguides/enabled"), tr("Ausrichtungshilfslinien auf (Alt+Umschalt+A)"));
    colorField(QStringLiteral("ws/alignguides/color"), tr("Farbe:"));
    radios(QStringLiteral("ws/alignguides/scope"), tr("Ausrichtungshilfslinien anzeigen für:"),
           {tr("Begrenzungsrahmen einer Gruppe"), tr("Einzelne Objekte einer Gruppe")});
    check(QStringLiteral("ws/alignguides/centerEdges"), tr("Kanten am Mittelpunkt ausrichten"));
    check(QStringLiteral("ws/alignguides/useMargins"), tr("Ränder als Ausrichtungshilfslinien verwenden"));
    number(QStringLiteral("ws/alignguides/margin"), tr("Rand:"), 0, 100, 1, QStringLiteral(" mm"));
    radios(QStringLiteral("ws/alignguides/marginScope"), tr("Anzeigen für:"), {tr("Nur Ränder"), tr("Ränder und Objekt")});
    // Perspektiven B3: gleiche Abstände und Seitenmitte beim Ziehen, unabhängig von den Ausrichtungshilfslinien
    QCheckBox* equalSpacing = check(QStringLiteral("ws/alignguides/equalSpacing"), tr("Gleiche Abstände anzeigen"));
    equalSpacing->setObjectName(QStringLiteral("equalSpacing"));
    equalSpacing->setToolTip(tr("Beim Verschieben und beim Ändern der Grösse gleiche Abstände zu den Nachbarn mit ihrem Mass "
                                "zeigen und daran einrasten; beim Verschieben auch an der Seitenmitte."));

    page(ws + tr("/Warnungen"), tr("Warnungen"));
    note(tr("Warnungen anzeigen bei:"));
    markLaterStart();
    checkList(QStringLiteral("ws/warnings/off"),
              {{QStringLiteral("spot"), tr("Anwenden von Transparenz auf Schmuckfarbe")},
               {QStringLiteral("pattern"), tr("Füllmuster nicht im RGB-Modus")},
               {QStringLiteral("duotone"), tr("Duoton-Bitmaps")},
               {QStringLiteral("lens"), tr("Anwenden von Linseneffekten")},
               {QStringLiteral("distort"), tr("Zu komplexe Verzerrung")},
               {QStringLiteral("mask"), tr("Weiche Maske")},
               {QStringLiteral("textfx"), tr("Effekte auf Text mit Grafiken")},
               {QStringLiteral("paste"), tr("Text einfügen und importieren")},
               {QStringLiteral("spreads"), tr("Doppelseiten importieren")},
               {QStringLiteral("singlepage"), tr("Zieldateiformat unterstützt nur einfache Seiten")},
               {QStringLiteral("guides"), tr("Ändern vorhandener Hilfslinien")}},
              true);
    laterRest();

    page(ws + tr("/Skripte"), tr("Skripte (JavaScript)"));
    textField(QStringLiteral("ws/scripts/folder"), tr("Skriptordner:"));
    note(tr("Leer = %1").arg(QDir::toNativeSeparators(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                                                            + QStringLiteral("/Skripte"))));
    number(QStringLiteral("ws/scripts/timeout"), tr("Skript abbrechen nach:"), 1, 3600, 0, tr(" Sekunden"));
    note(tr("Skripte sind JavaScript (ECMAScript 7) und arbeiten über das Objekt 'tg' mit dem Dokument. Jeder "
            "Lauf ist ein Rückgängig-Schritt; bei einem Fehler bleibt das Dokument unverändert. Andockfenster "
            "'Skripte' bzw. Extras > Skripte. Skripte haben keinen Zugriff auf Dateien oder Netz."));

    page(ws + tr("/Speichern"), tr("Speichern"));
    group(tr("Automatische Sicherungskopie"));
    check(QStringLiteral("ws/save/autosave"), tr("Automatische Sicherung"));
    choice(QStringLiteral("ws/save/autosaveMinutes"), tr("alle (Minuten):"), {});
    if (auto* combo = qobject_cast<QComboBox*>(m_fields.value(QStringLiteral("ws/save/autosaveMinutes")))) {
        const QSignalBlocker block(combo);
        const QList<int> minutes{1, 2, 5, 10, 15, 20, 30, 45, 60};
        for (int m : minutes)
            combo->addItem(QString::number(m), m);
        combo->setCurrentIndex(std::max(0, combo->findData(current(QStringLiteral("ws/save/autosaveMinutes")).toInt())));
        disconnect(combo, &QComboBox::currentIndexChanged, this, nullptr);
        connect(combo, &QComboBox::currentIndexChanged, this,
                [this, combo] { setPending(QStringLiteral("ws/save/autosaveMinutes"), combo->currentData().toInt()); });
    }
    radios(QStringLiteral("ws/save/folderMode"), tr("Standardordner:"), {tr("Temporärer Benutzerordner"), tr("Bestimmter Ordner")});
    textField(QStringLiteral("ws/save/folder"), tr("Ordner:"));
    button(tr("Durchsuchen …"), [this] {
        const QString dir = QFileDialog::getExistingDirectory(this, tr("Ordner für Sicherungskopien"));
        if (dir.isEmpty())
            return;
        if (auto* edit = qobject_cast<QLineEdit*>(m_fields.value(QStringLiteral("ws/save/folder"))))
            edit->setText(dir);
        setPending(QStringLiteral("ws/save/folderMode"), 1);
        if (auto* holder = m_fields.value(QStringLiteral("ws/save/folderMode"))) {
            const QList<QRadioButton*> buttons = holder->findChildren<QRadioButton*>();
            if (buttons.size() > 1)
                buttons[1]->setChecked(true);
        }
    });
    endGroup();
    group(tr("Text in vorheriger Version speichern"));
    markLaterStart();
    radios(QStringLiteral("ws/save/textMode"), QString(), {tr("Textdarstellung beibehalten"), tr("Text bearbeitbar lassen")});
    check(QStringLiteral("ws/save/askBeforeSave"), tr("Vor dem Speichern fragen"));
    laterRest();
    endGroup();
    check(QStringLiteral("ws/save/backupOnSave"), tr("Sicherungskopie beim Speichern erstellen"));

    page(ws + tr("/SuperTrace"), tr("SuperTrace"));
    choice(QStringLiteral("ws/trace/quick"), tr("Blitzvektorisierung:"),
           {tr("Zuletzt benutzt"), tr("Strichgrafik"), tr("Logo"), tr("Detailliertes Logo"), tr("ClipArt"),
            tr("Bild niedriger Qualität"), tr("Bild hoher Qualität")});
    slider(QStringLiteral("ws/trace/performance"), tr("Leistung (bessere Leistung … höhere Qualität):"), 0, 100, QString());
    radios(QStringLiteral("ws/trace/mergeMode"), tr("Farben mischen:"),
           {tr("Durchschnittliche Farbmischung"), tr("Mit zuerst ausgewählter Farbe mischen")});

    page(ws + tr("/Plugins"), tr("Plugins"));
    note(tr("Plugin-Ordner:"));
    markLaterStart();
    auto* plugins = new QListWidget(m_pageWidget);
    plugins->setMaximumHeight(160);
    m_layout->addWidget(plugins);
    m_laterMark << plugins;
    button(tr("Hinzufügen …"), {});
    button(tr("Entfernen"), {});
    laterRest();
}

void OptionsDialog::buildText()
{
    const QString base = tr("Arbeitsbereich/Text");
    page(base + tr("/Mengentextrahmen"), tr("Mengentextrahmen"));
    check(QStringLiteral("ws/text/frames/showLinks"), tr("Textrahmenverknüpfung anzeigen"));
    check(QStringLiteral("ws/text/frames/showFrames"), tr("Textrahmen anzeigen"));
    markLaterStart();
    check(QStringLiteral("ws/text/frames/autoFit"), tr("Mengentextrahmen erweitern und reduzieren, um Text einzupassen"));
    radios(QStringLiteral("ws/text/frames/formatScope"), tr("Textrahmenformatierung bei der Bearbeitung anwenden auf:"),
           {tr("alle verknüpften Rahmen"), tr("nur ausgewählte Rahmen"), tr("ausgewählte und folgende Rahmen")});
    check(QStringLiteral("ws/text/frames/webCompatible"), tr("Alle neuen Mengentextrahmen Web-kompatibel machen"));
    laterRest();

    page(base + tr("/Schriften"), tr("Schriften"));
    group(tr("Schriftlisteninhalt"));
    check(QStringLiteral("ws/text/fonts/truetype"), tr("TrueType-Schriften anzeigen"));
    check(QStringLiteral("ws/text/fonts/ttSymbols"), tr("TrueType-Symbole anzeigen"));
    markLaterStart();
    check(QStringLiteral("ws/text/fonts/type1"), tr("Type 1-Schriften anzeigen"));
    check(QStringLiteral("ws/text/fonts/t1Symbols"), tr("Type 1-Symbole anzeigen"));
    laterRest();
    check(QStringLiteral("ws/text/fonts/docFonts"), tr("Nur Dokumentschriften anzeigen"));
    endGroup();
    markLaterStart();
    check(QStringLiteral("ws/text/fonts/sampleFlyout"), tr("Flyout mit Schriftbeispiel neben der Schriftliste"));
    check(QStringLiteral("ws/text/fonts/styleFlyout"), tr("Flyout mit verfügbaren Schriftstilen"));
    laterRest();
    check(QStringLiteral("ws/text/fonts/previewName"), tr("Schrift für die Anzeige des Schriftnamens verwenden"));
    number(QStringLiteral("ws/text/fonts/recent"), tr("Anzahl kürzlich verwendeter Schriften:"), 0, 20, 0);
    markLaterStart();
    radios(QStringLiteral("ws/text/fonts/matching"), tr("Schriftvergleich:"),
           {tr("Schriftkatalog nicht verwenden"), tr("Schriftkatalog beim Öffnen verwenden")});
    button(tr("Panose-Schriftabgleichung …"), {});
    laterRest();

    page(base + tr("/Rechtschreibprüfung"), tr("Rechtschreibprüfung"));
    check(QStringLiteral("ws/text/spell/auto"), tr("Automatische Rechtschreibprüfung durchführen"));
    radios(QStringLiteral("ws/text/spell/visibility"), tr("Sichtbarkeit von Fehlern:"),
           {tr("Fehler in allen Textrahmen anzeigen"), tr("Fehler nur im ausgewählten Textrahmen anzeigen")});
    number(QStringLiteral("ws/text/spell/suggestions"), tr("Anzeigen (Vorschläge für Schreibweise):"), 1, 50, 0);
    check(QStringLiteral("ws/text/spell/addToAutocorrect"), tr("Korrekturen der Blitzkorrektur hinzufügen"));
    check(QStringLiteral("ws/text/spell/showIgnored"), tr("Ignorierte Fehler anzeigen"));
    note(tr("Wörterbuch nach der Sprache unter Text > Blitzkorrektur (Deutsch Schweiz/Deutschland, Englisch, "
            "Französisch). Rechtsklick auf ein rot unterstrichenes Wort zeigt Vorschläge; Text > "
            "Rechtschreibprüfung (Strg+F12) prüft das ganze Dokument."));

    page(base + tr("/Blitzkorrektur"), tr("Blitzkorrektur"));
    check(QStringLiteral("ws/text/autocorrect/capSentence"), tr("Ersten Buchstaben von Sätzen grossschreiben"));
    check(QStringLiteral("ws/text/autocorrect/twoCaps"), tr("Zwei aufeinander folgende Anfangsgrossbuchstaben korrigieren"));
    check(QStringLiteral("ws/text/autocorrect/dayNames"), tr("Tagesnamen grossschreiben"));
    check(QStringLiteral("ws/text/autocorrect/hyperlink"), tr("Automatisch Hyperlink setzen"));
    choice(QStringLiteral("ws/text/autocorrect/language"), tr("Sprache:"),
           {tr("Deutsch (Schweiz)"), tr("Deutsch (Deutschland)"), tr("Englisch"), tr("Französisch")});
    check(QStringLiteral("ws/text/autocorrect/typoQuotes"), tr("Gerade in typografische Anführungszeichen ändern"));
    check(QStringLiteral("ws/text/autocorrect/numbersStraight"), tr("Nach Zahlen gerade Anführungszeichen verwenden"));
    textField(QStringLiteral("ws/text/autocorrect/singleOpen"), tr("Einfache: Öffnen"));
    textField(QStringLiteral("ws/text/autocorrect/singleClose"), tr("Einfache: Schliessen"));
    textField(QStringLiteral("ws/text/autocorrect/doubleOpen"), tr("Doppelte: Öffnen"));
    textField(QStringLiteral("ws/text/autocorrect/doubleClose"), tr("Doppelte: Schliessen"));
    check(QStringLiteral("ws/text/autocorrect/replace"), tr("Text bei der Eingabe ersetzen"));
    note(tr("Ersatztext (Ersetzen → Durch), je Zeile \"alt=neu\":"));
    textField(QStringLiteral("ws/text/autocorrect/replacements"), tr("Ersatztext:"));
    note(tr("Beispiel: \"zb=z. B.;mfg=Mit freundlichen Grüssen\" (Strichpunkt oder neue Zeile trennt die Einträge). "
            "«Automatisch Hyperlink setzen» macht Webadressen (www., https://) und Mailadressen beim Tippen zu Links."));
}

void OptionsDialog::buildTools()
{
    const QString base = tr("Arbeitsbereich/Hilfsmittelpalette");
    const QString hint = tr("Hinsichtlich der Text- und Umrisseigenschaften von Bemassungen werden die Standardwerte des "
                            "Textwerkzeugs für Grafiktext sowie die Standardwerte für Umrisse herangezogen.");
    page(base + tr("/Bemassung"), tr("Bemassung"));
    choice(QStringLiteral("ws/tools/dimension/style"), tr("Stil:"), {tr("Dezimal"), tr("Bruch")});
    choice(QStringLiteral("ws/tools/dimension/precision"), tr("Präzision:"), {QStringLiteral("0"), QStringLiteral("0.0"), QStringLiteral("0.00"), QStringLiteral("0.000")});
    choice(QStringLiteral("ws/tools/dimension/units"), tr("Einheiten:"), DimensionObject::lengthUnits());
    textField(QStringLiteral("ws/tools/dimension/prefix"), tr("Präfix:"));
    textField(QStringLiteral("ws/tools/dimension/suffix"), tr("Suffix:"));
    note(hint);

    page(base + tr("/Formerkennung"), tr("Formerkennung"));
    slider(QStringLiteral("ws/tools/shapeRecognition/delay"), tr("Verzögerung:"), 10, 1000, tr(" Sekunde(n)"));
    note(tr("Gilt für das Smart-Zeichnen (Umschalt+S): so lange nach dem Loslassen kann man weiterzeichnen, bevor die Form erkannt wird."));

    page(base + QLatin1Char('/') + tr("Freihand/Bezier").replace(QLatin1Char('/'), QLatin1Char('|')), tr("Freihand/Bezier"));
    slider(QStringLiteral("ws/tools/freehand/smoothing"), tr("Freihandglättung:"), 0, 100, QString());
    number(QStringLiteral("ws/tools/freehand/corner"), tr("Eckengrenzwert:"), 1, 10, 0, tr(" Pixel"));
    number(QStringLiteral("ws/tools/freehand/straight"), tr("Geradengrenzwert:"), 1, 10, 0, tr(" Pixel"));
    number(QStringLiteral("ws/tools/freehand/autoJoin"), tr("Autom. verbinden:"), 0, 20, 0, tr(" Pixel"));

    page(base + tr("/Hilfsmittel 'Auswahl'"), tr("Hilfsmittel 'Auswahl'"));
    check(QStringLiteral("ws/tools/pick/crosshair"), tr("Fadenkreuz"));
    check(QStringLiteral("ws/tools/pick/treatFilled"), tr("Alle Objekte als gefüllt betrachten"));
    group(tr("Verschieben und ändern"));
    check(QStringLiteral("ws/tools/pick/redrawComplex"), tr("Komplexe Objekte neu zeichnen"));
    number(QStringLiteral("ws/tools/pick/delay"), tr("Verzögerung:"), 0, 10, 1, tr(" Sekunden"));
    endGroup();
    group(tr("Strg- und Umschalttaste"));
    radios(QStringLiteral("ws/tools/pick/modifiers"), QString(),
           {tr("Klassisch: Strg = Beschränkung, Umschalt = von der Mitte aus ändern"),
            tr("Windows-Standard: Strg = Original duplizieren/beibehalten, Umschalt = Beschränkung")});
    endGroup();

    page(base + tr("/Hilfsmittel 'Ellipse'"), tr("Hilfsmittel 'Ellipse'"));
    radios(QStringLiteral("ws/tools/ellipse/kind"), QString(), {tr("Ellipse"), tr("Kreissektor"), tr("Bogen")}, false);
    number(QStringLiteral("ws/tools/ellipse/start"), tr("Startwinkel:"), -360, 360, 1, tr(" Grad"));
    number(QStringLiteral("ws/tools/ellipse/end"), tr("Endwinkel:"), -360, 360, 1, tr(" Grad"));
    radios(QStringLiteral("ws/tools/ellipse/clockwise"), QString(), {tr("Linksläufig"), tr("Rechtsläufig")}, false);

    page(base + tr("/Hilfsmittel 'Radierer'"), tr("Hilfsmittel 'Radierer'"));
    number(QStringLiteral("ws/tools/eraser/width"), tr("Dicke:"), 0.01, 100, 2, QStringLiteral(" mm"));
    check(QStringLiteral("ws/tools/eraser/reduceNodes"), tr("Knoten der resultierenden Objekte automatisch reduzieren"));

    page(base + tr("/Hilfsmittel 'Rechteck'"), tr("Hilfsmittel 'Rechteck'"));
    radios(QStringLiteral("ws/tools/rect/cornerType"), tr("Eckentyp:"), {tr("Abgerundet"), tr("Gewellt"), tr("Abgeschrägt")}, false);
    number(QStringLiteral("ws/tools/rect/radius"), tr("Rechteck-Ecken:"), 0, 1000, 1, QStringLiteral(" mm"));
    check(QStringLiteral("ws/tools/rect/scaleCorners"), tr("Ecken skalieren"));

    page(base + tr("/Hilfsmittel 'Tabelle'"), tr("Hilfsmittel 'Tabelle'"));
    number(QStringLiteral("ws/tools/table/rows"), tr("Zeilen:"), 1, 99, 0);
    number(QStringLiteral("ws/tools/table/cols"), tr("Spalten:"), 1, 99, 0);
    radios(QStringLiteral("ws/tools/table/tabMode"), tr("Beim Bearbeiten einer Tabelle kann man mithilfe der Tabulatortaste:"),
           {tr("Tabulatorzeichen in den Text einfügen"), tr("Zur nächsten Zelle springen")});
    choice(QStringLiteral("ws/tools/table/tabOrder"), tr("Tabulatorreihenfolge:"),
           {tr("Von links nach rechts, von oben nach unten"), tr("Von rechts nach links, von oben nach unten")});

    page(base + tr("/Hilfsmittel 'Verbindung'"), tr("Hilfsmittel 'Verbindung'"));
    check(QStringLiteral("ws/tools/connector/anchors"), tr("Geometrische Ankerpunkte als Ausrichtungspunkte verwenden"));
    number(QStringLiteral("ws/tools/connector/distance"), tr("Abstand der Linien zu Objekten:"), 0, 100, 1, QStringLiteral(" mm"));

    page(base + tr("/Maschenfüllung"), tr("Maschenfüllung"));
    number(QStringLiteral("ws/tools/mesh/cols"), tr("Spaltenanzahl:"), 1, 50, 0);
    number(QStringLiteral("ws/tools/mesh/rows"), tr("Anzahl Reihen:"), 1, 50, 0);

    page(base + tr("/Messer"), tr("Messer"));
    check(QStringLiteral("ws/tools/knife/keepOne"), tr("Als ein Objekt belassen"));
    check(QStringLiteral("ws/tools/knife/autoClose"), tr("Objekt automatisch schliessen"));

    page(base + tr("/Millimeterpapier"), tr("Millimeterpapier"));
    number(QStringLiteral("ws/tools/graph/cols"), tr("Zellenanzahl (Breite):"), 1, 99, 0);
    number(QStringLiteral("ws/tools/graph/rows"), tr("Zellenanzahl (Höhe):"), 1, 99, 0);

    page(base + tr("/Spirale"), tr("Spirale"));
    radios(QStringLiteral("ws/tools/spiral/type"), QString(), {tr("Symmetrisch"), tr("Logarithmisch")});
    number(QStringLiteral("ws/tools/spiral/revolutions"), tr("Anzahl der Umdrehungen:"), 1, 100, 0);
    slider(QStringLiteral("ws/tools/spiral/expansion"), tr("Ausdehnung:"), 1, 100, QString());

    page(base + tr("/Winkelmasse"), tr("Winkelmasse"));
    choice(QStringLiteral("ws/tools/angle/precision"), tr("Präzision:"), {QStringLiteral("0"), QStringLiteral("0.0"), QStringLiteral("0.00"), QStringLiteral("0.000")});
    choice(QStringLiteral("ws/tools/angle/units"), tr("Einheiten:"), {QStringLiteral("°"), tr("Radiant"), tr("Gon")});
    textField(QStringLiteral("ws/tools/angle/prefix"), tr("Präfix:"));
    textField(QStringLiteral("ws/tools/angle/suffix"), tr("Suffix:"));
    note(hint);

    page(base + QLatin1Char('/') + tr("Zoom/Schwenken").replace(QLatin1Char('/'), QLatin1Char('|')), tr("Zoom/Schwenken"));
    radios(QStringLiteral("ws/tools/zoom/rightZoom"), tr("Rechte Maustaste für Zoom:"), {tr("Verkleinern"), tr("Kontextmenü")});
    radios(QStringLiteral("ws/tools/zoom/rightPan"), tr("Rechte Maustaste für das Hilfsmittel 'Schwenken':"),
           {tr("Verkleinern"), tr("Kontextmenü")});
    check(QStringLiteral("ws/tools/zoom/relative"), tr("Zoom relativ zu 1:1"));
    check(QStringLiteral("ws/tools/zoom/wheelCenter"), tr("Beim Zoomen mit dem Mausrad Maus zentrieren"));
    button(tr("Lineale kalibrieren …"), [this] {
        // Ein Lineal am Bildschirm an ein echtes Lineal anpassen
        QDialog d(this);
        d.setObjectName(QStringLiteral("calibrateRulersDialog"));
        d.setWindowTitle(tr("Lineale kalibrieren"));
        auto* l = new QVBoxLayout(&d);
        auto* ruler = new QLabel(&d);
        auto* factor = new ExpressionSpinBox(&d);
        factor->setRange(10, 400);
        factor->setDecimals(1);
        factor->setSuffix(QStringLiteral(" %"));
        factor->setValue(current(QStringLiteral("ws/tools/zoom/calibration")).toDouble() * 100.0);
        auto draw = [=, &d] {
            const double pxPerMm = factor->value() / 100.0 * d.logicalDpiX() / 25.4;
            QPixmap pix(int(110 * pxPerMm) + 20, 46);
            pix.fill(theme::pick(Qt::white, d.palette().color(QPalette::Base)));
            QPainter p(&pix);
            p.setPen(theme::pick(Qt::black, d.palette().color(QPalette::Text)));
            for (int mm = 0; mm <= 100; ++mm) {
                const double x = 10 + mm * pxPerMm;
                p.drawLine(QPointF(x, 0), QPointF(x, mm % 10 == 0 ? 22 : mm % 5 == 0 ? 14 : 8));
                if (mm % 10 == 0)
                    p.drawText(QPointF(x - 6, 38), QString::number(mm / 10));
            }
            p.end();
            ruler->setPixmap(pix);
        };
        l->addWidget(new QLabel(tr("Halten Sie ein Lineal an den Bildschirm und stellen Sie die Grösse so ein, dass "
                                   "die Zentimeter übereinstimmen:"), &d));
        l->addWidget(ruler);
        l->addWidget(factor);
        connect(factor, &QDoubleSpinBox::valueChanged, &d, draw);
        draw();
        auto* box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &d);
        box->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
        connect(box, &QDialogButtonBox::accepted, &d, &QDialog::accept);
        connect(box, &QDialogButtonBox::rejected, &d, &QDialog::reject);
        l->addWidget(box);
        if (d.exec() == QDialog::Accepted)
            setPending(QStringLiteral("ws/tools/zoom/calibration"), factor->value() / 100.0);
    });
}

void OptionsDialog::buildCustomization()
{
    const QString base = tr("Arbeitsbereich/Anpassung");
    page(base + tr("/Befehlsleisten"), tr("Befehlsleisten"));
    check(QStringLiteral("ws/custom/bar/menu"), tr("Menüleiste"));
    check(QStringLiteral("ws/custom/bar/status"), tr("Statusleiste"));
    check(QStringLiteral("ws/custom/bar/standard"), tr("Standard"));
    check(QStringLiteral("ws/custom/bar/property"), tr("Eigenschaftsleiste"));
    check(QStringLiteral("ws/custom/bar/toolbox"), tr("Hilfsmittelpalette"));
    check(QStringLiteral("ws/custom/bar/rulers"), tr("Lineale"));
    group(tr("Grösse"));
    markLaterStart();
    choice(QStringLiteral("ws/custom/buttonSize"), tr("Schaltfläche:"), {tr("1 - Gross"), tr("2 - Mittel"), tr("3 - Klein")});
    number(QStringLiteral("ws/custom/buttonLimit"), tr("Grenze:"), 0, 10, 0);
    choice(QStringLiteral("ws/custom/buttonFormat"), tr("Standardformat für Schaltflächen:"),
           {tr("Standard"), tr("Nur Symbol"), tr("Symbol und Text"), tr("Nur Text")});
    check(QStringLiteral("ws/custom/barTitles"), tr("Titel in verschiebbaren Symbolleisten anzeigen"));
    check(QStringLiteral("ws/custom/lockBars"), tr("Symbolleisten fixieren"));
    choice(QStringLiteral("ws/custom/menuMode"), tr("Menüleistenmodus:"), {tr("Normaler Modus")});
    laterRest();
    endGroup();
    if (auto* bars = m_window ? m_window->findChild<CustomToolbars*>() : nullptr)
        buildCustomBars(bars);

    page(base + tr("/Befehle"), tr("Befehle"));
    // Befehlsliste so hoch wie möglich (zum Ziehen auf die Symbolleisten)
    m_layout->addWidget(buildCommandsPage(), 20);

    page(base + tr("/Farbpalette"), tr("Farbpalette"));
    markLaterStart();
    check(QStringLiteral("ws/custom/palette/autoUpdate"), tr("Dokumentpalette automatisch aktualisieren"));
    number(QStringLiteral("ws/custom/palette/rows"), tr("Höchstzahl der Palettenzeilen im angedockten Zustand:"), 1, 10, 0);
    check(QStringLiteral("ws/custom/palette/wideBorders"), tr("Breite Ränder"));
    check(QStringLiteral("ws/custom/palette/largeSwatches"), tr("Grosse Muster"));
    check(QStringLiteral("ws/custom/palette/noColor"), tr("Farbkästchen für 'Keine Farbe' anzeigen"));
    radios(QStringLiteral("ws/custom/palette/rightClick"), tr("Rechte Maustaste:"), {tr("Kontextmenü"), tr("Umrissfarbe einstellen")});
    laterRest();

    page(base + tr("/Anwendung"), tr("Anwendung"));
    markLaterStart();
    check(QStringLiteral("ws/custom/app/transparent"), tr("Benutzeroberfläche transparent machen"));
    check(QStringLiteral("ws/custom/app/bars"), tr("Befehlsleisten"));
    check(QStringLiteral("ws/custom/app/dockers"), tr("Andockfenster"));
    check(QStringLiteral("ws/custom/app/colorUi"), tr("Benutzeroberfläche mit Farbinformationen"));
    slider(QStringLiteral("ws/custom/app/degree"), tr("Grad der Transparenz:"), 0, 100, QStringLiteral(" %"));
    laterRest();
}

QWidget* OptionsDialog::buildCommandsPage()
{
    // Befehle aus allen Menüs, Tastenkürzel ändern (gespeichert als JSON Pfad -> Kürzel)
    auto* holder = new QWidget(m_pageWidget);
    auto* layout = new QHBoxLayout(holder);
    auto* left = new QVBoxLayout;
    auto* categories = new QComboBox(holder);
    auto* list = new CommandList(holder);
    list->setObjectName(QStringLiteral("commandList"));
    list->setMinimumWidth(240);
    list->setIconSize(QSize(20, 20));
    list->setDragEnabled(true);
    list->setDragDropMode(QAbstractItemView::DragOnly);
    list->setDefaultDropAction(Qt::CopyAction);
    left->addWidget(categories);
    left->addWidget(list);
    layout->addLayout(left);
    auto* tabs = new QTabWidget(holder);
    layout->addWidget(tabs, 1);

    QList<std::pair<QString, QAction*>> actions;
    QStringList groupPrefixes;
    if (m_window) {
        for (QAction* top : perspective::commandMenus(m_window)) { // alle Befehle, auch in «Einfach»
            if (top->menu()) {
                categories->addItem(plain(top->text()));
                collectActions(top->menu(), plain(top->text()), actions);
            }
        }
        // Befehle ausserhalb der Menüleiste (Werkzeuge F6, F7 …, Schubsen mit den Pfeiltasten)
        for (QMenu* group : m_window->findChildren<QMenu*>()) {
            if (!group->property("commandGroup").toBool())
                continue;
            categories->addItem(plain(group->title()));
            collectActions(group, plain(group->title()), actions);
            groupPrefixes << plain(group->title()) + QLatin1Char('/');
        }
    }
    auto shortcuts = std::make_shared<QJsonObject>(
        QJsonDocument::fromJson(current(QStringLiteral("ws/custom/shortcuts")).toString().toUtf8()).object());

    // Allgemein
    auto* general = new QWidget(tabs);
    auto* gl = new QVBoxLayout(general);
    gl->addWidget(new QLabel(tr("Tooltip-Hilfe:"), general));
    auto* tip = new QLabel(general);
    tip->setWordWrap(true);
    tip->setFrameShape(QFrame::StyledPanel);
    gl->addWidget(tip);
    gl->addWidget(new QLabel(tr("Derzeit verfügbar für:"), general));
    auto* where = new QLabel(general);
    where->setFrameShape(QFrame::StyledPanel);
    gl->addWidget(where);
    gl->addStretch(1);
    tabs->addTab(general, tr("Allgemein"));

    // Tastaturbefehle
    auto* keys = new QWidget(tabs);
    auto* kl = new QVBoxLayout(keys);
    kl->addWidget(new QLabel(tr("Neuer Tastaturbefehl:"), keys));
    auto* seqRow = new QHBoxLayout;
    auto* sequence = new QKeySequenceEdit(keys);
    auto* assign = new QPushButton(tr("Zuweisen"), keys);
    seqRow->addWidget(sequence);
    seqRow->addWidget(assign);
    kl->addLayout(seqRow);
    kl->addWidget(new QLabel(tr("Zurzeit zugewiesen zu:"), keys));
    auto* conflict = new QLabel(keys);
    conflict->setFrameShape(QFrame::StyledPanel);
    kl->addWidget(conflict);
    kl->addWidget(new QLabel(tr("Aktuelle Tastaturbefehle:"), keys));
    auto* currentKeys = new QListWidget(keys);
    currentKeys->setMaximumHeight(80);
    kl->addWidget(currentKeys);
    auto* keyButtons = new QHBoxLayout;
    auto* remove = new QPushButton(tr("Löschen"), keys);
    auto* resetAll = new QPushButton(tr("Alle zurücksetzen"), keys);
    keyButtons->addWidget(remove);
    keyButtons->addWidget(resetAll);
    keyButtons->addStretch(1);
    kl->addLayout(keyButtons);
    kl->addStretch(1);
    tabs->addTab(keys, tr("Tastaturbefehle"));

    // Erscheinungsbild
    auto* look = new QWidget(tabs);
    auto* ll = new QVBoxLayout(look);
    ll->addWidget(new QLabel(tr("Titel:"), look));
    auto* title = new QLineEdit(look);
    title->setReadOnly(true);
    ll->addWidget(title);
    auto* image = new QLabel(look);
    image->setMinimumSize(64, 64);
    ll->addWidget(image);
    ll->addStretch(1);
    later(title);
    tabs->addTab(look, tr("Erscheinungsbild"));

    auto shortcutFor = [shortcuts](const QString& path, QAction* a) {
        return shortcuts->contains(path) ? QKeySequence(shortcuts->value(path).toString())
                                         : QKeySequence(a->property("defaultShortcut").toString().isEmpty()
                                                            ? a->shortcut().toString()
                                                            : a->property("defaultShortcut").toString());
    };
    auto store = [this, shortcuts] {
        setPending(QStringLiteral("ws/custom/shortcuts"), QString::fromUtf8(QJsonDocument(*shortcuts).toJson(QJsonDocument::Compact)));
    };
    auto showDetails = [=, this] {
        QListWidgetItem* item = list->currentItem();
        currentKeys->clear();
        if (!item)
            return;
        const int i = item->data(Qt::UserRole).toInt();
        const auto& [path, a] = actions[i];
        tip->setText(a->statusTip().isEmpty() ? a->toolTip() : a->statusTip());
        const bool inGroup = std::any_of(groupPrefixes.cbegin(), groupPrefixes.cend(),
                                         [&path](const QString& prefix) { return path.startsWith(prefix); });
        QStringList places{inGroup ? path : tr("Menüleiste/%1").arg(path)};
        if (auto* bars = m_window ? m_window->findChild<CustomToolbars*>() : nullptr)
            for (const QString& bar : bars->barsContaining(a))
                places << tr("Symbolleiste '%1'").arg(bar);
        where->setText(places.join(QLatin1Char('\n')));
        title->setText(plain(a->text()));
        image->setPixmap(a->icon().pixmap(48));
        const QKeySequence s = shortcutFor(path, a);
        if (!s.isEmpty())
            currentKeys->addItem(s.toString(QKeySequence::NativeText));
    };
    auto fill = [=, this] {
        list->clear();
        const QString category = categories->currentText();
        for (int i = 0; i < actions.size(); ++i) {
            if (!actions[i].first.startsWith(category + QLatin1Char('/')))
                continue;
            auto* item = new QListWidgetItem(actions[i].second->icon(), actions[i].first.mid(category.size() + 1), list);
            item->setData(Qt::UserRole, i);
            item->setData(Qt::UserRole + 1, quintptr(actions[i].second));
            item->setToolTip(tr("Ziehen Sie dieses Element auf eine eigene Symbolleiste, um es hinzuzufügen.\n"
                                "Tastaturbefehl ändern: rechts unter 'Tastaturbefehle'"));
        }
        list->setCurrentRow(0);
    };
    connect(categories, &QComboBox::currentIndexChanged, this, fill);
    connect(list, &QListWidget::currentItemChanged, this, showDetails);
    connect(sequence, &QKeySequenceEdit::keySequenceChanged, this, [=, this](const QKeySequence& s) {
        QString owner;
        for (const auto& [path, a] : actions) {
            if (!s.isEmpty() && shortcutFor(path, a) == s)
                owner = path;
        }
        conflict->setText(owner);
    });
    connect(assign, &QPushButton::clicked, this, [=, this] {
        QListWidgetItem* item = list->currentItem();
        if (!item || sequence->keySequence().isEmpty())
            return;
        // Kürzel ist eindeutig: beim bisherigen Besitzer entfernen
        for (const auto& [path, a] : actions) {
            if (shortcutFor(path, a) == sequence->keySequence())
                shortcuts->insert(path, QString());
        }
        shortcuts->insert(actions[item->data(Qt::UserRole).toInt()].first, sequence->keySequence().toString());
        store();
        sequence->clear();
        showDetails();
    });
    connect(remove, &QPushButton::clicked, this, [=, this] {
        if (QListWidgetItem* item = list->currentItem()) {
            shortcuts->insert(actions[item->data(Qt::UserRole).toInt()].first, QString());
            store();
            showDetails();
        }
    });
    connect(resetAll, &QPushButton::clicked, this, [=, this] {
        *shortcuts = QJsonObject();
        store();
        showDetails();
    });
    fill();
    m_fields.insert(QStringLiteral("ws/custom/shortcuts"), holder);
    return holder;
}

void OptionsDialog::buildCustomBars(CustomToolbars* bars)
{
    group(tr("Symbolleisten"));
    auto* list = new QListWidget(m_pageWidget);
    list->setObjectName(QStringLiteral("customBarList"));
    list->setMaximumHeight(120);
    m_layout->addWidget(list);
    auto refill = [list, bars] {
        const QString current = list->currentItem() ? list->currentItem()->data(Qt::UserRole).toString() : QString();
        const QSignalBlocker block(list);
        list->clear();
        for (CustomToolBar* b : bars->allBars()) {
            auto* item = new QListWidgetItem(b->builtin() ? tr("%1 (eingebaut)").arg(b->windowTitle()) : b->windowTitle(), list);
            item->setData(Qt::UserRole, b->id());
            item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
            item->setCheckState(b->isHidden() ? Qt::Unchecked : Qt::Checked);
            if (b->id() == current)
                list->setCurrentItem(item);
        }
        if (!list->currentItem() && list->count() > 0)
            list->setCurrentRow(list->count() - 1);
    };
    refill();
    connect(bars, &CustomToolbars::changed, list, refill);
    connect(list, &QListWidget::itemChanged, this, [bars](QListWidgetItem* item) {
        if (CustomToolBar* b = bars->bar(item->data(Qt::UserRole).toString()))
            b->setVisible(item->checkState() == Qt::Checked);
    });
    QBoxLayout* r = row();
    auto* add = new QPushButton(tr("Neu …"), m_pageWidget);
    add->setObjectName(QStringLiteral("customBarNew"));
    auto* rename = new QPushButton(tr("Umbenennen …"), m_pageWidget);
    auto* remove = new QPushButton(tr("Löschen"), m_pageWidget);
    auto* reset = new QPushButton(tr("Zurücksetzen"), m_pageWidget);
    reset->setObjectName(QStringLiteral("customBarReset"));
    reset->setToolTip(tr("Stellt bei einer eingebauten Leiste den Auslieferungszustand wieder her"));
    r->addWidget(add);
    r->addWidget(rename);
    r->addWidget(remove);
    r->addWidget(reset);
    r->addStretch(1);
    auto selected = [list, bars]() -> CustomToolBar* {
        return list->currentItem() ? bars->bar(list->currentItem()->data(Qt::UserRole).toString()) : nullptr;
    };
    // Eingebaute Leisten lassen sich nur anpassen und zurücksetzen, nicht umbenennen oder löschen
    auto updateButtons = [selected, rename, remove, reset] {
        const CustomToolBar* b = selected();
        rename->setEnabled(b && !b->builtin());
        remove->setEnabled(b && !b->builtin());
        reset->setEnabled(b && b->builtin() && !b->isDefault());
    };
    connect(list, &QListWidget::currentRowChanged, this, updateButtons);
    connect(bars, &CustomToolbars::changed, this, updateButtons);
    updateButtons();
    connect(reset, &QPushButton::clicked, this, [selected] {
        if (CustomToolBar* b = selected(); b && b->builtin())
            b->resetToDefaults();
    });
    connect(add, &QPushButton::clicked, this, [this, bars, list] {
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("Neue Symbolleiste"), tr("Name der Symbolleiste:"), QLineEdit::Normal,
                                                   tr("Symbolleiste %1").arg(bars->bars().size() + 1), &ok);
        if (ok && !name.trimmed().isEmpty()) {
            bars->create(name.trimmed());
            list->setCurrentRow(list->count() - 1);
        }
    });
    connect(rename, &QPushButton::clicked, this, [this, bars, selected] {
        CustomToolBar* b = selected();
        if (!b)
            return;
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("Symbolleiste umbenennen"), tr("Name der Symbolleiste:"),
                                                   QLineEdit::Normal, b->windowTitle(), &ok);
        if (ok)
            bars->rename(b, name);
    });
    connect(remove, &QPushButton::clicked, this, [this, bars, selected] {
        CustomToolBar* b = selected();
        if (b && QMessageBox::question(this, tr("Symbolleiste löschen"), tr("Symbolleiste '%1' löschen?").arg(b->windowTitle()))
                     == QMessageBox::Yes)
            bars->remove(b);
    });
    note(tr("Befehle unter 'Anpassung > Befehle' auf eine Symbolleiste ziehen, auch auf die Standardleiste. Solange die Optionen offen sind, "
            "lassen sich die Schaltflächen in den Leisten verschieben, in eine andere Leiste ziehen oder zum Entfernen "
            "herausziehen (sonst mit gedrückter Alt-Taste). Die Leisten selbst sind am Griff frei verschiebbar."));
    endGroup();
}

int OptionsDialog::exec()
{
    // Eigene Symbolleisten im Hauptfenster bleiben während der Optionen Ablageziel: deshalb nicht
    // modal, das übrige Hauptfenster ist so lange gesperrt.
    auto* bars = m_window ? m_window->findChild<CustomToolbars*>() : nullptr;
    if (!bars || parentWidget() != m_window || !m_window->isVisible())
        return QDialog::exec();
    QList<QPointer<QWidget>> locked;
    auto lock = [&locked](QWidget* w) {
        if (w && w->isEnabled()) {
            w->setEnabled(false);
            locked << w;
        }
    };
    lock(m_window->centralWidget());
    lock(m_window->menuBar());
    for (QToolBar* bar : m_window->findChildren<QToolBar*>(Qt::FindDirectChildrenOnly))
        if (!qobject_cast<CustomToolBar*>(bar))
            lock(bar);
    for (QDockWidget* dock : m_window->findChildren<QDockWidget*>(Qt::FindDirectChildrenOnly))
        lock(dock);
    bars->setCustomizing(true);
    setWindowModality(Qt::NonModal);
    show();
    raise();
    activateWindow();
    QEventLoop loop;
    connect(this, &QDialog::finished, &loop, &QEventLoop::quit);
    loop.exec(QEventLoop::DialogExec);
    bars->setCustomizing(false);
    for (const QPointer<QWidget>& w : std::as_const(locked))
        if (w)
            w->setEnabled(true);
    return result();
}

// --- Dokument ---------------------------------------------------------------------------------

void OptionsDialog::buildDocument()
{
    const QString doc = tr("Dokument");
    page(doc + tr("/Allgemein"), tr("Allgemein"));
    group(tr("Grundeinstellungen"));
    check(QStringLiteral("doc/general/fillOpenCurves"), tr("Offene Kurven füllen"));
    markLaterStart();
    check(QStringLiteral("doc/general/autoConvertBitmaps"), tr("Automatisch alle Bitmaps für Bitmap-Effekte umwandeln"));
    laterRest();
    choice(QStringLiteral("doc/general/viewMode"), tr("Ansichtsmodus:"),
           {tr("Entwurf"), tr("Erweitert"), tr("Einfacher Umriss"), tr("Umriss"), tr("Normal"), tr("Pixel")});
    endGroup();
    group(tr("Duplikatsabstand"));
    {
        auto* h = number(QStringLiteral("doc/general/duplicateX"), tr("Horizontal:"), -1000, 1000, 2, QStringLiteral(" mm"));
        auto* v = number(QStringLiteral("doc/general/duplicateY"), tr("Vertikal:"), -1000, 1000, 2, QStringLiteral(" mm"));
        // Steht schon auf der Masterseite (wie in der Eigenschaftsleiste ohne Auswahl)
        m_pending.remove(QStringLiteral("doc/general/duplicateX"));
        m_pending.remove(QStringLiteral("doc/general/duplicateY"));
        for (QDoubleSpinBox* s : {h, v})
            disconnect(s, &QDoubleSpinBox::valueChanged, this, nullptr);
        h->setValue(m_editor.duplicateOffset().x());
        v->setValue(m_editor.duplicateOffset().y());
        m_appliers << [this, h, v] { m_editor.setDuplicateOffset(QPointF(h->value(), v->value())); };
    }
    endGroup();
    group(tr("Farben"));
    markLaterStart();
    choice(QStringLiteral("doc/general/colorMode"), tr("Standard-Farbmodus:"), {QStringLiteral("RGB"), QStringLiteral("CMYK")});
    laterRest();
    note(tr("TANGENTA arbeitet in RGB; Farbbilder werden intern mit 16 Bit je Kanal gerechnet."));
    endGroup();

    page(doc + tr("/Seitengrösse"), tr("Seitengrösse"));
    group(tr("Grösse und Ausrichtung"));
    {
        QBoxLayout* r = row();
        r->addWidget(new QLabel(tr("Grösse:"), m_pageWidget));
        auto* sizes = new QComboBox(m_pageWidget);
        sizes->addItem(tr("Benutzerdefiniert"));
        for (const PageSize& p : kPageSizes)
            sizes->addItem(QLatin1String(p.name), p.size);
        r->addWidget(sizes);
        r->addStretch(1);
        QBoxLayout* r2 = row();
        r2->addWidget(new QLabel(tr("Breite:"), m_pageWidget));
        auto* w = new ExpressionSpinBox(m_pageWidget);
        w->setRange(1, 10000);
        w->setDecimals(1);
        w->setSuffix(QStringLiteral(" mm"));
        r2->addWidget(w);
        r2->addWidget(new QLabel(tr("Höhe:"), m_pageWidget));
        auto* h = new ExpressionSpinBox(m_pageWidget);
        h->setRange(1, 10000);
        h->setDecimals(1);
        h->setSuffix(QStringLiteral(" mm"));
        r2->addWidget(h);
        auto* portrait = new QPushButton(tr("Hochformat"), m_pageWidget);
        auto* landscape = new QPushButton(tr("Querformat"), m_pageWidget);
        r2->addWidget(portrait);
        r2->addWidget(landscape);
        r2->addStretch(1);
        auto* currentOnly = new QCheckBox(tr("Grösse nur auf aktuelle Seite anwenden"), m_pageWidget);
        m_layout->addWidget(currentOnly);
        const QSizeF size = m_editor.currentPage().size();
        w->setValue(size.width());
        h->setValue(size.height());
        auto matchPreset = [=, this] {
            const QSignalBlocker block(sizes);
            sizes->setCurrentIndex(0);
            for (int i = 1; i < sizes->count(); ++i) {
                const QSizeF s = sizes->itemData(i).toSizeF();
                if ((std::abs(s.width() - w->value()) < 0.05 && std::abs(s.height() - h->value()) < 0.05)
                    || (std::abs(s.height() - w->value()) < 0.05 && std::abs(s.width() - h->value()) < 0.05))
                    sizes->setCurrentIndex(i);
            }
        };
        matchPreset();
        connect(sizes, &QComboBox::currentIndexChanged, this, [=, this](int i) {
            if (i <= 0)
                return;
            QSizeF s = sizes->itemData(i).toSizeF();
            if (w->value() > h->value())
                s.transpose(); // Querformat beibehalten
            w->setValue(s.width());
            h->setValue(s.height());
        });
        connect(w, &QDoubleSpinBox::valueChanged, this, matchPreset);
        connect(h, &QDoubleSpinBox::valueChanged, this, matchPreset);
        connect(portrait, &QPushButton::clicked, this, [=, this] {
            if (w->value() > h->value()) {
                const double t = w->value();
                w->setValue(h->value());
                h->setValue(t);
            }
        });
        connect(landscape, &QPushButton::clicked, this, [=, this] {
            if (h->value() > w->value()) {
                const double t = w->value();
                w->setValue(h->value());
                h->setValue(t);
            }
        });
        m_fields.insert(QStringLiteral("page/width"), w);
        m_fields.insert(QStringLiteral("page/height"), h);
        m_fields.insert(QStringLiteral("page/currentOnly"), currentOnly);
        m_appliers << [this, w, h, currentOnly] {
            const QSizeF want(w->value(), h->value());
            if (want != m_editor.currentPage().size())
                m_editor.setPageSize(want, !currentOnly->isChecked());
        };
    }
    check(QStringLiteral("doc/page/showBorder"), tr("Seitenrand anzeigen"));
    button(tr("Seitenrahmen hinzufügen"), [this] {
        auto frame = std::make_unique<RectangleObject>(m_editor.currentPage().size());
        m_editor.addObject(std::move(frame), tr("Seitenrahmen hinzufügen"));
    });
    endGroup();
    group(tr("Auflösung"));
    number(QStringLiteral("doc/page/resolution"), tr("Wiedergabeauflösung:"), 72, 2400, 0, QStringLiteral(" DPI"));
    note(tr("Auflösung für Bitmap-Export und Rohbilder ohne eigene Auflösung."));
    endGroup();
    group(tr("Randanschnitt"));
    number(QStringLiteral("doc/page/bleed"), tr("Randanschnitt:"), 0, 100, 1, QStringLiteral(" mm"));
    check(QStringLiteral("doc/page/showBleed"), tr("Randanschnittbereich anzeigen"));
    endGroup();

    page(doc + tr("/Layout"), tr("Layout"));
    {
        // Seiten je Bogen: Spalten x Zeilen je Layout
        static const QList<QSize> kSplit = {QSize(1, 1), QSize(2, 1), QSize(2, 1), QSize(1, 2), QSize(2, 2), QSize(2, 2), QSize(3, 1)};
        QComboBox* type = choice(QStringLiteral("doc/layout/type"), tr("Layout:"),
                                 {tr("Ganze Seite"), tr("Buch"), tr("Heft"), tr("Klappkarte"), tr("Faltkarte horizontal"),
                                  tr("Faltkarte vertikal"), tr("Parallelfalz")});
        auto* info = new QLabel(m_pageWidget);
        auto* preview = new QLabel(m_pageWidget);
        preview->setFixedSize(220, 120);
        preview->setFrameShape(QFrame::StyledPanel);
        preview->setAlignment(Qt::AlignCenter);
        m_layout->addWidget(info);
        m_layout->addWidget(preview);
        const int before = Options::instance().integer(QStringLiteral("doc/layout/type"));
        // Bogengrösse: bei "Ganze Seite" die Seite selbst, sonst gemerkt
        const QSizeF current = m_editor.currentPage().size();
        const QSize oldSplit = kSplit.value(before, QSize(1, 1));
        const QSizeF sheet = before == 0 ? current : QSizeF(current.width() * oldSplit.width(), current.height() * oldSplit.height());
        auto refresh = [=, this] {
            const QSize split = kSplit.value(type->currentIndex(), QSize(1, 1));
            const QSizeF panel(sheet.width() / split.width(), sheet.height() / split.height());
            const int perSheet = split.width() * split.height();
            info->setText(tr("Breite: %1 mm   Höhe: %2 mm\n%3")
                              .arg(panel.width(), 0, 'f', 1)
                              .arg(panel.height(), 0, 'f', 1)
                              .arg(perSheet == 1 ? tr("Eine Seite pro Blatt") : tr("%1 Seiten pro Blatt").arg(perSheet)));
            QPixmap pix(200, 110);
            // Bogen weiss (Papier), drumherum im dunklen Schema die Fensterfarbe
            pix.fill(theme::pick(Qt::white, palette().color(QPalette::Window)));
            QPainter painter(&pix);
            const double s = std::min(180.0 / sheet.width(), 100.0 / sheet.height());
            const QRectF r(100 - sheet.width() * s / 2, 55 - sheet.height() * s / 2, sheet.width() * s, sheet.height() * s);
            if (theme::isDark())
                painter.fillRect(r, Qt::white);
            painter.setPen(QPen(Qt::black, 1));
            painter.drawRect(r);
            painter.setPen(QPen(QColor(0x2b, 0x5c, 0xd6), 1, Qt::DashLine));
            for (int i = 1; i < split.width(); ++i)
                painter.drawLine(QPointF(r.left() + r.width() * i / split.width(), r.top()), QPointF(r.left() + r.width() * i / split.width(), r.bottom()));
            for (int i = 1; i < split.height(); ++i)
                painter.drawLine(QPointF(r.left(), r.top() + r.height() * i / split.height()), QPointF(r.right(), r.top() + r.height() * i / split.height()));
            painter.end();
            preview->setPixmap(pix);
        };
        connect(type, &QComboBox::currentIndexChanged, this, refresh);
        refresh();
        check(QStringLiteral("doc/layout/facing"), tr("Doppelseiten anzeigen"));
        check(QStringLiteral("doc/layout/spreads"), tr("Buch: Objekte über den Bund auf beiden Seiten ausgeben"));
        choice(QStringLiteral("doc/layout/startOn"), tr("Beginnen bei:"), {tr("Linke Seite"), tr("Rechte Seite")});
        m_appliers << [=, this] {
            const int now = type->currentIndex();
            if (now == before)
                return;
            const QSize split = kSplit.value(now, QSize(1, 1));
            m_editor.setPageSize(QSizeF(sheet.width() / split.width(), sheet.height() / split.height()), true);
        };
    }
    note(tr("Wenn 'Doppelseiten' aktiviert ist, wird der Inhalt auf einer Seite zusammengeführt. Ein Teil des Inhalts "
            "kann je nach Ebenenstruktur auf eine weitere Seite gelangen. Ein Klick auf die zweite Seite macht sie zur "
            "aktuellen."));
    group(tr("Mehrseitenansicht"));
    check(QStringLiteral("doc/layout/multiPage"), tr("Alle Seiten gleichzeitig anzeigen"));
    choice(QStringLiteral("doc/layout/multiArrangement"), tr("Anordnung:"), {tr("Raster"), tr("Waagrecht"), tr("Senkrecht", "Anordnung der Seiten")});
    number(QStringLiteral("doc/layout/multiColumns"), tr("Spalten:"), 1, 50, 0, QString());
    number(QStringLiteral("doc/layout/multiSpacing"), tr("Abstand zwischen Seiten:"), 0, 1000, 1, QStringLiteral(" mm"));
    endGroup();

    page(doc + tr("/Etikett"), tr("Etikett"));
    {
        radios(QStringLiteral("doc/label/labels"), QString(), {tr("Normales Papier"), tr("Etiketten")}, false);
        // Baum mit Suche, Vorschau, «Etikett anpassen …» und «Beim Drucken» (LabelWidgets.cpp)
        auto* panel = new LabelOptionsPanel([this](const QString& key) { return current(key); },
                                            [this](const QString& key, const QVariant& value) { setPending(key, value); }, m_pageWidget);
        panel->setObjectName(QStringLiteral("labelPanel"));
        m_layout->addWidget(panel, 1);
        panel->setLabelMode(current(QStringLiteral("doc/label/labels")).toInt() == 1);
        if (auto* mode = m_fields.value(QStringLiteral("doc/label/labels")))
            for (auto* group : mode->findChildren<QButtonGroup*>())
                connect(group, &QButtonGroup::idClicked, panel, [panel](int id) { panel->setLabelMode(id == 1); });
        m_appliers << [=, this] {
            // Etikettenmodus: eine Seite ist ein Etikett
            const LabelStock& stock = panel->stock();
            if (Options::instance().integer(QStringLiteral("doc/label/labels")) == 1 && !stock.label.isEmpty()
                && stock.label != m_editor.currentPage().size())
                m_editor.setPageSize(stock.label, true);
        };
    }

    page(doc + tr("/Hintergrund"), tr("Hintergrund"));
    radios(QStringLiteral("doc/background/type"), QString(), {tr("Kein Hintergrund"), tr("Durchgezogen"), tr("Bitmaps")}, false);
    colorField(QStringLiteral("doc/background/color"), tr("Farbe:"));
    {
        QBoxLayout* r = row();
        r->addWidget(new QLabel(tr("Bitmap:"), m_pageWidget));
        auto* path = new QLineEdit(m_pageWidget);
        path->setReadOnly(true);
        const QString source = current(QStringLiteral("doc/background/bitmap")).toString();
        path->setText(source.startsWith(QLatin1String("pool:")) ? tr("(eingebettet)") : source);
        r->addWidget(path, 1);
        auto* browse = new QPushButton(tr("Durchsuchen …"), m_pageWidget);
        r->addWidget(browse);
        connect(browse, &QPushButton::clicked, this, [this, path] {
            const QString file = QFileDialog::getOpenFileName(this, tr("Hintergrund-Bitmap"), QString(),
                                                              tr("Bilder (*.png *.jpg *.jpeg *.tif *.tiff *.bmp *.webp)"));
            if (file.isEmpty())
                return;
            path->setText(file);
            setPending(QStringLiteral("doc/background/bitmap"), file);
            setPending(QStringLiteral("doc/background/type"), 2);
            if (auto* holder = m_fields.value(QStringLiteral("doc/background/type"))) {
                const QList<QRadioButton*> bs = holder->findChildren<QRadioButton*>();
                if (bs.size() == 3)
                    bs[2]->setChecked(true);
            }
        });
    }
    radios(QStringLiteral("doc/background/linked"), tr("Quelle:"), {tr("Verknüpft"), tr("Eingebettet")});
    check(QStringLiteral("doc/background/customSize"), tr("Angepasste Grösse (sonst Standardgrösse, gekachelt)"));
    QDoubleSpinBox* bgWidth = number(QStringLiteral("doc/background/width"), tr("H:"), 0, 10000, 1, QStringLiteral(" mm"));
    QDoubleSpinBox* bgHeight = number(QStringLiteral("doc/background/height"), tr("V:"), 0, 10000, 1, QStringLiteral(" mm"));
    QCheckBox* bgRatio = check(QStringLiteral("doc/background/keepRatio"), tr("Seitenverhältnis beibehalten"));
    {
        // Seitenverhältnis beibehalten: V folgt H im Verhältnis der gewählten Bilddatei (V dann nur Anzeige)
        auto follow = [this, bgWidth, bgHeight, bgRatio] {
            const QString source = current(QStringLiteral("doc/background/bitmap")).toString();
            const QSize size = source.startsWith(QLatin1String("pool:")) ? imagepool::size(source.mid(5))
                               : source.isEmpty()                         ? QSize()
                                                                           : QImageReader(source).size();
            const bool linked = bgRatio->isChecked() && size.width() > 0 && size.height() > 0;
            if (linked && bgWidth->value() > 0)
                bgHeight->setValue(bgWidth->value() * size.height() / double(size.width()));
            bgHeight->setEnabled(!linked);
        };
        connect(bgWidth, &QDoubleSpinBox::valueChanged, this, follow);
        connect(bgRatio, &QCheckBox::toggled, this, follow);
        follow();
    }
    check(QStringLiteral("doc/background/printExport"), tr("Hintergrund drucken und exportieren"));
    m_appliers.prepend([this] {
        // Eingebettet: Datei in den Bildpool (wird mit dem Dokument gespeichert)
        const QString source = m_pending.value(QStringLiteral("doc/background/bitmap")).toString();
        if (source.isEmpty() || source.startsWith(QLatin1String("pool:")))
            return;
        if (current(QStringLiteral("doc/background/linked")).toInt() == 1) {
            QFile file(source);
            if (file.open(QIODevice::ReadOnly)) {
                const QString key = imagepool::add(file.readAll());
                if (!key.isEmpty())
                    Options::instance().set(QStringLiteral("doc/background/bitmap"), QStringLiteral("pool:") + key);
            }
        }
    });

    buildGuidePages();

    page(doc + tr("/Gitter"), tr("Gitter"));
    group(tr("Dokumentgitter"));
    choice(QStringLiteral("doc/grid/mode"), tr("Angabe:"), {tr("Gitterlinien pro Millimeter"), tr("Abstand in Millimetern")});
    number(QStringLiteral("doc/grid/h"), tr("Horizontal:"), 0.001, 1000, 3);
    number(QStringLiteral("doc/grid/v"), tr("Vertikal:"), 0.001, 1000, 3);
    check(QStringLiteral("doc/grid/snap"), tr("An Gitter ausrichten"));
    check(QStringLiteral("doc/grid/show"), tr("Gitter anzeigen"));
    radios(QStringLiteral("doc/grid/dots"), QString(), {tr("Als Linien"), tr("Als Punkte")}, false);
    endGroup();
    group(tr("Grundlinienraster"));
    number(QStringLiteral("doc/grid/baseline/top"), tr("Oberste Linie (von oben):"), 0, 10000, 2, QStringLiteral(" mm"));
    number(QStringLiteral("doc/grid/baseline/step"), tr("Linienabstand:"), 0.5, 1000, 2, QStringLiteral(" mm"));
    number(QStringLiteral("doc/grid/baseline/bottom"), tr("Unterste Linie (von unten):"), 0, 10000, 2, QStringLiteral(" mm"));
    colorField(QStringLiteral("doc/grid/baseline/color"), tr("Farbe:"));
    check(QStringLiteral("doc/grid/baseline/snap"), tr("An Gitter ausrichten"));
    check(QStringLiteral("doc/grid/baseline/show"), tr("Gitter anzeigen"));
    check(QStringLiteral("doc/grid/baseline/text"), tr("Mengentext am Gitter ausrichten"));
    {
        const int moved = BaselineGrid::parseMoved(current(QStringLiteral("doc/grid/baseline/moved")).toString()).size();
        QWidget* reset = button(tr("Verschobene Linien zurücksetzen (%1)").arg(moved), nullptr);
        reset->setEnabled(moved > 0);
        connect(static_cast<QPushButton*>(reset), &QPushButton::clicked, this, [this, reset] {
            setPending(QStringLiteral("doc/grid/baseline/moved"), QString());
            static_cast<QPushButton*>(reset)->setText(tr("Verschobene Linien zurücksetzen (%1)").arg(0));
            reset->setEnabled(false);
        });
    }
    note(tr("Mit dem Auswahlwerkzeug an den Griffen neben der Seite ziehen: erste oder letzte Linie dehnt "
            "das Raster, jede andere Linie verschiebt nur sich selbst. Strg verschiebt nur die gezogene Linie, "
            "Umschalt das ganze Raster. Doppelklick auf den Griff setzt eine verschobene Linie zurück."));
    endGroup();
    group(tr("Pixelgitter"));
    slider(QStringLiteral("doc/grid/pixel/opacity"), tr("Deckkraft:"), 0, 100, QString());
    colorField(QStringLiteral("doc/grid/pixel/color"), tr("Farbe:"));
    check(QStringLiteral("doc/grid/pixel/show"), tr("Gitter anzeigen (auf mind. 800 % vergrössern)"));
    check(QStringLiteral("doc/grid/pixel/snap"), tr("An Pixel ausrichten"));
    endGroup();

    page(doc + tr("/Lineale"), tr("Lineale"));
    group(tr("Schrittweise verschieben"));
    {
        auto* nudge = number(QStringLiteral("doc/rulers/nudge"), tr("Schrittweite:"), 0.001, 1000, 3, QStringLiteral(" mm"));
        m_pending.remove(QStringLiteral("doc/rulers/nudge"));
        disconnect(nudge, &QDoubleSpinBox::valueChanged, this, nullptr);
        nudge->setValue(m_editor.nudge());
        m_appliers << [this, nudge] { m_editor.setNudge(nudge->value()); };
    }
    number(QStringLiteral("doc/rulers/super"), tr("Grössere Schrittweite (Umschalt): ×"), 1, 100, 0);
    number(QStringLiteral("doc/rulers/micro"), tr("Kleinere Schrittweite (Strg): ÷"), 1, 100, 0);
    markLaterStart();
    check(QStringLiteral("doc/rulers/sameUnits"), tr("Gleiche Einheiten für Duplikatentfernung, Schrittweite und Lineale"));
    laterRest();
    endGroup();
    group(tr("Einheiten"));
    choice(QStringLiteral("doc/rulers/units"), tr("Horizontal:"), Options::unitNames());
    choice(QStringLiteral("doc/rulers/unitsV"), tr("Vertikal:"), Options::unitNames());
    check(QStringLiteral("doc/rulers/sameHV"), tr("Gleiche Einheiten für horizontales und vertikales Lineal"));
    endGroup();
    group(tr("Ursprung"));
    number(QStringLiteral("doc/rulers/originX"), tr("Horizontal:"), -10000, 10000, 3, QStringLiteral(" mm"));
    number(QStringLiteral("doc/rulers/originY"), tr("Vertikal:"), -10000, 10000, 3, QStringLiteral(" mm"));
    note(tr("Tipp: Aus der Ecke zwischen den Linealen auf die Zeichenfläche ziehen setzt den Ursprung dort."));
    endGroup();
    group(tr("Unterteilungen"));
    number(QStringLiteral("doc/rulers/ticks"), tr("Unterteilungen pro Einheit:"), 1, 100, 0);
    check(QStringLiteral("doc/rulers/moreTicks"), tr("Weitere Unterteilungen anzeigen"));
    endGroup();
    check(QStringLiteral("ws/custom/bar/rulers"), tr("Lineale anzeigen"));
    group(tr("Zeichnungsmassstab (Skalierung bearbeiten)"));
    number(QStringLiteral("doc/rulers/scale"), tr("1 mm auf der Seite entspricht (mm):"), 0.0001, 1000000, 4);
    note(tr("Beispiel 1:100 – 1 mm auf der Seite sind 100 mm in Wirklichkeit; die Lineale und die Statusleiste zeigen "
            "dann die wirklichen Masse."));
    endGroup();

    page(doc + tr("/Speichern"), tr("Speichern"));
    markLaterStart();
    check(QStringLiteral("doc/save/cmx"), tr("Präsentationsaustausch speichern (CMX)"));
    laterRest();
    note(tr("Dateioptimierung:"));
    markLaterStart();
    check(QStringLiteral("doc/save/bitmapCompression"), tr("Bitmap-Komprimierung verwenden"));
    check(QStringLiteral("doc/save/graphicCompression"), tr("Grafikobjekt-Komprimierung verwenden"));
    radios(QStringLiteral("doc/save/patterns"), tr("Füllmuster:"),
           {tr("Füllmuster mit Datei speichern"), tr("Füllmuster beim Öffnen der Datei neu aufbauen")});
    radios(QStringLiteral("doc/save/blends"), tr("Überblendungen und Extrusionen:"),
           {tr("Mit der Datei speichern"), tr("Beim Öffnen der Datei neu aufbauen")});
    laterRest();
    note(tr("TANGENTA-Dateien (.vek) sind ZIP-Archive; Bilder werden darin unverändert abgelegt."));

    page(doc + tr("/HTML exportieren"), tr("HTML exportieren"));
    markLaterStart();
    number(QStringLiteral("doc/html/tolerance"), tr("Positionstoleranz:"), 0, 100, 0);
    number(QStringLiteral("doc/html/whitespace"), tr("Weisser Leerraum im Bild:"), 0, 1000, 0);
    number(QStringLiteral("doc/html/whitespacePos"), tr("Weissen Leerraum positionieren:"), 0, 100, 0);
    check(QStringLiteral("doc/html/client"), tr("Imagemap: Client"));
    check(QStringLiteral("doc/html/server"), tr("Imagemap: Server"));
    radios(QStringLiteral("doc/html/serverType"), QString(), {QStringLiteral("NCSA"), QStringLiteral("CERN")}, false);
    laterRest();
}

void OptionsDialog::buildGuidePages()
{
    const QString base = tr("Dokument/Hilfslinien");
    page(base, tr("Hilfslinien"));
    check(QStringLiteral("doc/guides/show"), tr("Hilfslinien anzeigen"));
    check(QStringLiteral("doc/guides/snap"), tr("An Hilfslinien ausrichten"));
    colorField(QStringLiteral("doc/guides/color"), tr("Standardfarbe für Hilfslinien:"));
    colorField(QStringLiteral("doc/guides/presetColor"), tr("Standardfarbe für voreingestellte Hilfslinien:"));

    // Waagrechte, senkrechte und schräge Hilfslinien als Listen der Arbeitskopie
    enum class Kind { Horizontal, Vertical, Slanted };
    auto listPage = [this](Kind kind, const QString& path, const QString& title) {
        page(path, title);
        auto* holder = new QWidget(m_pageWidget);
        auto* l = new QHBoxLayout(holder);
        auto* left = new QVBoxLayout;
        auto* x = new ExpressionSpinBox(holder);
        x->setRange(-100000, 100000);
        x->setDecimals(3);
        x->setSuffix(QStringLiteral(" mm"));
        auto* y = new ExpressionSpinBox(holder);
        y->setRange(-100000, 100000);
        y->setDecimals(3);
        y->setSuffix(QStringLiteral(" mm"));
        auto* angle = new ExpressionSpinBox(holder);
        angle->setRange(-360, 360);
        angle->setDecimals(3);
        angle->setSuffix(tr(" Grad"));
        auto* onPage = new QCheckBox(tr("Nur auf dieser Seite"), holder);
        if (kind == Kind::Slanted) {
            auto* f = new QHBoxLayout;
            f->addWidget(new QLabel(QStringLiteral("X:"), holder));
            f->addWidget(x);
            f->addWidget(new QLabel(QStringLiteral("Y:"), holder));
            f->addWidget(y);
            f->addWidget(new QLabel(tr("Winkel:"), holder));
            f->addWidget(angle);
            left->addLayout(f);
        } else {
            left->addWidget(kind == Kind::Horizontal ? y : x);
            x->setVisible(kind == Kind::Vertical);
            y->setVisible(kind == Kind::Horizontal);
            angle->hide();
        }
        left->addWidget(onPage);
        auto* list = new QListWidget(holder);
        left->addWidget(list);
        l->addLayout(left, 1);
        auto* buttons = new QVBoxLayout;
        auto* add = new QPushButton(tr("Hinzufügen"), holder);
        auto* move = new QPushButton(tr("Verschieben"), holder);
        auto* del = new QPushButton(tr("Löschen"), holder);
        auto* clear = new QPushButton(tr("Alle löschen"), holder);
        for (QPushButton* b : {add, move, del, clear})
            buttons->addWidget(b);
        buttons->addStretch(1);
        l->addLayout(buttons);
        m_layout->addWidget(holder);

        auto matches = [kind](const Guide& g) {
            return kind == Kind::Horizontal ? g.isHorizontal() : kind == Kind::Vertical ? g.isVertical() : !g.isHorizontal() && !g.isVertical();
        };
        auto refresh = [=, this] {
            const int row = list->currentRow();
            list->clear();
            for (int i = 0; i < m_guides.size(); ++i) {
                const auto& [g, local] = m_guides[i];
                if (!matches(g))
                    continue;
                QString text = kind == Kind::Horizontal ? QString::number(g.anchor.y(), 'f', 3)
                               : kind == Kind::Vertical ? QString::number(g.anchor.x(), 'f', 3)
                                                        : QStringLiteral("(%1, %2) %3°").arg(g.anchor.x(), 0, 'f', 2).arg(g.anchor.y(), 0, 'f', 2).arg(g.angle, 0, 'f', 2);
                if (local)
                    text += tr("  (nur diese Seite)");
                auto* item = new QListWidgetItem(text, list);
                item->setData(Qt::UserRole, i);
            }
            list->setCurrentRow(std::min(row, list->count() - 1));
        };
        m_guideRefreshers << refresh;
        auto made = [=, this] {
            if (kind == Kind::Horizontal)
                return Guide::horizontal(y->value(), 0.0);
            if (kind == Kind::Vertical)
                return Guide::vertical(x->value(), 0.0);
            return Guide{QPointF(x->value(), y->value()), angle->value()};
        };
        auto changed = [this] {
            m_guidesChanged = true;
            for (const auto& r : std::as_const(m_guideRefreshers))
                r();
        };
        connect(list, &QListWidget::currentItemChanged, this, [=, this](QListWidgetItem* item) {
            if (!item)
                return;
            const auto& [g, local] = m_guides[item->data(Qt::UserRole).toInt()];
            x->setValue(g.anchor.x());
            y->setValue(g.anchor.y());
            angle->setValue(g.angle);
            onPage->setChecked(local);
        });
        connect(add, &QPushButton::clicked, this, [=, this] {
            m_guides << std::pair{made(), onPage->isChecked()};
            changed();
        });
        connect(move, &QPushButton::clicked, this, [=, this] {
            if (QListWidgetItem* item = list->currentItem()) {
                m_guides[item->data(Qt::UserRole).toInt()] = std::pair{made(), onPage->isChecked()};
                changed();
            }
        });
        connect(del, &QPushButton::clicked, this, [=, this] {
            if (QListWidgetItem* item = list->currentItem()) {
                m_guides.removeAt(item->data(Qt::UserRole).toInt());
                changed();
            }
        });
        connect(clear, &QPushButton::clicked, this, [=, this] {
            m_guides.removeIf([&](const std::pair<Guide, bool>& e) { return matches(e.first); });
            changed();
        });
        refresh();
        if (kind != Kind::Slanted) {
            check(QStringLiteral("doc/guides/show"), tr("Hilfslinien anzeigen"));
            check(QStringLiteral("doc/guides/snap"), tr("An Hilfslinien ausrichten"));
        }
        m_fields.insert(QStringLiteral("guides/") + title, holder);
    };
    listPage(Kind::Horizontal, base + tr("/Horizontal"), tr("Horizontal"));
    listPage(Kind::Vertical, base + tr("/Vertikal"), tr("Vertikal"));
    listPage(Kind::Slanted, base + tr("/Hilfslinien"), tr("Hilfslinien"));

    page(base + tr("/Voreinstellungen"), tr("Voreinstellungen"));
    radios(QStringLiteral("doc/guides/presetMode"), QString(), {tr("Standard-Voreinstellungen"), tr("Benutzerdefinierte Voreinstellungen")}, false);
    checkList(QStringLiteral("doc/guides/presets"),
              {{QStringLiteral("cm"), tr("Ein-Zentimeter-Ränder")}, {QStringLiteral("bleed"), tr("Randanschnittbereich")},
               {QStringLiteral("page"), tr("Seitenränder")}, {QStringLiteral("printable"), tr("Druckbarer Bereich")},
               {QStringLiteral("columns"), tr("Dreispaltiges Rundschreiben")}, {QStringLiteral("grid"), tr("Grundgitter")},
               {QStringLiteral("origin"), tr("Ausgangspunkt für Gitter (obere linke Ecke)")}});
    group(tr("Benutzerdefiniert"));
    number(QStringLiteral("doc/guides/custom/margin"), tr("Ränder:"), 0, 1000, 2, QStringLiteral(" mm"));
    number(QStringLiteral("doc/guides/custom/columns"), tr("Spalten:"), 1, 50, 0);
    number(QStringLiteral("doc/guides/custom/gutter"), tr("Spaltenabstand:"), 0, 1000, 2, QStringLiteral(" mm"));
    number(QStringLiteral("doc/guides/custom/gridH"), tr("Raster waagrecht (mit 'Grundgitter'):"), 0, 1000, 2, QStringLiteral(" mm"));
    number(QStringLiteral("doc/guides/custom/gridV"), tr("Raster senkrecht:"), 0, 1000, 2, QStringLiteral(" mm"));
    endGroup();
    button(tr("Voreinstellung zuweisen"), [this] {
        // Hilfslinien mit den gewählten (noch nicht übernommenen) Werten in die Arbeitskopie; erst OK übernimmt sie,
        // Abbrechen verwirft Werte und Hilfslinien (Farbe: voreingestellt)
        for (const Guide& g : Options::instance().presetGuides(m_editor.currentPage().size(), m_pending))
            m_guides << std::pair{g, false};
        m_guidesChanged = true;
        for (const auto& r : std::as_const(m_guideRefreshers))
            r();
    });

    m_appliers << [this] {
        if (!m_guidesChanged)
            return;
        QList<Guide> global;
        QList<Guide> local;
        for (const auto& [g, onPage] : std::as_const(m_guides))
            (onPage ? local : global) << g;
        m_editor.replaceGuides(global, local);
    };
}

// --- Global -----------------------------------------------------------------------------------

void OptionsDialog::buildGlobal()
{
    const QString base = tr("Global");
    page(base + tr("/Drucken"), tr("Drucken"));
    choice(QStringLiteral("global/print/style"), tr("Standarddruckstil:"),
           QStringList{printdlg::standardStyleName()} + printdlg::styleNames());
    check(QStringLiteral("global/print/currentOnly"), tr("Standardmässig nur aktuelle Seite drucken"));
    choice(QStringLiteral("global/print/orientation"), tr("Papierausrichtung beim Drucken:"),
           {tr("Nach der Seite anpassen"), tr("Immer Hochformat"), tr("Immer Querformat")});
    note(tr("Etiketten (Dokument > Etikett) und Layouts wie 'Buch' werden beim Drucken auf die Bögen verteilt."));

    page(base + tr("/Drucken/Treiberkompatibilität"), tr("Treiberkompatibilität"));
    markLaterStart();
    check(QStringLiteral("global/print/textAsGraphics"), tr("Gesamten Text als Grafik"));
    check(QStringLiteral("global/print/softwareClip"), tr("Software-Schneidung für Füllungen verwenden"));
    check(QStringLiteral("global/print/bitmapChunks"), tr("Bitmaps in 64-KB-Stücken ausgeben"));
    check(QStringLiteral("global/print/beziers"), tr("Bézier-Kurven und Strecken an Treiber senden"));
    check(QStringLiteral("global/print/bands"), tr("Streifen an Treiber senden"));
    laterRest();
    check(QStringLiteral("global/print/pageSize"), tr("Drucker kann Dokumentseitengrössen anpassen"));
    note(tr("Ohne diese Option wird der Bogen mittig auf das Papier des Druckers gesetzt und wenn nötig "
            "verkleinert. Text wird immer als Kurven gedruckt; die übrigen Schalter betreffen alte "
            "Windows-Druckertreiber und haben in TANGENTA keine Wirkung."));

    page(base + tr("/Bitmap Effects"), tr("Bitmap Effects"));
    radios(QStringLiteral("global/bitmapfx/preview"), tr("Vorschaumethode beim Öffnen:"),
           {tr("Vollbild"), tr("Vorher/Nachher"), tr("Nur Ergebnis"), tr("Zuletzt benutzt")});
    check(QStringLiteral("global/bitmapfx/lastValues"), tr("In den Eingabefeldern zuletzt verwendete Werte anzeigen"));
    note(tr("Gilt für Effekte > Anpassen und Korrektur. 'Vollbild' zeigt wie 'Nur Ergebnis' die ganze "
            "Vorschau; in jedem Dialog lässt sich die Vorschau unter dem Bild umschalten."));

    page(base + tr("/Vorlagen"), tr("Vorlagen"));
    group(tr("Vorlagen für alle Benutzer (global)"));
    {
        QBoxLayout* folderRow = textField(QStringLiteral("global/templates/global"), tr("Ordner:"));
        widenFolderField(folderRow, m_fields.value(QStringLiteral("global/templates/global")));
    }
    if (templates::globalFolderLocked()) {
        if (QWidget* field = m_fields.value(QStringLiteral("global/templates/global")))
            field->setEnabled(false);
#ifdef Q_OS_WIN
        note(tr("Von der IT vorgegeben (Gruppenrichtlinie): %1").arg(QDir::toNativeSeparators(templates::globalFolder())));
#else
        note(tr("Von der IT vorgegeben: %1").arg(QDir::toNativeSeparators(templates::globalFolder())));
#endif
    }
    button(tr("Durchsuchen …"), [this] {
        if (templates::globalFolderLocked())
            return;
        const QString dir = QFileDialog::getExistingDirectory(this, tr("Globaler Vorlagenordner"));
        if (!dir.isEmpty())
            if (auto* edit = qobject_cast<QLineEdit*>(m_fields.value(QStringLiteral("global/templates/global"))))
                edit->setText(dir);
    });
#if defined(Q_OS_WIN)
    note(tr("Leer = %1. Hier installiert das Setup die mitgelieferten Vorlagen; die IT kann eigene dazulegen oder den "
            "Ordner (z. B. ein Netzlaufwerk) unter HKLM\\Software\\TANGENTA (GlobalTemplateFolder) vorgeben; mit "
            "GlobalTemplateFolderHasPriority = 1 hat ihre Vorgabe Vorrang vor der Wahl hier.")
             .arg(QDir::toNativeSeparators(templates::defaultGlobalFolder())));
#elif defined(Q_OS_MACOS)
    note(tr("Leer = %1. Hier installiert das Installationsprogramm die mitgelieferten Vorlagen; die IT kann eigene "
            "dazulegen oder den Ordner mit einem Profil für ch.tangenta.Tangenta (GlobalTemplateFolder) vorgeben.")
             .arg(templates::defaultGlobalFolder()));
#else
    note(tr("Leer = %1. Hier legt das Paket tangenta-templates die mitgelieferten Vorlagen ab; die IT kann eigene "
            "dazulegen oder den Ordner in /etc/tangenta/tangenta.ini ([Templates] GlobalTemplateFolder=…) vorgeben.")
             .arg(templates::defaultGlobalFolder()));
#endif
    endGroup();
    group(tr("Eigene Vorlagen (lokal)"));
    {
        QBoxLayout* folderRow = textField(QStringLiteral("global/templates/local"), tr("Ordner:"));
        widenFolderField(folderRow, m_fields.value(QStringLiteral("global/templates/local")));
    }
    button(tr("Durchsuchen …"), [this] {
        const QString dir = QFileDialog::getExistingDirectory(this, tr("Eigener Vorlagenordner"));
        if (!dir.isEmpty())
            if (auto* edit = qobject_cast<QLineEdit*>(m_fields.value(QStringLiteral("global/templates/local"))))
                edit->setText(dir);
    });
    note(tr("Leer = %1. Datei › Als Vorlage speichern legt hier ab; Unterordner erscheinen im Vorlagen-Dialog als Kategorien.")
             .arg(QDir::toNativeSeparators(templates::defaultLocalFolder())));
    endGroup();
    // Globaler CI-Ordner (ROKA 07.12.2026): Kunden-CIs für alle, von der IT vorgegeben wie der Vorlagenordner
    group(tr("CI-Pakete für alle Benutzer (global)"));
    {
        QBoxLayout* folderRow = textField(QStringLiteral("global/ci/folder"), tr("Ordner:"));
        widenFolderField(folderRow, m_fields.value(QStringLiteral("global/ci/folder")));
    }
    if (cisupport::globalFolderLocked()) {
        if (QWidget* field = m_fields.value(QStringLiteral("global/ci/folder")))
            field->setEnabled(false);
        note(tr("Von der IT vorgegeben: %1").arg(QDir::toNativeSeparators(cisupport::globalFolder())));
    }
    button(tr("Durchsuchen …"), [this] {
        if (cisupport::globalFolderLocked())
            return;
        const QString dir = QFileDialog::getExistingDirectory(this, tr("Globaler CI-Ordner"));
        if (!dir.isEmpty())
            if (auto* edit = qobject_cast<QLineEdit*>(m_fields.value(QStringLiteral("global/ci/folder"))))
                edit->setText(dir);
    });
#if defined(Q_OS_WIN)
    note(tr("Leer = %1. Hier sucht TANGENTA die CI-Pakete (.vci) der Kunden; die IT kann den Ordner unter HKLM\\Software\\TANGENTA "
            "(GlobalCiFolder, mit GlobalCiFolderHasPriority = 1 verbindlich) vorgeben, dazu TrustedCiKeys und RequireSignedCi.")
             .arg(QDir::toNativeSeparators(cisupport::defaultGlobalFolder())));
#elif defined(Q_OS_MACOS)
    note(tr("Leer = %1. Hier sucht TANGENTA die CI-Pakete (.vci) der Kunden; die IT kann den Ordner mit einem Profil für "
            "ch.tangenta.Tangenta (GlobalCiFolder, TrustedCiKeys, RequireSignedCi) vorgeben.")
             .arg(cisupport::defaultGlobalFolder()));
#else
    note(tr("Leer = %1. Hier sucht TANGENTA die CI-Pakete (.vci) der Kunden; die IT kann den Ordner in /etc/tangenta/tangenta.ini "
            "([Ci] GlobalCiFolder=…, TrustedCiKeys=…, RequireSignedCi=1) vorgeben.")
             .arg(cisupport::defaultGlobalFolder()));
#endif
    endGroup();

    buildMyAddress();
    buildQrBill();

    page(base + tr("/Filter"), tr("Filter"));
    note(tr("Importieren kann TANGENTA alle Bildformate von Qt (PNG, JPEG, TIFF 16 Bit, WebP, GIF, BMP, …) und "
            "Kamera-Rohdaten (NEF, CR2, CR3, ARW, DNG, RAF, ORF, …)."));
    markLaterStart();
    button(tr("Zurücksetzen"), {});
    laterRest();

    page(base + tr("/Filter/Verknüpfen"), tr("Verknüpfen"));
#ifndef Q_OS_WIN
    markLaterStart();
#endif
    checkList(QStringLiteral("global/filters/associate"),
              {{QStringLiteral("vek"), tr("VEK (TANGENTA)")}, {QStringLiteral("svg"), tr("SVG (Scalable Vector Graphics)")},
               {QStringLiteral("nef"), tr("NEF (Nikon-Rohdaten)")}, {QStringLiteral("png"), tr("PNG")}});
#ifndef Q_OS_WIN
    laterRest();
#ifdef Q_OS_MACOS
    note(tr("Unter macOS ordnet das Programmpaket die Dateitypen zu; andere Programme wählt der Finder unter Informationen > Öffnen mit."));
#else
    note(tr("Unter Linux ordnet die Desktop-Datei (tangenta.desktop) die Dateitypen zu."));
#endif
#else
    note(tr("VEK-Dateien öffnen sich danach per Doppelklick in TANGENTA. Die übrigen Typen erscheinen im "
            "Explorer unter 'Öffnen mit', ohne das bisherige Standardprogramm zu ersetzen."));
#endif

    page(base + tr("/Farbe"), tr("Farbe"));
    markLaterStart();
    choice(QStringLiteral("global/color/spotPalette"), tr("Standard-Schmuckfarbenpalette:"), {tr("Keine (nur RGB)")});
    choice(QStringLiteral("global/color/pantone"), tr("PANTONE-Farben:"), {tr("Keine")});
    check(QStringLiteral("global/color/paletteDialog"), tr("Dialogfeld 'Farbpalette auswählen' anzeigen"));
    laterRest();

    // Bildersuche (Datei > Bildersuche): Schlüssel bleiben lokal beim Benutzer
    page(base + tr("/Bildersuche"), tr("Bildersuche"));
    note(tr("Wikimedia Commons, Openverse und Icons8 (kleine PNG) funktionieren ohne Schlüssel. Für die übrigen "
            "Archive hier je einen API-Schlüssel eintragen; leere Felder = Archiv wird nicht gefragt. Die Schlüssel "
            "bleiben lokal in den Einstellungen dieses Benutzers."));
    auto* tester = new ImageSearch(this);
    for (const imagesearch::Source& s : imagesearch::sources()) {
        if (s.key == QLatin1String("commons") || s.key == QLatin1String("openverse") || s.key == QLatin1String("flaticon"))
            continue;
        const QString key = imagesearch::optionKey(s.key);
        QBoxLayout* r = textField(key, s.key == QLatin1String("magnific") ? tr("Magnific / Flaticon:") : s.name + QLatin1Char(':'));
        auto* edit = qobject_cast<QLineEdit*>(field(key));
        if (!edit)
            continue;
        edit->setEchoMode(QLineEdit::Password); // auch beim Tippen verdeckt (Bildschirmaufnahmen)
        edit->setMaximumWidth(320);
        edit->setToolTip(s.hint);
        // Test: kleiner echter Abruf mit dem Schlüssel im Feld (auch ungespeichert), Ergebnis darunter
        auto* test = new QPushButton(tr("Test"), m_pageWidget);
        test->setObjectName(QStringLiteral("test-") + s.key);
        test->setToolTip(tr("Schlüssel mit einer kleinen Probesuche prüfen (lädt nichts herunter)"));
        r->insertWidget(2, test);
        auto* result = new QLabel(m_pageWidget);
        result->setObjectName(QStringLiteral("result-") + s.key);
        result->setWordWrap(true);
        result->setTextInteractionFlags(Qt::TextSelectableByMouse);
        result->setContentsMargins(176, 0, 0, 4);
        result->hide();
        m_layout->addWidget(result);
        const QString sourceKey = s.key;
        connect(test, &QPushButton::clicked, this, [tester, sourceKey, edit, test, result] {
            // Ein gesperrter Knopf gibt den Fokus ans nächste Feld weiter (das Schlüsselfeld darunter)
            if (test->hasFocus())
                edit->setFocus();
            test->setEnabled(false);
            result->setStyleSheet(QString());
            result->setText(tr("Prüfe …"));
            result->show();
            QPointer<QLabel> label(result);
            QPointer<QPushButton> button(test);
            tester->testKey(sourceKey, edit->text(), [label, button](bool ok, const QString& message) {
                if (button)
                    button->setEnabled(true);
                if (!label)
                    return;
                label->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(ok ? theme::Ui::Success : theme::Ui::Error)));
                label->setText((ok ? QStringLiteral("✔ ") : QStringLiteral("✘ ")) + message);
            });
        });
        connect(edit, &QLineEdit::textChanged, result, &QLabel::hide);
    }
    note(tr("Flaticon gehört zu Magnific (früher Freepik) und nimmt denselben Schlüssel. Magnific rechnet die "
            "Schnittstelle getrennt vom Abonnement ab. Getty, iStock und Adobe Stock liefern nur Vorschauen mit "
            "Wasserzeichen."));

    // KI (Ansicht > Andockfenster > KI): Zugänge zu den Anbietern, lokal je Benutzer
    page(base + tr("/KI"), tr("KI"));
    note(tr("Zugänge zu KI-Anbietern. Am günstigsten ist „Claude (Abo über Claude Code)“: es nutzt das installierte "
            "Claude Code mit dem eigenen Claude-Abo, ohne API-Kosten. Die übrigen Zugänge rechnen nach Verbrauch ab. "
            "Der mit ★ markierte Zugang ist die Vorgabe im KI-Fenster. Schlüssel bleiben lokal bei diesem Benutzer."));
    {
        auto state = std::make_shared<QList<ai::Account>>(ai::accountsFromJson(
            QJsonDocument::fromJson(current(QStringLiteral("global/ai/accounts")).toString().toUtf8()).array()));
        auto chosen = std::make_shared<QString>(current(QStringLiteral("global/ai/account")).toString());
        auto* list = new QListWidget(m_pageWidget);
        list->setObjectName(QStringLiteral("ai-accounts"));
        list->setMinimumHeight(140);
        m_layout->addWidget(list);
        auto* result = new QLabel(m_pageWidget);
        result->setObjectName(QStringLiteral("ai-result"));
        result->setWordWrap(true);
        result->setTextInteractionFlags(Qt::TextSelectableByMouse);
        result->hide();
        auto refill = [this, state, chosen, list] {
            const int row = list->currentRow();
            list->clear();
            if (!state->isEmpty() && std::none_of(state->begin(), state->end(), [&](const ai::Account& a) { return a.id == *chosen; }))
                *chosen = state->first().id;
            for (const ai::Account& a : std::as_const(*state)) {
                const ai::Kind* k = ai::kind(a.kind);
                const QString model = a.model.isEmpty() && k ? k->defaultModel : a.model;
                const QString kindName = k ? k->name : a.kind;
                const QString name = a.label.trimmed().isEmpty() ? kindName : a.label.trimmed() + QStringLiteral("  —  ") + kindName;
                auto* item = new QListWidgetItem((a.id == *chosen ? QStringLiteral("★ ") : QStringLiteral("    ")) + name +
                                                     (model.isEmpty() ? QString() : QStringLiteral(" · ") + model),
                                                 list);
                item->setData(Qt::UserRole, a.id);
            }
            list->setCurrentRow(std::clamp(row, 0, int(list->count()) - 1));
            setPending(QStringLiteral("global/ai/accounts"), QString::fromUtf8(QJsonDocument(ai::toJson(*state)).toJson(QJsonDocument::Compact)));
            setPending(QStringLiteral("global/ai/account"), *chosen);
        };
        refill();
        auto* buttons = new QHBoxLayout;
        auto add = [&](const QString& text, const QString& name) {
            auto* b = new QPushButton(text, m_pageWidget);
            b->setObjectName(name);
            buttons->addWidget(b);
            return b;
        };
        QPushButton* create = add(tr("Neu …"), QStringLiteral("ai-new"));
        QPushButton* edit = add(tr("Bearbeiten …"), QStringLiteral("ai-edit"));
        QPushButton* remove = add(tr("Entfernen"), QStringLiteral("ai-remove"));
        QPushButton* standard = add(tr("Als Vorgabe"), QStringLiteral("ai-default"));
        QPushButton* test = add(tr("Test"), QStringLiteral("ai-test"));
        QPushButton* login = add(tr("Anmelden"), QStringLiteral("ai-login"));
        buttons->addStretch(1);
        m_layout->addLayout(buttons);
        m_layout->addWidget(result);
        auto selected = [state, list]() -> ai::Account* {
            const QString id = list->currentItem() ? list->currentItem()->data(Qt::UserRole).toString() : QString();
            for (ai::Account& a : *state)
                if (a.id == id)
                    return &a;
            return nullptr;
        };
        auto updateButtons = [=] {
            const ai::Account* a = selected();
            edit->setEnabled(a);
            remove->setEnabled(a);
            standard->setEnabled(a);
            test->setEnabled(a);
            login->setEnabled(a && a->kind == QLatin1String("claude_code"));
        };
        connect(list, &QListWidget::currentRowChanged, this, [=] {
            updateButtons();
            result->hide();
        });
        updateButtons();
        connect(create, &QPushButton::clicked, this, [=, this] {
            ai::Account a;
            a.id = ai::newAccountId();
            a.kind = state->isEmpty() || std::none_of(state->begin(), state->end(), [](const ai::Account& x) { return x.kind == QLatin1String("claude_code"); })
                         ? QStringLiteral("claude_code")
                         : QStringLiteral("claude");
            if (!editAiAccount(a))
                return;
            state->append(a);
            if (state->size() == 1)
                *chosen = a.id;
            refill();
            list->setCurrentRow(int(list->count()) - 1);
        });
        connect(edit, &QPushButton::clicked, this, [=, this] {
            if (ai::Account* a = selected()) {
                ai::Account copy = *a;
                if (editAiAccount(copy)) {
                    *a = copy;
                    refill();
                }
            }
        });
        connect(list, &QListWidget::itemDoubleClicked, edit, &QPushButton::click);
        connect(remove, &QPushButton::clicked, this, [=] {
            if (const ai::Account* a = selected()) {
                const QString id = a->id;
                state->erase(std::remove_if(state->begin(), state->end(), [&](const ai::Account& x) { return x.id == id; }), state->end());
                refill();
                updateButtons();
            }
        });
        connect(standard, &QPushButton::clicked, this, [=] {
            if (const ai::Account* a = selected()) {
                *chosen = a->id;
                refill();
            }
        });
        connect(test, &QPushButton::clicked, this, [=, this] {
            const ai::Account* a = selected();
            if (!a)
                return;
            const ai::Account account = *a;
            test->setEnabled(false);
            result->setStyleSheet(QString());
            result->setText(tr("Prüfe …"));
            result->show();
            QPointer<QLabel> label(result);
            QPointer<QPushButton> button(test);
            auto show = [label, button](bool ok, const QString& message) {
                if (button)
                    button->setEnabled(true);
                if (!label)
                    return;
                label->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(ok ? theme::Ui::Success : theme::Ui::Error)));
                label->setText((ok ? QStringLiteral("✔ ") : QStringLiteral("✘ ")) + message);
            };
            if (account.kind == QLatin1String("claude_code")) {
                ClaudeCode::status(this, [this, account, show](bool found, bool loggedIn, const QString& info) {
                    if (!found || !loggedIn)
                        return show(false, info);
                    auto* runner = new ClaudeCode(this);
                    const ai::Kind* k = ai::kind(account.kind);
                    runner->test(account.model.isEmpty() ? k->defaultModel : account.model, [runner, info, show](bool ok, const QString& message) {
                        show(ok, ok ? info + QLatin1Char('\n') + message : message);
                        runner->deleteLater();
                    });
                });
                return;
            }
            ai::Provider* provider = ai::Provider::create(account, this);
            provider->test([provider, show](bool ok, const QString& message) {
                show(ok, message);
                provider->deleteLater();
            });
        });
        connect(login, &QPushButton::clicked, this, [=] {
            result->show();
            if (!ClaudeCode::login()) {
                result->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Error)));
                result->setText(tr("✘ Claude Code ist nicht installiert oder nicht gefunden. Installation: claude.com/claude-code; "
                                   "der Pfad lässt sich unten angeben."));
                return;
            }
            result->setStyleSheet(QString());
            result->setText(tr("Die Anmeldung läuft in einem eigenen Fenster und im Browser. Danach hier „Test“ wählen."));
        });
    }
    check(QStringLiteral("global/ai/mayWrite"), tr("KI darf das Dokument ändern (Vorgabe im KI-Fenster)"));
    textField(QStringLiteral("global/ai/claudePath"), tr("Pfad zu Claude Code:"));
    if (auto* path = qobject_cast<QLineEdit*>(field(QStringLiteral("global/ai/claudePath")))) {
        path->setMinimumWidth(420);
        path->setPlaceholderText(ClaudeCode::executable().isEmpty() ? tr("nicht gefunden") : ClaudeCode::executable());
        path->setToolTip(tr("Leer = automatisch suchen (PATH, npm, ~/.local/bin)"));
    }

    // Lokale KI-Modelle (ONNX Runtime): auf welcher Grafikkarte sie rechnen (AiDevice.h)
    {
        const QList<aidevice::Adapter> cards = matting::adapters();
        QBoxLayout* r = row();
        auto* label = new QLabel(tr("Grafikkarte für KI-Modelle:"), m_pageWidget);
        label->setMinimumWidth(170);
        r->addWidget(label);
        auto* combo = new QComboBox(m_pageWidget);
        combo->setObjectName(QStringLiteral("ai-gpu"));
        combo->addItem(tr("Automatisch"), QString::fromLatin1(aidevice::kAuto));
        for (const aidevice::Adapter& card : cards) {
            QStringList ways;
            for (aidevice::Provider p : card.providers)
                ways << aidevice::providerName(p);
            combo->addItem(QStringLiteral("%1 · %2").arg(card.label(), ways.join(QStringLiteral(", "))), card.key());
        }
        combo->addItem(tr("Aus (nur Prozessor)"), QString::fromLatin1(aidevice::kCpu));
        combo->setCurrentIndex(std::max(0, combo->findData(current(QStringLiteral("global/ai/gpu")).toString())));
        connect(combo, &QComboBox::currentIndexChanged, this,
                [this, combo] { setPending(QStringLiteral("global/ai/gpu"), combo->currentData().toString()); });
        r->addWidget(combo);
        r->addStretch(1);
        m_fields.insert(QStringLiteral("global/ai/gpu"), combo);
        m_laterMark << label << combo;
        note(tr("Gilt für die KI-Modelle, die auf diesem Rechner rechnen: Bild freistellen, Zeichnen und Stiltransfer "
                "der künstlerischen Striche, Auflösung mit KI erhöhen. Auf der Grafikkarte rechnen sie um ein Vielfaches "
                "schneller. Automatisch nimmt die Grafikkarte mit dem meisten Speicher. Modelle, für die ihr Speicher nicht "
                "reicht oder an denen sie scheitert, rechnen auf dem Prozessor; TANGENTA merkt sich das und meldet es "
                "einmal in der Statusleiste. Eine neue Wahl hier versucht es wieder."));
        if (cards.isEmpty()) {
            QString text = tr("Keine geeignete Grafikkarte gefunden: die Modelle rechnen auf dem Prozessor.");
            const QStringList notes = matting::deviceNotes();
            if (!notes.isEmpty())
                text += QLatin1Char('\n') + notes.join(QLatin1Char('\n'));
            note(text);
        }
    }

    // Websuche der KI
    // MCP: TANGENTA für externe Programme (Claude Code, Claude Desktop, Agenten) steuerbar machen
    page(base + tr("/MCP"), tr("MCP"));
    note(tr("Über das Model Context Protocol (MCP) können Programme wie Claude Code TANGENTA steuern: Dokument "
            "ansehen, zeichnen, Bilder einsetzen, exportieren. Die Schnittstelle hört nur auf diesem Rechner "
            "(127.0.0.1) und verlangt den Schlüssel. Für eine einzelne Sitzung geht auch der Startparameter --mcp."));
    check(QStringLiteral("global/mcp/enabled"), tr("MCP-Schnittstelle für externe Programme"))->setObjectName(QStringLiteral("mcp-enabled"));
    number(QStringLiteral("global/mcp/port"), tr("Port:"), 1024, 65535, 0, QString());
    check(QStringLiteral("global/mcp/write"), tr("Programme dürfen das Dokument ändern (sonst nur lesen)"));
    {
        if (current(QStringLiteral("global/mcp/token")).toString().isEmpty())
            setPending(QStringLiteral("global/mcp/token"), ExternalMcp::newToken());
        QBoxLayout* r = row();
        auto* label = new QLabel(tr("Schlüssel:"), m_pageWidget);
        label->setMinimumWidth(170);
        r->addWidget(label);
        auto* token = new QLineEdit(current(QStringLiteral("global/mcp/token")).toString(), m_pageWidget);
        token->setObjectName(QStringLiteral("mcp-token"));
        token->setReadOnly(true);
        token->setEchoMode(QLineEdit::Password);
        r->addWidget(token, 1);
        auto* renew = new QPushButton(tr("Neu erzeugen"), m_pageWidget);
        r->addWidget(renew);
        connect(renew, &QPushButton::clicked, this, [this, token] {
            const QString t = ExternalMcp::newToken();
            token->setText(t);
            setPending(QStringLiteral("global/mcp/token"), t);
        });
        QBoxLayout* buttons = row();
        auto* copy = new QPushButton(tr("Befehl für Claude Code kopieren"), m_pageWidget);
        copy->setObjectName(QStringLiteral("mcp-copy"));
        auto* skill = new QPushButton(tr("Claude-Skill installieren"), m_pageWidget);
        skill->setObjectName(QStringLiteral("mcp-skill"));
        buttons->addWidget(copy);
        buttons->addWidget(skill);
        buttons->addStretch(1);
        auto* status = new QLabel(m_pageWidget);
        status->setWordWrap(true);
        status->setTextInteractionFlags(Qt::TextSelectableByMouse);
        m_layout->addWidget(status);
        connect(copy, &QPushButton::clicked, this, [this, token, status] {
            const int port = current(QStringLiteral("global/mcp/port")).toInt();
            QGuiApplication::clipboard()->setText(
                ExternalMcp::claudeCommand(QStringLiteral("http://127.0.0.1:%1/mcp").arg(port), token->text()));
            status->setText(tr("Befehl kopiert. Im Terminal einfügen und ausführen; danach kennt Claude Code die Werkzeuge "
                               "mcp__tangenta__…"));
        });
        connect(skill, &QPushButton::clicked, this, [status] {
            QString path, error;
            status->setText(ExternalMcp::installSkill(&path, &error) ? tr("Claude-Skill installiert: %1").arg(QDir::toNativeSeparators(path))
                                                                     : error);
        });
        note(tr("Adresse und Schlüssel der laufenden Schnittstelle stehen in %1.").arg(QDir::toNativeSeparators(ExternalMcp::discoveryFile())));
    }

    // 3D: Rechenweg des Raytracers
    page(base + tr("/3D"), tr("3D"));
    note(tr("3D-Objekte rechnet ein Raytracer. Am schnellsten ist die Grafikkarte: CUDA bei NVIDIA, sonst Vulkan, "
            "Direct3D, Metal oder OpenGL. Die CPU geht immer und rechnet genau dasselbe Bild, nur langsamer. "
            "Automatisch nimmt den schnellsten Weg, der auf diesem Rechner läuft."));
    choice(QStringLiteral("global/3d/backend"), tr("Rechenweg:"),
           {tr("Automatisch"), QStringLiteral("CUDA"), QStringLiteral("Vulkan"), QStringLiteral("Direct3D 11"), QStringLiteral("OpenGL"),
            QStringLiteral("Metal"), tr("CPU")});
    {
        QBoxLayout* r = row();
        auto* check = new QPushButton(tr("Grafikkarten prüfen"), m_pageWidget);
        check->setObjectName(QStringLiteral("d3-check-backends"));
        r->addWidget(check);
        r->addStretch(1);
        auto* found = new QLabel(m_pageWidget);
        found->setObjectName(QStringLiteral("d3-backends"));
        found->setWordWrap(true);
        found->setTextInteractionFlags(Qt::TextSelectableByMouse);
        m_layout->addWidget(found);
        connect(check, &QPushButton::clicked, this, [found] {
            QGuiApplication::setOverrideCursor(Qt::WaitCursor);
            const QStringList list = Render3DQueue::instance().describeBackends();
            QGuiApplication::restoreOverrideCursor();
            found->setText(list.join(QLatin1Char('\n')));
        });
    }

    page(base + tr("/Websuche"), tr("Websuche"));
    note(tr("Womit die KI im Web sucht. SearXNG ist eine freie Metasuchmaschine auf einem eigenen Server (in dessen "
            "settings.yml muss unter search > formats „json“ stehen). Brave Search ist ein Dienst mit eigenem "
            "Schlüssel (api-dashboard.search.brave.com, kostenloses Kontingent)."));
    radios(QStringLiteral("global/web/provider"), tr("Suchdienst:"), {tr("SearXNG (eigener Server)"), tr("Brave Search API")}, false);
    textField(QStringLiteral("global/web/searxng"), tr("SearXNG-Adresse:"));
    if (auto* e = qobject_cast<QLineEdit*>(field(QStringLiteral("global/web/searxng"))))
        e->setMinimumWidth(320);
    textField(QStringLiteral("global/web/searxngKey"), tr("SearXNG-Schlüssel (falls verlangt):"));
    textField(QStringLiteral("global/web/braveKey"), tr("Brave-Schlüssel:"));
    for (const char* k : {"global/web/searxngKey", "global/web/braveKey"})
        if (auto* e = qobject_cast<QLineEdit*>(field(QLatin1String(k)))) {
            e->setEchoMode(QLineEdit::Password);
            e->setMaximumWidth(320);
        }
    {
        auto* searcher = new WebSearch(this);
        auto* result = new QLabel(m_pageWidget);
        result->setObjectName(QStringLiteral("web-result"));
        result->setWordWrap(true);
        result->hide();
        QWidget* testButton = button(tr("Test"), {});
        testButton->setObjectName(QStringLiteral("web-test"));
        m_layout->addWidget(result);
        connect(static_cast<QPushButton*>(testButton), &QPushButton::clicked, this, [this, searcher, result, testButton] {
            testButton->setEnabled(false);
            result->setStyleSheet(QString());
            result->setText(tr("Prüfe …"));
            result->show();
            QPointer<QLabel> label(result);
            QPointer<QWidget> button(testButton);
            searcher->test(current(QStringLiteral("global/web/provider")).toInt(), current(QStringLiteral("global/web/searxng")).toString(),
                           current(current(QStringLiteral("global/web/provider")).toInt() == 1 ? QStringLiteral("global/web/braveKey")
                                                                                              : QStringLiteral("global/web/searxngKey")).toString(),
                           [label, button](bool ok, const QString& message) {
                               if (button)
                                   button->setEnabled(true);
                               if (!label)
                                   return;
                               label->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(ok ? theme::Ui::Success : theme::Ui::Error)));
                               label->setText((ok ? QStringLiteral("✔ ") : QStringLiteral("✘ ")) + message);
                           });
        });
    }
}

QString OptionsDialog::myAddressPagePath()
{
    return tr("Global") + tr("/Meine Adresse");
}

void OptionsDialog::buildMyAddress()
{
    // Absenderadresse für die Absenderetiketten in «Einfach» (Startseite › Etiketten › Absender)
    page(myAddressPagePath(), tr("Meine Adresse"));
    note(tr("Ihre Absenderadresse steht auf den Absenderetiketten (Startseite › Etiketten › Absender). Ohne Angaben hier gilt der "
            "Zahlungsempfänger der QR-Rechnung."));
    group(tr("Absender"));
    auto makeEdit = [this](const char* field, const char* key, const QString& placeholder) {
        auto* edit = new QLineEdit(current(QLatin1String(key)).toString(), m_pageWidget);
        edit->setObjectName(QStringLiteral("myaddress-option-") + QLatin1String(field));
        edit->setPlaceholderText(placeholder);
        edit->setClearButtonEnabled(true);
        const QString k = QLatin1String(key);
        connect(edit, &QLineEdit::textChanged, this, [this, k](const QString& t) { setPending(k, t.trimmed()); });
        m_fields.insert(k, edit);
        return edit;
    };
    auto line = [this](const QString& label, std::initializer_list<std::pair<QLineEdit*, int>> parts) {
        QBoxLayout* r = row();
        auto* l = new QLabel(label, m_pageWidget);
        l->setMinimumWidth(170);
        r->addWidget(l);
        for (const auto& [edit, stretch] : parts) {
            r->addWidget(edit, stretch);
            l->setBuddy(l->buddy() ? l->buddy() : edit);
        }
        r->addStretch(0);
    };
    line(tr("Name oder Firma:"), {{makeEdit("name", "global/me/name", tr("Name oder Firma")), 1}});
    line(tr("Strasse und Nummer:"), {{makeEdit("street", "global/me/street", tr("Strasse und Nummer")), 1}});
    QLineEdit* zip = makeEdit("postalCode", "global/me/postalCode", tr("PLZ"));
    zip->setMaximumWidth(80);
    line(tr("PLZ und Ort:"), {{zip, 1}, {makeEdit("town", "global/me/town", tr("Ort")), 4}});
    endGroup();
}

QString OptionsDialog::qrBillPagePath()
{
    return tr("Global") + tr("/QR-Rechnung");
}

void OptionsDialog::buildQrBill()
{
    // Zahlungsempfänger der Schweizer QR-Rechnung: QR-Rechnungen mit «Zahlungsempfänger aus den Optionen» zeigen und
    // drucken diese Angaben (auch die aus Vorlagen); Währung und Sprache gelten für neu eingefügte QR-Rechnungen
    page(qrBillPagePath(), tr("QR-Rechnung"));
    note(tr("Angaben für den Zahlteil der Schweizer QR-Rechnung (Bearbeiten › Schweizer QR-Rechnung …). QR-Rechnungen mit "
            "«Zahlungsempfänger aus den Optionen» – neu eingefügte und die aus Vorlagen wie «Rechnung und Offerte (mit QR-Zahlteil)» – "
            "zeigen und drucken Konto und Adresse von hier. Die Angaben bleiben lokal bei diesem Benutzer; gespeicherte "
            "Dokumente enthalten eine Kopie."));
    group(tr("Zahlungsempfänger"));
    auto edits = std::make_shared<QHash<QString, QLineEdit*>>();
    auto makeEdit = [this, edits](const char* field, const char* key, const QString& placeholder) {
        auto* edit = new QLineEdit(current(QLatin1String(key)).toString(), m_pageWidget);
        edit->setObjectName(QStringLiteral("qrbill-option-") + QLatin1String(field));
        edit->setPlaceholderText(placeholder);
        edit->setClearButtonEnabled(true);
        const QString k = QLatin1String(key);
        connect(edit, &QLineEdit::textChanged, this, [this, k](const QString& t) { setPending(k, t.trimmed()); });
        m_fields.insert(k, edit);
        edits->insert(QLatin1String(field), edit);
        return edit;
    };
    auto line = [this](const QString& label, std::initializer_list<std::pair<QLineEdit*, int>> parts) {
        QBoxLayout* r = row();
        auto* l = new QLabel(label, m_pageWidget);
        l->setMinimumWidth(170);
        r->addWidget(l);
        for (const auto& [edit, stretch] : parts) {
            r->addWidget(edit, stretch);
            l->setBuddy(l->buddy() ? l->buddy() : edit);
        }
        r->addStretch(0);
    };
    QLineEdit* account = makeEdit("account", "global/qrbill/account", tr("CH.. .... .... .... .... . (IBAN oder QR-IBAN)"));
    account->setMinimumWidth(280);
    line(tr("Konto (IBAN oder QR-IBAN):"), {{account, 1}});
    QLineEdit* name = makeEdit("creditorName", "global/qrbill/name", tr("Inhaber des Kontos (Firma oder Name)"));
    line(tr("Name:"), {{name, 1}});
    QLineEdit* street = makeEdit("creditorStreet", "global/qrbill/street", tr("Strasse oder Postfach"));
    QLineEdit* building = makeEdit("creditorBuilding", "global/qrbill/building", tr("Nr."));
    building->setMaximumWidth(80);
    line(tr("Strasse und Hausnummer:"), {{street, 4}, {building, 1}});
    QLineEdit* postal = makeEdit("creditorPostalCode", "global/qrbill/postalCode", tr("PLZ"));
    postal->setMaximumWidth(80);
    QLineEdit* town = makeEdit("creditorTown", "global/qrbill/town", tr("Ort"));
    line(tr("PLZ und Ort:"), {{postal, 1}, {town, 4}});
    QLineEdit* country = makeEdit("creditorCountry", "global/qrbill/country", tr("CH"));
    country->setMaximumWidth(80);
    country->setToolTip(tr("Land als zweistelliger Code nach ISO 3166 (CH, LI, DE …)"));
    line(tr("Land:"), {{country, 1}});
    auto* status = new QLabel(m_pageWidget);
    status->setObjectName(QStringLiteral("qrbill-options-status"));
    status->setWordWrap(true);
    status->setTextInteractionFlags(Qt::TextSelectableByMouse);
    status->setContentsMargins(176, 4, 0, 0);
    m_layout->addWidget(status);
    auto* qrIban = new QLabel(m_pageWidget);
    qrIban->setObjectName(QStringLiteral("qrbill-options-qriban"));
    qrIban->setWordWrap(true);
    qrIban->setContentsMargins(176, 0, 0, 0);
    m_layout->addWidget(qrIban);
    endGroup();

    // Sofortige Prüfung mit den Regeln der Implementation Guidelines: Feld rot umrandet, Gründe darunter
    auto check = [edits, status, qrIban] {
        qrbill::Creditor c;
        auto text = [&](const char* field) { return edits->value(QLatin1String(field))->text().trimmed(); };
        c.account = text("account");
        c.address = {text("creditorName"), text("creditorStreet"), text("creditorBuilding"), text("creditorPostalCode"), text("creditorTown"),
                     text("creditorCountry").isEmpty() ? QStringLiteral("CH") : text("creditorCountry")};
        const QList<qrbill::Problem> problems = c.isEmpty() ? QList<qrbill::Problem>() : qrbill::validateCreditor(c);
        for (auto it = edits->cbegin(); it != edits->cend(); ++it) {
            QStringList messages;
            for (const qrbill::Problem& p : problems)
                if (p.field == it.key())
                    messages << p.message;
            it.value()->setStyleSheet(messages.isEmpty() ? QString()
                                                         : QStringLiteral("QLineEdit { border: 1px solid %1; }").arg(theme::hex(theme::Ui::Error)));
            it.value()->setToolTip(messages.join(QLatin1Char('\n')));
        }
        if (c.isEmpty()) {
            status->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Warning)));
            status->setText(tr("Noch keine Angaben: QR-Rechnungen mit «Zahlungsempfänger aus den Optionen» zeigen "
                               "«Zahlungsempfänger fehlt» statt des QR-Codes."));
        } else if (problems.isEmpty()) {
            status->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Success)));
            status->setText(tr("✔ Vollständig und gültig: QR-Rechnungen mit «Zahlungsempfänger aus den Optionen» verwenden "
                               "diese Angaben."));
        } else {
            QStringList lines;
            for (const qrbill::Problem& p : problems)
                lines << QStringLiteral("✘ ") + p.message;
            status->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Error)));
            status->setText(lines.join(QLatin1Char('\n')));
        }
        const QString iban = qrbill::compact(c.account);
        const bool isQr = qrbill::isValidIban(iban) && qrbill::isQrIban(iban);
        qrIban->setVisible(isQr);
        qrIban->setStyleSheet(QStringLiteral("color: %1;").arg(theme::isDark() ? theme::hex(theme::Ui::Note) : QStringLiteral("#444")));
        qrIban->setText(tr("Hinweis: Das ist eine QR-IBAN (Institut 30000–31999). Rechnungen damit brauchen eine QR-Referenz "
                           "(27 Ziffern mit Prüfziffer) und die Währung CHF; neue QR-Rechnungen stellen die Referenzart darauf ein."));
    };
    for (QLineEdit* edit : std::as_const(*edits))
        connect(edit, &QLineEdit::textChanged, this, check);
    // Gültige IBAN in Viererblöcken, wie im Zahlteil
    connect(account, &QLineEdit::editingFinished, this, [account] {
        const QString iban = qrbill::compact(account->text());
        if (qrbill::isValidIban(iban) && account->text() != qrbill::ibanDisplay(iban))
            account->setText(qrbill::ibanDisplay(iban));
    });
    check();

    group(tr("Vorgaben für neue QR-Rechnungen"));
    choice(QStringLiteral("global/qrbill/currency"), tr("Währung:"), {QStringLiteral("CHF"), QStringLiteral("EUR")});
    choice(QStringLiteral("global/qrbill/language"), tr("Sprache des Zahlteils:"),
           {tr("Sprache der Seite"), tr("Deutsch"), tr("Französisch"), tr("Italienisch"), tr("Englisch"), tr("Rätoromanisch")});
    note(tr("Neu eingefügte QR-Rechnungen übernehmen Währung und Sprache von hier und haben «Zahlungsempfänger aus den "
            "Optionen» eingeschaltet, sobald Konto oder Adresse eingetragen sind. Bestehende QR-Rechnungen behalten ihre "
            "Währung und Sprache."));
    endGroup();
}

bool OptionsDialog::editAiAccount(ai::Account& account)
{
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("aiAccountDialog"));
    dialog.setWindowTitle(tr("KI-Zugang"));
    auto* form = new QFormLayout(&dialog);
    auto* kind = new QComboBox(&dialog);
    kind->setObjectName(QStringLiteral("kind"));
    for (const ai::Kind& k : ai::kinds())
        kind->addItem(k.name, k.key);
    kind->setCurrentIndex(std::max(0, kind->findData(account.kind)));
    form->addRow(tr("Art:"), kind);
    auto* hint = new QLabel(&dialog);
    hint->setObjectName(QStringLiteral("hint"));
    hint->setWordWrap(true);
    hint->setStyleSheet(QStringLiteral("color: %1;").arg(theme::isDark() ? theme::hex(theme::Ui::Hint) : QStringLiteral("#555")));
    hint->setMinimumWidth(420);
    form->addRow(hint);
    auto* label = new QLineEdit(account.label, &dialog);
    label->setObjectName(QStringLiteral("label"));
    // Beispiel passend zur Art (Video 55: «Claude privat» stand auch bei OpenAI)
    auto placeholder = [kind, label] {
        const QString provider = kind->currentText().section(QLatin1Char(' '), 0, 0);
        label->setPlaceholderText(tr("frei, z.B. „%1 privat“").arg(provider.isEmpty() ? QStringLiteral("Claude") : provider));
    };
    placeholder();
    connect(kind, &QComboBox::currentIndexChanged, &dialog, placeholder);
    form->addRow(tr("Bezeichnung:"), label);
    auto* key = new QLineEdit(account.key, &dialog);
    key->setObjectName(QStringLiteral("key"));
    key->setEchoMode(QLineEdit::Password); // auch beim Tippen und Einfügen verdeckt
    form->addRow(tr("API-Schlüssel:"), key);
    auto* url = new QLineEdit(account.baseUrl, &dialog);
    url->setObjectName(QStringLiteral("url"));
    form->addRow(tr("Adresse:"), url);
    auto* modelRow = new QHBoxLayout;
    auto* model = new QComboBox(&dialog);
    model->setObjectName(QStringLiteral("model"));
    model->setEditable(true);
    model->setMinimumWidth(260);
    auto* load = new QPushButton(tr("Modelle laden"), &dialog);
    modelRow->addWidget(model, 1);
    modelRow->addWidget(load);
    form->addRow(tr("Modell:"), modelRow);
    auto* status = new QLabel(&dialog);
    status->setWordWrap(true);
    form->addRow(status);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    auto fillModels = [model](const QStringList& ids, const QString& keep) {
        model->clear();
        model->addItems(ids);
        model->setCurrentText(keep);
    };
    // Hinweis und sichtbare Zeilen ändern sich mit der Art: Fensterhöhe neu bestimmen, sonst wird der
    // umbrochene Hinweis abgeschnitten und überlappt die nächste Zeile
    auto fit = [&dialog, form] {
        form->invalidate();
        form->activate();
        dialog.resize(dialog.width(), std::max(form->totalHeightForWidth(dialog.width()), form->totalMinimumSize().height()));
    };
    auto updateKind = [&, kind, key, url, hint, fillModels, fit](bool first) {
        const ai::Kind* k = ai::kind(kind->currentData().toString());
        hint->setText(k->hint);
        key->setEnabled(k->key != QLatin1String("claude_code"));
        form->setRowVisible(key, k->key != QLatin1String("claude_code"));
        form->setRowVisible(url, k->key != QLatin1String("claude_code"));
        url->setPlaceholderText(k->needsUrl ? tr("z.B. %1").arg(k->baseUrl.isEmpty() ? QStringLiteral("http://server:4000/v1") : k->baseUrl)
                                            : tr("leer = %1").arg(k->baseUrl));
        key->setPlaceholderText(k->needsKey ? QString() : tr("optional"));
        fillModels(k->fallbackModels, first && !account.model.isEmpty() ? account.model : k->defaultModel);
        if (!first)
            fit();
    };
    updateKind(true);
    connect(kind, &QComboBox::currentIndexChanged, &dialog, [updateKind] { updateKind(false); });
    connect(load, &QPushButton::clicked, &dialog, [&, kind, key, url, model, status, fillModels] {
        ai::Account probe{account.id, kind->currentData().toString(), label->text(), url->text(), key->text(), model->currentText()};
        const ai::Kind* k = ai::kind(probe.kind);
        if (probe.kind == QLatin1String("claude_code")) {
            fillModels(k->fallbackModels, model->currentText());
            status->setText(tr("Claude Code nimmt die Kurznamen opus, sonnet, haiku oder eine Modell-ID."));
            return;
        }
        ai::Provider* provider = ai::Provider::create(probe, &dialog);
        status->setText(tr("Lade Modelle …"));
        const QString keep = model->currentText();
        provider->models([provider, status, fillModels, keep](const QStringList& ids, const QString& error) {
            fillModels(ids, keep);
            status->setText(error.isEmpty() ? tr("%n Modelle geladen.", nullptr, int(ids.size())) : error);
            provider->deleteLater();
        });
    });
    if (dialog.exec() != QDialog::Accepted)
        return false;
    account.kind = kind->currentData().toString();
    account.label = label->text().trimmed();
    account.key = account.kind == QLatin1String("claude_code") ? QString() : key->text().trimmed();
    account.baseUrl = account.kind == QLatin1String("claude_code") ? QString() : url->text().trimmed();
    account.model = model->currentText().trimmed();
    return true;
}

// --- Seiten -----------------------------------------------------------------------------------

QString OptionsDialog::currentPagePath() const
{
    for (auto it = m_items.begin(); it != m_items.end(); ++it)
        if (it.value() == m_tree->currentItem())
            return it.key();
    return {};
}

bool OptionsDialog::selectPage(const QString& path)
{
    QTreeWidgetItem* item = m_items.value(path);
    if (!item)
        return false;
    m_tree->setCurrentItem(item);
    m_stack->setCurrentIndex(item->data(0, Qt::UserRole).toInt());
    return true;
}

// --- Suche ------------------------------------------------------------------------------------

namespace {

QString plainLabelText(QString text)
{
    static const QRegularExpression tags(QStringLiteral("<[^>]*>"));
    text.remove(tags);
    text.remove(QLatin1Char('&'));
    return text;
}

// Alle Texte eines Bedienelements (Beschriftung, Einträge, Kopfzeilen, Hinweis)
QString textsOf(QWidget* w)
{
    QStringList parts;
    if (auto* label = qobject_cast<QLabel*>(w))
        parts << plainLabelText(label->text());
    else if (auto* button = qobject_cast<QAbstractButton*>(w))
        parts << plainLabelText(button->text());
    else if (auto* box = qobject_cast<QGroupBox*>(w))
        parts << plainLabelText(box->title());
    else if (auto* combo = qobject_cast<QComboBox*>(w)) {
        for (int i = 0; i < combo->count(); ++i)
            parts << combo->itemText(i);
    } else if (auto* tabs = qobject_cast<QTabBar*>(w)) {
        for (int i = 0; i < tabs->count(); ++i)
            parts << plainLabelText(tabs->tabText(i));
    } else if (auto* tree = qobject_cast<QTreeWidget*>(w)) {
        if (QTreeWidgetItem* header = tree->headerItem())
            for (int c = 0; c < tree->columnCount(); ++c)
                parts << header->text(c);
        QTreeWidgetItemIterator it(tree);
        while (*it) {
            for (int c = 0; c < tree->columnCount(); ++c)
                parts << (*it)->text(c);
            ++it;
        }
    } else if (auto* list = qobject_cast<QListWidget*>(w)) {
        for (int i = 0; i < list->count(); ++i)
            parts << list->item(i)->text();
    } else if (auto* table = qobject_cast<QTableWidget*>(w)) {
        for (int c = 0; c < table->columnCount(); ++c)
            if (table->horizontalHeaderItem(c))
                parts << table->horizontalHeaderItem(c)->text();
    } else if (auto* edit = qobject_cast<QLineEdit*>(w))
        parts << edit->placeholderText();
    parts << plainLabelText(w->toolTip());
    return parts.join(QLatin1Char(' ')).simplified();
}

} // namespace

void OptionsDialog::buildSearchIndex()
{
    m_searchIndex.clear();
    m_pageText.clear();
    QHash<int, QString> pathOf;
    for (auto it = m_items.cbegin(); it != m_items.cend(); ++it) {
        const int index = it.value()->data(0, Qt::UserRole).toInt();
        if (index >= 0 && m_pageItems.value(index) == it.value())
            pathOf.insert(index, it.key());
    }
    for (int i = 0; i < m_stack->count(); ++i) {
        auto* scroll = qobject_cast<QScrollArea*>(m_stack->widget(i));
        QWidget* root = scroll ? scroll->widget() : m_stack->widget(i);
        if (!root)
            continue;
        QStringList all{pathOf.value(i)};
        QList<SearchEntry>& entries = m_searchIndex[i];
        for (QWidget* w : root->findChildren<QWidget*>()) {
            const QString text = textsOf(w);
            if (text.isEmpty())
                continue;
            const QString folded = templates::foldForSearch(text);
            entries.append({w, folded});
            all << text;
        }
        m_pageText.insert(i, templates::foldForSearch(all.join(QLatin1Char(' '))));
    }
}

void OptionsDialog::clearHighlights()
{
    qDeleteAll(m_marks);
    m_marks.clear();
}

void OptionsDialog::setSearchText(const QString& text)
{
    m_search->setText(text);
}

int OptionsDialog::searchHitCount() const
{
    return m_searchWords.isEmpty() ? int(m_pageItems.size()) : int(m_hitPages.size());
}

bool OptionsDialog::pageVisible(const QString& path) const
{
    QTreeWidgetItem* item = m_items.value(path);
    return item && !item->isHidden();
}

void OptionsDialog::applySearch()
{
    clearHighlights();
    const QStringList words = templates::searchWords(m_search->text());
    const bool wasSearching = !m_searchWords.isEmpty();
    m_searchWords = words;
    m_hitPages.clear();
    if (words.isEmpty()) {
        // alles wie vorher: Einträge zeigen, Aufklappzustand zurück
        QTreeWidgetItemIterator it(m_tree);
        while (*it) {
            (*it)->setHidden(false);
            const QVariant before = (*it)->data(0, Qt::UserRole + 1);
            if (wasSearching && before.isValid())
                (*it)->setExpanded(before.toBool());
            (*it)->setData(0, Qt::UserRole + 1, QVariant());
            ++it;
        }
        m_searchInfo->hide();
        return;
    }
    if (!wasSearching) {
        QTreeWidgetItemIterator it(m_tree);
        while (*it) {
            (*it)->setData(0, Qt::UserRole + 1, (*it)->isExpanded());
            ++it;
        }
    }
    auto pageMatches = [this, &words](int index) {
        const QString text = m_pageText.value(index);
        for (const QString& word : words)
            if (!text.contains(word))
                return false;
        return true;
    };
    // Baum: Seiten mit Treffer bleiben, ihre Eltern auch (aufgeklappt)
    std::function<bool(QTreeWidgetItem*)> visit = [&](QTreeWidgetItem* item) {
        bool keep = false;
        const int index = item->data(0, Qt::UserRole).toInt();
        if (index >= 0 && m_pageItems.value(index) == item && pageMatches(index)) {
            keep = true;
            m_hitPages << index;
        }
        bool childKept = false;
        for (int i = 0; i < item->childCount(); ++i)
            childKept |= visit(item->child(i));
        item->setHidden(!(keep || childKept));
        if (childKept)
            item->setExpanded(true);
        return keep || childKept;
    };
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        visit(m_tree->topLevelItem(i));
    // Hervorhebung auf allen Trefferseiten
    for (int index : std::as_const(m_hitPages))
        for (const SearchEntry& e : m_searchIndex.value(index)) {
            for (const QString& word : words)
                if (e.text.contains(word)) {
                    m_marks << new SearchMark(e.widget);
                    break;
                }
        }
    if (m_hitPages.isEmpty()) {
        m_searchInfo->setText(tr("Keine Treffer"));
    } else {
        m_searchInfo->setText(m_hitPages.size() == 1 ? tr("1 Seite") : tr("%1 Seiten").arg(m_hitPages.size()));
        // Ist die angezeigte Seite kein Treffer, die erste Trefferseite zeigen
        if (!m_hitPages.contains(m_stack->currentIndex()))
            m_tree->setCurrentItem(m_pageItems.value(m_hitPages.first()));
    }
    m_searchInfo->show();
}

void OptionsDialog::nextSearchHit()
{
    if (m_hitPages.isEmpty())
        return;
    const int pos = int(m_hitPages.indexOf(m_stack->currentIndex()));
    m_tree->setCurrentItem(m_pageItems.value(m_hitPages.value((pos + 1) % m_hitPages.size())));
}

bool OptionsDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_search && event->type() == QEvent::KeyPress) {
        const int key = static_cast<QKeyEvent*>(event)->key();
        if (key == Qt::Key_Escape && !m_search->text().isEmpty()) {
            m_search->clear(); // erst das Feld leeren, das Fenster bleibt
            return true;
        }
        if (key == Qt::Key_Return || key == Qt::Key_Enter) {
            nextSearchHit(); // nicht «OK»
            return true;
        }
    }
    return QDialog::eventFilter(watched, event);
}

QStringList OptionsDialog::pagePaths() const
{
    return m_items.keys();
}

void OptionsDialog::accept()
{
    Options::instance().apply(m_pending);
    for (const auto& apply : std::as_const(m_appliers))
        apply();
    QDialog::accept();
}

} // namespace vek
