#include "LanguagePicker.h"

#include "Document.h"
#include "Icons.h"
#include "LanguageBar.h"
#include "Languages.h"

#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QStyleOptionToolButton>
#include <QWidgetAction>

#include <functional>

namespace vek {

namespace {

const QColor kText(0x1d, 0x1f, 0x23);
const QColor kMuted(0x6b, 0x70, 0x79);
const QColor kBlue(0x2f, 0x6f, 0xcf);
const QColor kDarkBlue(0x1d, 0x3f, 0x73);

QString stateWord(int state)
{
    switch (Document::VariantState(state)) {
    case Document::VariantState::Original:
        return LanguagePicker::tr("Original");
    case Document::VariantState::Copy:
        return LanguagePicker::tr("noch nicht übersetzt");
    case Document::VariantState::Translated:
        return LanguagePicker::tr("übersetzt");
    case Document::VariantState::Outdated:
        return LanguagePicker::tr("veraltet");
    case Document::VariantState::Missing:
        return LanguagePicker::tr("fehlt");
    }
    return {};
}

// Zeile der Liste: Kürzel als Marke, Name, darunter der Zustand der aktuellen Seite, rechts ein Häkchen
class Row : public QWidget {
public:
    Row(const QString& code, int state, bool active, int page, QWidget* parent)
        : QWidget(parent), m_code(code), m_state(state), m_active(active), m_page(page)
    {
        setObjectName(QStringLiteral("languagePickerRow"));
        setAttribute(Qt::WA_Hover);
        setMouseTracking(true);
        setMinimumWidth(280);
        setFixedHeight(44);
        setCursor(Qt::PointingHandCursor);
    }
    std::function<void()> chosen;

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        if (underMouse()) {
            QPainterPath shape;
            shape.addRoundedRect(QRectF(rect()).adjusted(4.5, 1.5, -4.5, -1.5), 6, 6);
            p.fillPath(shape, QColor(0xe6, 0xee, 0xf9));
        }
        // Kürzel als Marke
        const QRectF badge(14, (height() - 22) / 2.0, 40, 22);
        QPainterPath pill;
        pill.addRoundedRect(badge, 5, 5);
        p.fillPath(pill, m_active ? kBlue : QColor(0xe2, 0xe7, 0xee));
        QFont small = font();
        small.setPointSizeF(small.pointSizeF() * 0.85);
        small.setWeight(QFont::DemiBold);
        p.setFont(small);
        p.setPen(m_active ? Qt::white : kDarkBlue);
        p.drawText(badge, Qt::AlignCenter, doclang::shortName(m_code));
        // Name und Zustand
        QFont name = font();
        name.setWeight(m_active ? QFont::DemiBold : QFont::Normal);
        p.setFont(name);
        p.setPen(kText);
        const int left = 66;
        const QFontMetrics nm(name);
        p.drawText(QPoint(left, height() / 2 - 2), doclang::displayName(m_code));
        QFont sub = font();
        sub.setPointSizeF(sub.pointSizeF() * 0.88);
        p.setFont(sub);
        const QIcon dot = LanguageBar::stateIcon(m_state);
        const bool original = Document::VariantState(m_state) == Document::VariantState::Original;
        int x = left;
        if (!original) {
            dot.paint(&p, QRect(left - 2, height() / 2 + 3, 12, 12));
            x += 13;
        }
        p.setPen(kMuted);
        p.drawText(QPoint(x, height() / 2 + 13),
                   original ? LanguagePicker::tr("Original") : LanguagePicker::tr("Seite %1: %2").arg(m_page + 1).arg(stateWord(m_state)));
        if (m_active) {
            // Häkchen
            p.setPen(QPen(kBlue, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            const double cx = width() - 24, cy = height() / 2.0;
            p.drawPolyline(QPolygonF{QPointF(cx - 6, cy), QPointF(cx - 2, cy + 4), QPointF(cx + 6, cy - 5)});
        }
        Q_UNUSED(nm);
    }
    void mouseReleaseEvent(QMouseEvent* event) override
    {
        if (event->button() == Qt::LeftButton && rect().contains(event->position().toPoint()) && chosen)
            chosen();
    }

private:
    QString m_code;
    int m_state;
    bool m_active;
    int m_page;
};

} // namespace

LanguagePicker::LanguagePicker(QWidget* parent) : QToolButton(parent)
{
    setObjectName(QStringLiteral("languageButton"));
    setCursor(Qt::PointingHandCursor);
    setPopupMode(QToolButton::InstantPopup);
    setAttribute(Qt::WA_Hover);
    m_menu = new QMenu(this);
    m_menu->setObjectName(QStringLiteral("languagePickerMenu"));
    // Runde Ecken ohne weisse Ecken dahinter
    m_menu->setAttribute(Qt::WA_TranslucentBackground);
    m_menu->setWindowFlag(Qt::FramelessWindowHint);
    m_menu->setStyleSheet(QStringLiteral(
        "QMenu#languagePickerMenu { background: #ffffff; border: 1px solid #c9ced6; border-radius: 8px; padding: 6px 0px; }"
        "QMenu#languagePickerMenu::item { padding: 7px 18px 7px 12px; margin: 0px 4px; border-radius: 6px; color: #1d1f23; }"
        "QMenu#languagePickerMenu::item:selected { background: #e6eef9; }"
        "QMenu#languagePickerMenu::separator { height: 1px; background: #e1e4e8; margin: 5px 10px; }"
        "QMenu#languagePickerMenu::icon { padding-left: 8px; }"));
    setMenu(m_menu);
    connect(m_menu, &QMenu::aboutToShow, this, &LanguagePicker::fill);
}

void LanguagePicker::sync(const Document& doc, int pageIndex, bool comparing)
{
    m_codes = doc.languages();
    m_active = doc.activeLanguage();
    m_page = pageIndex;
    m_comparing = comparing;
    m_states.clear();
    for (const QString& code : std::as_const(m_codes))
        m_states << int(doc.variantState(pageIndex, code));
    setToolTip(tr("Sprache: %1 – klicken, um die Sprache zu wählen").arg(doclang::displayName(m_active)));
    updateGeometry();
    update();
}

void LanguagePicker::fill()
{
    m_menu->clear();
    for (int i = 0; i < m_codes.size(); ++i) {
        const QString code = m_codes[i];
        auto* action = new QWidgetAction(m_menu);
        action->setData(code);
        auto* row = new Row(code, m_states.value(i), code == m_active, m_page, m_menu);
        row->chosen = [this, action] {
            action->trigger();
            m_menu->close();
        };
        action->setDefaultWidget(row);
        connect(action, &QAction::triggered, this, [this, code] { emit languageRequested(code); });
        m_menu->addAction(action);
    }
    m_menu->addSeparator();
    QAction* compare = m_menu->addAction(vek::icon(QStringLiteral("pages-multi")), tr("Nebeneinander vergleichen"));
    compare->setCheckable(true);
    compare->setChecked(m_comparing);
    connect(compare, &QAction::toggled, this, &LanguagePicker::compareToggled);
    m_menu->addAction(vek::icon(QStringLiteral("view-language")), tr("Neue Sprache …"), this, &LanguagePicker::addRequested);
}

QSize LanguagePicker::sizeHint() const
{
    QFont bold = font();
    bold.setWeight(QFont::DemiBold);
    const int code = QFontMetrics(bold).horizontalAdvance(doclang::shortName(m_active));
    const int name = fontMetrics().horizontalAdvance(doclang::displayName(m_active));
    return {10 + 16 + 6 + code + 6 + std::min(name, 170) + 8 + 10 + 10, std::max(22, fontMetrics().height() + 8)};
}

void LanguagePicker::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF box = QRectF(rect()).adjusted(0.5, 1.5, -0.5, -1.5);
    QPainterPath pill;
    pill.addRoundedRect(box, box.height() / 2, box.height() / 2);
    const bool hot = underMouse() || isDown() || m_menu->isVisible();
    p.fillPath(pill, hot ? QColor(0xd6, 0xe3, 0xf5) : QColor(0xe9, 0xf0, 0xfa));
    p.setPen(QPen(hot ? QColor(0x91, 0xaf, 0xd6) : QColor(0xb8, 0xcb, 0xe2), 1.0));
    p.drawPath(pill);
    int x = 10;
    vek::icon(QStringLiteral("view-language")).paint(&p, QRect(x, (height() - 16) / 2, 16, 16));
    x += 22;
    QFont bold = font();
    bold.setWeight(QFont::DemiBold);
    p.setFont(bold);
    p.setPen(kDarkBlue);
    const QString code = doclang::shortName(m_active);
    p.drawText(QRect(x, 0, width(), height()), Qt::AlignVCenter | Qt::AlignLeft, code);
    x += QFontMetrics(bold).horizontalAdvance(code) + 6;
    p.setFont(font());
    p.setPen(kText);
    const int right = width() - 22;
    p.drawText(QRect(x, 0, std::max(0, right - x), height()), Qt::AlignVCenter | Qt::AlignLeft,
               fontMetrics().elidedText(doclang::displayName(m_active), Qt::ElideRight, std::max(0, right - x)));
    // Pfeil nach oben (die Liste öffnet sich über der Leiste) bzw. unten
    const double cx = width() - 13, cy = height() / 2.0;
    p.setPen(QPen(kDarkBlue, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawPolyline(QPolygonF{QPointF(cx - 4, cy - 2), QPointF(cx, cy + 2), QPointF(cx + 4, cy - 2)});
}

} // namespace vek
