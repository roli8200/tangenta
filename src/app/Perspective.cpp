#include "Perspective.h"

#include "Icons.h"
#include "Options.h"
#include "TemplateLibrary.h"
#include "Theme.h"

#include <QAbstractSpinBox>
#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QComboBox>
#include <QDockWidget>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QResizeEvent>
#include <QScopeGuard>
#include <QSettings>
#include <QTextEdit>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>
#include <QWidgetAction>

#include <algorithm>

namespace vek {

namespace {

// Wie MainWindow (saveState/restoreState)
constexpr int kStateVersion = 4;

bool g_askEnabled = false;

QStringList keyTexts(const QList<QKeySequence>& keys)
{
    QStringList out;
    for (const QKeySequence& k : keys)
        out << k.toString(QKeySequence::PortableText);
    return out;
}

QList<QKeySequence> keysFromTexts(const QStringList& texts)
{
    QList<QKeySequence> out;
    for (const QString& t : texts)
        out << QKeySequence(t, QKeySequence::PortableText);
    return out;
}

// Kennung einer eigenen Perspektive in den Einstellungen: Name ohne Gross/klein, hexadezimal (beliebige Zeichen)
QString customId(const QString& name)
{
    return QString::fromLatin1(name.trimmed().toCaseFolded().toUtf8().toHex());
}

bool isBarOrDock(const QWidget* w)
{
    return qobject_cast<const QToolBar*>(w) || qobject_cast<const QDockWidget*>(w);
}

} // namespace

// --- perspective:: ------------------------------------------------------------------------------------------------

namespace perspective {

const QList<Perspective>& all()
{
    static const QList<Perspective> list{Perspective::Simple, Perspective::Advanced, Perspective::Illustrator, Perspective::InDesign};
    return list;
}

bool forSwitchers(Perspective p)
{
    return p == Perspective::Illustrator || p == Perspective::InDesign;
}

QString key(Perspective p)
{
    switch (p) {
    case Perspective::Simple:
        return QStringLiteral("Simple");
    case Perspective::Illustrator:
        return QStringLiteral("Illustrator");
    case Perspective::InDesign:
        return QStringLiteral("InDesign");
    case Perspective::Advanced:
        break;
    }
    return QStringLiteral("Advanced");
}

std::optional<Perspective> fromKey(const QString& text)
{
    const QString k = text.trimmed();
    for (Perspective p : all())
        if (k.compare(key(p), Qt::CaseInsensitive) == 0)
            return p;
    return std::nullopt;
}

QString displayName(Perspective p)
{
    switch (p) {
    case Perspective::Simple:
        return QCoreApplication::translate("vek::PerspectiveManager", "Einfach");
    case Perspective::Illustrator:
        return QCoreApplication::translate("vek::PerspectiveManager", "Adobe® Illustrator®");
    case Perspective::InDesign:
        return QCoreApplication::translate("vek::PerspectiveManager", "Adobe® InDesign®");
    case Perspective::Advanced:
        break;
    }
    return QCoreApplication::translate("vek::PerspectiveManager", "Fortgeschritten");
}

QString description(Perspective p)
{
    switch (p) {
    case Perspective::Simple:
        return QCoreApplication::translate("vek::PerspectiveManager", "Vorlagen, Formen, Text und Fotos mit wenigen Klicks, Herunterladen nach Zweck");
    case Perspective::Illustrator:
        return QCoreApplication::translate("vek::PerspectiveManager",
                                           "Aussehen und Tastenkürzel wie in Adobe® Illustrator®, damit Illustrator-Benutzer sofort mit "
                                           "TANGENTA loslegen können.");
    case Perspective::InDesign:
        return QCoreApplication::translate("vek::PerspectiveManager",
                                           "Aussehen und Tastenkürzel wie in Adobe® InDesign®, damit InDesign-Benutzer sofort mit TANGENTA "
                                           "loslegen können.");
    case Perspective::Advanced:
        break;
    }
    return QCoreApplication::translate("vek::PerspectiveManager", "Alle Werkzeuge, Menüs und Andockfenster wie bisher");
}

QString iconName(Perspective p)
{
    return QStringLiteral("perspective-") + key(p).toLower();
}

QString trademarkNote()
{
    return QCoreApplication::translate("vek::PerspectiveManager",
                                       "Adobe, Illustrator und InDesign sind Marken von Adobe Inc. TANGENTA steht in keiner Verbindung zu Adobe.");
}

bool dockInFront(const QMainWindow* window, const QDockWidget* dock)
{
    if (!window || !dock || !dock->isVisible())
        return false;
    if (dock->isFloating())
        return true;
    // Reitergruppe: Qt schiebt die hinteren Reiter aus dem Fenster hinaus (für Qt bleiben sie sichtbar)
    return QRect(QPoint(0, 0), window->size()).intersects(dock->geometry());
}

bool isTypingKey(const QKeySequence& sequence)
{
    if (sequence.count() != 1)
        return false;
    const QKeyCombination c = sequence[0];
    if (c.keyboardModifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier))
        return false;
    const int k = c.key();
    return !(k >= Qt::Key_F1 && k <= Qt::Key_F35) && k != Qt::Key_Escape;
}

bool readSystemConfig(const QString& file, MachinePolicy* policy)
{
    if (!QFileInfo(file).isFile())
        return false;
    const bool plist = file.endsWith(QStringLiteral(".plist"), Qt::CaseInsensitive);
    QSettings s(file, plist ? QSettings::NativeFormat : QSettings::IniFormat);
    // ini: Abschnitt [Perspective]; plist (Mac): Schlüssel auf oberster Ebene
    auto value = [&s](const QString& key) {
        const QString grouped = QStringLiteral("Perspective/") + key;
        return s.contains(grouped) ? s.value(grouped) : s.value(key);
    };
    MachinePolicy p;
    p.perspective = fromKey(value(QStringLiteral("DefaultPerspective")).toString());
    const auto yesNo = [](const QString& v) { return v != QLatin1String("0") && v.compare(QStringLiteral("false"), Qt::CaseInsensitive) != 0; };
    const QString ask = value(QStringLiteral("AskPerspective")).toString().trimmed();
    if (!ask.isEmpty())
        p.ask = yesNo(ask);
    const QString update = value(QStringLiteral("UpdateCheck")).toString().trimmed();
    if (!update.isEmpty())
        p.updateCheck = yesNo(update);
    if (!p.perspective && !p.ask && !p.updateCheck)
        return false;
    *policy = p;
    return true;
}

MachinePolicy machinePolicy()
{
    MachinePolicy p;
    if (qEnvironmentVariableIsSet("VEK_SYSTEM_CONFIG")) {
        readSystemConfig(qEnvironmentVariable("VEK_SYSTEM_CONFIG"), &p);
        return p;
    }
#ifdef Q_OS_WIN
    const QSettings hklm(QStringLiteral("HKEY_LOCAL_MACHINE\\Software\\TANGENTA"), QSettings::NativeFormat);
    p.perspective = fromKey(hklm.value(QStringLiteral("DefaultPerspective")).toString());
    if (hklm.contains(QStringLiteral("AskPerspective")))
        p.ask = hklm.value(QStringLiteral("AskPerspective")).toInt() != 0;
    // Wahl des Setups bzw. MSI (UPDATECHECK, als Zeichenkette «0»/«1»)
    if (const QString update = hklm.value(QStringLiteral("UpdateCheck")).toString().trimmed(); !update.isEmpty())
        p.updateCheck = update != QLatin1String("0");
#else
    for (const QString& file : templates::systemConfigFiles())
        if (readSystemConfig(file, &p))
            break;
#endif
    return p;
}

void setAskEnabled(bool on)
{
    g_askEnabled = on;
}

bool askEnabled()
{
    return g_askEnabled;
}

QList<QAction*> commandMenus(const QMainWindow* window)
{
    if (!window)
        return {};
    if (const auto* manager = window->findChild<PerspectiveManager*>(QString(), Qt::FindDirectChildrenOnly))
        return manager->commandMenuActions();
    return window->menuBar()->actions();
}

const QList<SimpleMenu>& simpleMenus()
{
    // Vorschlag ROKA 14.12.2026; Etappen B1–B3 ergänzen hier ihre Befehle
    static const QList<SimpleMenu> menus{
        {QStringLiteral("menu-file"),
         {QStringLiteral("fileNew"), QStringLiteral("fileNewFromTemplate"), QStringLiteral("fileNewLabels"), QStringLiteral("fileOpen"), QStringLiteral("menu-recent"),
          QStringLiteral("-"), QStringLiteral("fileSave"), QStringLiteral("fileSaveAs"), QStringLiteral("fileSaveAsTemplate"),
          QStringLiteral("-"), QStringLiteral("fileResizeDocument"), QStringLiteral("-"), QStringLiteral("fileDownload"),
          QStringLiteral("filePrintCheck"), QStringLiteral("fileSharePdf"), QStringLiteral("fileExport"), QStringLiteral("filePrint"), QStringLiteral("-"),
          QStringLiteral("fileQuit")}},
        {QStringLiteral("menu-edit"),
         {QStringLiteral("editUndo"), QStringLiteral("editRedo"), QStringLiteral("-"), QStringLiteral("editCut"), QStringLiteral("editCopy"),
          QStringLiteral("editPaste"), QStringLiteral("editDuplicate"), QStringLiteral("editDelete"), QStringLiteral("-"),
          QStringLiteral("editSelectAll"), QStringLiteral("-"), QStringLiteral("objectLink"), QStringLiteral("objectAltText")}},
        {QStringLiteral("menu-insert"),
         {QStringLiteral("insertImageFile"), QStringLiteral("insertImageSearch"), QStringLiteral("bitmapAiGenerate"), QStringLiteral("-"),
          QStringLiteral("tableNew"), QStringLiteral("menu-insert-chart"), QStringLiteral("insertQrCode"), QStringLiteral("editInsertBarcode"),
          QStringLiteral("insertQrBill"), QStringLiteral("-"), QStringLiteral("insertLabels"), QStringLiteral("insertMockup")}},
        {QStringLiteral("menu-view"),
         {QStringLiteral("viewZoomIn"), QStringLiteral("viewZoomOut"), QStringLiteral("viewFitPage"), QStringLiteral("-"),
          QStringLiteral("bookView"), QStringLiteral("-"), QStringLiteral("viewPageStripRight"), QStringLiteral("viewPageStripBottom"),
          QStringLiteral("-"), QStringLiteral("viewSafetyMargin"), QStringLiteral("viewGuides"),
          QStringLiteral("viewColumnGuides"), QStringLiteral("-"), QStringLiteral("menu-ui-language")}},
        {QStringLiteral("menu-arrange"),
         {QStringLiteral("arrangeForward"), QStringLiteral("arrangeBackward"), QStringLiteral("arrangeToFront"),
          QStringLiteral("arrangeToBack"), QStringLiteral("-"), QStringLiteral("arrangeGroup"), QStringLiteral("arrangeUngroup")}},
        {QStringLiteral("menu-window"), {QStringLiteral("menu-perspective"), QStringLiteral("-"), QStringLiteral("toolsOptions")}},
        {QStringLiteral("menu-help"), {QStringLiteral("*")}},
    };
    return menus;
}

} // namespace perspective

// --- PerspectiveManager -------------------------------------------------------------------------------------------

PerspectiveManager::PerspectiveManager(QMainWindow* window)
    : QObject(window)
    , m_window(window)
{
    setObjectName(QStringLiteral("perspectives"));
    loadCustoms();

    // Fenster › Perspektive (füllt sich beim Aufklappen)
    m_menu = new QMenu(tr("&Perspektive"), window);
    m_menu->setObjectName(QStringLiteral("menu-perspective"));
    m_menu->setIcon(icon(QStringLiteral("perspective")));
    m_menu->menuAction()->setProperty("withoutDocument", true);
    connect(m_menu, &QMenu::aboutToShow, this, &PerspectiveManager::fillMenu);
    createMenuActions();
    fillMenu();

    m_showAll = new QAction(icon(QStringLiteral("perspective-advanced")), tr("Alle Befehle: zu «Fortgeschritten» wechseln"), this);
    m_showAll->setObjectName(QStringLiteral("perspectiveShowAll"));
    m_showAll->setProperty("withoutDocument", true);
    connect(m_showAll, &QAction::triggered, this, [this] { switchLater([this] { setCurrent(Perspective::Advanced); }); });

    // Umschalter oben rechts neben den Menüs (ROKA 15.12.2026): ein Dropdown wie «Ausrichten an» mit Symbol und Name der
    // aktuellen Perspektive; sein Menü ist Fenster › Perspektive (alle eingebauten, eigene, Speichern unter …). So bleibt
    // es bei einem Knopf, auch wenn weitere Perspektiven dazukommen. Er sitzt in einem Behälter in der Ecke der
    // Menüleiste, der auch die Knöpfe eines maximierten Dokuments aufnimmt.
    m_corner = new QWidget(window->menuBar());
    m_corner->setObjectName(QStringLiteral("perspectiveCorner"));
    m_cornerLayout = new QHBoxLayout(m_corner);
    m_cornerLayout->setContentsMargins(0, 1, 2, 1);
    m_cornerLayout->setSpacing(6);
    m_switch = new QToolButton(m_corner);
    m_switch->setObjectName(QStringLiteral("perspectiveSwitch"));
    m_switch->setAccessibleName(tr("Perspektive"));
    m_switch->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_switch->setIconSize(QSize(16, 16));
    m_switch->setPopupMode(QToolButton::InstantPopup);
    m_switch->setFocusPolicy(Qt::NoFocus);
    m_switch->setMenu(m_menu);
    m_cornerLayout->addWidget(m_switch, 0, Qt::AlignVCenter);
    static const QString kSwitchSheet = QStringLiteral(R"(
        QToolButton#perspectiveSwitch { border: 1px solid @snapBorder; background: @field; color: @text; padding: 1px 18px 1px 5px; }
        QToolButton#perspectiveSwitch:hover { background: @hover; border-color: @hoverBorder; }
        QToolButton#perspectiveSwitch::menu-indicator { image: url(@arrowDown); width: 12px; height: 12px;
            subcontrol-origin: padding; subcontrol-position: right center; right: 3px; }
    )");
    theme::bind(m_switch, [this] {
        m_switch->setStyleSheet(theme::css(kSwitchSheet));
        syncSwitch();
    });
    window->menuBar()->setCornerWidget(m_corner, Qt::TopRightCorner);
    m_corner->show(); // setCornerWidget setzt das Elternteil neu und blendet dabei aus
    // Ein maximiertes Dokumentfenster (QMdiSubWindow) blendet die bisherige Ecke aus und setzt seine Knöpfe hinein:
    // danach holt adoptCorner die Knöpfe in den Behälter, neben den Umschalter
    m_corner->installEventFilter(this);

    // Hält die Menüs von «Fortgeschritten» am Fenster, solange «Einfach» die verkürzten zeigt: ihre Kürzel gelten weiter.
    // Kind der Menüleiste (gesperrt oder ausgeblendet mit ihr), sichtbar, aber ohne Fläche
    m_shortcutHolder = new QWidget(window->menuBar());
    m_shortcutHolder->setObjectName(QStringLiteral("perspectiveShortcutHolder"));
    m_shortcutHolder->setFixedSize(0, 0);
    m_shortcutHolder->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_shortcutHolder->setFocusPolicy(Qt::NoFocus);
    m_shortcutHolder->show();
    syncSwitch();
}

PerspectiveManager::~PerspectiveManager()
{
    if (m_filterInstalled)
        qApp->removeEventFilter(this);
}

QString PerspectiveManager::currentTitle() const
{
    return m_custom.isEmpty() ? perspective::displayName(m_current) : m_custom;
}

QList<QAction*> PerspectiveManager::commandMenuActions() const
{
    // Bevor «Einfach» zum ersten Mal gezeigt wurde, ist die Menüleiste die von «Fortgeschritten»
    return m_advancedMenus.isEmpty() ? m_window->menuBar()->actions() : m_advancedMenus;
}

void PerspectiveManager::setCurrent(Perspective p)
{
    if (p == m_current && m_custom.isEmpty())
        return;
    activate(p, QString(), Mode::Switch);
}

bool PerspectiveManager::setCustom(const QString& name)
{
    const int i = customIndex(name);
    if (i < 0)
        return false;
    if (m_custom == m_customs[i].name)
        return true;
    activate(m_customs[i].level, m_customs[i].name, Mode::Switch);
    return true;
}

QStringList PerspectiveManager::customNames() const
{
    QStringList names;
    for (const Custom& c : m_customs)
        names << c.name;
    return names;
}

std::optional<Perspective> PerspectiveManager::customLevel(const QString& name) const
{
    const int i = customIndex(name);
    if (i < 0)
        return std::nullopt;
    return m_customs[i].level;
}

bool PerspectiveManager::hasCustom(const QString& name) const
{
    return customIndex(name) >= 0;
}

int PerspectiveManager::customIndex(const QString& name) const
{
    const QString id = customId(name);
    for (int i = 0; i < m_customs.size(); ++i)
        if (customId(m_customs[i].name) == id)
            return i;
    return -1;
}

void PerspectiveManager::saveAs(const QString& given)
{
    const QString name = given.trimmed();
    if (name.isEmpty())
        return;
    const QByteArray state = m_host.saveState ? m_host.saveState() : m_window->saveState(kStateVersion);
    // Die bisherige Perspektive behält diese Lage als Arbeitsstand (wie beim Verlassen)
    const QString oldKey = stateKey(m_current, m_custom);
    m_states.insert(oldKey, state);
    m_known.insert(oldKey, knownWidgets(m_current));
    if (const int i = customIndex(name); i >= 0)
        m_customs.removeAt(i);
    m_customs.append(Custom{name, m_current, state});
    std::sort(m_customs.begin(), m_customs.end(), [](const Custom& a, const Custom& b) { return a.name.localeAwareCompare(b.name) < 0; });
    storeCustoms();
    m_custom = name;
    const QString newKey = stateKey(m_current, name);
    m_states.insert(newKey, state);
    m_known.insert(newKey, knownWidgets(m_current));
    syncSwitch();
    emit customListChanged();
    emit changed(m_current);
}

void PerspectiveManager::reset()
{
    const QString k = stateKey(m_current, m_custom);
    const QByteArray state = defaultState(m_current, m_custom);
    m_states.insert(k, state);
    m_known.remove(k); // Vorgabe: die Bedienelemente der Perspektive sind sichtbar
    if (m_host.restoreState)
        m_host.restoreState(state);
    else
        m_window->restoreState(state, kStateVersion);
    applyWidgets();
    emit changed(m_current);
}

bool PerspectiveManager::remove(const QString& name)
{
    const int i = customIndex(name);
    if (i < 0)
        return false;
    const Custom removed = m_customs.takeAt(i);
    const QString k = stateKey(removed.level, removed.name);
    m_states.remove(k);
    m_known.remove(k);
    storeCustoms();
    QSettings().remove(QStringLiteral("perspectives/custom/") + customId(removed.name));
    if (customId(m_custom) == customId(removed.name))
        activate(removed.level, QString(), Mode::Discard);
    else
        syncSwitch();
    emit customListChanged();
    return true;
}

QString PerspectiveManager::stateKey(Perspective p, const QString& custom) const
{
    if (!custom.isEmpty())
        return QStringLiteral("custom/") + customId(custom);
    return perspective::key(p).toLower(); // simple, advanced, illustrator, indesign
}

QByteArray PerspectiveManager::defaultState(Perspective p, const QString& custom) const
{
    if (!custom.isEmpty())
        if (const int i = customIndex(custom); i >= 0 && !m_customs[i].definition.isEmpty())
            return m_customs[i].definition;
    return m_defaults[std::size_t(p)];
}

QByteArray PerspectiveManager::storedState(Perspective p, const QString& custom) const
{
    const QString k = stateKey(p, custom);
    if (m_states.contains(k))
        return m_states.value(k);
    return QSettings().value(QStringLiteral("perspectives/") + k + QStringLiteral("/state")).toByteArray();
}

QStringList PerspectiveManager::knownWidgets(Perspective p) const
{
    QStringList names;
    for (const Registered& r : m_registered)
        if (r.widget && r.perspective == p && isBarOrDock(r.widget) && !r.widget->objectName().isEmpty())
            names << r.widget->objectName();
    return names;
}

void PerspectiveManager::setDefaultLayout(Perspective p, std::function<void()> arrange)
{
    m_layouts.insert(int(p), std::move(arrange));
}

void PerspectiveManager::captureDefaults(const QList<QWidget*>& shownInSimple)
{
    // Lage wie frisch installiert, mit echten Massen (das Fenster ist noch nicht gezeigt)
    auto relayout = [this] {
        if (QLayout* layout = m_window->layout())
            layout->setGeometry(QRect(QPoint(0, 0), m_window->size()));
    };
    relayout();
    const QByteArray advanced = m_window->saveState(kStateVersion);
    m_defaults[std::size_t(Perspective::Advanced)] = advanced;
    // «Einfach»: alle Leisten und Andockfenster aus, ausser den genannten und denen von «Einfach»
    QList<std::pair<QWidget*, bool>> before;
    QList<QWidget*> items;
    for (QToolBar* bar : m_window->findChildren<QToolBar*>())
        if (bar->parentWidget() == m_window)
            items << bar;
    for (QDockWidget* dock : m_window->findChildren<QDockWidget*>())
        if (dock->parentWidget() == m_window)
            items << dock;
    QList<QWidget*> simpleOnes = shownInSimple;
    QList<QWidget*> advancedOnes;
    for (const Registered& r : m_registered)
        if (r.widget)
            (r.perspective == Perspective::Simple ? simpleOnes : advancedOnes) << r.widget;
    for (QWidget* w : std::as_const(items)) {
        before.append({w, !w->isHidden()});
        w->setVisible(simpleOnes.contains(w) && !advancedOnes.contains(w));
    }
    m_defaults[std::size_t(Perspective::Simple)] = m_window->saveState(kStateVersion);
    auto backToAdvanced = [&] {
        m_window->restoreState(advanced, kStateVersion);
        for (const auto& [w, visible] : std::as_const(before))
            w->setVisible(visible);
    };
    // Für Umsteiger: von der Lage von «Fortgeschritten» aus angeordnet; Bedienelemente anderer Perspektiven aus
    for (Perspective p : perspective::all()) {
        const auto it = m_layouts.constFind(int(p));
        if (it == m_layouts.cend())
            continue;
        backToAdvanced();
        for (const Registered& r : std::as_const(m_registered))
            if (r.widget && isBarOrDock(r.widget))
                r.widget->setVisible(r.perspective == p);
        relayout();
        (*it)();
        relayout();
        m_defaults[std::size_t(p)] = m_window->saveState(kStateVersion);
    }
    backToAdvanced();
}

void PerspectiveManager::start(const QByteArray& legacyAdvancedState)
{
    QSettings s;
    Perspective level = Perspective::Advanced;
    QString custom;
    // Optionen › Arbeitsbereich › Allgemein › Perspektive beim Start: 0 Einfach, 1 Fortgeschritten, 2 Zuletzt verwendet,
    // 3 Adobe® Illustrator®, 4 Adobe® InDesign®
    switch (Options::instance().integer(QStringLiteral("ws/general/startPerspective"))) {
    case 0:
        level = Perspective::Simple;
        break;
    case 1:
        level = Perspective::Advanced;
        break;
    case 3:
        level = Perspective::Illustrator;
        break;
    case 4:
        level = Perspective::InDesign;
        break;
    default:
        if (const std::optional<Perspective> last = perspective::fromKey(s.value(QStringLiteral("ui/perspective")).toString())) {
            level = *last;
            const QString name = s.value(QStringLiteral("ui/perspectiveCustom")).toString();
            if (const int i = customIndex(name); !name.isEmpty() && i >= 0) {
                custom = m_customs[i].name;
                level = m_customs[i].level;
            }
        } else if (const std::optional<Perspective> machine = perspective::machinePolicy().perspective) {
            level = *machine; // noch nie gewählt: Vorgabe des Rechners (Schulen, Vereine)
        }
        break;
    }
    // «Fortgeschritten» sieht nach einem Update genau aus wie vorher: bisherige Lage, bis es eine eigene Ablage gibt
    if (!s.contains(QStringLiteral("perspectives/advanced/state")) && !legacyAdvancedState.isEmpty())
        m_states.insert(QStringLiteral("advanced"), legacyAdvancedState);
    m_started = true;
    activate(level, custom, Mode::Initial);
}

void PerspectiveManager::saveSettings()
{
    QSettings s;
    if (m_started) {
        const QString k = stateKey(m_current, m_custom);
        m_states.insert(k, m_host.saveState ? m_host.saveState() : m_window->saveState(kStateVersion));
        m_known.insert(k, knownWidgets(m_current));
    }
    s.setValue(QStringLiteral("ui/perspective"), perspective::key(m_current));
    s.setValue(QStringLiteral("ui/perspectiveCustom"), m_custom);
    for (auto it = m_states.cbegin(); it != m_states.cend(); ++it) {
        // gelöschte eigene Perspektiven nicht wieder anlegen
        if (it.key().startsWith(QLatin1String("custom/"))) {
            bool exists = false;
            for (const Custom& c : m_customs)
                exists = exists || stateKey(c.level, c.name) == it.key();
            if (!exists)
                continue;
        }
        s.setValue(QStringLiteral("perspectives/") + it.key() + QStringLiteral("/state"), it.value());
        s.setValue(QStringLiteral("perspectives/") + it.key() + QStringLiteral("/known"), m_known.value(it.key()));
    }
    // Ältere Versionen lesen window/state: dort steht die Lage von «Fortgeschritten»
    const QByteArray advanced = storedState(Perspective::Advanced);
    if (!advanced.isEmpty())
        s.setValue(QStringLiteral("window/state"), advanced);
}

void PerspectiveManager::activate(Perspective p, const QString& custom, Mode mode)
{
    if (mode == Mode::Switch) {
        const QString oldKey = stateKey(m_current, m_custom);
        if (m_host.saveState)
            m_states.insert(oldKey, m_host.saveState());
        m_known.insert(oldKey, knownWidgets(m_current));
    }
    m_current = p;
    m_custom = custom;
    const QString k = stateKey(p, custom);
    QByteArray state = m_states.value(k);
    if (state.isEmpty()) {
        QSettings s;
        state = s.value(QStringLiteral("perspectives/") + k + QStringLiteral("/state")).toByteArray();
        if (!state.isEmpty())
            m_known.insert(k, s.value(QStringLiteral("perspectives/") + k + QStringLiteral("/known")).toStringList());
    }
    if (state.isEmpty()) {
        // noch nie benutzt: eingebaute Vorgabe bzw. die gespeicherte Lage der eigenen Perspektive
        state = defaultState(p, custom);
        m_known.remove(k);
    }
    // Erst Menüs und Kürzel der Stufe, dann die Lage, dann die Bedienelemente der Perspektive
    applyLevel();
    if (!state.isEmpty()) {
        if (m_host.restoreState)
            m_host.restoreState(state);
        else
            m_window->restoreState(state, kStateVersion);
    }
    applyWidgets();
    emit changed(p);
}

void PerspectiveManager::switchLater(const std::function<void()>& fn)
{
    // Aus einem Menü heraus: erst nach dem Schliessen der Menüs die Menüleiste umbauen
    QTimer::singleShot(0, this, fn);
}

void PerspectiveManager::applyLevel()
{
    applyMenus();
    syncSwitch();
    refreshShortcuts();
}

void PerspectiveManager::applyMenus()
{
    QMenuBar* bar = m_window->menuBar();
    if (m_advancedMenus.isEmpty())
        m_advancedMenus = bar->actions();
    const bool simple = m_current == Perspective::Simple;
    if (simple && !m_simpleBuilt) {
        buildSimpleMenus();
        m_simpleBuilt = true;
    }
    const QList<QAction*>& wanted = simple ? m_simpleBar : m_advancedMenus;
    if (bar->actions() != wanted) {
        for (QAction* a : bar->actions())
            bar->removeAction(a);
        bar->addActions(wanted);
    }
    // Menüs, die die Menüleiste gerade nicht zeigt: ihre Befehle behalten die Kürzel
    for (QAction* a : m_shortcutHolder->actions())
        m_shortcutHolder->removeAction(a);
    if (simple)
        for (QAction* a : std::as_const(m_advancedMenus))
            if (!wanted.contains(a))
                m_shortcutHolder->addAction(a);
}

void PerspectiveManager::buildSimpleMenus()
{
    QMenuBar* bar = m_window->menuBar();
    auto advancedMenu = [this](const QString& id) -> QMenu* {
        for (QAction* a : std::as_const(m_advancedMenus))
            if (a->menu() && a->menu()->objectName() == id)
                return a->menu();
        return nullptr;
    };
    auto command = [this](const QString& id) -> QAction* {
        if (QMenu* menu = m_window->findChild<QMenu*>(id))
            return menu->menuAction();
        const QList<QAction*> found = m_window->findChildren<QAction*>(id);
        return found.value(0);
    };
    for (const perspective::SimpleMenu& spec : perspective::simpleMenus()) {
        QMenu* source = advancedMenu(spec.menu);
        if (spec.commands == QStringList{QStringLiteral("*")}) {
            // das ganze Menü (Hilfe)
            if (source)
                m_simpleBar << source->menuAction();
            continue;
        }
        auto* menu = new QMenu(source ? source->title() : spec.menu, bar);
        menu->setObjectName(QStringLiteral("simple-") + spec.menu);
        int count = 0;
        bool separator = false;
        for (const QString& id : spec.commands) {
            if (id == QLatin1String("-")) {
                separator = count > 0;
                continue;
            }
            QAction* a = command(id);
            if (!a)
                continue;
            if (separator)
                menu->addSeparator();
            separator = false;
            menu->addAction(a);
            ++count;
        }
        if (count == 0) {
            delete menu; // leere Menüs zeigt «Einfach» nicht
            continue;
        }
        menu->addSeparator();
        menu->addAction(m_showAll);
        // Zustände wie beim Aufklappen des Menüs von «Fortgeschritten» (Häkchen, Wiederholen …)
        if (source)
            connect(menu, &QMenu::aboutToShow, source, [source] { emit source->aboutToShow(); });
        m_simpleMenus << menu;
        m_simpleBar << menu->menuAction();
    }
}

void PerspectiveManager::applyWidgets()
{
    const bool hidden = m_host.layoutHidden && m_host.layoutHidden();
    const QStringList known = m_known.value(stateKey(m_current, m_custom));
    for (const Registered& r : std::as_const(m_registered)) {
        if (!r.widget)
            continue;
        if (r.perspective != m_current) {
            r.widget->hide();
            continue;
        }
        if (!isBarOrDock(r.widget)) {
            r.widget->show();
            continue;
        }
        // Leisten und Andockfenster: gespeicherte Sichtbarkeit; neu in dieser Lage: sichtbar (Startseite: später)
        if (!hidden && !known.contains(r.widget->objectName()))
            r.widget->show();
    }
}

void PerspectiveManager::syncSwitch()
{
    // Häkchen in Fenster › Perspektive (auch ohne Aufklappen, z. B. nach einem Wechsel aus der Frage oder den Optionen)
    for (Perspective p : perspective::all())
        if (QAction* a = m_choose[std::size_t(p)])
            a->setChecked(m_custom.isEmpty() && m_current == p);
    if (!m_switch)
        return;
    // Dropdown: Symbol und Name der aktuellen (eigene: ihr Name); lange Namen in der Mitte gekürzt, ganz im Tooltip
    const QString title = currentTitle();
    m_switch->setIcon(icon(perspective::iconName(m_current)));
    m_switch->setText(m_switch->fontMetrics().elidedText(title, Qt::ElideMiddle, kSwitchTextWidth).replace(QLatin1Char('&'), QStringLiteral("&&")));
    m_switch->setToolTip(m_custom.isEmpty()
                             ? tr("Perspektive «%1»: %2").arg(title, perspective::description(m_current))
                             : tr("Eigene Perspektive «%1» auf Grundlage von «%2»").arg(m_custom, perspective::displayName(m_current)));
    // Die Menüleiste legt ihre Ecke nur beim Ändern ihrer Grösse neu an: sonst würde ein längerer Name abgeschnitten
    if (QMenuBar* bar = m_window->menuBar(); bar && m_corner) {
        m_corner->adjustSize();
        QResizeEvent relayout(bar->size(), bar->size());
        QCoreApplication::sendEvent(bar, &relayout);
    }
}

void PerspectiveManager::adoptCorner()
{
    QMenuBar* bar = m_window->menuBar();
    QWidget* other = bar->cornerWidget(Qt::TopRightCorner);
    if (other && other != m_corner) {
        // Knöpfe des maximierten Dokuments (beim Verkleinern nimmt QMdiSubWindow sie selbst wieder heraus)
        bar->setCornerWidget(m_corner, Qt::TopRightCorner);
        m_cornerLayout->addWidget(other, 0, Qt::AlignVCenter);
        other->show();
    }
    if (m_corner->isHidden())
        m_corner->show();
}

void PerspectiveManager::createMenuActions()
{
    // Gehören dem Verwalter, nicht dem Menü: der Neuaufbau beim Aufklappen behält sie (Häkchen, Verweise darauf)
    m_menuGroup = new QActionGroup(this);
    m_menuGroup->setExclusionPolicy(QActionGroup::ExclusionPolicy::ExclusiveOptional); // eigene aktiv: keine eingebaute
    auto make = [this](const QString& iconName, const QString& text, const QString& id) {
        auto* a = new QAction(icon(iconName), text, this);
        a->setObjectName(id);
        a->setProperty("withoutDocument", true);
        return a;
    };
    for (Perspective p : perspective::all()) {
        // perspectiveChooseSimple, …Advanced, …Illustrator, …InDesign
        QAction* a = make(perspective::iconName(p), perspective::displayName(p), QStringLiteral("perspectiveChoose") + perspective::key(p));
        a->setCheckable(true);
        a->setStatusTip(perspective::description(p));
        m_menuGroup->addAction(a);
        // Auch die schon gewählte: danach stimmt das Häkchen wieder
        connect(a, &QAction::triggered, this, [this, p] {
            switchLater([this, p] {
                setCurrent(p);
                syncSwitch();
            });
        });
        m_choose[std::size_t(p)] = a;
    }
    // Überschrift «Für Umsteiger» über Adobe® Illustrator® und Adobe® InDesign® (kein Befehl)
    auto* caption = new QLabel(tr("Für Umsteiger"));
    caption->setObjectName(QStringLiteral("perspectiveSwitchersCaption"));
    caption->setContentsMargins(12, 3, 12, 1);
    theme::bind(caption, [caption] {
        caption->setStyleSheet(theme::css(QStringLiteral("QLabel#perspectiveSwitchersCaption { color: @mutedText; background: transparent; }")));
    });
    m_switchersCaption = new QWidgetAction(this);
    m_switchersCaption->setObjectName(QStringLiteral("perspectiveSwitchersCaption"));
    m_switchersCaption->setDefaultWidget(caption);
    m_switchersCaption->setProperty("withoutDocument", true);
    m_switchersCaption->setProperty("dynamicEntry", true);
    m_saveAsAction = make(QStringLiteral("doc-save-as"), tr("Perspektive &speichern unter …"), QStringLiteral("perspectiveSaveAs"));
    connect(m_saveAsAction, &QAction::triggered, this, [this] {
        bool ok = false;
        const QString title = tr("Perspektive speichern unter");
        const QString name = QInputDialog::getText(m_window, title, tr("Name der Perspektive:"), QLineEdit::Normal, m_custom, &ok).trimmed();
        if (!ok || name.isEmpty())
            return;
        for (Perspective p : perspective::all())
            if (name.compare(perspective::displayName(p), Qt::CaseInsensitive) == 0) {
                QMessageBox::information(m_window, title, tr("«%1» ist eine eingebaute Perspektive. Bitte einen anderen Namen wählen.").arg(name));
                return;
            }
        if (hasCustom(name) && customId(name) != customId(m_custom)
            && QMessageBox::question(m_window, title, tr("Die Perspektive «%1» gibt es schon. Ersetzen?").arg(name)) != QMessageBox::Yes)
            return;
        saveAs(name);
    });
    m_resetAction = make(QStringLiteral("frame-reset"), tr("Perspektive &zurücksetzen"), QStringLiteral("perspectiveReset"));
    m_resetAction->setStatusTip(tr("Leisten und Andockfenster wie in der Vorgabe dieser Perspektive"));
    connect(m_resetAction, &QAction::triggered, this, [this] { switchLater([this] { reset(); }); });
    m_removeAction = make(QStringLiteral("edit-delete"), tr("Eigene Perspektive &löschen …"), QStringLiteral("perspectiveDelete"));
    connect(m_removeAction, &QAction::triggered, this, [this] {
        const QStringList names = customNames();
        if (names.isEmpty())
            return;
        bool ok = false;
        const QString name = QInputDialog::getItem(m_window, tr("Eigene Perspektive löschen"), tr("Eigene Perspektive:"), names,
                                                   int(std::max<qsizetype>(0, names.indexOf(m_custom))), false, &ok);
        if (ok && !name.isEmpty())
            remove(name);
    });
}

void PerspectiveManager::fillMenu()
{
    m_menu->clear(); // löscht nur Trennlinien und die Einträge der eigenen Perspektiven (gehören dem Menü)
    m_menu->addAction(m_choose[std::size_t(Perspective::Simple)]);
    m_menu->addAction(m_choose[std::size_t(Perspective::Advanced)]);
    // Für Umsteiger (mit Überschrift)
    m_menu->addSeparator();
    m_menu->addAction(m_switchersCaption);
    m_menu->addAction(m_choose[std::size_t(Perspective::Illustrator)]);
    m_menu->addAction(m_choose[std::size_t(Perspective::InDesign)]);
    if (!m_customs.isEmpty()) {
        m_menu->addSeparator();
        for (const Custom& c : std::as_const(m_customs)) {
            auto* a = new QAction(QString(c.name).replace(QLatin1Char('&'), QStringLiteral("&&")), m_menu);
            a->setProperty("withoutDocument", true);
            a->setProperty("dynamicEntry", true); // eigene Namen: Auswahlliste ohne Symbol
            a->setCheckable(true);
            a->setStatusTip(tr("Eigene Perspektive auf Grundlage von «%1»").arg(perspective::displayName(c.level)));
            m_menuGroup->addAction(a);
            a->setChecked(customId(m_custom) == customId(c.name));
            connect(a, &QAction::triggered, this, [this, name = c.name] { switchLater([this, name] { setCustom(name); }); });
            m_menu->addAction(a);
        }
    }
    m_menu->addSeparator();
    m_menu->addActions({m_saveAsAction, m_resetAction, m_removeAction});
    m_removeAction->setEnabled(!m_customs.isEmpty());
    for (Perspective p : perspective::all())
        m_choose[std::size_t(p)]->setChecked(m_custom.isEmpty() && m_current == p);
}

void PerspectiveManager::loadCustoms()
{
    m_customs.clear();
    QSettings s;
    s.beginGroup(QStringLiteral("perspectives/custom"));
    for (const QString& id : s.childGroups()) {
        Custom c;
        c.name = s.value(id + QStringLiteral("/name")).toString().trimmed();
        c.level = perspective::fromKey(s.value(id + QStringLiteral("/level")).toString()).value_or(Perspective::Advanced);
        c.definition = s.value(id + QStringLiteral("/definition")).toByteArray();
        if (!c.name.isEmpty())
            m_customs << c;
    }
    std::sort(m_customs.begin(), m_customs.end(), [](const Custom& a, const Custom& b) { return a.name.localeAwareCompare(b.name) < 0; });
}

void PerspectiveManager::storeCustoms() const
{
    QSettings s;
    s.beginGroup(QStringLiteral("perspectives/custom"));
    QStringList ids;
    for (const Custom& c : m_customs)
        ids << customId(c.name);
    for (const QString& id : s.childGroups())
        if (!ids.contains(id))
            s.remove(id);
    for (const Custom& c : m_customs) {
        const QString id = customId(c.name);
        s.setValue(id + QStringLiteral("/name"), c.name);
        s.setValue(id + QStringLiteral("/level"), perspective::key(c.level));
        s.setValue(id + QStringLiteral("/definition"), c.definition);
    }
}

void PerspectiveManager::registerWidget(QWidget* widget, Perspective p)
{
    if (!widget)
        return;
    m_registered.append(Registered{widget, p});
    if (m_started)
        applyWidgets();
}

QList<QWidget*> PerspectiveManager::registeredWidgets(Perspective p) const
{
    QList<QWidget*> out;
    for (const Registered& r : m_registered)
        if (r.widget && r.perspective == p)
            out << r.widget;
    return out;
}

void PerspectiveManager::registerShortcut(QAction* action, Perspective p)
{
    if (!action)
        return;
    m_shortcuts.append(Shortcut{action, p, action->shortcuts()});
    m_window->addAction(action);
    if (!m_filterInstalled) {
        qApp->installEventFilter(this);
        m_filterInstalled = true;
    }
    refreshShortcuts();
}

void PerspectiveManager::assignShortcut(QAction* action, Perspective p, const QList<QKeySequence>& keys)
{
    if (!action || keys.isEmpty())
        return;
    m_assigned.append(Shortcut{action, p, keys});
    refreshShortcuts();
}

void PerspectiveManager::refreshShortcuts()
{
    const auto done = qScopeGuard([this] { emit shortcutsRefreshed(); });
    // Ruhende Kürzel zurückgeben, sofern sie seither niemand neu gesetzt hat (Optionen › Befehle)
    for (const QPointer<QAction>& a : std::as_const(m_suspended)) {
        if (!a)
            continue;
        if (keyTexts(a->shortcuts()) == a->property("perspectiveSuspendedTo").toStringList())
            a->setShortcuts(keysFromTexts(a->property("perspectiveSuspendedFrom").toStringList()));
        a->setProperty("perspectiveSuspendedFrom", QVariant());
        a->setProperty("perspectiveSuspendedTo", QVariant());
    }
    m_suspended.clear();
    if (m_shortcuts.isEmpty() && m_assigned.isEmpty())
        return;
    QList<QKeySequence> active;
    QList<QAction*> own;
    // Zuletzt angemeldet gewinnt, wenn zwei Befehle derselben Perspektive dieselbe Taste wollen (sonst wäre sie mehrdeutig)
    for (auto it = m_shortcuts.crbegin(); it != m_shortcuts.crend(); ++it) {
        const Shortcut& s = *it;
        if (!s.action)
            continue;
        own << s.action;
        QList<QKeySequence> keys;
        if (s.perspective == m_current)
            for (const QKeySequence& k : s.keys)
                if (!active.contains(k))
                    keys << k;
        s.action->setShortcuts(keys);
        active << keys;
    }
    // Tasten der Perspektive für vorhandene Befehle (assignShortcut): vorne, damit die Menüs sie zeigen; jede Taste
    // nur einmal (zuerst angemeldet gewinnt)
    QHash<QAction*, QList<QKeySequence>> front;
    for (const Shortcut& s : std::as_const(m_assigned)) {
        if (!s.action || s.perspective != m_current)
            continue;
        for (const QKeySequence& k : s.keys)
            if (!active.contains(k)) {
                front[s.action.data()] << k;
                active << k;
            }
    }
    if (active.isEmpty())
        return;
    // Gleich belegte Befehle ruhen, solange die Perspektive gilt (sonst wäre das Kürzel mehrdeutig)
    for (QAction* a : m_window->findChildren<QAction*>()) {
        if (own.contains(a))
            continue;
        const QList<QKeySequence> before = a->shortcuts();
        QList<QKeySequence> after = front.value(a);
        for (const QKeySequence& k : before)
            if (!active.contains(k))
                after << k;
        if (after == before)
            continue;
        a->setProperty("perspectiveSuspendedFrom", keyTexts(before));
        a->setProperty("perspectiveSuspendedTo", keyTexts(after));
        a->setShortcuts(after);
        m_suspended << a;
    }
}

bool PerspectiveManager::typingNow() const
{
    QWidget* f = QApplication::focusWidget();
    if (qobject_cast<QLineEdit*>(f) || qobject_cast<QTextEdit*>(f) || qobject_cast<QPlainTextEdit*>(f) || qobject_cast<QAbstractSpinBox*>(f))
        return true;
    if (const auto* combo = qobject_cast<QComboBox*>(f); combo && combo->isEditable())
        return true;
    return m_typing && m_typing();
}

bool PerspectiveManager::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_corner) {
        if (event->type() == QEvent::Hide)
            QTimer::singleShot(0, this, &PerspectiveManager::adoptCorner);
        return QObject::eventFilter(watched, event);
    }
    // Beim Schreiben gehört die Taste dem Feld bzw. dem Textwerkzeug, nicht dem Kürzel der Perspektive
    if (event->type() == QEvent::ShortcutOverride && watched == QApplication::focusWidget()) {
        const auto* key = static_cast<QKeyEvent*>(event);
        const QKeySequence pressed(key->keyCombination());
        // Zeichen, die Umschalt brauchen («/» ist auf der Schweizer Tastatur Umschalt+7), lösen das Kürzel auch ohne aus
        Qt::KeyboardModifiers withoutShift = key->modifiers();
        withoutShift.setFlag(Qt::ShiftModifier, false);
        const QKeySequence unshifted(QKeyCombination(withoutShift, Qt::Key(key->key())));
        for (const Shortcut& s : std::as_const(m_shortcuts)) {
            if (s.action && s.perspective == m_current && (s.keys.contains(pressed) || s.keys.contains(unshifted)) && typingNow()) {
                event->accept();
                return true;
            }
        }
    }
    return QObject::eventFilter(watched, event);
}

} // namespace vek
