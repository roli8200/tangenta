#include "HelpWindow.h"
#include "ResourcePacks.h"
#include "StartupTrace.h"

#include "Language.h"
#include "Theme.h"

#include <QApplication>
#include <QFile>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPointer>
#include <QRegularExpression>
#include <QScreen>
#include <QSplitter>
#include <QTextBrowser>
#include <QTextDocument>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>

namespace vek {

namespace {

QString pageOf(const QUrl& url)
{
    QString name = url.fileName();
    if (name.endsWith(QLatin1String(".html")))
        name.chop(5);
    return name;
}

// Hilfeseiten bringen ihr Stylesheet mit hellen Farben mit (tools/build-help.py). Im dunklen Farbschema werden
// diese Farben beim Laden ersetzt; Bilder bleiben, wie sie sind.
class HelpBrowser final : public QTextBrowser {
public:
    using QTextBrowser::QTextBrowser;

    QVariant loadResource(int type, const QUrl& name) override
    {
        QVariant data = QTextBrowser::loadResource(type, name);
        if (type != QTextDocument::HtmlResource || !theme::isDark())
            return data;
        static const std::pair<const char*, const char*> kColors[] = {
            {"#1d1d1d", "#e3e5e8"}, // Text
            {"#1f2d3a", "#cfe0f5"}, // Überschriften
            {"#f2f3f5", "#33363b"}, // Code
            {"#e4ecf6", "#2f3a4a"}, // Tabellenkopf
            {"#fff6e5", "#3d3426"}, // Hinweis
            {"#1f5fae", "#8ab8f0"}, // Links
        };
        QString html = data.typeId() == QMetaType::QByteArray ? QString::fromUtf8(data.toByteArray()) : data.toString();
        for (const auto& [light, dark] : kColors)
            html.replace(QLatin1String(light), QLatin1String(dark), Qt::CaseInsensitive);
        return html;
    }
};

} // namespace

QString HelpWindow::helpLanguage(const QString& uiLanguage)
{
    resourcepacks::ensureHelp(); // Hilfe je Sprache als Datei neben dem Programm (lang/*.rcc), erst wenn sie gebraucht wird
    const QString lang = uiLanguage.left(2);
    if (!lang.isEmpty() && QFile::exists(QStringLiteral(":/help/%1/toc.json").arg(lang)))
        return lang;
    if (QFile::exists(QStringLiteral(":/help/en/toc.json")))
        return QStringLiteral("en");
    return QStringLiteral("de");
}

void HelpWindow::keyPressEvent(QKeyEvent* event)
{
    if (event->key() != Qt::Key_Escape) {
        QWidget::keyPressEvent(event);
        return;
    }
    if (m_search && m_search->hasFocus() && !m_search->text().isEmpty())
        m_search->clear();
    else
        close();
}

HelpWindow::HelpWindow(QWidget* parent) : QWidget(parent, Qt::Window)
{
    setObjectName(QStringLiteral("helpWindow"));
    setWindowTitle(tr("TANGENTA-Hilfe"));
    setAttribute(Qt::WA_DeleteOnClose);
    m_base = QStringLiteral(":/help/%1/").arg(helpLanguage(activeLanguage()));

    auto* splitter = new QSplitter(this);
    auto* side = new QWidget(splitter);
    auto* sideLayout = new QVBoxLayout(side);
    sideLayout->setContentsMargins(6, 6, 0, 6);
    m_search = new QLineEdit(side);
    m_search->setObjectName(QStringLiteral("helpSearch"));
    m_search->setPlaceholderText(tr("Suchen …"));
    m_search->setClearButtonEnabled(true);
    sideLayout->addWidget(m_search);
    m_results = new QListWidget(side);
    m_results->setObjectName(QStringLiteral("helpResults"));
    m_results->hide();
    sideLayout->addWidget(m_results, 1);
    m_tree = new QTreeWidget(side);
    m_tree->setObjectName(QStringLiteral("helpContents"));
    m_tree->setHeaderHidden(true);
    sideLayout->addWidget(m_tree, 1);

    auto* main = new QWidget(splitter);
    auto* mainLayout = new QVBoxLayout(main);
    mainLayout->setContentsMargins(0, 6, 6, 6);
    auto* bar = new QHBoxLayout;
    auto button = [main, bar](const QString& text, const QString& tip) {
        auto* b = new QToolButton(main);
        b->setText(text);
        b->setToolTip(tip);
        b->setAutoRaise(true);
        bar->addWidget(b);
        return b;
    };
    QToolButton* back = button(QStringLiteral("◀"), tr("Zurück"));
    QToolButton* forward = button(QStringLiteral("▶"), tr("Vorwärts"));
    QToolButton* home = button(tr("Startseite"), tr("Zur Übersicht der Hilfe"));
    bar->addStretch(1);
    mainLayout->addLayout(bar);
    m_browser = new HelpBrowser(main);
    m_browser->setObjectName(QStringLiteral("helpBrowser"));
    // Nach einem Wechsel des Farbschemas die Seite mit den passenden Farben neu laden
    connect(theme::notifier(), &theme::Notifier::changed, m_browser, [this] {
        if (!m_browser->source().isEmpty())
            m_browser->reload();
    });
    m_browser->setOpenExternalLinks(true);
    m_browser->setSearchPaths({m_base});
    mainLayout->addWidget(m_browser, 1);
    splitter->addWidget(side);
    splitter->addWidget(main);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({260, 760});
    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(splitter);

    loadContents();
    connect(back, &QToolButton::clicked, m_browser, &QTextBrowser::backward);
    connect(forward, &QToolButton::clicked, m_browser, &QTextBrowser::forward);
    connect(m_browser, &QTextBrowser::backwardAvailable, back, &QToolButton::setEnabled);
    connect(m_browser, &QTextBrowser::forwardAvailable, forward, &QToolButton::setEnabled);
    back->setEnabled(false);
    forward->setEnabled(false);
    connect(home, &QToolButton::clicked, this, [this] { showTopic(QString()); });
    connect(m_tree, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem* item) {
        m_browser->setSource(QUrl(item->data(0, Qt::UserRole).toString()));
    });
    connect(m_browser, &QTextBrowser::sourceChanged, this, [this](const QUrl& url) {
        // Inhaltsverzeichnis folgt der Seite
        const QString file = pageOf(url) + QStringLiteral(".html");
        for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
            QTreeWidgetItem* top = m_tree->topLevelItem(i);
            if (top->data(0, Qt::UserRole).toString() == file) {
                m_tree->setCurrentItem(top);
                top->setExpanded(true);
            }
        }
        setWindowTitle(tr("TANGENTA-Hilfe – %1").arg(m_browser->documentTitle()));
    });
    connect(m_search, &QLineEdit::textChanged, this, &HelpWindow::runSearch);
    connect(m_results, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        m_browser->setSource(QUrl(item->data(Qt::UserRole).toString()));
        if (!m_search->text().trimmed().isEmpty())
            m_browser->find(m_search->text().trimmed().split(QLatin1Char(' ')).first());
    });

    const QRect screen = QGuiApplication::primaryScreen() ? QGuiApplication::primaryScreen()->availableGeometry() : QRect(0, 0, 1280, 800);
    resize(std::min(1100, screen.width() * 8 / 10), std::min(800, screen.height() * 85 / 100));
}

void HelpWindow::loadContents()
{
    startuptrace::Scope startupTrace("Hilfe: Inhalt laden");
    QFile f(m_base + QStringLiteral("toc.json"));
    if (!f.open(QIODevice::ReadOnly))
        return;
    const QJsonObject toc = QJsonDocument::fromJson(f.readAll()).object();
    const QJsonObject anchors = toc.value(QStringLiteral("anchors")).toObject();
    for (auto it = anchors.begin(); it != anchors.end(); ++it)
        m_anchors.insert(it.key(), it.value().toString());
    for (const QJsonValue& v : toc.value(QStringLiteral("chapters")).toArray()) {
        const QJsonObject c = v.toObject();
        const QString file = c.value(QStringLiteral("file")).toString();
        auto* top = new QTreeWidgetItem(m_tree, {c.value(QStringLiteral("title")).toString()});
        top->setData(0, Qt::UserRole, file);
        for (const QJsonValue& s : c.value(QStringLiteral("sections")).toArray()) {
            const QJsonObject o = s.toObject();
            auto* item = new QTreeWidgetItem(top, {o.value(QStringLiteral("title")).toString()});
            item->setData(0, Qt::UserRole, file + QLatin1Char('#') + o.value(QStringLiteral("id")).toString());
        }
        // Klartext für die Suche
        QFile page(m_base + file);
        if (page.open(QIODevice::ReadOnly)) {
            QTextDocument doc;
            doc.setHtml(QString::fromUtf8(page.readAll()));
            m_text.insert(file, doc.toPlainText());
        }
    }
}

QString HelpWindow::pageFor(const QString& topic) const
{
    const QString page = m_anchors.value(topic);
    return page.isEmpty() ? QString() : page + QStringLiteral(".html");
}

void HelpWindow::showTopic(const QString& topic)
{
    const QString page = pageFor(topic);
    if (page.isEmpty()) {
        m_browser->setSource(QUrl(QStringLiteral("00-index.html")));
        return;
    }
    m_browser->setSource(QUrl(page + QLatin1Char('#') + topic));
}

QString HelpWindow::currentPage() const
{
    return pageOf(m_browser->source());
}

QStringList HelpWindow::search(const QString& text) const
{
    const QStringList words = text.toLower().split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
    if (words.isEmpty())
        return {};
    QList<std::pair<int, QString>> hits;
    for (auto it = m_text.begin(); it != m_text.end(); ++it) {
        const QString body = it.value().toLower();
        int score = 0;
        bool all = true;
        for (const QString& w : words) {
            const int n = int(body.count(w));
            all = all && n > 0;
            score += n;
        }
        if (all)
            hits.append({score, it.key()});
    }
    std::sort(hits.begin(), hits.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
    QStringList out;
    for (const auto& h : hits)
        out << h.second;
    return out;
}

void HelpWindow::setSearchText(const QString& text)
{
    m_search->setText(text);
    runSearch();
}

void HelpWindow::runSearch()
{
    const QString text = m_search->text().trimmed();
    m_results->clear();
    m_results->setVisible(!text.isEmpty());
    m_tree->setVisible(text.isEmpty());
    if (text.isEmpty())
        return;
    QHash<QString, QString> titles;
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i)
        titles.insert(m_tree->topLevelItem(i)->data(0, Qt::UserRole).toString(), m_tree->topLevelItem(i)->text(0));
    const QStringList pages = search(text);
    for (const QString& p : pages) {
        auto* item = new QListWidgetItem(titles.value(p, p), m_results);
        item->setData(Qt::UserRole, p);
    }
    if (pages.isEmpty())
        new QListWidgetItem(tr("Nichts gefunden"), m_results);
}

HelpWindow* HelpWindow::open(QWidget* mainWindow, const QString& topic)
{
    static QPointer<HelpWindow> mainHelp;
    QWidget* modal = QApplication::activeModalWidget();
    HelpWindow* help = nullptr;
    if (modal) {
        // Zum Dialog: eigenes Fenster, sonst sperrt der Dialog die Hilfe
        help = modal->findChild<HelpWindow*>(QString(), Qt::FindDirectChildrenOnly);
        if (!help)
            help = new HelpWindow(modal);
    } else {
        if (!mainHelp)
            mainHelp = new HelpWindow(mainWindow);
        help = mainHelp;
    }
    help->showTopic(topic);
    help->show();
    help->raise();
    help->activateWindow();
    return help;
}

} // namespace vek
