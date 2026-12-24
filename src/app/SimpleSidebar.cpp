#include "SimpleSidebar.h"
#include "ResourcePacks.h"
#include "StartupTrace.h"

#include "Canvas.h"
#include "ChartObject.h"
#include "Editor.h"
#include "GroupObject.h"
#include "Icons.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Perspective.h"
#include "SimpleChartGallery.h"
#include "SimpleElements.h"
#include "SimpleFontCombos.h"
#include "SimpleLayouts.h"
#include "SimpleMockups.h"
#include "SimpleRegisters.h"
#include "SimpleUsage.h"
#include "SimpleTables.h"
#include "SuperClipObject.h"
#include "TableObject.h"
#include "TextObject.h"
#include "TextTool.h"
#include "Theme.h"
#include "Tool.h"

#include <QAction>
#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeyEvent>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QFrame>
#include <QScrollArea>
#include <QSet>
#include <QStackedWidget>
#include <QTimer>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

constexpr int kRailWidth = 72;
constexpr int kRailMargin = 3; // Rand links und rechts der Registerknöpfe
constexpr int kDrawerWidth = 290;
constexpr int kDrawerMinimum = 220; // schmaler nur, wenn der Benutzer zieht (alle Andockfenster offen: Fenster passt auf 1000 px)

// Inhalt des Andockfensters: Breite wie im Entwurf (Leiste + Schublade), zugeklappt nur die Leiste
class SidebarBody : public QWidget {
public:
    using QWidget::QWidget;
    bool expanded = true;
    int drawer = kDrawerWidth; // Breite der Schublade des offenen Registers
    QSize sizeHint() const override { return QSize(expanded ? kRailWidth + drawer : kRailWidth, QWidget::sizeHint().height()); }
};

// Lokale Bilddateien (ohne Vektorformate) bzw. Bilddaten in Ziehdaten
QStringList droppedImages(const QMimeData* mime)
{
    static const QStringList vector{QStringLiteral("svg"), QStringLiteral("pdf"), QStringLiteral("ai"), QStringLiteral("eps"),
                                    QStringLiteral("ps"),  QStringLiteral("dxf"), QStringLiteral("cdr"), QStringLiteral("cmx")};
    QStringList files;
    const QStringList formats = imagepool::importSuffixes();
    for (const QUrl& url : mime->urls()) {
        const QString suffix = QFileInfo(url.toLocalFile()).suffix().toLower();
        if (url.isLocalFile() && formats.contains(suffix) && !vector.contains(suffix))
            files << url.toLocalFile();
    }
    return files;
}

// Kennungen der deutschen Hilfe (einmal gelesen)
const QSet<QString>& helpAnchors()
{
    static const QSet<QString> anchors = [] {
        QSet<QString> out;
        resourcepacks::ensureLanguage(QStringLiteral("de")); // Hilfe als Sprachpaket neben dem Programm
        QFile f(QStringLiteral(":/help/de/toc.json"));
        if (f.open(QIODevice::ReadOnly)) {
            const QJsonObject a = QJsonDocument::fromJson(f.readAll()).object().value(QStringLiteral("anchors")).toObject();
            for (auto it = a.begin(); it != a.end(); ++it)
                out.insert(it.key());
        }
        return out;
    }();
    return anchors;
}

// Fotorahmen in o (auch in Gruppen) unter doc, oberster zuerst
NodeId frameIn(const DrawObject& o, const QPointF& doc, double tolerance)
{
    if (const auto* clip = node_cast<SuperClipObject>(&o)) {
        if (SimpleSidebar::isPhotoFrame(*clip) && clip->frame() && clip->frame()->hitTest(doc, tolerance, true))
            return clip->id();
        return InvalidNodeId;
    }
    if (node_cast<GroupObject>(&o)) {
        for (int i = o.childCount() - 1; i >= 0; --i)
            if (const auto* child = node_cast<DrawObject>(o.child(i)))
                if (const NodeId id = frameIn(*child, doc, tolerance))
                    return id;
    }
    return InvalidNodeId;
}

// Leere Fotorahmen der aktuellen Seite (auch in Gruppen)
void emptyFrames(const DrawObject& o, QList<const SuperClipObject*>& out)
{
    if (const auto* clip = node_cast<SuperClipObject>(&o)) {
        if (clip->contents().isEmpty() && clip->frame() && !clip->hidden())
            out << clip;
        return;
    }
    if (node_cast<GroupObject>(&o) && !o.hidden())
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* child = node_cast<DrawObject>(o.child(i)))
                emptyFrames(*child, out);
}

} // namespace

// Platzhalter über leeren Fotorahmen (nur am Bildschirm, nie in Druck oder Export): Bildsymbol und «Foto hierher ziehen»
class FramePlaceholders : public QWidget {
public:
    FramePlaceholders(Canvas& canvas, std::function<bool()> active)
        : QWidget(&canvas)
        , m_canvas(canvas)
        , m_active(std::move(active))
    {
        setObjectName(QStringLiteral("simpleFramePlaceholders"));
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_NoSystemBackground);
        setFocusPolicy(Qt::NoFocus);
        setGeometry(canvas.rect());
        show();
        raise();
    }

    // Leere Fotorahmen, die gerade einen Platzhalter zeigen (Tests)
    QList<NodeId> shown() const
    {
        QList<NodeId> ids;
        if (!m_active())
            return ids;
        QList<const SuperClipObject*> frames;
        for (const DrawObject* o : m_canvas.editor().pickableObjects())
            emptyFrames(*o, frames);
        for (const SuperClipObject* c : std::as_const(frames))
            ids << c->id();
        return ids;
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        if (!m_active())
            return;
        QList<const SuperClipObject*> frames;
        QList<QPainterPath> shapes;
        for (const DrawObject* o : m_canvas.editor().pickableObjects()) {
            emptyFrames(*o, frames);
            for (const simple::tables::PictureCell& cell : simple::tables::emptyPictureCells(*o))
                shapes << cell.shape; // Bildzellen von Tabellen
        }
        for (const SuperClipObject* clip : std::as_const(frames))
            shapes.prepend(clip->frame()->path());
        if (shapes.isEmpty())
            return;
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QTransform view = m_canvas.viewTransform();
        for (const QPainterPath& frameShape : std::as_const(shapes)) {
            const QPainterPath shape = view.map(frameShape);
            const QRectF r = shape.boundingRect();
            if (r.width() < 8 || r.height() < 8)
                continue;
            p.save();
            p.setClipPath(shape);
            p.setPen(QPen(QColor(0x6a, 0x71, 0x7d), 1.2, Qt::DashLine));
            p.setBrush(Qt::NoBrush);
            p.drawPath(shape);
            if (r.width() < 24 || r.height() < 24) {
                p.restore(); // sehr klein (weit weggezoomt): nur der gestrichelte Rand
                continue;
            }
            // Kleine Felder (Bildzellen einer Tabelle): nur das Bildsymbol in der Mitte
            const bool small = std::min(r.width(), r.height()) < 60.0;
            const double side = small ? std::clamp(std::min(r.width(), r.height()) * 0.6, 12.0, 30.0)
                                      : std::clamp(std::min(r.width(), r.height()) * 0.28, 14.0, 48.0);
            const QRectF iconRect(r.center().x() - side / 2, r.center().y() - side * (small ? 0.5 : 0.85), side, side);
            p.drawPixmap(iconRect.toRect(), originalIcon(QStringLiteral("image-search")).pixmap(QSize(int(side), int(side))));
            if (small) {
                p.restore();
                continue;
            }
            QFont f = font();
            f.setPointSizeF(std::clamp(side / 4.0, 7.0, 11.0));
            p.setFont(f);
            p.setPen(QColor(0x4a, 0x50, 0x5a));
            p.drawText(QRectF(r.left() + 4, iconRect.bottom() + 2, r.width() - 8, side), Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap,
                       SimpleSidebar::tr("Foto hierher ziehen"));
            p.restore();
        }
    }

private:
    Canvas& m_canvas;
    std::function<bool()> m_active;
};

SimpleSidebar::SimpleSidebar(QMainWindow* window, Editor& editor, Canvas& canvas, Hooks hooks)
    : QDockWidget(tr("Seitenleiste"), window)
    , m_window(window)
    , m_editor(editor)
    , m_canvas(canvas)
    , m_hooks(std::move(hooks))
{
    setObjectName(QStringLiteral("simpleSidebar"));
    setFeatures(QDockWidget::NoDockWidgetFeatures);
    setAllowedAreas(Qt::LeftDockWidgetArea);
    setTitleBarWidget(new QWidget(this)); // ohne Titelzeile: Teil des Fensters, nicht abdockbar

    auto* body = new SidebarBody(this);
    body->setObjectName(QStringLiteral("simpleSidebarBody"));
    auto* row = new QHBoxLayout(body);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(0);

    // Leiste der Register: Symbol über dem Namen; in einem Rollbereich ohne Rollbalken (kleine Fenster: Mausrad)
    m_railScroll = new QScrollArea(body);
    m_railScroll->setObjectName(QStringLiteral("simpleRailScroll"));
    m_railScroll->setFrameShape(QFrame::NoFrame);
    m_railScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_railScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_railScroll->setWidgetResizable(true);
    m_railScroll->setFixedWidth(kRailWidth);
    m_rail = new QWidget(m_railScroll);
    m_rail->setObjectName(QStringLiteral("simpleRail"));
    m_rail->setFixedWidth(kRailWidth);
    m_rail->setAttribute(Qt::WA_StyledBackground);
    m_rail->setProperty("density", QStringLiteral("normal"));
    m_railLayout = new QVBoxLayout(m_rail);
    m_railLayout->setContentsMargins(kRailMargin, 8, kRailMargin, 8);
    m_railLayout->setSpacing(2);
    m_railLayout->addStretch(1);
    m_railScroll->setWidget(m_rail);
    m_railScroll->viewport()->installEventFilter(this);
    row->addWidget(m_railScroll);
    m_buttons = new QButtonGroup(this);
    m_buttons->setExclusive(false); // Klick auf das aktive Register klappt zu

    // Schublade: Titel mit «?», darunter das Register
    m_drawer = new QWidget(body);
    m_drawer->setObjectName(QStringLiteral("simpleDrawer"));
    m_drawer->setAttribute(Qt::WA_StyledBackground);
    m_drawer->setMinimumWidth(kDrawerMinimum);
    auto* drawerLayout = new QVBoxLayout(m_drawer);
    drawerLayout->setContentsMargins(0, 0, 0, 0);
    drawerLayout->setSpacing(0);
    auto* head = new QHBoxLayout;
    head->setContentsMargins(12, 10, 8, 4);
    m_drawerTitle = new QLabel(m_drawer);
    m_drawerTitle->setObjectName(QStringLiteral("simpleDrawerTitle"));
    QFont titleFont = m_drawerTitle->font();
    titleFont.setPointSizeF(titleFont.pointSizeF() * 1.25);
    titleFont.setBold(true);
    m_drawerTitle->setFont(titleFont);
    head->addWidget(m_drawerTitle, 1);
    m_help = new QToolButton(m_drawer);
    m_help->setObjectName(QStringLiteral("simpleRegisterHelp"));
    m_help->setText(QStringLiteral("?"));
    m_help->setAutoRaise(true);
    m_help->setFixedSize(26, 26);
    m_help->setToolTip(tr("Hilfe zu diesem Register"));
    m_help->setAccessibleName(tr("Hilfe zu diesem Register"));
    connect(m_help, &QToolButton::clicked, this, [this] {
        if (!m_hooks.showHelp || m_current.isEmpty())
            return;
        // Ein Register kann genauer sagen, wo es gerade ist (Elemente › «Alle anzeigen»: simple-elemente-<Abschnitt>),
        // sobald die deutsche Hilfe den Abschnitt kennt
        const QWidget* content = registerWidget(m_current);
        const QString detail = content ? content->property("helpTopic").toString() : QString();
        m_hooks.showHelp(!detail.isEmpty() && helpAnchors().contains(detail) ? detail : helpTopic(m_current));
    });
    head->addWidget(m_help);
    drawerLayout->addLayout(head);
    m_stack = new QStackedWidget(m_drawer);
    drawerLayout->addWidget(m_stack, 1);
    row->addWidget(m_drawer, 1);
    setWidget(body);

    static const QString kSheet = QStringLiteral(R"(
        QWidget#simpleRail { background: @bar; border-right: 1px solid @barBorder; }
        QWidget#simpleRail QToolButton { border: none; border-radius: 8px; padding: 6px 0px 5px 0px; color: @mutedText;
                                         background: transparent; font-size: 11px; }
        QWidget#simpleRail QToolButton:hover { background: @hover; color: @text; }
        QWidget#simpleRail QToolButton:checked { background: @checked; color: @text; }
        QWidget#simpleRail[density="compact"] QToolButton { padding: 3px 0px 2px 0px; font-size: 10px; }
        QWidget#simpleRail[density="tight"] QToolButton { padding: 4px 0px 4px 0px; }
        QFrame#simpleRailSeparator { background: @barBorder; border: none; margin: 0px 12px; }
        QScrollArea#simpleRailScroll { background: @bar; border: none; }
        QWidget#simpleDrawer { background: @panel; border-right: 1px solid @barBorder; }
        QWidget#simpleDrawer QScrollArea, QWidget#simpleDrawer QScrollArea > QWidget > QWidget { background: transparent; }
        QToolButton#simpleRegisterHelp { border: 1px solid @fieldBorder; border-radius: 13px; font-weight: bold; color: @mutedText; }
        QToolButton#simpleRegisterHelp:hover { background: @hover; color: @text; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });

    createRegisters();

    // Buchstaben in «Einfach»: T Text (gleich schreiben), R Rechteck, C Kreis, L Linie, mitten auf der Seite und gewählt
    auto letter = [this](const QString& id, Qt::Key key, const QString& text, const std::function<void()>& run) {
        auto* a = new QAction(text, this);
        a->setObjectName(id);
        a->setShortcut(QKeySequence(key));
        a->setShortcutContext(Qt::WindowShortcut);
        connect(a, &QAction::triggered, this, run);
        m_letters << a;
    };
    letter(QStringLiteral("simpleInsertText"), Qt::Key_T, tr("Text einfügen"), [this] {
        const NodeId id = insertText(QStringLiteral("letter"));
        if (id == InvalidNodeId)
            return;
        m_canvas.setTool(ToolId::Text);
        m_canvas.textTool().beginEditing(id);
        QKeyEvent all(QEvent::KeyPress, Qt::Key_A, Qt::ControlModifier); // Text gleich ersetzen
        QCoreApplication::sendEvent(&m_canvas, &all);
        m_canvas.setFocus();
    });
    letter(QStringLiteral("simpleInsertRectangle"), Qt::Key_R, tr("Rechteck einfügen"), [this] { insertElement(QStringLiteral("rect")); });
    letter(QStringLiteral("simpleInsertEllipse"), Qt::Key_C, tr("Kreis einfügen"), [this] { insertElement(QStringLiteral("circle")); });
    letter(QStringLiteral("simpleInsertLine"), Qt::Key_L, tr("Linie einfügen"), [this] { insertElement(QStringLiteral("line")); });

    auto* perspectives = window->findChild<PerspectiveManager*>(QString(), Qt::FindDirectChildrenOnly);
    m_perspectives = perspectives;
    if (perspectives) {
        for (QAction* a : std::as_const(m_letters))
            perspectives->registerShortcut(a, Perspective::Simple);
        perspectives->registerWidget(this, Perspective::Simple);
    }
    auto active = [guard = QPointer<PerspectiveManager>(perspectives)] { return guard && guard->current() == Perspective::Simple; };
    m_placeholders = new FramePlaceholders(canvas, active);
    canvas.installEventFilter(this);
    auto refresh = [this] {
        if (m_placeholders)
            m_placeholders->update();
    };
    connect(&m_editor, &Editor::documentChanged, this, refresh);
    connect(&m_editor, &Editor::documentReplaced, this, refresh);
    connect(&m_editor, &Editor::currentPageChanged, this, refresh);
    connect(&m_canvas, &Canvas::viewChanged, this, refresh);
    if (perspectives)
        connect(perspectives, &PerspectiveManager::changed, this, refresh);
    setCurrent(QStringLiteral("vorlagen"));
}

// Die Zeichenfläche kann beim Abbau des Fensters schon fort sein; der Filter fällt mit diesem Objekt von selbst weg
SimpleSidebar::~SimpleSidebar() = default;

bool SimpleSidebar::simpleActive() const
{
    return m_perspectives && m_perspectives->current() == Perspective::Simple;
}

QList<NodeId> SimpleSidebar::placeholderFrames() const
{
    return m_placeholders ? static_cast<const FramePlaceholders*>(m_placeholders.data())->shown() : QList<NodeId>();
}

QString SimpleSidebar::mimeFormat()
{
    return QStringLiteral("application/x-tangenta-simple-item");
}

QString SimpleSidebar::helpTopic(const QString& id)
{
    const QString own = QStringLiteral("simple-") + id;
    if (helpAnchors().contains(own))
        return own;
    // Bis Etappe C die Abschnitte schreibt: der nächste vorhandene
    static const QHash<QString, QString> fallback{
        {QStringLiteral("vorlagen"), QStringLiteral("templates")},  {QStringLiteral("elemente"), QStringLiteral("tool-shapes")},
        {QStringLiteral("text"), QStringLiteral("tool-text")},      {QStringLiteral("fotos"), QStringLiteral("bilder-importieren")},
        {QStringLiteral("marke"), QStringLiteral("ci-overview")},   {QStringLiteral("ki"), QStringLiteral("docker-ai")},
        {QStringLiteral("ebenen"), QStringLiteral("layers")},       {QStringLiteral("layouts"), QStringLiteral("simple-layouts")},
        {QStringLiteral("bildersuche"), QStringLiteral("simple-bildersuche")}, {QStringLiteral("etiketten"), QStringLiteral("simple-labels")},
    };
    return fallback.value(id, QStringLiteral("first-start"));
}

void SimpleSidebar::createRegisters()
{
    startuptrace::Steps steps;
    steps.next("Register vorlagen");
    addRegister(QStringLiteral("vorlagen"), tr("Vorlagen"), icon(QStringLiteral("doc-template")), new simple::TemplatesRegister(*this));
    // Marke gleich unter Vorlagen, danach Layouts (ROKA 18.12.2026): diese drei legen die Grundgestaltung fest; eine dezente
    // Linie nach Layouts trennt sie von den Registern, die etwas einfügen
    steps.next("Register marke");
    addRegister(QStringLiteral("marke"), tr("Marke"), icon(QStringLiteral("color-palettes")), simple::createBrandRegister(*this));
    // Layouts und Elemente mit eigenen Rollbereichen (Übersicht, Suchergebnisse, «Alle anzeigen», die lange Liste der Symbole)
    steps.next("Register layouts");
    addRegister(QStringLiteral("layouts"), tr("Layouts"), icon(QStringLiteral("pages-grid")), new simple::LayoutsRegister(*this), false);
    {
        auto* line = new QFrame(m_rail);
        line->setObjectName(QStringLiteral("simpleRailSeparator"));
        line->setFixedHeight(1);
        const int at = m_railLayout->count() - 1; // vor dem Dehnraum am Ende
        m_railLayout->insertSpacing(at, 6);
        m_railLayout->insertWidget(at + 1, line);
        m_railLayout->insertSpacing(at + 2, 6);
    }
    steps.next("Register elemente");
    addRegister(QStringLiteral("elemente"), tr("Elemente"), icon(QStringLiteral("perfect-basic")), simple::createElementsRegister(*this), false);
    steps.next("Register text");
    addRegister(QStringLiteral("text"), tr("Text"), icon(QStringLiteral("tool-text")), simple::createTextRegister(*this));
    steps.next("Register fotos");
    addRegister(QStringLiteral("fotos"), tr("Fotos"), icon(QStringLiteral("trace-photo-high")), new simple::PhotosRegister(*this));
    // Bildersuche: die Trefferliste rollt selbst (lädt unten angekommen weitere Treffer)
    steps.next("Register bildersuche");
    addRegister(QStringLiteral("bildersuche"), tr("Bildersuche"), icon(QStringLiteral("image-search")), new simple::ImageSearchRegister(*this), false);
    // Inhalt setzt das Hauptfenster: SimpleKiPanel (Bild und KI, SimpleImageWidgets.h) mit eigenem Rollbereich
    steps.next("Register ki");
    addRegister(QStringLiteral("ki"), tr("KI"), icon(QStringLiteral("ai-assistant")), new QWidget, false);
    // Etiketten (ROKA 23.12.2026): Bogen, Liste, Gestalten und Drucken in einer breiteren Schublade; Inhalt setzt das Hauptfenster (die
    // Abschnitte des Etikettendokuments, sonst ein leerer Zustand mit «Etiketten anlegen …»)
    steps.next("Register etiketten");
    addRegister(QStringLiteral("etiketten"), tr("Etiketten"), icon(QStringLiteral("label-sheet")), new QWidget, false);
    setRegisterWidth(QStringLiteral("etiketten"), 404);
    steps.next("Register ebenen");
    addRegister(QStringLiteral("ebenen"), tr("Ebenen"), icon(QStringLiteral("docker-objects")), new simple::LayersRegister(*this), false);
}

void SimpleSidebar::addRegister(const QString& id, const QString& title, const QIcon& ic, QWidget* content, bool scroll)
{
    if (m_registers.contains(id) || !content)
        return;
    Register r;
    r.title = title;
    r.scroll = scroll;
    r.button = new QToolButton(m_rail);
    r.button->setObjectName(QStringLiteral("simpleRegister-") + id);
    r.button->setText(title);
    r.button->setIcon(ic);
    r.button->setIconSize(QSize(24, 24));
    r.button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    r.button->setCheckable(true);
    r.button->setFocusPolicy(Qt::TabFocus);
    r.button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    r.button->setMinimumHeight(54);
    r.button->setToolTip(title);
    m_railLayout->insertWidget(m_railLayout->count() - 1, r.button);
    m_railHeight = -1; // Dichte neu bestimmen (auch für Register, die später dazukommen)
    QTimer::singleShot(0, this, &SimpleSidebar::fitRail);
    m_buttons->addButton(r.button);
    connect(r.button, &QToolButton::clicked, this, [this, id] {
        // Klick auf das aktive Register: Schublade zu; sonst dieses zeigen
        setCurrent(m_expanded && m_current == id ? QString() : id);
    });
    if (scroll) {
        auto* area = new QScrollArea(m_stack);
        area->setWidgetResizable(true);
        area->setFrameShape(QFrame::NoFrame);
        area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        area->setWidget(content);
        r.page = area;
    } else {
        auto* holder = new QWidget(m_stack);
        auto* l = new QVBoxLayout(holder);
        l->setContentsMargins(0, 0, 0, 0);
        l->addWidget(content);
        r.page = holder;
    }
    content->setObjectName(content->objectName().isEmpty() ? QStringLiteral("simpleRegisterContent-") + id : content->objectName());
    r.content = content;
    m_stack->addWidget(r.page);
    m_registers.insert(id, r);
    m_order << id;
}

void SimpleSidebar::setRegisterWidget(const QString& id, QWidget* content)
{
    auto it = m_registers.find(id);
    if (it == m_registers.end() || !content)
        return;
    if (it->content) {
        it->content->hide();
        it->content->deleteLater();
    }
    if (auto* area = qobject_cast<QScrollArea*>(it->page)) {
        area->takeWidget();
        area->setWidget(content);
    } else {
        it->page->layout()->addWidget(content);
    }
    it->content = content;
}

QWidget* SimpleSidebar::registerWidget(const QString& id) const
{
    return m_registers.value(id).content.data();
}

void SimpleSidebar::setRegisterWidth(const QString& id, int drawerWidth)
{
    auto it = m_registers.find(id);
    if (it == m_registers.end())
        return;
    it->width = std::max(0, drawerWidth);
    if (m_expanded && m_current == id)
        updateWidth();
}

int SimpleSidebar::drawerWidth() const
{
    const int own = m_registers.value(m_current).width;
    return own > 0 ? own : kDrawerWidth;
}

QToolButton* SimpleSidebar::registerButton(const QString& id) const
{
    return m_registers.value(id).button;
}

void SimpleSidebar::setCurrent(const QString& id)
{
    const bool open = !id.isEmpty() && m_registers.contains(id);
    if (open) {
        m_current = id;
        const Register& r = m_registers[id];
        m_stack->setCurrentWidget(r.page);
        m_drawerTitle->setText(r.title);
        m_help->setToolTip(tr("Hilfe zu «%1»").arg(r.title));
    }
    m_expanded = open;
    for (auto it = m_registers.cbegin(); it != m_registers.cend(); ++it)
        it->button->setChecked(open && it.key() == m_current);
    m_drawer->setVisible(open);
    updateWidth();
}

void SimpleSidebar::updateWidth()
{
    // Zugeklappt nur die schmale Leiste; aufgeklappt mit Schublade (je Register eigene Breite möglich)
    const int width = m_expanded ? kRailWidth + drawerWidth() : kRailWidth;
    static_cast<SidebarBody*>(widget())->expanded = m_expanded;
    static_cast<SidebarBody*>(widget())->drawer = drawerWidth();
    widget()->setMaximumWidth(m_expanded ? QWIDGETSIZE_MAX : kRailWidth);
    widget()->updateGeometry();
    if (m_window && isVisible())
        m_window->resizeDocks({this}, {width}, Qt::Horizontal);
}

// --- Einfügen -------------------------------------------------------------------------------------------------------

NodeId SimpleSidebar::insertElement(const QString& id, std::optional<QPointF> at)
{
    // Befehle statt Objekte: Diagramme (Befehl des Hauptfensters), «Mehr» (Dialoge)
    if (id.startsWith(QLatin1String("chart-"))) {
        QAction* action = m_window ? m_window->findChild<QAction*>(simple::chartAction(id)) : nullptr;
        if (!action || !action->isEnabled())
            return InvalidNodeId;
        // Der Befehl fügt in der Mitte ein; abgelegt kommt das Diagramm an die Stelle, alles ein Rückgängig-Schritt
        Document& doc = m_editor.document();
        const std::size_t mark = doc.undoMark();
        const QList<NodeId> before = m_editor.selection();
        action->trigger();
        const QList<NodeId> now = m_editor.selection();
        const bool inserted = now.size() == 1 && now != before && &m_editor.document() == &doc;
        // Vorlage der Galerie (gruppiert, gestapelt, 100 %, Halbring …): Daten und Aussehen, Mitte bleibt
        if (inserted && node_cast<ChartObject>(doc.find(now.first())))
            m_editor.modifyObject(now.first(), [&id](DrawObject& o) {
                if (auto* c = node_cast<ChartObject>(&o))
                    simple::charts::apply(id, *c);
            }, tr("%1 einfügen").arg(simple::elementName(id)));
        if (inserted && at) {
            const QPointF d = *at - m_editor.selectionBounds().center();
            m_editor.transformSelection(QTransform::fromTranslate(d.x(), d.y()), tr("Verschieben"));
        }
        if (inserted && doc.undoMark() != mark)
            doc.mergeUndo(mark, tr("%1 einfügen").arg(simple::elementName(id)));
        return inserted ? now.first() : InvalidNodeId;
    }
    const QHash<QString, std::function<void()>> commands{{QStringLiteral("more-qr"), m_hooks.insertQrCode},
                                                         {QStringLiteral("more-qrbill"), m_hooks.insertQrBill},
                                                         {QStringLiteral("more-barcode"), m_hooks.insertBarcode}};
    if (commands.contains(id)) {
        if (const std::function<void()>& run = commands.value(id))
            run();
        return InvalidNodeId;
    }
    if (m_canvas.toolId() != ToolId::Pick)
        m_canvas.setTool(ToolId::Pick);
    // Mockups (SimpleMockups.cpp): Klick auf eine neue Seite, Ziehen an die Stelle, gewähltes Mockup: Foto wechseln
    if (id.startsWith(simple::mockups::prefix())) {
        QString message;
        const NodeId placed = simple::mockups::insertFromRegister(m_editor, id, at, &message);
        if (m_hooks.message && !message.isEmpty())
            m_hooks.message(message);
        return placed;
    }
    // Hintergrund der Seite: ersetzen bzw. entfernen
    if (id == QLatin1String("bg-none")) {
        if (!m_editor.removePageBackground(tr("Hintergrund entfernen")) && m_hooks.message)
            m_hooks.message(tr("Diese Seite hat keinen Hintergrund."));
        return InvalidNodeId;
    }
    std::unique_ptr<DrawObject> object = simple::makeElement(id, m_editor);
    if (!object)
        return InvalidNodeId;
    if (id.startsWith(QLatin1String("bg-"))) {
        const NodeId bg = m_editor.setPageBackground(std::move(object), tr("Hintergrund"));
        if (bg != InvalidNodeId && m_hooks.message)
            m_hooks.message(tr("Hintergrund gesetzt; er liegt gesperrt auf der Ebene «Hintergrund». Ein anderer ersetzt ihn."));
        return bg;
    }
    const QString label = simple::elementName(id);
    // Raster liegen schon an ihrem Platz im Satzspiegel
    if (id.startsWith(QLatin1String("grid-")))
        return m_editor.addObject(std::move(object), tr("%1 einfügen").arg(label));
    return m_editor.insertCentered(std::move(object), at, tr("%1 einfügen").arg(label));
}

NodeId SimpleSidebar::insertText(const QString& level, std::optional<QPointF> at, const QString& styleName)
{
    // Schriftkombinationen (Register «Text», SimpleFontCombos.h): Ziehdaten text:combo-…
    if (level.startsWith(QLatin1String("combo-"))) {
        QWidget* text = registerWidget(QStringLiteral("text"));
        auto* combos = text ? text->findChild<simple::combos::CombosPane*>() : nullptr;
        return combos ? combos->insert(level, at) : InvalidNodeId;
    }
    std::unique_ptr<TextObject> text = simple::makeText(level, m_editor, styleName);
    if (!text)
        return InvalidNodeId;
    if (m_canvas.toolId() != ToolId::Pick)
        m_canvas.setTool(ToolId::Pick);
    return m_editor.insertCentered(std::move(text), at, tr("Text einfügen"));
}

NodeId SimpleSidebar::insertImage(const QByteArray& data, const QString& name, std::optional<QPointF> at, NodeId frame)
{
    if (frame == InvalidNodeId)
        frame = at ? photoFrameAt(*at) : selectedPhotoFrame();
    if (frame != InvalidNodeId) {
        if (m_editor.fillPhotoFrame(frame, data, name, tr("Foto in den Rahmen")) != InvalidNodeId)
            return frame;
    }
    // Bildzelle einer Tabelle: abgelegt auf der Zelle bzw. die erste leere der ausgewählten Tabelle
    if (frame == InvalidNodeId) {
        std::optional<simple::tables::PictureCell> cell;
        if (at) {
            cell = simple::tables::pictureCellAt(m_editor.pickableObjects(), *at, m_canvas.pixelsToDoc(3.0));
        } else if (const QList<const DrawObject*> sel = m_editor.selectedObjects(); sel.size() == 1) {
            cell = simple::tables::firstEmptyPictureCell(*sel.first());
        }
        if (cell && !m_editor.isLocked(cell->table)) {
            const QString key = imagepool::add(data);
            if (!key.isEmpty()) {
                m_editor.modifyTable(cell->table, [&cell, &key](TableObject& t) { t.setCellImage(cell->row, cell->column, key); }, tr("Foto in die Tabelle"));
                return cell->table;
            }
        }
    }
    if (m_canvas.toolId() != ToolId::Pick)
        m_canvas.setTool(ToolId::Pick);
    return m_editor.importImage(data, at, name);
}

bool SimpleSidebar::isPhotoFrame(const SuperClipObject& clip)
{
    // Leer oder mit genau einem Bild: ein abgelegtes Foto ersetzt den Inhalt
    const QList<const DrawObject*> contents = clip.contents();
    return contents.isEmpty() || (contents.size() == 1 && node_cast<ImageObject>(contents.first()));
}

NodeId SimpleSidebar::selectedPhotoFrame() const
{
    const QList<const DrawObject*> selection = m_editor.selectedObjects();
    if (selection.size() != 1)
        return InvalidNodeId;
    const DrawObject* o = selection.first();
    if (const auto* clip = node_cast<SuperClipObject>(o))
        return isPhotoFrame(*clip) ? clip->id() : InvalidNodeId;
    if (node_cast<GroupObject>(o)) {
        // Polaroid: Karte und Rahmen als Gruppe
        NodeId found = InvalidNodeId;
        for (int i = 0; i < o->childCount(); ++i)
            if (const auto* clip = node_cast<SuperClipObject>(o->child(i)); clip && isPhotoFrame(*clip)) {
                if (found != InvalidNodeId)
                    return InvalidNodeId; // mehrere: unklar
                found = clip->id();
            }
        return found;
    }
    return InvalidNodeId;
}

NodeId SimpleSidebar::importTargetFrame() const
{
    if (const NodeId selected = selectedPhotoFrame(); selected != InvalidNodeId)
        return selected;
    if (!m_editor.selectedObjects().isEmpty())
        return InvalidNodeId; // etwas anderes gewählt: frei auf die Seite
    const QList<NodeId> empty = placeholderFrames();
    return empty.size() == 1 ? empty.first() : InvalidNodeId; // mehrere leere: unklar, welcher
}

NodeId SimpleSidebar::photoFrameAt(const QPointF& doc) const
{
    const QList<const DrawObject*> objects = m_editor.pickableObjects();
    const double tolerance = m_canvas.pixelsToDoc(3.0);
    for (auto it = objects.rbegin(); it != objects.rend(); ++it) {
        if (const NodeId id = frameIn(**it, doc, tolerance))
            return id;
        if ((*it)->hitTest(doc, tolerance, true))
            return InvalidNodeId; // ein anderes Objekt liegt darüber
    }
    return InvalidNodeId;
}

void SimpleSidebar::dropOnCanvas(const QMimeData* mime, const QPointF& doc)
{
    const QString payload = QString::fromUtf8(mime->data(mimeFormat()));
    const QString kind = payload.section(QLatin1Char(':'), 0, 0);
    const QString value = payload.section(QLatin1Char(':'), 1);
    if (kind == QLatin1String("shape") || kind == QLatin1String("frame")) {
        if (insertElement(value, doc) != InvalidNodeId)
            simple::Usage::instance().noteUsed(QStringLiteral("elemente"), value); // «Zuletzt verwendet»
    } else if (kind == QLatin1String("text")) {
        insertText(value, doc);
    } else if (kind == QLatin1String("photo")) {
        if (auto* search = qobject_cast<simple::ImageSearchRegister*>(registerWidget(QStringLiteral("bildersuche"))))
            search->insertHit(value.toInt(), doc, photoFrameAt(doc));
    } else if (kind == QLatin1String("docimage")) {
        if (auto* photos = qobject_cast<simple::PhotosRegister*>(registerWidget(QStringLiteral("fotos"))))
            photos->insertDocumentImage(value, doc, photoFrameAt(doc));
    } else if (kind == QLatin1String("layout")) {
        // Nach dem Ablegen (die Frage ist ein eigenes Fenster; nicht mitten im Ziehen öffnen)
        QTimer::singleShot(0, this, [this, value] { applyLayout(value); });
    }
}

bool SimpleSidebar::applyLayout(const QString& id)
{
    const basiclayout::Layout* layout = basiclayout::find(id);
    if (!layout)
        return false;
    if (m_canvas.toolId() != ToolId::Pick)
        m_canvas.setTool(ToolId::Pick);
    const QString name = basiclayout::name(*layout);
    bool replace = false;
    if (m_editor.pageHasEditableObjects()) {
        simple::LayoutMode mode = simple::layoutMode();
        if (mode == simple::LayoutMode::Ask) {
            QMessageBox box(window());
            box.setObjectName(QStringLiteral("simpleLayoutQuestion"));
            box.setProperty("helpTopic", helpTopic(QStringLiteral("layouts")));
            box.setWindowTitle(tr("Layout anwenden"));
            box.setIconPixmap(icon(QStringLiteral("pages-grid")).pixmap(48, 48));
            box.setTextFormat(Qt::RichText);
            box.setText(QStringLiteral("<b>%1</b>").arg(tr("Auf dieser Seite liegt schon etwas.").toHtmlEscaped()));
            box.setInformativeText(tr("Soll das Layout «%1» dazukommen, oder soll es die Seite ersetzen?").arg(name));
            QPushButton* add = box.addButton(tr("Layout hinzufügen"), QMessageBox::AcceptRole);
            add->setObjectName(QStringLiteral("simpleLayoutAdd"));
            add->setToolTip(tr("Das Layout kommt über die Objekte der Seite; nichts geht verloren"));
            QPushButton* replaceButton = box.addButton(tr("Seite ersetzen"), QMessageBox::DestructiveRole);
            replaceButton->setObjectName(QStringLiteral("simpleLayoutReplace"));
            replaceButton->setToolTip(tr("Die Objekte der Seite fallen weg (Rückgängig holt sie zurück); der gesperrte Hintergrund bleibt"));
            QPushButton* cancel = box.addButton(tr("Abbrechen"), QMessageBox::RejectRole);
            cancel->setObjectName(QStringLiteral("simpleLayoutCancel"));
            box.setDefaultButton(add);
            box.setEscapeButton(cancel);
            auto* dontAsk = new QCheckBox(tr("Nicht mehr fragen"), &box);
            dontAsk->setObjectName(QStringLiteral("simpleLayoutDontAsk"));
            dontAsk->setToolTip(tr("Wieder fragen lässt sich unten im Register «Layouts»"));
            box.setCheckBox(dontAsk);
            box.exec();
            if (box.clickedButton() == add)
                mode = simple::LayoutMode::Add;
            else if (box.clickedButton() == replaceButton)
                mode = simple::LayoutMode::Replace;
            else
                return false;
            if (dontAsk->isChecked()) {
                simple::setLayoutMode(mode);
                if (auto* layouts = qobject_cast<simple::LayoutsRegister*>(registerWidget(QStringLiteral("layouts"))))
                    layouts->updateModeLabel();
            }
        }
        replace = mode == simple::LayoutMode::Replace;
    }
    std::vector<std::unique_ptr<DrawObject>> objects = simple::makeLayout(id, m_editor);
    const QList<Guide> guides = m_layoutGuides ? simple::layoutGuides(objects, m_editor.currentPage().size()) : QList<Guide>();
    if (m_editor.applyPageLayout(std::move(objects), replace, tr("Layout «%1»").arg(name), guides).isEmpty())
        return false;
    simple::Usage::instance().noteUsed(QStringLiteral("layouts"), id); // «Zuletzt verwendet»
    emit layoutApplied(id);
    if (m_hooks.message)
        m_hooks.message(basiclayout::photoCount(*layout) > 0
                            ? tr("Layout «%1»: Fotos auf die grauen Felder ziehen, Texte mit einem Doppelklick ändern.").arg(name)
                            : tr("Layout «%1»: Texte mit einem Doppelklick ändern.").arg(name));
    return true;
}

QString SimpleSidebar::railDensity() const
{
    return m_rail->property("density").toString();
}

void SimpleSidebar::fitRail()
{
    const int available = m_railScroll->viewport()->height();
    if (available <= 0 || available == m_railHeight)
        return;
    m_railHeight = available;
    // Die grösste Dichte, bei der alle Knöpfe Platz haben (sonst die kleinste; die Leiste rollt dann)
    auto apply = [this](const QString& density) {
        const bool normal = density == QLatin1String("normal"), tight = density == QLatin1String("tight");
        m_rail->setProperty("density", density);
        m_railLayout->setContentsMargins(kRailMargin, normal ? 8 : 4, kRailMargin, normal ? 8 : 4);
        for (const QString& id : std::as_const(m_order)) {
            QToolButton* b = m_registers.value(id).button;
            b->setIconSize(normal ? QSize(24, 24) : QSize(20, 20));
            b->setToolButtonStyle(tight ? Qt::ToolButtonIconOnly : Qt::ToolButtonTextUnderIcon);
            b->setMinimumHeight(normal ? 54 : tight ? 34 : 44);
            b->setStyleSheet(QString());
            b->style()->unpolish(b);
            b->style()->polish(b);
            // Name zu breit (lange Wörter, Übersetzungen): kleinere Schrift für diesen Knopf statt abgeschnitten
            if (!tight) {
                const int room = kRailWidth - 2 * kRailMargin - 4;
                QFont f = b->font();
                int px = QFontInfo(f).pixelSize();
                const int start = px;
                while (px > 8 && QFontMetrics(f).horizontalAdvance(b->text()) > room)
                    f.setPixelSize(--px);
                if (px != start)
                    b->setStyleSheet(QStringLiteral("font-size: %1px;").arg(px));
            }
            b->updateGeometry();
        }
        m_railLayout->invalidate();
        return m_railLayout->minimumSize().height();
    };
    for (const QString& density : {QStringLiteral("normal"), QStringLiteral("compact"), QStringLiteral("tight")})
        if (apply(density) <= available)
            break;
}

bool SimpleSidebar::eventFilter(QObject* watched, QEvent* event)
{
    if (m_railScroll && watched == m_railScroll->viewport()) {
        if (event->type() == QEvent::Resize)
            fitRail();
        return false;
    }
    if (watched != &m_canvas)
        return QDockWidget::eventFilter(watched, event);
    if (event->type() == QEvent::Resize && m_placeholders) { // (Platzhalter: Kind der Zeichenfläche)
        m_placeholders->setGeometry(m_canvas.rect());
        m_placeholders->raise();
        return false;
    }
    switch (event->type()) {
    case QEvent::DragEnter:
    case QEvent::DragMove:
    case QEvent::Drop:
    case QEvent::MouseButtonDblClick:
        break;
    default:
        return false;
    }
    if (!simpleActive())
        return false;
    switch (event->type()) {
    case QEvent::DragEnter:
    case QEvent::DragMove: {
        auto* e = static_cast<QDragMoveEvent*>(event);
        const QMimeData* mime = e->mimeData();
        if (mime->hasFormat(mimeFormat())) {
            e->acceptProposedAction();
            return true;
        }
        // Bild auf einen Fotorahmen oder eine Bildzelle einer Tabelle: annehmen (sonst entscheidet die Zeichenfläche)
        const QPointF at = m_canvas.toDoc(e->position());
        if ((!droppedImages(mime).isEmpty() || mime->hasImage())
            && (photoFrameAt(at) != InvalidNodeId || simple::tables::pictureCellAt(m_editor.pickableObjects(), at, m_canvas.pixelsToDoc(3.0)))) {
            e->acceptProposedAction();
            return true;
        }
        return false;
    }
    case QEvent::Drop: {
        auto* e = static_cast<QDropEvent*>(event);
        const QMimeData* mime = e->mimeData();
        const QPointF doc = m_canvas.toDoc(e->position());
        if (mime->hasFormat(mimeFormat())) {
            e->acceptProposedAction();
            dropOnCanvas(mime, doc);
            m_canvas.activateWindow();
            m_canvas.setFocus();
            return true;
        }
        auto dropped = [mime](QByteArray& data, QString& name) {
            if (const QStringList files = droppedImages(mime); !files.isEmpty()) {
                QFile f(files.first());
                if (f.open(QIODevice::ReadOnly))
                    data = f.readAll();
                name = QFileInfo(files.first()).fileName();
            } else if (mime->hasImage()) {
                data = imagepool::encoded(imagepool::addImage(qvariant_cast<QImage>(mime->imageData())));
            }
        };
        if (const NodeId frame = photoFrameAt(doc); frame != InvalidNodeId) {
            QByteArray data;
            QString name;
            dropped(data, name);
            if (!data.isEmpty() && m_editor.fillPhotoFrame(frame, data, name, tr("Foto in den Rahmen")) != InvalidNodeId) {
                e->acceptProposedAction();
                m_canvas.activateWindow();
                m_canvas.setFocus();
                return true;
            }
        }
        // Bildzelle einer Tabelle (insertImage füllt sie, ein Rückgängig-Schritt)
        if (simple::tables::pictureCellAt(m_editor.pickableObjects(), doc, m_canvas.pixelsToDoc(3.0))) {
            QByteArray data;
            QString name;
            dropped(data, name);
            if (!data.isEmpty() && insertImage(data, name, doc) != InvalidNodeId) {
                e->acceptProposedAction();
                m_canvas.activateWindow();
                m_canvas.setFocus();
                return true;
            }
        }
        return false;
    }
    case QEvent::MouseButtonDblClick: {
        // Doppelklick auf einen gefüllten Fotorahmen: Foto im Rahmen verschieben (SuperClip bearbeiten)
        auto* e = static_cast<QMouseEvent*>(event);
        if (e->button() != Qt::LeftButton || m_canvas.toolId() != ToolId::Pick || m_editor.editedSuperClip() != InvalidNodeId)
            return false;
        const NodeId frame = photoFrameAt(m_canvas.toDoc(e->position()));
        const auto* clip = m_editor.document().findAs<SuperClipObject>(frame);
        if (!clip || clip->contents().isEmpty())
            return false;
        return m_editor.beginSuperClipEdit(frame);
    }
    default:
        return false;
    }
}

} // namespace vek
