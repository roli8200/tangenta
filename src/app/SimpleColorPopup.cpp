#include "SimpleColorPopup.h"

#include "ColorDialog.h"
#include "DocumentPalette.h"
#include "Editor.h"
#include "Icons.h"
#include "SimpleStyles.h"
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
        QFrame#simpleColorPopup QToolButton#replaceEverywhere { padding: 2px 6px; color: @menuText; }
        QFrame#simpleColorPopup QToolButton#replaceEverywhere:checked { border-color: @accent; background: @checked; }
        QFrame#simpleColorPopup QLabel#replaceEverywhereHint { color: @accent; font-size: 11px; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });
    rebuild();
}

QList<Color> SimpleColorPopup::basicColors()
{
    // Je Spalte ein Farbton (Rot, Orange, Gelb, Grün, Türkis, Blau, Violett, Rosa), je Zeile eine Stufe; zuoberst Grautöne
    // (ROKA 17.12.2026: dreimal so viele wie die früheren zwölf, die alle dabei sind)
    static const quint32 values[] = {
        0xffffff, 0xf2f2f2, 0xd9d9d9, 0x999999, 0x4d4d4d, 0x262626, 0x000000, 0xf4f1ea, // Grautöne
        0xfbd3cf, 0xfde2c8, 0xfff2c2, 0xd5ecd9, 0xcfeeee, 0xd3e5f8, 0xe2d8f0, 0xffd6ea, // hell
        0xd63a26, 0xf2793a, 0xffd166, 0x2f8a4c, 0x1a9e9a, 0x2f7fd8, 0x6e3a78, 0xff99cc, // kräftig
        0x9b2418, 0xb2531c, 0xc99a1d, 0x1f5c33, 0x0f6664, 0x1d4f8c, 0x4a2560, 0xb0416f, // tief
        0x5a1610, 0x6b3410, 0x6e5410, 0x13361f, 0x0b3b3a, 0x0f2a4d, 0x241b46, 0x5e1f3c, // dunkel
    };
    QList<Color> out;
    for (const quint32 v : values)
        out << Color(std::uint8_t(v >> 16), std::uint8_t(v >> 8), std::uint8_t(v));
    return out;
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
    // Fotofarben: Hauptfarben der Bilder im Dokument (ROKA 16.12.2026, Teil B)
    m_photos = simple::docstyle::photoColors(m_editor, kColumns);
    if (!m_photos.isEmpty()) {
        QList<std::pair<QString, Color>> named;
        for (const Color& c : std::as_const(m_photos))
            named.append({c.toHex(), c});
        addSwatches(layout, tr("Fotofarben"), named, false);
    }
    QList<std::pair<QString, Color>> basic;
    for (const Color& c : basicColors())
        basic.append({c.toHex(), c});
    addSwatches(layout, tr("Grundfarben"), basic, false);
    // «Überall ändern»: Hinweis über den Knöpfen, sichtbar, solange der Schalter an ist
    m_replaceHint = new QLabel(this);
    m_replaceHint->setObjectName(QStringLiteral("replaceEverywhereHint"));
    m_replaceHint->setWordWrap(true);
    m_replaceHint->hide();
    layout->addWidget(m_replaceHint);

    auto* row = new QHBoxLayout;
    row->setSpacing(6);
    if (m_allowNone) {
        auto* none = new QPushButton(icon(QStringLiteral("fill-none")), tr("Keine"), this);
        none->setObjectName(QStringLiteral("noColor"));
        connect(none, &QPushButton::clicked, this, [this] { choose(std::nullopt, QString()); });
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
        if (m_replaceFrom)
            initial = *m_replaceFrom;
        hide();
        if (const std::optional<Color> c = ColorDialog::getColor(owner, title, initial))
            choose(*c, QString());
        close();
    });
    row->addWidget(more);
    row->addStretch(1);
    // «Überall ändern»: erst sichtbar, wenn die bisherige Farbe im Dokument vorkommt (setReplaceSource)
    m_replace = new QToolButton(this);
    m_replace->setObjectName(QStringLiteral("replaceEverywhere"));
    m_replace->setIcon(icon(QStringLiteral("fx-adjust-replacecolors")));
    m_replace->setText(tr("Überall ändern"));
    m_replace->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_replace->setCheckable(true);
    m_replace->hide();
    connect(m_replace, &QToolButton::toggled, this, [this](bool on) {
        if (m_replaceFrom)
            m_replaceHint->setText(tr("Die gewählte Farbe ersetzt %1 überall im Dokument: alle Seiten, Flächen, Konturen, Verläufe und Text.")
                                       .arg(m_replaceFrom->toHex().toUpper()));
        m_replaceHint->setVisible(on);
        adjustSize();
    });
    row->addWidget(m_replace);
    layout->addLayout(row);
}

void SimpleColorPopup::setReplaceSource(const std::optional<Color>& from)
{
    m_replaceFrom = from ? std::optional<Color>(Color(from->r, from->g, from->b)) : std::nullopt;
    const bool usable = m_replaceFrom && simple::docstyle::foreignColorsAllowed(m_editor)
                        && simple::docstyle::colorUsage(m_editor, *m_replaceFrom).objects > 0;
    m_replace->setVisible(usable);
    m_replace->setToolTip(usable ? tr("%1 nicht nur hier, sondern überall im Dokument durch die gewählte Farbe ersetzen").arg(m_replaceFrom->toHex().toUpper())
                                 : QString());
    if (!usable)
        m_replace->setChecked(false);
    adjustSize();
}

bool SimpleColorPopup::replaceEverywhere() const
{
    return m_replace && m_replace->isVisible() && m_replace->isChecked();
}

void SimpleColorPopup::setReplaceEverywhere(bool on)
{
    if (m_replace && m_replace->isVisible())
        m_replace->setChecked(on);
}

void SimpleColorPopup::choose(const std::optional<Color>& color, const QString& ciName)
{
    // Überall ändern: die bisherige Farbe auf allen Seiten ersetzen (fragt bei Hausfarben des CI); «Keine» gibt es dort nicht
    if (replaceEverywhere() && color && m_replaceFrom) {
        const Color from = *m_replaceFrom;
        QWidget* owner = parentWidget() ? parentWidget()->window() : nullptr;
        Editor* editor = &m_editor;
        hide();
        int changed = 0;
        const bool done = simple::docstyle::replaceColorAsking(*editor, from, *color, owner, &changed);
        if (done)
            emit replacedEverywhere(changed);
        close();
        return;
    }
    close();
    emit colorChosen(color, ciName);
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
        connect(b, &QToolButton::clicked, this, [this, color, name, ci] { choose(color, ci ? name : QString()); });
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
