#include "FontBox.h"

#include "CiCascade.h"

#include "Document.h"
#include "Editor.h"
#include "Options.h"
#include "TableObject.h"
#include "TextObject.h"

#include <QEvent>
#include <QTimer>
#include <QAbstractItemView>
#include <QFrame>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QScreen>
#include <QStandardItemModel>
#include <QStyledItemDelegate>
#include <QVBoxLayout>
#include <QCompleter>
#include <QFontDatabase>
#include <QLineEdit>
#include <QListView>
#include <QMutex>
#include <QThreadPool>
#include <QSettings>
#include <QSignalBlocker>
#include <QStringListModel>

#include <functional>

namespace vek {

namespace {

const QString kRecentKey = QStringLiteral("fonts/recent");

// Gefilterte Liste der installierten Schriften: einmal rechnen (jede Schrift einzeln abzufragen dauert mit vielen
// Schriften Sekunden; das erste Umschalten aufs Textwerkzeug stand so lange still, Prüfstand 26.11.). Neu
// eingelesene Schriften ändern die Anzahl der Familien, dann wird neu gerechnet.
struct FamilyCache {
    QMutex mutex;
    qsizetype count = -1;
    bool scalable = false;
    bool symbols = false;
    QStringList list;
};

FamilyCache& familyCache()
{
    static FamilyCache cache;
    return cache;
}

bool isSymbolFont(const QString& family);

QStringList installedFamilies(bool scalable, bool symbols)
{
    const QStringList all = QFontDatabase::families();
    FamilyCache& c = familyCache();
    QMutexLocker lock(&c.mutex);
    if (c.count == all.size() && c.scalable == scalable && c.symbols == symbols)
        return c.list;
    QStringList result;
    for (const QString& family : all) {
        if (QFontDatabase::isPrivateFamily(family))
            continue;
        if (!symbols && isSymbolFont(family))
            continue;
        // "TrueType-Schriften": skalierbare Umrissschriften (TrueType/OpenType)
        if (!scalable && QFontDatabase::isSmoothlyScalable(family))
            continue;
        result << family;
    }
    c.list = result;
    c.count = all.size();
    c.scalable = scalable;
    c.symbols = symbols;
    return result;
}

bool isSymbolFont(const QString& family)
{
    const QList<QFontDatabase::WritingSystem> systems = QFontDatabase::writingSystems(family);
    return systems.contains(QFontDatabase::Symbol) && !systems.contains(QFontDatabase::Latin);
}

// Alle Zeilen gleich hoch (die Liste misst sonst jede Zeile in ihrer eigenen Schrift und lädt dafür jede Schrift)
class FixedRowDelegate final : public QStyledItemDelegate {
public:
    FixedRowDelegate(int height, QObject* parent) : QStyledItemDelegate(parent), m_height(height) {}
    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        Q_UNUSED(index);
        return QSize(option.rect.width(), m_height);
    }

private:
    int m_height;
};

// Grösse der Schriftnamen in der Liste: etwas grösser als die Oberfläche, damit man die Schriften erkennt
int previewPointSize(const QFont& base)
{
    return std::max(11, base.pointSize() + 3);
}

} // namespace

FontBox::FontBox(const Editor& editor, QWidget* parent) : QComboBox(parent), m_editor(editor)
{
    // Eingabefeld zum Suchen: Treffer irgendwo im Namen, ohne Gross-/Kleinschreibung
    setEditable(true);
    setInsertPolicy(QComboBox::NoInsert);
    setMaxVisibleItems(20);
    // Alle Zeilen gleich hoch: sonst misst die Liste beim Wählen einer Schrift jede Zeile in ihrer eigenen Schrift und
    // lädt dafür jede installierte Schrift (Linux, 380 Schriften: 5 s Stillstand beim ersten Text, Prüfstand 27.11.)
    auto* list = new QListView(this);
    list->setUniformItemSizes(true);
    setView(list);
    m_names = new QStringListModel(this);
    auto* completer = new QCompleter(m_names, this);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchContains);
    completer->setCompletionMode(QCompleter::PopupCompletion);
    completer->setMaxVisibleItems(20);
    setCompleter(completer);
    rebuild();
    connect(this, &QComboBox::activated, this, [this](int index) { choose(itemData(index).toString()); });
    connect(completer, qOverload<const QString&>(&QCompleter::activated), this, [this](const QString& family) { choose(family); });
    connect(lineEdit(), &QLineEdit::editingFinished, this, [this] { takeTyped(); });
    // Passen mehrere Schriften ("Poppins" -> Poppins, Poppins Black …), bleibt die Trefferliste offen.
    // Ein Klick daneben schliesst sie nur und kommt nicht beim Ziel an; editingFinished folgte dann
    // nie und die nächsten Eingaben landeten im Schriftfeld. Darum gilt beim Schliessen der Liste
    // ein genau getippter Name, und der Fokus geht zurück.
    completer->popup()->installEventFilter(this);
}

bool FontBox::eventFilter(QObject* watched, QEvent* event)
{
    if ((watched == m_recentView || watched == m_allView) && event->type() == QEvent::KeyPress) {
        auto* list = static_cast<QListView*>(watched);
        const int key = static_cast<QKeyEvent*>(event)->key();
        if (key == Qt::Key_Return || key == Qt::Key_Enter) {
            const QString family = list->currentIndex().data(Qt::UserRole).toString();
            hidePopup();
            choose(family);
            return true;
        }
        if (key == Qt::Key_Escape) {
            hidePopup();
            return true;
        }
    }
    if (watched == m_popup && event->type() == QEvent::Hide)
        QTimer::singleShot(0, this, [this] {
            if (!interacting())
                showCurrent();
        });
    if (watched == completer()->popup() && event->type() == QEvent::Hide)
        QTimer::singleShot(0, this, [this] {
            if (!completer()->popup()->isVisible() && !exactMatch(lineEdit()->text()).isEmpty()) {
                takeTyped();
                lineEdit()->clearFocus();
            }
        });
    return QComboBox::eventFilter(watched, event);
}

QString FontBox::exactMatch(const QString& text) const
{
    const QString typed = text.trimmed();
    return m_names->stringList().contains(typed) ? typed : familyIgnoringCase(typed);
}

void FontBox::takeTyped()
{
    // Getippter Name einer vorhandenen Schrift wählt sie, alles andere zeigt wieder die aktuelle
    const QString match = exactMatch(lineEdit()->text());
    if (!match.isEmpty() && match != m_current)
        choose(match);
    else
        showCurrent();
}

void FontBox::choose(const QString& family)
{
    if (family.isEmpty())
        return;
    noteUsed(family);
    m_current = family;
    emit familyActivated(family);
    rebuild();
    showCurrent();
}

QString FontBox::familyIgnoringCase(const QString& name) const
{
    for (const QString& f : m_names->stringList())
        if (f.compare(name, Qt::CaseInsensitive) == 0)
            return f;
    return {};
}

QString FontBox::currentFamily() const
{
    return m_current;
}

bool FontBox::interacting() const
{
    return (lineEdit() && lineEdit()->hasFocus()) || (view() && view()->isVisible()) || (m_popup && m_popup->isVisible())
           || (completer() && completer()->popup() && completer()->popup()->isVisible());
}

void FontBox::buildPopup()
{
    m_popup = new QFrame(this, Qt::Popup);
    m_popup->setFrameShape(QFrame::StyledPanel);
    m_popup->setAccessibleName(tr("Schriftliste"));
    auto* layout = new QVBoxLayout(m_popup);
    layout->setContentsMargins(1, 1, 1, 1);
    layout->setSpacing(0);
    QFont listFont = font();
    listFont.setPointSize(previewPointSize(font()));
    const int rowHeight = QFontMetrics(listFont).height() + 8;
    auto makeList = [&](const QString& name) {
        auto* list = new QListView(m_popup);
        list->setAccessibleName(name);
        list->setFont(listFont);
        list->setUniformItemSizes(true);
        list->setItemDelegate(new FixedRowDelegate(rowHeight, list));
        list->setFrameShape(QFrame::NoFrame);
        list->setEditTriggers(QAbstractItemView::NoEditTriggers);
        list->setMouseTracking(true);
        list->installEventFilter(this);
        connect(list, &QListView::clicked, this, [this](const QModelIndex& index) {
            const QString family = index.data(Qt::UserRole).toString();
            hidePopup();
            choose(family);
        });
        // Darüberfahren hebt nur hervor (Mausverfolgung); die aktuelle Schrift bleibt markiert
        return list;
    };
    m_recentModel = new QStandardItemModel(this);
    m_allModel = new QStandardItemModel(this);
    m_recentView = makeList(tr("Zuletzt verwendete Schriften"));
    m_recentView->setModel(m_recentModel);
    m_recentView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_recentView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_allView = makeList(tr("Alle Schriften"));
    m_allView->setModel(m_allModel);
    auto* line = new QFrame(m_popup);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    layout->addWidget(m_recentView);
    layout->addWidget(line);
    layout->addWidget(m_allView, 1);
    m_popup->installEventFilter(this);
}

void FontBox::fillPopup()
{
    const bool preview = Options::instance().flag(QStringLiteral("ws/text/fonts/previewName"));
    const int points = previewPointSize(font());
    auto fill = [&](QStandardItemModel* model, const QStringList& families) {
        model->clear();
        for (const QString& f : families) {
            auto* item = new QStandardItem(f);
            item->setData(f, Qt::UserRole);
            if (preview)
                item->setData(QFont(f, points), Qt::FontRole);
            model->appendRow(item);
        }
    };
    fill(m_recentModel, allowedRecent());
    fill(m_allModel, families(m_editor.document()));
}

void FontBox::showPopup()
{
    if (!m_popup)
        buildPopup();
    fillPopup();
    const int rowHeight = m_allView->sizeHintForRow(0) > 0 ? m_allView->sizeHintForRow(0) : 24;
    const int recentRows = m_recentModel->rowCount();
    m_recentView->setVisible(recentRows > 0);
    m_recentView->setFixedHeight(recentRows * rowHeight + 2);
    const int allRows = std::min(maxVisibleItems(), std::max(1, m_allModel->rowCount()));
    m_allView->setFixedHeight(allRows * rowHeight + 2);
    const int width = std::max(this->width(), 340);
    m_popup->setFixedWidth(width);
    m_popup->adjustSize();
    // unter dem Feld; reicht der Platz nicht, darüber
    QPoint at = mapToGlobal(QPoint(0, height()));
    if (const QScreen* screen = this->screen()) {
        const QRect area = screen->availableGeometry();
        if (at.y() + m_popup->height() > area.bottom())
            at.setY(std::max(area.top(), mapToGlobal(QPoint(0, 0)).y() - m_popup->height()));
        at.setX(std::clamp(at.x(), area.left(), std::max(area.left(), area.right() - width)));
    }
    m_popup->move(at);
    m_popup->show();
    // aktuelle Schrift in der ganzen Liste markieren und in die Mitte rollen
    for (int row = 0; row < m_allModel->rowCount(); ++row) {
        if (m_allModel->item(row)->data(Qt::UserRole).toString().compare(m_current, Qt::CaseInsensitive) == 0) {
            const QModelIndex index = m_allModel->index(row, 0);
            m_allView->setCurrentIndex(index);
            m_allView->scrollTo(index, QAbstractItemView::PositionAtCenter);
            break;
        }
    }
    m_allView->setFocus();
}

void FontBox::hidePopup()
{
    if (m_popup && m_popup->isVisible())
        m_popup->hide();
    QComboBox::hidePopup();
    // Während die Liste offen war, zurückgehaltene Auffrischung nachholen
    if (!lineEdit() || !lineEdit()->hasFocus())
        QTimer::singleShot(0, this, [this] {
            if (!interacting())
                showCurrent();
        });
}

void FontBox::setCurrentFamily(const QString& family)
{
    m_current = family;
    // Die Eigenschaftsleiste frischt bei jeder Änderung auf (Textwerkzeug: jede Cursorbewegung). Tippt jemand gerade
    // im Feld oder blättert in der Liste, nichts darunter wegziehen (ROKA 27.11.: das Suchen ging nicht, der getippte
    // Text wurde überschrieben; die offene Liste sprang zur aktuellen Schrift). Nachgeholt beim Schliessen.
    if (interacting())
        return;
    showCurrent();
}

void FontBox::showCurrent()
{
    const QString family = m_current;
    const QSignalBlocker block(this);
    // Den Eintrag in der alphabetischen Liste wählen (den letzten Treffer), nicht den in
    // "zuletzt benutzt": So öffnet sich die Liste an der Stelle der Schrift. Gross-/Kleinschreibung
    // zählt nicht, Namen aus Dateien weichen darin oft ab.
    int index = -1;
    for (int i = count() - 1; i >= 0 && index < 0; --i)
        if (itemData(i).toString() == family)
            index = i;
    for (int i = count() - 1; i >= 0 && index < 0; --i)
        if (itemData(i).toString().compare(family, Qt::CaseInsensitive) == 0)
            index = i;
    if (index < 0 && !family.isEmpty()) {
        insertItem(0, family, family);
        index = 0;
    }
    setCurrentIndex(index); // beim Öffnen rollt Qt selbst zum gewählten Eintrag
}

void FontBox::rebuild()
{
    const QString current = currentFamily();
    const QSignalBlocker block(this);
    clear();
    const bool preview = Options::instance().flag(QStringLiteral("ws/text/fonts/previewName"));
    auto add = [this, preview](const QString& family) {
        addItem(family, family);
        if (preview)
            setItemData(count() - 1, QFont(family, font().pointSize()), Qt::FontRole);
    };
    const QStringList recent = allowedRecent();
    for (const QString& f : recent)
        add(f);
    if (!recent.isEmpty())
        insertSeparator(count());
    QStringList all = families(m_editor.document());
    for (const QString& f : all)
        add(f);
    for (const QString& f : recent)
        if (!all.contains(f))
            all << f;
    m_names->setStringList(all);
    if (!current.isEmpty())
        setCurrentFamily(current);
}

void FontBox::noteUsed(const QString& family)
{
    QSettings settings;
    QStringList list = settings.value(kRecentKey).toStringList();
    list.removeAll(family);
    list.prepend(family);
    while (list.size() > 20)
        list.removeLast();
    settings.setValue(kRecentKey, list);
}

QStringList FontBox::allowedRecent() const
{
    const ci::Link link = ci::linkOf(m_editor.document());
    QStringList out;
    for (const QString& f : recentFamilies())
        if (link.allowsFont(f))
            out << f;
    return out;
}

QStringList FontBox::recentFamilies()
{
    const int n = std::clamp(Options::instance().integer(QStringLiteral("ws/text/fonts/recent")), 0, 20);
    return QSettings().value(kRecentKey).toStringList().mid(0, n);
}

QStringList FontBox::documentFamilies(const Document& document)
{
    QStringList result;
    std::function<void(const Node&)> visit = [&](const Node& n) {
        if (const auto* t = node_cast<TextObject>(&n)) {
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs)
                    if (!result.contains(r.format.family))
                        result << r.format.family;
        } else if (const auto* table = node_cast<TableObject>(&n)) {
            if (!result.contains(table->textFormat().family))
                result << table->textFormat().family;
        }
        for (int i = 0; i < n.childCount(); ++i)
            visit(*n.child(i));
    };
    visit(document.root());
    result.sort(Qt::CaseInsensitive);
    return result;
}

QStringList FontBox::families(const Document& document)
{
    // CI verbietet fremde Schriften (ROKA 07.12.2026): nur die Schriften des CI zur Wahl
    if (const ci::Link link = ci::linkOf(document); !link.isEmpty() && !link.foreignFonts) {
        QStringList fonts = link.fonts();
        fonts.sort(Qt::CaseInsensitive);
        return fonts;
    }
    const Options& o = Options::instance();
    if (o.flag(QStringLiteral("ws/text/fonts/docFonts")))
        return documentFamilies(document);
    return installedFamilies(o.flag(QStringLiteral("ws/text/fonts/truetype")), o.flag(QStringLiteral("ws/text/fonts/ttSymbols")));
}

void FontBox::prepareFamilies()
{
    const Options& o = Options::instance();
    const bool scalable = o.flag(QStringLiteral("ws/text/fonts/truetype"));
    const bool symbols = o.flag(QStringLiteral("ws/text/fonts/ttSymbols"));
    QThreadPool::globalInstance()->start([scalable, symbols] { installedFamilies(scalable, symbols); });
}

} // namespace vek
