#include "SimpleColorPopup.h"

#include "ColorDialog.h"
#include "DocumentPalette.h"
#include "Editor.h"
#include "Icons.h"
#include "Theme.h"

#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QScreen>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

constexpr int kColumns = 8;
constexpr int kSwatch = 26;

QIcon swatchIcon(const Color& c)
{
    QPixmap pm(kSwatch - 6, kSwatch - 6);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor(0, 0, 0, 90), 1));
    p.setBrush(c.toQColor());
    p.drawRoundedRect(QRectF(0.5, 0.5, pm.width() - 1, pm.height() - 1), 3, 3);
    return QIcon(pm);
}

} // namespace

SimpleColorPopup::SimpleColorPopup(Editor& editor, const QString& title, bool allowNone, QWidget* parent)
    : QFrame(parent, Qt::Popup), m_editor(editor), m_title(title), m_allowNone(allowNone)
{
    setObjectName(QStringLiteral("simpleColorPopup"));
    setAttribute(Qt::WA_DeleteOnClose);
    setFrameShape(QFrame::StyledPanel);
    static const QString kSheet = QStringLiteral(R"(
        QFrame#simpleColorPopup { background: @menu; border: 1px solid @menuBorder; border-radius: 6px; }
        QFrame#simpleColorPopup QLabel { color: @mutedText; }
        QFrame#simpleColorPopup QToolButton { border: 1px solid transparent; border-radius: 4px; padding: 1px; background: transparent; }
        QFrame#simpleColorPopup QToolButton:hover { border-color: @accent; background: @hover; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });
    rebuild();
}

QList<Color> SimpleColorPopup::basicColors()
{
    return {Color(255, 255, 255), Color(0, 0, 0),     Color(77, 77, 77),    Color(153, 153, 153), Color(214, 58, 38),
            Color(242, 121, 58),  Color(255, 209, 102), Color(47, 138, 76), Color(47, 127, 216),  Color(36, 27, 70),
            Color(110, 58, 120),  Color(255, 153, 204)};
}

void SimpleColorPopup::rebuild()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 8, 10, 10);
    layout->setSpacing(4);
    // Hausfarben: nur die, die als Farbstil im Dokument stehen (dann bleibt der Verweis), sonst als Wert
    m_ci = m_editor.ciLink().namedColors();
    if (!m_ci.isEmpty())
        addSwatches(layout, tr("Hausfarben"), m_ci, true);
    // Dokumentpalette und die im Dokument verwendeten Farben (ohne die Hausfarben)
    m_document.clear();
    auto addDocument = [this](const Color& c) {
        for (const auto& [name, ci] : std::as_const(m_ci))
            if (ci == c)
                return;
        if (!m_document.contains(c) && m_document.size() < kColumns * 2)
            m_document << c;
    };
    for (const Color& c : m_editor.document().paletteColors())
        addDocument(c);
    for (const Color& c : DocumentPalette::documentColors(m_editor.document()))
        addDocument(c);
    if (!m_document.isEmpty()) {
        QList<std::pair<QString, Color>> named;
        for (const Color& c : std::as_const(m_document))
            named.append({c.toHex(), c});
        addSwatches(layout, tr("Dokumentfarben"), named, false);
    }
    QList<std::pair<QString, Color>> basic;
    for (const Color& c : basicColors())
        basic.append({c.toHex(), c});
    addSwatches(layout, tr("Grundfarben"), basic, false);

    auto* row = new QHBoxLayout;
    row->setSpacing(6);
    if (m_allowNone) {
        auto* none = new QPushButton(icon(QStringLiteral("fill-none")), tr("Keine"), this);
        none->setObjectName(QStringLiteral("noColor"));
        connect(none, &QPushButton::clicked, this, [this] {
            close();
            emit colorChosen(std::nullopt, QString());
        });
        row->addWidget(none);
    }
    auto* more = new QPushButton(icon(QStringLiteral("color-models")), tr("Weitere Farben …"), this);
    more->setObjectName(QStringLiteral("moreColors"));
    connect(more, &QPushButton::clicked, this, [this] {
        // Erst schliessen: der Farbdialog ist modal; sein Elternteil ist das Hauptfenster
        QWidget* owner = parentWidget() ? parentWidget()->window() : nullptr;
        const QString title = m_title;
        Editor* editor = &m_editor;
        const QList<const DrawObject*> sel = editor->selectedObjects();
        Color initial(0, 0, 0);
        if (!sel.isEmpty())
            if (const std::optional<Color> c = sel.first()->style().fill.representativeColor())
                initial = *c;
        hide();
        if (const std::optional<Color> c = ColorDialog::getColor(owner, title, initial))
            emit colorChosen(*c, QString());
        close();
    });
    row->addWidget(more);
    row->addStretch(1);
    layout->addLayout(row);
}

void SimpleColorPopup::addSwatches(QVBoxLayout* into, const QString& heading, const QList<std::pair<QString, Color>>& colors, bool ci)
{
    auto* label = new QLabel(heading, this);
    QFont f = label->font();
    f.setWeight(QFont::DemiBold);
    label->setFont(f);
    into->addWidget(label);
    auto* grid = new QGridLayout;
    grid->setSpacing(2);
    for (int i = 0; i < colors.size(); ++i) {
        const auto& [name, color] = colors[i];
        auto* b = new QToolButton(this);
        b->setObjectName(ci ? QStringLiteral("ciColor") : QStringLiteral("color"));
        b->setProperty("color", color.toHex());
        b->setProperty("ciName", ci ? name : QString());
        b->setIcon(swatchIcon(color));
        b->setIconSize(QSize(kSwatch - 6, kSwatch - 6));
        b->setFixedSize(kSwatch + 4, kSwatch + 4);
        b->setToolTip(ci ? tr("%1 (Hausfarbe, %2)").arg(name, color.toHex()) : color.toHex());
        b->setAccessibleName(ci ? name : color.toHex());
        connect(b, &QToolButton::clicked, this, [this, color, name, ci] {
            close();
            emit colorChosen(color, ci ? name : QString());
        });
        grid->addWidget(b, i / kColumns, i % kColumns);
    }
    grid->setColumnStretch(kColumns, 1); // linksbündig, auch mit wenigen Farben
    into->addLayout(grid);
}

void SimpleColorPopup::popup(QWidget* anchor)
{
    adjustSize();
    QPoint pos = anchor->mapToGlobal(QPoint(0, anchor->height() + 2));
    if (const QScreen* screen = anchor->screen()) {
        const QRect avail = screen->availableGeometry();
        if (pos.y() + height() > avail.bottom())
            pos.setY(anchor->mapToGlobal(QPoint(0, 0)).y() - height() - 2);
        pos.setX(std::clamp(pos.x(), avail.left(), std::max(avail.left(), avail.right() - width())));
    }
    move(pos);
    show();
}

} // namespace vek
