#include "CommandSearch.h"
#include "TrFallback.h"

#include "HelpWindow.h"
#include "Icons.h"
#include "Language.h"
#include "Perspective.h"
#include "TemplateSearch.h"
#include "Theme.h"

#include <QAction>
#include <QApplication>
#include <QCoreApplication>
#include <QFile>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QScreen>
#include <QSet>
#include <QSettings>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidgetAction>

#include <algorithm>

namespace vek {

namespace commandsearch {

namespace {

const QString kSeparator = QStringLiteral(" › ");

// «fileSharePdf» -> «file share pdf» (englische Suchwörter aus der Kennung)
QString splitIdentifier(const QString& id)
{
    QString out;
    for (const QChar c : id) {
        if (c.isUpper() && !out.isEmpty())
            out += QLatin1Char(' ');
        out += c == QLatin1Char(':') || c == QLatin1Char('-') ? QLatin1Char(' ') : c.toLower();
    }
    return out;
}

// Klartext aus dem HTML der Hilfe (tools/build-help.py schreibt einfache Tags und wenige Entitäten)
QString plainFromHtml(QString html)
{
    static const QRegularExpression tags(QStringLiteral("<[^>]*>"));
    static const QRegularExpression numeric(QStringLiteral("&#(x?)([0-9a-fA-F]+);"));
    html.replace(tags, QStringLiteral(" "));
    QString out;
    qsizetype last = 0;
    for (const QRegularExpressionMatch& m : numeric.globalMatch(html)) {
        out += html.mid(last, m.capturedStart() - last);
        bool ok = false;
        const uint code = m.captured(2).toUInt(&ok, m.captured(1).isEmpty() ? 10 : 16);
        if (ok) {
            const char32_t ch = char32_t(code);
            out += QString::fromUcs4(&ch, 1);
        }
        last = m.capturedEnd();
    }
    out += html.mid(last);
    out.replace(QStringLiteral("&lt;"), QStringLiteral("<"))
        .replace(QStringLiteral("&gt;"), QStringLiteral(">"))
        .replace(QStringLiteral("&quot;"), QStringLiteral("\""))
        .replace(QStringLiteral("&nbsp;"), QStringLiteral(" "))
        .replace(QStringLiteral("&amp;"), QStringLiteral("&"));
    return out.simplified();
}

} // namespace

QString plainText(const QString& menuText)
{
    const QString text = menuText.section(QLatin1Char('\t'), 0, 0);
    QString out;
    out.reserve(text.size());
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text.at(i) == QLatin1Char('&')) {
            if (i + 1 < text.size() && text.at(i + 1) == QLatin1Char('&')) {
                out += QLatin1Char('&');
                ++i;
            }
            continue;
        }
        out += text.at(i);
    }
    return out.trimmed();
}

QList<Entry> commands(QMainWindow* window, const std::function<QString(const QAction*)>& reason)
{
    QList<Entry> out;
    if (!window)
        return out;
    QSet<const QAction*> seen;
    QSet<const QMenu*> walked;
    auto add = [&](QAction* a, const QString& path) {
        if (!a || seen.contains(a) || a->isSeparator() || !a->isVisible() || qobject_cast<QWidgetAction*>(a)
            || a->property("commandSearchSkip").toBool())
            return;
        const QString title = plainText(a->text());
        if (title.isEmpty())
            return;
        seen.insert(a);
        Entry e;
        e.kind = Entry::Kind::Command;
        e.action = a;
        e.title = title;
        e.path = path;
        e.key = a->objectName().isEmpty() ? path + kSeparator + title : a->objectName();
        e.shortcut = a->shortcut().toString(QKeySequence::NativeText);
        e.icon = a->icon();
        e.enabled = a->isEnabled();
        e.checkable = a->isCheckable() && a->property("toolName").toString().isEmpty(); // Werkzeuge ohne «ein/aus»
        e.checked = a->isChecked();
        if (!e.enabled && reason)
            e.reason = reason(a);
        e.search = templates::foldForSearch(QStringList{plainText(a->statusTip()), plainText(a->toolTip()), splitIdentifier(a->objectName()),
                                                        a->property("commandKeywords").toString()}
                                                .join(QLatin1Char(' ')));
        out << e;
    };
    std::function<void(QMenu*, const QString&)> walk = [&](QMenu* menu, const QString& path) {
        if (!menu || walked.contains(menu))
            return;
        walked.insert(menu);
        emit menu->aboutToShow(); // Zustände und Listen wie beim Aufklappen
        for (QAction* a : menu->actions()) {
            if (a->isSeparator() || !a->isVisible())
                continue;
            if (QMenu* sub = a->menu())
                walk(sub, path + kSeparator + plainText(a->text()));
            else
                add(a, path);
        }
    };
    // 1. Die Menüs mit allen Befehlen (in «Einfach» gelten ihre Kürzel weiter)
    for (QAction* top : perspective::commandMenus(window))
        if (QMenu* menu = top->menu(); menu && top->isVisible())
            walk(menu, plainText(top->text()));
    // 2. Was nur die kurzen Menüs von «Einfach» haben (Herunterladen, Grösse ändern …), auch bevor sie gebaut sind
    for (const perspective::SimpleMenu& spec : perspective::simpleMenus()) {
        const QMenu* source = window->findChild<QMenu*>(spec.menu);
        const QString title = source ? plainText(source->title()) : QString();
        for (const QString& id : spec.commands) {
            if (id == QLatin1String("-") || id == QLatin1String("*"))
                continue;
            if (QMenu* menu = window->findChild<QMenu*>(id))
                walk(menu, title + kSeparator + plainText(menu->title()));
            else
                add(window->findChild<QAction*>(id), title);
        }
    }
    // 3. Werkzeuge (Hilfsmittel): nur die echten Werkzeuge, nicht Schubsen und Leertaste
    if (QMenu* tools = window->findChild<QMenu*>(QStringLiteral("toolCommands")))
        for (QAction* a : tools->actions())
            if (!a->property("toolName").toString().isEmpty())
                add(a, plainText(tools->title()));
    return out;
}

const QList<Entry>& helpSections()
{
    static QList<Entry> sections;
    static QString language;
    const QString wanted = HelpWindow::helpLanguage(activeLanguage());
    if (wanted == language && !sections.isEmpty())
        return sections;
    sections.clear();
    language = wanted;
    const QString base = QStringLiteral(":/help/%1/").arg(language);
    QFile tocFile(base + QStringLiteral("toc.json"));
    if (!tocFile.open(QIODevice::ReadOnly))
        return sections;
    static const QRegularExpression heading(QStringLiteral("<h([1-4]) id=\"([a-z0-9-]+)\">(.*?)</h\\1>"),
                                            QRegularExpression::DotMatchesEverythingOption);
    const QJsonArray chapters = QJsonDocument::fromJson(tocFile.readAll()).object().value(QStringLiteral("chapters")).toArray();
    for (const QJsonValue& v : chapters) {
        const QJsonObject chapter = v.toObject();
        QFile page(base + chapter.value(QStringLiteral("file")).toString());
        if (!page.open(QIODevice::ReadOnly))
            continue;
        const QString html = QString::fromUtf8(page.readAll());
        const QString chapterTitle = chapter.value(QStringLiteral("title")).toString();
        QList<QRegularExpressionMatch> heads;
        for (const QRegularExpressionMatch& m : heading.globalMatch(html))
            heads << m;
        for (qsizetype i = 0; i < heads.size(); ++i) {
            const QRegularExpressionMatch& m = heads.at(i);
            const qsizetype end = i + 1 < heads.size() ? heads.at(i + 1).capturedStart() : html.size();
            const QString body = plainFromHtml(html.mid(m.capturedEnd(), end - m.capturedEnd()));
            Entry e;
            e.kind = Entry::Kind::Help;
            e.title = plainFromHtml(m.captured(3));
            if (e.title.isEmpty())
                continue;
            e.path = m.captured(1) == QLatin1String("1") ? QString() : chapterTitle;
            e.topic = m.captured(2);
            e.key = QStringLiteral("help:") + e.topic;
            e.excerpt = body.left(160);
            e.search = templates::foldForSearch(body);
            e.icon = icon(QStringLiteral("help-contents"));
            sections << e;
        }
    }
    return sections;
}

QList<Entry> match(const QList<Entry>& entries, const QString& query, int limit, double cutoff)
{
    const QStringList words = templates::searchWords(query);
    if (words.isEmpty() || limit <= 0)
        return {};
    const QString whole = templates::foldForSearch(query);
    struct Hit {
        int score;
        qsizetype length;
        qsizetype index;
    };
    QList<Hit> hits;
    for (qsizetype i = 0; i < entries.size(); ++i) {
        const Entry& e = entries.at(i);
        templates::SearchFields fields;
        fields.title = templates::foldForSearch(e.title);
        fields.category = templates::foldForSearch(e.path);
        fields.keywords = e.search;
        int score = templates::matchScore(words, fields);
        if (score <= 0)
            continue;
        if (fields.title.startsWith(whole))
            score += 25; // ganze Eingabe am Anfang des Namens
        else if (fields.title.contains(whole))
            score += 10;
        if (e.kind == Entry::Kind::Command && !e.enabled)
            score -= 4; // gleich gut: die ausführbaren zuerst
        if (e.kind == Entry::Kind::Help) {
            // Hilfe: Abschnitte, die das Wort oft nennen, vor solchen, die es nur streifen
            int often = 0;
            for (const QString& w : words)
                often += int(std::min<qsizetype>(e.search.count(w), 8));
            score += 2 * often;
        }
        hits.append({score, e.title.size(), i});
    }
    std::stable_sort(hits.begin(), hits.end(), [](const Hit& a, const Hit& b) {
        return a.score != b.score ? a.score > b.score : a.length < b.length;
    });
    QList<Entry> out;
    const int best = hits.isEmpty() ? 0 : hits.first().score;
    for (const Hit& h : std::as_const(hits)) {
        if (out.size() >= limit || h.score < best * cutoff)
            break;
        out << entries.at(h.index);
    }
    return out;
}

QStringList recent()
{
    return QSettings().value(QStringLiteral("commandSearch/recent")).toStringList();
}

void remember(const QString& key)
{
    if (key.isEmpty())
        return;
    QStringList keys = recent();
    keys.removeAll(key);
    keys.prepend(key);
    while (keys.size() > 8)
        keys.removeLast();
    QSettings().setValue(QStringLiteral("commandSearch/recent"), keys);
}

} // namespace commandsearch

// --- Aufklapper ---------------------------------------------------------------------------------------------------

namespace {

using commandsearch::Entry;

enum Role {
    KindRole = Qt::UserRole + 1, // 0 Überschrift, 1 Befehl, 2 Hilfe
    IndexRole,                   // Index in m_shown
    PathRole,
    ShortcutRole,
    ReasonRole,
    EnabledRole,
    CheckRole, // 0 nicht umschaltbar, 1 aus, 2 ein
};

constexpr int kHeaderHeight = 26;
constexpr int kEntryHeight = 44;

class EntryDelegate final : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        return QSize(option.rect.width(), index.data(KindRole).toInt() == 0 ? kHeaderHeight : kEntryHeight);
    }

    void paint(QPainter* p, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        using theme::Ui;
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        const QRect r = option.rect;
        QFont font = option.font;
        if (index.data(KindRole).toInt() == 0) {
            font.setPointSizeF(font.pointSizeF() * 0.9);
            font.setWeight(QFont::DemiBold);
            p->setFont(font);
            p->setPen(theme::color(Ui::MutedText));
            p->drawText(r.adjusted(10, 6, -10, 0), Qt::AlignLeft | Qt::AlignVCenter, index.data(Qt::DisplayRole).toString());
            p->restore();
            return;
        }
        const bool selected = option.state & QStyle::State_Selected;
        const bool hover = option.state & QStyle::State_MouseOver;
        const bool enabled = index.data(EnabledRole).toBool();
        if (selected || hover) {
            QPainterPath shape;
            shape.addRoundedRect(QRectF(r).adjusted(2.5, 1.5, -2.5, -1.5), 5, 5);
            p->fillPath(shape, theme::color(selected ? Ui::MenuSelected : Ui::PanelHover));
            if (selected) {
                p->setPen(QPen(theme::color(Ui::MenuSelectedBorder), 1));
                p->drawPath(shape);
            }
        }
        // Symbol
        const QIcon icon = qvariant_cast<QIcon>(index.data(Qt::DecorationRole));
        const QRect iconRect(r.left() + 12, r.top() + (r.height() - 20) / 2, 20, 20);
        if (!icon.isNull())
            icon.paint(p, iconRect, Qt::AlignCenter, enabled ? QIcon::Normal : QIcon::Disabled);
        // Kürzel rechts als Taste, Schalter als Häkchen
        int right = r.right() - 12;
        QFont small = font;
        small.setPointSizeF(font.pointSizeF() * 0.88);
        const QString key = index.data(ShortcutRole).toString();
        if (!key.isEmpty()) {
            const QFontMetrics fm(small);
            const int w = fm.horizontalAdvance(key) + 12;
            const QRect keyRect(right - w, r.top() + (r.height() - fm.height() - 6) / 2, w, fm.height() + 6);
            p->setPen(QPen(theme::color(Ui::FieldBorder), 1));
            p->setBrush(theme::color(Ui::Field));
            p->drawRoundedRect(QRectF(keyRect).adjusted(0.5, 0.5, -0.5, -0.5), 4, 4);
            p->setFont(small);
            p->setPen(theme::color(Ui::MutedText));
            p->drawText(keyRect, Qt::AlignCenter, key);
            right = keyRect.left() - 8;
        }
        const int check = index.data(CheckRole).toInt();
        if (check > 0) {
            const QString state = check == 2 ? tr("ein") : tr("aus");
            p->setFont(small);
            const QFontMetrics fm(small);
            const int w = fm.horizontalAdvance(state);
            p->setPen(theme::color(check == 2 ? Ui::Success : Ui::MutedText));
            p->drawText(QRect(right - w, r.top(), w, r.height()), Qt::AlignVCenter | Qt::AlignRight, state);
            right -= w + 8;
        }
        // Name und darunter Menüpfad bzw. Grund
        const int left = iconRect.right() + 10;
        const QRect textRect(left, r.top() + 4, std::max(10, right - left), r.height() - 8);
        QFont title = font;
        p->setFont(title);
        p->setPen(theme::color(enabled ? Ui::MenuText : Ui::FaintText));
        const QFontMetrics tm(title);
        p->drawText(QRect(textRect.left(), textRect.top(), textRect.width(), textRect.height() / 2 + 1), Qt::AlignLeft | Qt::AlignVCenter,
                    tm.elidedText(index.data(Qt::DisplayRole).toString(), Qt::ElideRight, textRect.width()));
        const QString reason = index.data(ReasonRole).toString();
        QString second = index.data(PathRole).toString();
        if (!enabled && !reason.isEmpty())
            second = second.isEmpty() ? reason : second + QStringLiteral(" · ") + reason;
        p->setFont(small);
        p->setPen(theme::color(!enabled && !reason.isEmpty() ? Ui::Warning : Ui::MutedText));
        const QFontMetrics sm(small);
        p->drawText(QRect(textRect.left(), textRect.top() + textRect.height() / 2, textRect.width(), textRect.height() / 2),
                    Qt::AlignLeft | Qt::AlignVCenter, sm.elidedText(second, Qt::ElideRight, textRect.width()));
        p->restore();
    }

private:
    static QString tr(const char* text) { return translateIn({"vek::EntryDelegate", "vek::CommandSearchPopup"}, text); }
};

} // namespace

CommandSearchPopup::CommandSearchPopup(Hooks hooks, QWidget* parent)
    : QFrame(parent, Qt::Popup), m_hooks(std::move(hooks))
{
    setObjectName(QStringLiteral("commandSearch"));
    setWindowTitle(tr("Befehlssuche"));
    setAttribute(Qt::WA_DeleteOnClose);
    setProperty("helpTopic", QStringLiteral("simple-command-search"));
    static const QString kSheet = QStringLiteral(R"(
        QFrame#commandSearch { background: @menu; border: 1px solid @menuBorder; border-radius: 8px; }
        QFrame#commandSearch QLineEdit#commandSearchField { background: @field; border: 1px solid @fieldBorder; border-radius: 6px;
            padding: 6px 8px; font-size: 11pt; }
        QFrame#commandSearch QLineEdit#commandSearchField:focus { border-color: @accent; }
        QFrame#commandSearch QListWidget#commandSearchList { background: transparent; border: none; outline: none; }
        QFrame#commandSearch QLabel#commandSearchKeys { color: @mutedText; }
        QFrame#commandSearch QLabel#commandSearchStatus { color: @warning; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 8);
    layout->setSpacing(6);
    m_field = new QLineEdit(this);
    m_field->setObjectName(QStringLiteral("commandSearchField"));
    m_field->setPlaceholderText(tr("Befehl oder Hilfe suchen, z. B. «Text an Pfad», «Seriendruck», «Anschnitt» …"));
    m_field->setClearButtonEnabled(true);
    m_field->addAction(icon(QStringLiteral("edit-find")), QLineEdit::LeadingPosition);
    m_field->setAccessibleName(tr("Befehlssuche"));
    m_field->installEventFilter(this);
    layout->addWidget(m_field);

    m_list = new QListWidget(this);
    m_list->setObjectName(QStringLiteral("commandSearchList"));
    m_list->setFocusPolicy(Qt::NoFocus);
    m_list->setItemDelegate(new EntryDelegate(m_list));
    m_list->setMouseTracking(true);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_list->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_list->setUniformItemSizes(false);
    layout->addWidget(m_list, 1);

    auto* footer = new QHBoxLayout;
    footer->setContentsMargins(4, 0, 4, 0);
    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("commandSearchStatus"));
    m_status->setWordWrap(true);
    m_keys = new QLabel(tr("↑ ↓ auswählen · Eingabe ausführen · Esc schliessen"), this);
    m_keys->setObjectName(QStringLiteral("commandSearchKeys"));
    QFont small = m_keys->font();
    small.setPointSizeF(small.pointSizeF() * 0.9);
    m_keys->setFont(small);
    m_status->setFont(small);
    footer->addWidget(m_status, 1);
    footer->addWidget(m_keys, 0, Qt::AlignRight | Qt::AlignVCenter);
    layout->addLayout(footer);

    if (m_hooks.commands)
        m_commands = m_hooks.commands();
    connect(m_field, &QLineEdit::textChanged, this, &CommandSearchPopup::refill);
    connect(m_list, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        const int index = item->data(IndexRole).toInt();
        if (item->data(KindRole).toInt() != 0)
            activate(index);
    });
    refill();
}

void CommandSearchPopup::setQuery(const QString& text)
{
    m_field->setText(text);
}

QList<commandsearch::Entry> CommandSearchPopup::shownEntries() const
{
    return m_shown;
}

int CommandSearchPopup::currentEntry() const
{
    const QListWidgetItem* item = m_list->currentItem();
    return item && item->data(KindRole).toInt() != 0 ? item->data(IndexRole).toInt() : -1;
}

void CommandSearchPopup::setCurrentEntry(int index)
{
    for (int row = 0; row < m_list->count(); ++row) {
        QListWidgetItem* item = m_list->item(row);
        if (item->data(KindRole).toInt() != 0 && item->data(IndexRole).toInt() == index) {
            m_list->setCurrentItem(item);
            m_list->scrollToItem(item);
            return;
        }
    }
}

void CommandSearchPopup::addHeader(const QString& text)
{
    auto* item = new QListWidgetItem(text, m_list);
    item->setData(KindRole, 0);
    item->setFlags(Qt::NoItemFlags);
}

void CommandSearchPopup::addEntry(const Entry& entry)
{
    auto* item = new QListWidgetItem(entry.title, m_list);
    item->setData(KindRole, entry.kind == Entry::Kind::Command ? 1 : 2);
    item->setData(IndexRole, int(m_shown.size()));
    item->setData(Qt::DecorationRole, entry.icon);
    item->setData(ShortcutRole, entry.shortcut);
    item->setData(EnabledRole, entry.kind == Entry::Kind::Help || entry.enabled);
    item->setData(CheckRole, entry.checkable ? (entry.checked ? 2 : 1) : 0);
    QString path = entry.path;
    if (entry.kind == Entry::Kind::Help && !entry.topic.isEmpty())
        path = path.isEmpty() ? tr("Hilfe") : tr("Hilfe › %1").arg(path);
    item->setData(PathRole, path);
    item->setData(ReasonRole, entry.enabled ? QString() : (entry.reason.isEmpty() ? tr("Geht gerade nicht") : entry.reason));
    QString tip = entry.kind == Entry::Kind::Help ? entry.excerpt : entry.action ? commandsearch::plainText(entry.action->statusTip()) : QString();
    if (!entry.enabled && !entry.reason.isEmpty())
        tip = entry.reason;
    item->setToolTip(tip);
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    m_shown << entry;
}

void CommandSearchPopup::refill()
{
    using commandsearch::Entry;
    m_list->clear();
    m_shown.clear();
    m_status->clear();
    const QString query = m_field->text().trimmed();
    auto byKey = [this](const QString& key) -> const Entry* {
        for (const Entry& e : std::as_const(m_commands))
            if (e.key == key)
                return &e;
        return nullptr;
    };
    if (query.isEmpty()) {
        // Ohne Suchwort: zuletzt verwendete Befehle und Vorschläge zur Auswahl
        QStringList used;
        for (const QString& key : commandsearch::recent()) {
            if (used.size() >= 5)
                break;
            if (byKey(key))
                used << key;
        }
        if (!used.isEmpty()) {
            addHeader(tr("Zuletzt verwendet"));
            for (const QString& key : std::as_const(used))
                addEntry(*byKey(key));
        }
        QStringList suggested;
        if (m_hooks.suggestions)
            for (const QString& key : m_hooks.suggestions()) {
                if (suggested.size() >= 6)
                    break;
                if (!used.contains(key) && !suggested.contains(key) && byKey(key))
                    suggested << key;
            }
        if (!suggested.isEmpty()) {
            addHeader(tr("Vorschläge"));
            for (const QString& key : std::as_const(suggested))
                addEntry(*byKey(key));
        }
    } else {
        const QList<Entry> found = commandsearch::match(m_commands, query, 12);
        const QList<Entry> help = commandsearch::match(commandsearch::helpSections(), query, 5, 0.5);
        if (!found.isEmpty()) {
            addHeader(tr("Befehle"));
            for (const Entry& e : found)
                addEntry(e);
        }
        if (!help.isEmpty()) {
            addHeader(tr("Hilfe"));
            for (const Entry& e : help)
                addEntry(e);
        }
        if (found.isEmpty() && help.isEmpty())
            addHeader(tr("Kein Befehl gefunden"));
        if (m_hooks.searchHelp) {
            // Volltext: alle Seiten der Hilfe, die alle Wörter enthalten
            Entry all;
            all.kind = Entry::Kind::Help;
            all.title = tr("In der ganzen Hilfe suchen: «%1»").arg(query);
            all.key = QStringLiteral("help-search");
            all.icon = icon(QStringLiteral("edit-find"));
            all.excerpt = tr("Öffnet die Hilfe mit allen Seiten, die diese Wörter enthalten");
            addEntry(all);
        }
    }
    // Erste wählbare Zeile markieren
    for (int row = 0; row < m_list->count(); ++row)
        if (m_list->item(row)->flags() & Qt::ItemIsSelectable) {
            m_list->setCurrentRow(row);
            break;
        }
    // Höhe nach dem Inhalt, höchstens etwa zehn Zeilen
    int height = 0;
    for (int row = 0; row < m_list->count(); ++row)
        height += m_list->item(row)->data(KindRole).toInt() == 0 ? kHeaderHeight : kEntryHeight;
    m_list->setFixedHeight(std::clamp(height + 4, kEntryHeight, 10 * kEntryHeight + 2 * kHeaderHeight));
    if (isVisible())
        adjustSize();
}

void CommandSearchPopup::moveCurrent(int step)
{
    const int count = m_list->count();
    if (count == 0)
        return;
    int row = m_list->currentRow();
    const int direction = step > 0 ? 1 : -1;
    int remaining = std::abs(step);
    int candidate = row;
    while (remaining > 0) {
        int next = candidate + direction;
        while (next >= 0 && next < count && !(m_list->item(next)->flags() & Qt::ItemIsSelectable))
            next += direction;
        if (next < 0 || next >= count)
            break;
        candidate = next;
        --remaining;
    }
    if (candidate != row && candidate >= 0) {
        m_list->setCurrentRow(candidate);
        m_list->scrollToItem(m_list->item(candidate));
    }
}

bool CommandSearchPopup::activate(int index)
{
    if (index < 0 || index >= m_shown.size())
        return false;
    const Entry entry = m_shown.at(index);
    if (entry.kind == Entry::Kind::Help) {
        const QString query = m_field->text().trimmed();
        close();
        if (entry.key == QLatin1String("help-search")) {
            if (m_hooks.searchHelp)
                m_hooks.searchHelp(query);
        } else if (m_hooks.showHelp) {
            m_hooks.showHelp(entry.topic);
        }
        return true;
    }
    QPointer<QAction> action = entry.action;
    if (!action)
        return false;
    if (!action->isEnabled()) {
        // Grau: den Grund zeigen, der Aufklapper bleibt offen
        m_status->setText(entry.reason.isEmpty() ? tr("«%1» geht gerade nicht.").arg(entry.title) : entry.reason);
        return false;
    }
    commandsearch::remember(entry.key);
    emit commandRun(entry.key);
    close();
    // Erst nach dem Schliessen ausführen (Dialoge des Befehls öffnen sich sonst unter dem Aufklapper)
    QTimer::singleShot(0, action.data(), [action] {
        if (action && action->isEnabled())
            action->trigger();
    });
    return true;
}

bool CommandSearchPopup::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_field && event->type() == QEvent::KeyPress) {
        const auto* key = static_cast<QKeyEvent*>(event);
        switch (key->key()) {
        case Qt::Key_Down: moveCurrent(1); return true;
        case Qt::Key_Up: moveCurrent(-1); return true;
        case Qt::Key_PageDown: moveCurrent(6); return true;
        case Qt::Key_PageUp: moveCurrent(-6); return true;
        case Qt::Key_Return:
        case Qt::Key_Enter: activate(currentEntry()); return true;
        case Qt::Key_Escape: close(); return true;
        default: break;
        }
    }
    return QFrame::eventFilter(watched, event);
}

void CommandSearchPopup::popup(QWidget* window, QWidget* anchor)
{
    const QWidget* area = window ? window : parentWidget();
    const int width = area ? std::clamp(area->width() - 32, 380, 640) : 600;
    setFixedWidth(width);
    adjustSize();
    QPoint pos;
    if (anchor && anchor->isVisible()) {
        pos = anchor->mapToGlobal(QPoint(anchor->width() - this->width(), anchor->height() + 4));
    } else if (area) {
        int top = 48;
        if (const auto* main = qobject_cast<const QMainWindow*>(area); main && main->menuBar())
            top += main->menuBar()->height();
        pos = area->mapToGlobal(QPoint((area->width() - this->width()) / 2, top));
    }
    if (const QScreen* screen = area ? area->screen() : QGuiApplication::primaryScreen()) {
        const QRect avail = screen->availableGeometry();
        pos.setX(std::clamp(pos.x(), avail.left(), std::max(avail.left(), avail.right() - this->width())));
        pos.setY(std::clamp(pos.y(), avail.top(), std::max(avail.top(), avail.bottom() - height())));
    }
    move(pos);
    show();
    m_field->setFocus();
}

} // namespace vek
