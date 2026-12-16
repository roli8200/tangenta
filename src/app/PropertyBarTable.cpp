// Tabellen in der Eigenschaftsleiste (ROKA 15.12.2026): «Einfach» bekommt eine kurze Leiste mit Stil, Farbe und Linien,
// «Fortgeschritten» nach den typeigenen Feldern den Knopf «Tabellenstil». Beide öffnen dasselbe Menü: Stile (Linien,
// Streifen, Rahmen, Abgerundet …), Titel-, Kopf- und Summenzeile, erste Spalte, Akzentfarbe.
#include "PropertyBar.h"

#include "Canvas.h"
#include "ColorDialog.h"
#include "Editor.h"
#include "Icons.h"
#include "SimpleColorPopup.h"
#include "SimpleElements.h"
#include "SimpleTables.h"
#include "TableObject.h"

#include <QActionGroup>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QToolButton>

namespace vek {

namespace {

const TableObject* selectedTable(const Editor& editor)
{
    const QList<const DrawObject*> objects = editor.selectedObjects();
    return objects.size() == 1 ? node_cast<TableObject>(objects.first()) : nullptr;
}

// Akzentfarbe für eine Tabelle ohne Stil: Hauptfarbe des Dokuments (CI) bzw. das Petrol der Elemente
Color fallbackAccent(const Editor& editor)
{
    return simple::elementColors(editor).primary;
}

// Bild des gewählten Stils mit Häkchen-Marke (im hellen Schema zeigt das Menü bei Einträgen mit Bild kein Häkchen)
QIcon markedIcon(const QIcon& icon, const QSize& size)
{
    QPixmap pm = icon.pixmap(size, 2.0);
    pm.setDevicePixelRatio(2.0);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const double d = size.height() * 0.56;
    const QRectF badge(size.width() - d, size.height() - d, d, d);
    p.setPen(QPen(Qt::white, 1.2));
    p.setBrush(QColor(0x1f, 0x8a, 0x4c));
    p.drawEllipse(badge.adjusted(0.6, 0.6, -0.6, -0.6));
    QPainterPath tick;
    tick.moveTo(badge.left() + d * 0.28, badge.top() + d * 0.52);
    tick.lineTo(badge.left() + d * 0.44, badge.top() + d * 0.68);
    tick.lineTo(badge.left() + d * 0.74, badge.top() + d * 0.34);
    p.setPen(QPen(Qt::white, std::max(1.2, d * 0.14), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawPath(tick);
    p.end();
    return QIcon(pm);
}

} // namespace

void PropertyBar::fillTableStyleMenu(QMenu* menu, QWidget* anchor, bool compact)
{
    menu->clear();
    qDeleteAll(menu->findChildren<QActionGroup*>(Qt::FindDirectChildrenOnly));
    const TableObject* table = selectedTable(m_editor);
    if (!table)
        return;
    const NodeId id = table->id();
    const TableObject::Look look = table->look();
    const Color accent = look.accent.value_or(fallbackAccent(m_editor));
    const double pt = table->textFormat().sizePt;
    auto change = [this, id](const std::function<void(TableObject::Look&)>& fn, const QString& label) {
        m_editor.modifyObject(id, [&fn](DrawObject& o) {
            if (auto* t = node_cast<TableObject>(&o)) {
                TableObject::Look l = t->look();
                fn(l);
                t->setLook(l);
            }
        }, label);
        refresh();
    };
    // Stile mit Bildchen in der Akzentfarbe
    const QString current = simple::tables::styleOf(look);
    auto* group = new QActionGroup(menu);
    for (const simple::tables::StylePreset& s : simple::tables::stylePresets()) {
        const QIcon styleIcon = simple::tables::styleIcon(s.id, accent, QSize(28, 22));
        QAction* a = menu->addAction(current == s.id ? markedIcon(styleIcon, QSize(28, 22)) : styleIcon, s.name);
        a->setObjectName(QStringLiteral("tableStyle-") + s.id);
        a->setCheckable(true);
        a->setChecked(current == s.id);
        group->addAction(a);
        const QString styleId = s.id;
        connect(a, &QAction::triggered, this, [change, styleId, accent, pt] {
            change([&](TableObject::Look& l) { l = simple::tables::applyStyle(styleId, l, accent, pt); }, tr("Tabellenstil"));
        });
    }
    menu->addSeparator();
    // Aufbau: welche Zeilen hervorgehoben sind (gilt, solange ein Stil mit Farbe gewählt ist)
    struct Toggle {
        QString name;
        QString text;
        bool on;
        std::function<void(TableObject::Look&, bool)> set;
    };
    const QList<Toggle> toggles{
        {QStringLiteral("title"), tr("Titelzeile"), look.titleRows > 0, [](TableObject::Look& l, bool on) { l.titleRows = on ? 1 : 0; }},
        {QStringLiteral("header"), tr("Kopfzeile"), look.headerRows > 0, [](TableObject::Look& l, bool on) { l.headerRows = on ? 1 : 0; }},
        {QStringLiteral("bands"), tr("Streifen"), look.bands, [](TableObject::Look& l, bool on) { l.bands = on; }},
        {QStringLiteral("total"), tr("Summenzeile"), look.totalRows > 0, [](TableObject::Look& l, bool on) { l.totalRows = on ? 1 : 0; }},
        {QStringLiteral("firstColumn"), tr("Erste Spalte hervorheben"), look.firstColumn, [](TableObject::Look& l, bool on) { l.firstColumn = on; }},
        {QStringLiteral("rounded"), tr("Ecken abrunden"), look.radius > 0.0,
         [pt](TableObject::Look& l, bool on) { l.radius = on ? pt * 25.4 / 72.0 * 0.9 : 0.0; }},
    };
    for (const Toggle& t : toggles) {
        QAction* a = menu->addAction(t.text);
        a->setObjectName(QStringLiteral("tableLook-") + t.name);
        a->setCheckable(true);
        a->setChecked(t.on && look.active());
        const auto set = t.set;
        connect(a, &QAction::triggered, this, [change, set, accent](bool on) {
            change([&](TableObject::Look& l) {
                if (!l.accent)
                    l.accent = accent; // ein Schalter macht aus der schlichten Tabelle eine gestaltete
                set(l, on);
            }, tr("Tabellenstil"));
        });
    }
    menu->addSeparator();
    QAction* color = menu->addAction(simple::tables::styleIcon(QStringLiteral("rows"), accent, QSize(28, 22)), tr("Akzentfarbe …"));
    color->setObjectName(QStringLiteral("tableAccent"));
    connect(color, &QAction::triggered, this, [this, anchor, compact, change, accent] {
        auto apply = [change](const Color& c) {
            change([&c](TableObject::Look& l) {
                l.accent = c;
                if (l.titleRows <= 0 && l.headerRows <= 0)
                    l.headerRows = 1;
            }, tr("Tabellenfarbe"));
        };
        if (compact) {
            auto* popup = new SimpleColorPopup(m_editor, tr("Farbe der Tabelle"), false, anchor);
            connect(popup, &SimpleColorPopup::colorChosen, this, [apply](std::optional<Color> c, const QString&) {
                if (c)
                    apply(*c);
            });
            popup->popup(anchor);
        } else if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Farbe der Tabelle"), accent)) {
            apply(*c);
        }
    });
}

QToolButton* PropertyBar::addTableStyleButton(bool compact)
{
    QToolButton* b = compact ? addCompactButton(QString(), tr("Stil"), tr("Tabellenstil: Kopf, Streifen, Linien und Farbe"), {})
                             : addButton(QString(), tr("Tabellenstil: Kopf, Streifen, Linien und Farbe"), {});
    b->setObjectName(compact ? QStringLiteral("compactTableStyle") : QStringLiteral("tableStyle"));
    b->setPopupMode(QToolButton::InstantPopup);
    if (compact)
        b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    auto* menu = new QMenu(b);
    menu->setObjectName(QStringLiteral("tableStyleMenu"));
    connect(menu, &QMenu::aboutToShow, this, [this, menu, b, compact] { fillTableStyleMenu(menu, b, compact); });
    b->setMenu(menu);
    m_refreshers.append([this, b, compact] {
        if (const TableObject* t = selectedTable(m_editor)) {
            const Color accent = t->look().accent.value_or(fallbackAccent(m_editor));
            const QString style = simple::tables::styleOf(t->look());
            b->setIcon(simple::tables::styleIcon(style.isEmpty() ? QStringLiteral("rows") : style, accent, compact ? QSize(28, 22) : QSize(24, 18)));
            b->setEnabled(!m_editor.isLocked(t->id()));
        }
    });
    return b;
}

void PropertyBar::buildTableSection()
{
    addSeparator();
    addTableStyleButton(false);
}

void PropertyBar::buildCompactTable()
{
    // Stil (Menü), Farbe der Tabelle, Farbe der Linien, Transparenz; Zellen bearbeitet ein Doppelklick
    addTableStyleButton(true);
    QToolButton* color = addCompactButton(QString(), tr("Farbe"), tr("Farbe der Tabelle (Kopf, Titel und Streifen)"), {});
    color->setObjectName(QStringLiteral("compactTableColor"));
    color->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    connect(color, &QToolButton::clicked, this, [this, color] {
        const TableObject* t = selectedTable(m_editor);
        if (!t)
            return;
        const NodeId id = t->id();
        auto* popup = new SimpleColorPopup(m_editor, tr("Farbe der Tabelle"), false, color);
        connect(popup, &SimpleColorPopup::colorChosen, this, [this, id](std::optional<Color> c, const QString&) {
            if (!c)
                return;
            m_editor.modifyObject(id, [&c](DrawObject& o) {
                if (auto* table = node_cast<TableObject>(&o)) {
                    TableObject::Look l = table->look();
                    l.accent = *c;
                    if (l.titleRows <= 0 && l.headerRows <= 0)
                        l.headerRows = 1;
                    table->setLook(l);
                }
            }, tr("Tabellenfarbe"));
            refresh();
        });
        popup->popup(color);
    });
    m_refreshers.append([this, color] {
        const TableObject* t = selectedTable(m_editor);
        if (!t)
            return;
        // Farbfeld wie bei Füllung und Kontur
        QPixmap pm(22, 22);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor(0, 0, 0, 110), 1));
        p.setBrush(t->look().accent ? t->look().accent->toQColor() : QColor(Qt::white));
        p.drawRoundedRect(QRectF(2.5, 2.5, 17, 17), 4, 4);
        p.end();
        color->setIcon(QIcon(pm));
        color->setEnabled(!m_editor.isLocked(t->id()));
    });
    QToolButton* lines = addCompactColorButton(tr("Linien"), tr("Farbe der Linien"), true, false);
    lines->setObjectName(QStringLiteral("compactTableLines"));
    buildCompactTransparency();
}

} // namespace vek
