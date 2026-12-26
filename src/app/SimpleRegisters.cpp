// Register der Seitenleiste von «Einfach» (ROKA 14.12.2026, Etappe B1)
#include "SimpleRegisters.h"

#include "Canvas.h"
#include "CiDialogs.h"
#include "CurveObject.h"
#include "DocumentIO.h"
#include "DocumentPalette.h"
#include "Editor.h"
#include "EllipseObject.h"
#include "GroupObject.h"
#include "Icons.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "ImageSearch.h"
#include "ImageSearchDialog.h"
#include "ObjectManager.h"
#include "PageFormats.h"
#include "PerfectShape.h"
#include "PolygonObject.h"
#include "RectangleObject.h"
#include "SimpleElementsRegister.h"
#include "SimpleFontCombos.h"
#include "SimpleColorPopup.h"
#include "SimpleSidebar.h"
#include "SimpleWidgets.h"
#include "TemplatePages.h"
#include "SimpleUsage.h"
#include "SimpleStyles.h"
#include "SimpleTemplateDetail.h"
#include "StyleSheet.h"
#include "SuperClipObject.h"
#include "TableObject.h"
#include "TextObject.h"
#include "TemplatesEmptyState.h"
#include "Theme.h"

#include <QApplication>
#include <QTextLayout>
#include <QSettings>
#include <QMessageBox>
#include <QCheckBox>
#include <QDateTime>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QLocale>
#include <QMenu>
#include <QMimeData>
#include <QMouseEvent>
#include <QPointer>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollArea>
#include <QScrollBar>
#include <QSet>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace vek::simple {

namespace {

// Hinweistext in der Farbe des Farbschemas (auch nach dem Umschalten hell/dunkel)
void hintStyled(QWidget* w, const QString& extra = QString())
{
    theme::bind(w, [w, extra] { w->setStyleSheet(theme::hintStyle() + extra); });
}

} // namespace

namespace {

// Grosser Knopf: so hoch, wie Titel und umbrochene Beschreibung es brauchen (Höhe nach der Breite; ROKA 15.12.2026: «Der
// Text ist nicht sauber eingelayoutet.» – mit fester Höhe war die zweite Zeile der Beschreibung unten abgeschnitten)
class BigButton final : public QPushButton {
public:
    using QPushButton::QPushButton;
    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override { return std::max(minimumHeight(), layout()->totalHeightForWidth(width)); }
    // Nicht von der aktuellen Breite abhängig (sonst schaukeln sich Rollbereiche mit «Rollbalken nach Bedarf» auf); die
    // Höhe zur Breite kommt über heightForWidth
    QSize sizeHint() const override
    {
        const QSize s = layout()->totalSizeHint();
        return {s.width(), std::max(s.height(), minimumHeight())};
    }
    QSize minimumSizeHint() const override { return {layout()->totalMinimumSize().width(), minimumHeight()}; }
};

} // namespace

// Grosser Knopf mit Titel und Beschreibung (Mehr, Fotos, Marke): Symbol links mittig zum Text, gleicher Rand oben und unten
QPushButton* bigButton(const QString& title, const QString& description, const QIcon& ic, QWidget* parent)
{
    auto* b = new BigButton(parent);
    b->setObjectName(QStringLiteral("simpleBigButton"));
    b->setProperty("bigButton", true); // Stil (die Aufrufer geben dem Knopf meist einen eigenen Namen)
    b->setMinimumHeight(description.isEmpty() ? 40 : 52);
    QSizePolicy policy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    policy.setHeightForWidth(true);
    b->setSizePolicy(policy);
    b->setCursor(Qt::PointingHandCursor);
    auto* row = new QHBoxLayout(b);
    row->setContentsMargins(10, 8, 10, 8);
    row->setSpacing(10);
    if (!ic.isNull()) {
        auto* glyph = new QLabel(b);
        glyph->setObjectName(QStringLiteral("simpleBigButtonIcon"));
        glyph->setPixmap(ic.pixmap(22, 22));
        glyph->setFixedSize(22, 22);
        glyph->setAttribute(Qt::WA_TransparentForMouseEvents);
        row->addWidget(glyph, 0, Qt::AlignVCenter);
    }
    auto* texts = new QVBoxLayout;
    texts->setSpacing(2);
    texts->addStretch(1); // Text mittig, wenn der Knopf höher ist als nötig
    auto* t = new QLabel(title, b);
    t->setObjectName(QStringLiteral("simpleBigButtonTitle"));
    t->setWordWrap(true); // lange Titel (Übersetzungen, schmale Schublade) umbrechen statt abschneiden
    QFont f = t->font();
    f.setBold(true);
    t->setFont(f);
    t->setAttribute(Qt::WA_TransparentForMouseEvents);
    texts->addWidget(t);
    if (!description.isEmpty()) {
        auto* d = new QLabel(description, b);
        d->setObjectName(QStringLiteral("simpleBigButtonText"));
        d->setWordWrap(true);
        hintStyled(d, QStringLiteral(" font-size: 11px;"));
        d->setAttribute(Qt::WA_TransparentForMouseEvents);
        texts->addWidget(d);
    }
    texts->addStretch(1);
    row->addLayout(texts, 1);
    b->setAccessibleName(title);
    b->setToolTip(description);
    return b;
}

namespace {

const QString kBigButtonSheet = QStringLiteral(R"(
    QPushButton[bigButton="true"] { text-align: left; border: 1px solid @fieldBorder; border-radius: 8px; background: @field; }
    QPushButton[bigButton="true"]:hover { background: @hover; border-color: @hoverBorder; }
    QPushButton[bigButton="true"]:pressed { background: @checked; }
    QPushButton[bigButton="true"]:disabled { background: @bar; border-color: @barSeparator; }
    QToolButton#simpleTile { border: 1px solid @fieldBorder; border-radius: 8px; background: @field; }
    QToolButton#simpleTile:hover { border-color: @accent; background: @hover; }
    QToolButton[chip="true"] { border: 1px solid @fieldBorder; border-radius: 11px; padding: 2px 10px; background: transparent; color: @text; }
    QToolButton[chip="true"]:hover { background: @hover; }
    QToolButton[chip="true"]:checked { border-color: @accent; color: @accent; }
    QLabel#simpleDropZone { border: 1.5px dashed @fieldBorder; border-radius: 8px; padding: 8px; color: @mutedText; }
)");

} // namespace

QString registerStyleSheet()
{
    return theme::css(kBigButtonSheet);
}

namespace {

// Inhalt eines Registers: senkrecht, mit Rand; Knöpfe im Stil der Leiste
QVBoxLayout* registerLayout(QWidget* w)
{
    auto* box = new QVBoxLayout(w);
    box->setContentsMargins(12, 4, 12, 12);
    box->setSpacing(8);
    theme::bind(w, [w] { w->setStyleSheet(theme::css(kBigButtonSheet)); });
    return box;
}

// Absatzstil-Muster: Name in der Schrift des Stils (Grösse begrenzt), dahinter Schrift und Grösse
QPushButton* styleSample(const ParagraphStyle& style, QWidget* parent)
{
    auto* b = new QPushButton(parent);
    b->setObjectName(QStringLiteral("simpleStyleSample"));
    b->setProperty("styleName", style.name);
    b->setCursor(Qt::PointingHandCursor);
    b->setFlat(true);
    b->setStyleSheet(QStringLiteral("text-align: left; padding: 4px 6px;"));
    QFont f = b->font();
    f.setFamily(style.chars.family);
    f.setBold(style.chars.bold);
    f.setItalic(style.chars.italic);
    f.setPixelSize(int(std::clamp(style.chars.sizePt * 0.9, 11.0, 24.0)));
    b->setFont(f);
    b->setText(style.name);
    b->setToolTip(QStringLiteral("%1 · %2 %3 pt").arg(style.name, style.chars.family, QLocale().toString(style.chars.sizePt, 'g', 3)));
    return b;
}

// Auf die gewählten Texte anwenden, sonst neuen Text in diesem Stil einfügen
void useParagraphStyle(SimpleSidebar& bar, const QString& name)
{
    if (!bar.editor().selectedTexts().isEmpty()) {
        bar.editor().applyStyle(QStringLiteral("paragraph"), name);
        return;
    }
    bar.insertText(QStringLiteral("body"), std::nullopt, name);
}

// Pfeil am Rand der Kategorien: weicher Übergang in die Fläche der Schublade, darauf ein runder Knopf mit Winkel
class ChipArrow final : public QAbstractButton {
public:
    ChipArrow(int direction, QWidget* parent) : QAbstractButton(parent), m_direction(direction)
    {
        setObjectName(direction < 0 ? QStringLiteral("simpleChipsLeft") : QStringLiteral("simpleChipsRight"));
        setToolTip(direction < 0 ? SimpleSidebar::tr("Vorherige Kategorien") : SimpleSidebar::tr("Weitere Kategorien"));
        setAccessibleName(toolTip());
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::NoFocus);
        setAttribute(Qt::WA_Hover);
    }
    static constexpr int kWidth = 44; // Übergang und Knopf
    static constexpr int kButton = 24;

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QColor panel = theme::color(theme::Ui::Panel);
        QColor clear = panel;
        clear.setAlpha(0);
        // Übergang: aussen deckend, zur Mitte der Zeile durchsichtig
        QLinearGradient fade(m_direction < 0 ? QPointF(0, 0) : QPointF(width(), 0), m_direction < 0 ? QPointF(width(), 0) : QPointF(0, 0));
        fade.setColorAt(0.0, panel);
        fade.setColorAt(0.55, panel);
        fade.setColorAt(1.0, clear);
        p.fillRect(rect(), fade);
        const double x = m_direction < 0 ? 1.0 : width() - kButton - 1.0;
        const QRectF circle(x, (height() - kButton) / 2.0, kButton, kButton);
        const bool hot = underMouse() || isDown();
        p.setPen(QPen(theme::color(hot ? theme::Ui::HoverBorder : theme::Ui::FieldBorder), 1.0));
        p.setBrush(theme::color(isDown() ? theme::Ui::Checked : hot ? theme::Ui::Hover : theme::Ui::Field));
        p.drawEllipse(circle.adjusted(0.5, 0.5, -0.5, -0.5));
        // Winkel ‹ bzw. ›
        const QPointF c = circle.center();
        const double s = 3.5 * m_direction;
        QPainterPath chevron;
        chevron.moveTo(c.x() - s * 0.6, c.y() - 4.5);
        chevron.lineTo(c.x() + s * 0.6, c.y());
        chevron.lineTo(c.x() - s * 0.6, c.y() + 4.5);
        p.setPen(QPen(theme::color(theme::Ui::Text), 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPath(chevron);
    }

private:
    int m_direction;
};

// Eine Zeile Kategorien, seitlich rollbar: mit dem Mausrad oder den runden Pfeilen am Rand, ohne Rollbalken (ROKA
// 23.12.2026: der Rollbalken unter den Chips sah unfertig aus). Viele Kategorien in mehreren Zeilen liessen in der
// schmalen Schublade kaum Platz für die Vorlagen selbst.
class ChipScroller final : public QScrollArea {
public:
    explicit ChipScroller(QWidget* parent) : QScrollArea(parent)
    {
        setObjectName(QStringLiteral("simpleChipScroller"));
        setFrameShape(QFrame::NoFrame);
        setWidgetResizable(true);
        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        viewport()->setAutoFillBackground(false);
        setFixedHeight(kChipHeight + 4);
        m_left = new ChipArrow(-1, this);
        m_right = new ChipArrow(1, this);
        m_slide = new QPropertyAnimation(horizontalScrollBar(), "value", this);
        m_slide->setDuration(220);
        m_slide->setEasingCurve(QEasingCurve::OutCubic);
        connect(m_left, &QAbstractButton::clicked, this, [this] { step(-1); });
        connect(m_right, &QAbstractButton::clicked, this, [this] { step(1); });
        connect(horizontalScrollBar(), &QScrollBar::rangeChanged, this, [this] { placeArrows(); });
        connect(horizontalScrollBar(), &QScrollBar::valueChanged, this, [this] { placeArrows(); });
        placeArrows();
    }
    static constexpr int kChipHeight = 26;
    QAbstractButton* leftArrow() const { return m_left; }
    QAbstractButton* rightArrow() const { return m_right; }
    // Um gut zwei Drittel der sichtbaren Breite weiter (Pfeile)
    void step(int direction)
    {
        QScrollBar* bar = horizontalScrollBar();
        const int from = m_slide->state() == QAbstractAnimation::Running ? m_slide->endValue().toInt() : bar->value();
        const int to = std::clamp(from + direction * std::max(60, viewport()->width() * 2 / 3), bar->minimum(), bar->maximum());
        m_slide->stop();
        m_slide->setStartValue(bar->value());
        m_slide->setEndValue(to);
        m_slide->start();
    }

protected:
    void resizeEvent(QResizeEvent* e) override
    {
        QScrollArea::resizeEvent(e);
        placeArrows();
    }
    void changeEvent(QEvent* e) override
    {
        QScrollArea::changeEvent(e);
        if (e->type() == QEvent::StyleChange || e->type() == QEvent::PaletteChange) {
            m_left->update(); // helles und dunkles Schema
            m_right->update();
        }
    }
    void wheelEvent(QWheelEvent* e) override
    {
        QScrollBar* bar = horizontalScrollBar();
        if (bar->maximum() <= 0) {
            e->ignore(); // passt alles: das Register rollt
            return;
        }
        const int delta = e->angleDelta().y() != 0 ? e->angleDelta().y() : e->angleDelta().x();
        m_slide->stop();
        bar->setValue(bar->value() - delta);
        e->accept();
    }

private:
    // Pfeile nur auf der Seite, auf der noch Chips verborgen sind; sie liegen über dem Rand der Zeile
    void placeArrows()
    {
        const QScrollBar* bar = horizontalScrollBar();
        m_left->setGeometry(0, 0, ChipArrow::kWidth, height());
        m_right->setGeometry(width() - ChipArrow::kWidth, 0, ChipArrow::kWidth, height());
        m_left->setVisible(bar->value() > bar->minimum());
        m_right->setVisible(bar->value() < bar->maximum());
        m_left->raise();
        m_right->raise();
    }

    ChipArrow* m_left = nullptr;
    ChipArrow* m_right = nullptr;
    QPropertyAnimation* m_slide = nullptr;
};

void clearLayout(QLayout* layout)
{
    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide();
            w->setObjectName(QString()); // nicht mehr auffindbar (Tests, Barrierefreiheit), gelöscht wird später
            w->deleteLater();
        }
        else if (QLayout* l = item->layout())
            clearLayout(l);
        delete item;
    }
}

// Bevorzugte Absatzstile je Stufe (ohne Gross/klein)
QStringList preferredStyles(const QString& level)
{
    if (level == QLatin1String("heading"))
        return {QStringLiteral("Titel"), QStringLiteral("Überschrift"), QStringLiteral("Überschrift 1"), QStringLiteral("Headline"),
                QStringLiteral("Title"), QStringLiteral("Heading 1")};
    if (level == QLatin1String("subtitle"))
        return {QStringLiteral("Untertitel"), QStringLiteral("Überschrift 2"), QStringLiteral("Zwischentitel"), QStringLiteral("Subtitle"),
                QStringLiteral("Heading 2")};
    return {QStringLiteral("Grundtext"), QStringLiteral("Fliesstext"), QStringLiteral("Standard"), QStringLiteral("Text"), QStringLiteral("Body")};
}

} // namespace

bool sameProportions(const QSizeF& a, const QSizeF& b)
{
    if (a.isEmpty() || b.isEmpty())
        return false;
    const double ra = a.width() / a.height(), rb = b.width() / b.height();
    return std::abs(ra - rb) / rb < 0.015;
}

QLabel* sectionLabel(const QString& text, QWidget* parent)
{
    auto* l = new QLabel(text.toUpper(), parent);
    l->setObjectName(QStringLiteral("simpleSection"));
    QFont f = l->font();
    f.setPointSizeF(std::max(7.5, f.pointSizeF() - 1.0));
    f.setBold(true);
    f.setLetterSpacing(QFont::PercentageSpacing, 106);
    l->setFont(f);
    hintStyled(l);
    l->setContentsMargins(0, 6, 0, 0);
    return l;
}

QString ciStyleFor(const QString& level, const Editor& editor)
{
    if (!editor.hasCi())
        return {};
    const StyleSheet sheet = editor.styles();
    if (sheet.paragraphs.isEmpty())
        return {};
    QStringList wanted = preferredStyles(level);
    if (level != QLatin1String("heading") && level != QLatin1String("subtitle"))
        wanted.prepend(editor.ciLink().baseParagraphStyle());
    for (const QString& name : std::as_const(wanted))
        for (const ParagraphStyle& p : sheet.paragraphs)
            if (!name.isEmpty() && p.name.compare(name, Qt::CaseInsensitive) == 0)
                return p.name;
    // Der nächste: nach Schriftgrösse (Titel der grösste, Untertitel der zweitgrösste, sonst der Grundstil)
    QList<ParagraphStyle> bySize = sheet.paragraphs;
    std::stable_sort(bySize.begin(), bySize.end(), [](const ParagraphStyle& a, const ParagraphStyle& b) { return a.chars.sizePt > b.chars.sizePt; });
    if (level == QLatin1String("heading"))
        return bySize.first().name;
    if (level == QLatin1String("subtitle"))
        return bySize.value(1, bySize.first()).name;
    return bySize.last().name;
}

QString documentStyleFor(const QString& level, const Editor& editor)
{
    if (editor.hasCi())
        return ciStyleFor(level, editor);
    const StyleSheet sheet = editor.styles();
    for (const QString& name : preferredStyles(level))
        for (const ParagraphStyle& p : sheet.paragraphs)
            if (p.name.compare(name, Qt::CaseInsensitive) == 0)
                return p.name;
    return {};
}

std::unique_ptr<TextObject> makeText(const QString& level, const Editor& editor, const QString& styleName)
{
    const double width = editor.currentPage().size().width();
    CharFormat f = editor.textDefaults(TextObject::Kind::Artistic);
    QString content;
    if (level == QLatin1String("heading")) {
        content = SimpleSidebar::tr("Überschrift");
        f.sizePt = std::clamp(width * 0.16, 14.0, 160.0);
        f.bold = true;
    } else if (level == QLatin1String("subtitle")) {
        content = SimpleSidebar::tr("Untertitel");
        f.sizePt = std::clamp(width * 0.09, 10.0, 96.0);
        f.bold = true;
    } else if (level == QLatin1String("letter")) {
        content = SimpleSidebar::tr("Text");
        f.sizePt = std::clamp(width * 0.09, 10.0, 96.0);
    } else {
        content = SimpleSidebar::tr("Fliesstext für weitere Angaben");
        f.sizePt = std::clamp(width * 0.05, 7.0, 48.0);
    }
    const QString style = styleName.isEmpty() ? ciStyleFor(level, editor) : styleName;
    if (!styleName.isEmpty())
        content = styleName;
    // Stil des Dokuments (Register «Marke», SimpleStyles.h): Titel in der Titelschrift, sonst die Textschrift; Textfarbe der
    // Palette. Ein Absatzstil des CI geht vor
    if (const docstyle::Stored stored = docstyle::stored(editor.document()); style.isEmpty()) {
        const bool title = level == QLatin1String("heading") || level == QLatin1String("subtitle");
        if (stored.fonts) {
            f.family = title ? stored.fonts->heading : stored.fonts->body;
            if (title && stored.fonts->headingBold)
                f.bold = *stored.fonts->headingBold;
        }
        if (stored.palette && !editor.hasCi())
            f.color = stored.palette->colors[std::size_t(docstyle::Role::Text)];
    }
    auto text = std::make_unique<TextObject>(TextObject::Kind::Artistic);
    text->setPlainText(content, f);
    const StyleSheet sheet = editor.styles();
    if (!style.isEmpty() && sheet.paragraph(style))
        text->applyToParagraphs([&](TextParagraph& p) { sheet.applyParagraph(p, style); });
    else
        editor.prepareNewText(*text);
    text->setStyle(editor.newTextStyle());
    text->setName(level == QLatin1String("heading") ? SimpleSidebar::tr("Überschrift") : level == QLatin1String("subtitle") ? SimpleSidebar::tr("Untertitel") : QString());
    // Textfeld mit Umbruch (ROKA 15.12.2026): so breit wie der Mustertext (T: mindestens die halbe Seite, zum Lostippen),
    // höchstens 90 % der Seite; die Höhe folgt dem Text, die Seitengriffe ändern die Breite
    const double em = text->paragraphs().first().runs.first().format.sizePt * 25.4 / 72.0;
    double frameWidth = text->frameRect().width() + std::max(0.5, em * 0.1);
    if (level == QLatin1String("letter"))
        frameWidth = std::max(frameWidth, width * 0.5);
    frameWidth = std::min(frameWidth, width * 0.9);
    auto frame = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(frameWidth, 1.0));
    frame->setParagraphs(text->paragraphs());
    frame->setAutoHeight(true);
    frame->setStyle(text->style());
    frame->setName(text->name());
    return frame;
}

// --- 1. Vorlagen ----------------------------------------------------------------------------------------------------

namespace {
constexpr int kPathRole = Qt::UserRole;
constexpr int kIndexRole = Qt::UserRole + 1;
constexpr int kPagesRole = Qt::UserRole + 2; // Seitenzahl (beim ersten Überfahren gelesen)
constexpr int kShownRole = Qt::UserRole + 3; // gezeigte Seite beim Durchblättern
constexpr int kRatioRole = Qt::UserRole + 4; // Breite / Höhe der ersten Seite
constexpr QSize kTileIcon(104, 136);

// Seitengrösse je Vorlage (Pfad + Änderungszeit), einmal gelesen
QSizeF templateSize(const QString& path)
{
    static QHash<QString, QSizeF> cache;
    const QString key = path + QString::number(QFileInfo(path).lastModified().toMSecsSinceEpoch());
    if (const auto it = cache.constFind(key); it != cache.constEnd())
        return *it;
    const QSizeF size = io::firstPageSize(path);
    cache.insert(key, size);
    return size;
}

// Wo das Bild der Seite in der Kachel steht (wie templateTileIcon: eingepasst in 100 × 132, unten auf einer Linie)
QRect tileImageRect(const QRect& item, double ratio)
{
    const QRect icon(item.center().x() - kTileIcon.width() / 2 + 1, item.top() + 4, kTileIcon.width(), kTileIcon.height());
    QSize fit = ratio > 0 ? QSize(1000, int(std::lround(1000 / ratio))).scaled(100, 132, Qt::KeepAspectRatio) : QSize(80, 127);
    return QRect(icon.left() + (icon.width() - fit.width()) / 2, icon.top() + icon.height() - fit.height() - 2, fit.width(), fit.height());
}

// Kachel einer Vorlage: Bild, Titel (zwei Zeilen), Stern (Favorit; unter der Maus zum Anklicken), beim Durchblättern
// «2 von 5»
class TemplateTileDelegate final : public QStyledItemDelegate {
public:
    explicit TemplateTileDelegate(QListWidget* list)
        : QStyledItemDelegate(list)
        , m_list(list)
    {
    }
    QSize sizeHint(const QStyleOptionViewItem&, const QModelIndex&) const override { return m_list->gridSize(); }
    void paint(QPainter* p, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        const QRect r = option.rect;
        const bool hover = option.state & QStyle::State_MouseOver;
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        p->setRenderHint(QPainter::SmoothPixmapTransform);
        if (hover) {
            p->setPen(Qt::NoPen);
            p->setBrush(theme::color(theme::Ui::Hover));
            p->drawRoundedRect(QRectF(r).adjusted(2, 1, -2, -1), 8, 8);
        }
        const QIcon icon = index.data(Qt::DecorationRole).value<QIcon>();
        const QRect iconRect(r.center().x() - kTileIcon.width() / 2 + 1, r.top() + 4, kTileIcon.width(), kTileIcon.height());
        icon.paint(p, iconRect);
        // Titel: zwei Zeilen, mittig
        QFont f = option.font;
        p->setFont(f);
        p->setPen(theme::color(theme::Ui::Text));
        const QRect textRect(r.left() + 4, iconRect.bottom() + 4, r.width() - 8, r.bottom() - iconRect.bottom() - 4);
        const QFontMetrics fm(f);
        QString text = index.data(Qt::DisplayRole).toString();
        // höchstens zwei Zeilen, die zweite gekürzt
        QTextLayout layout(text, f);
        layout.beginLayout();
        QStringList lines;
        while (lines.size() < 2) {
            QTextLine line = layout.createLine();
            if (!line.isValid())
                break;
            line.setLineWidth(textRect.width());
            QString part = text.mid(line.textStart(), line.textLength()).trimmed();
            if (lines.size() == 1 && line.textStart() + line.textLength() < text.length())
                part = fm.elidedText(text.mid(line.textStart()), Qt::ElideRight, textRect.width());
            lines << part;
        }
        layout.endLayout();
        for (int i = 0; i < lines.size(); ++i)
            p->drawText(QRect(textRect.left(), textRect.top() + i * fm.lineSpacing(), textRect.width(), fm.lineSpacing()),
                        Qt::AlignHCenter | Qt::AlignTop, lines[i]);
        const QString path = index.data(kPathRole).toString();
        const QRect image = tileImageRect(r, index.data(kRatioRole).toDouble());
        // Durchblättern: «2 von 5» unten links im Bild
        const int pages = index.data(kPagesRole).toInt();
        if ((hover || index.data(kShownRole).toInt() > 0) && pages > 1) {
            QFont small = f;
            small.setPixelSize(10);
            small.setBold(true);
            const QString badge = SimpleSidebar::tr("%1 von %2").arg(index.data(kShownRole).toInt() + 1).arg(pages);
            const QFontMetrics sm(small);
            const QRectF b(image.left() + 4, image.bottom() - sm.height() - 6, sm.horizontalAdvance(badge) + 10, sm.height() + 3);
            p->setPen(Qt::NoPen);
            p->setBrush(QColor(20, 22, 26, 190));
            p->drawRoundedRect(b, b.height() / 2, b.height() / 2);
            p->setFont(small);
            p->setPen(Qt::white);
            p->drawText(b, Qt::AlignCenter, badge);
        }
        const bool favorite = Usage::instance().isFavorite(QStringLiteral("vorlagen"), path);
        if (favorite || hover)
            paintFavoriteStar(*p, favoriteStarRect(image), favorite);
        p->restore();
    }

private:
    QListWidget* m_list;
};

QListWidget* templateList(QWidget* parent, const QString& name)
{
    auto* list = new QListWidget(parent);
    list->setObjectName(name);
    list->setViewMode(QListView::IconMode);
    list->setIconSize(kTileIcon);
    list->setGridSize(QSize(122, 176));
    list->setResizeMode(QListView::Adjust);
    list->setMovement(QListView::Static);
    list->setWordWrap(true);
    list->setUniformItemSizes(true);
    list->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    list->setFrameShape(QFrame::NoFrame);
    list->setSelectionMode(QAbstractItemView::NoSelection);
    list->setCursor(Qt::PointingHandCursor);
    list->setMouseTracking(true);
    list->viewport()->setAttribute(Qt::WA_Hover);
    list->setStyleSheet(QStringLiteral("QListWidget { background: transparent; }"));
    return list;
}

// Höhe der Liste nach ihrem Inhalt (die Liste rollt nicht selbst, das Register rollt)
void fitHeight(QListWidget* list)
{
    list->doItemsLayout();
    int bottom = 0;
    for (int i = 0; i < list->count(); ++i)
        if (!list->item(i)->isHidden())
            bottom = std::max(bottom, list->visualItemRect(list->item(i)).bottom() + list->verticalScrollBar()->value());
    list->setFixedHeight(bottom > 0 ? bottom + 2 * list->frameWidth() + 8 : 0);
}

QString favoriteText(bool on)
{
    return on ? SimpleSidebar::tr("Aus den Favoriten entfernen") : SimpleSidebar::tr("Zu den Favoriten");
}
} // namespace

QIcon templateTilePlaceholder()
{
    QPixmap pm(kTileIcon);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setPen(QColor(210, 210, 210));
    p.setBrush(QColor(248, 248, 248));
    p.drawRect(QRect(12, 4, 80, 127));
    return QIcon(pm);
}

QIcon templateTileIcon(const QImage& img)
{
    QPixmap pm(kTileIcon);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    // Unten auf einer Linie (Hoch- und Querformat neben einander), Platz für den Schatten
    const QSize fit = img.size().scaled(100, 132, Qt::KeepAspectRatio);
    const QRect r((kTileIcon.width() - fit.width()) / 2, kTileIcon.height() - fit.height() - 2, fit.width(), fit.height());
    p.fillRect(r.translated(2, 2), QColor(0, 0, 0, 40));
    p.drawImage(r, img);
    p.setPen(QColor(200, 200, 200));
    p.drawRect(r.adjusted(0, 0, -1, -1));
    p.end();
    QIcon ic;
    ic.addPixmap(pm, QIcon::Normal);
    ic.addPixmap(pm, QIcon::Selected);
    return ic;
}

QListWidget* templateTileList(QWidget* parent, const QString& objectName)
{
    return templateList(parent, objectName);
}

void fitListHeight(QListWidget* list)
{
    fitHeight(list);
}

TemplatesRegister::TemplatesRegister(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
{
    setObjectName(QStringLiteral("simpleTemplates"));
    QVBoxLayout* outer = registerLayout(this);
    // Liste (Suche, Kategorien, Favoriten, zuletzt verwendet, Vorlagen) oder Detailansicht einer Vorlage
    m_listPane = new QWidget(this);
    auto* box = new QVBoxLayout(m_listPane);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(8);
    outer->addWidget(m_listPane);
    m_detail = new TemplateDetail(this);
    m_detail->hide();
    outer->addWidget(m_detail);
    outer->addStretch(1);
    m_search = new QLineEdit(this);
    m_search->setObjectName(QStringLiteral("simpleTemplateSearch"));
    m_search->setPlaceholderText(SimpleSidebar::tr("Vorlagen durchsuchen"));
    m_search->setClearButtonEnabled(true);
    m_search->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    m_search->setMinimumHeight(30);
    box->addWidget(m_search);
    m_chipScroll = new ChipScroller(this);
    m_chips = new QWidget(m_chipScroll);
    m_chips->setAutoFillBackground(false);
    m_chipLayout = new QHBoxLayout(m_chips);
    m_chipLayout->setContentsMargins(0, 2, 0, 2);
    m_chipLayout->setSpacing(6);
    m_chipScroll->setWidget(m_chips);
    box->addWidget(m_chipScroll);
    // Favoriten und zuletzt verwendet (nur ohne Suche und bei «Alle»)
    m_favoritesLabel = sectionLabel(SimpleSidebar::tr("Favoriten"), this);
    box->addWidget(m_favoritesLabel);
    m_favorites = templateList(this, QStringLiteral("simpleTemplatesFavorites"));
    box->addWidget(m_favorites);
    m_recentLabel = sectionLabel(SimpleSidebar::tr("Zuletzt verwendet"), this);
    box->addWidget(m_recentLabel);
    m_recent = templateList(this, QStringLiteral("simpleTemplatesRecent"));
    box->addWidget(m_recent);
    m_matchingLabel = sectionLabel(QString(), this);
    box->addWidget(m_matchingLabel);
    m_matching = templateList(this, QStringLiteral("simpleTemplatesMatching"));
    box->addWidget(m_matching);
    m_otherLabel = sectionLabel(SimpleSidebar::tr("Weitere Vorlagen"), this);
    box->addWidget(m_otherLabel);
    m_other = templateList(this, QStringLiteral("simpleTemplatesOther"));
    box->addWidget(m_other);
    m_empty = new QLabel(this);
    m_empty->setWordWrap(true);
    hintStyled(m_empty);
    box->addWidget(m_empty);
    // Keine Vorlagen gefunden (ROKA 15.12.2026): warum, Ordner wählen, Setup
    m_missing = new TemplatesEmptyState(this);
    m_missing->hide();
    box->addWidget(m_missing);
    connect(m_missing, &TemplatesEmptyState::folderChanged, this, &TemplatesRegister::reload);
    auto* hint = new QLabel(SimpleSidebar::tr("Klick zeigt, was mit der Vorlage geht; beim Überfahren blättert sie ihre Seiten durch. "
                                              "Der Stern merkt sie als Favorit."),
                            this);
    hint->setObjectName(QStringLiteral("simpleTemplatesHint"));
    hint->setWordWrap(true);
    hintStyled(hint, QStringLiteral(" font-size: 11px;"));
    box->addWidget(hint);
    box->addStretch(1);
    connect(m_search, &QLineEdit::textChanged, this, &TemplatesRegister::fill);
    // Breite geändert (Schublade, Fenster): Höhe der Listen nach den Zeilen; Maus: Stern und Durchblättern
    for (QListWidget* list : lists()) {
        list->setItemDelegate(new TemplateTileDelegate(list));
        list->installEventFilter(this);
        list->viewport()->installEventFilter(this);
        connect(list, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
            showMenu(item->data(kPathRole).toString(), QCursor::pos(), item->data(kShownRole).toInt());
        });
    }
    m_hoverTimer = new QTimer(this);
    m_hoverTimer->setInterval(900);
    connect(m_hoverTimer, &QTimer::timeout, this, &TemplatesRegister::stepHover);
    // Detailansicht
    connect(m_detail, &TemplateDetail::backRequested, this, &TemplatesRegister::showList);
    connect(m_detail, &TemplateDetail::templateRequested, this, [this](const QString& path) { showDetail(path, 0); });
    connect(m_detail, &TemplateDetail::actionRequested, this, [this](const QString& path, TemplateDetail::Action action, int page) {
        switch (action) {
        case TemplateDetail::Action::ThisPage: use(path, Use::ThisPage, page); break;
        case TemplateDetail::Action::NewPage: use(path, Use::NewPages, page); break;
        case TemplateDetail::Action::NewPagesAll: use(path, Use::NewPages, -1); break;
        case TemplateDetail::Action::ReplaceAll: use(path, Use::ReplaceAll); break;
        case TemplateDetail::Action::NewDocument: use(path, Use::NewDocument); break;
        }
    });
    // Favoriten geändert (Stern hier, in der Detailansicht oder auf der Startseite)
    connect(&Usage::instance(), &Usage::changed, this, [this](const QString& area) {
        if (area != QLatin1String("vorlagen") || !m_loaded)
            return;
        fillUsage();
        for (QListWidget* list : lists())
            list->viewport()->update();
    });
    // Seitenformat geändert (anderes Dokument, Seite): passende neu bestimmen
    auto refresh = [this] {
        if (m_loaded && isVisible())
            fill();
        else
            m_dirty = true; // beim nächsten Zeigen
    };
    connect(&m_bar.editor(), &Editor::documentReplaced, this, refresh);
    connect(&m_bar.editor(), &Editor::currentPageChanged, this, refresh);
}

QList<QListWidget*> TemplatesRegister::lists() const
{
    return {m_favorites, m_recent, m_matching, m_other};
}

void TemplatesRegister::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if (!m_loaded)
        reload();
    else if (std::exchange(m_dirty, false))
        fill();
    else
        QTimer::singleShot(0, this, [this] {
            for (QListWidget* list : lists())
                fitHeight(list);
            loadPreviews();
        });
}

bool TemplatesRegister::eventFilter(QObject* watched, QEvent* event)
{
    for (QListWidget* list : lists()) {
        if (watched == list && event->type() == QEvent::Resize) {
            if (static_cast<QResizeEvent*>(event)->size().width() != static_cast<QResizeEvent*>(event)->oldSize().width())
                QTimer::singleShot(0, list, [list] { fitHeight(list); });
            break;
        }
        if (watched != list->viewport())
            continue;
        switch (event->type()) {
        case QEvent::MouseMove:
            hoverItem(list, list->itemAt(static_cast<QMouseEvent*>(event)->position().toPoint()));
            break;
        case QEvent::Leave:
            hoverItem(nullptr, nullptr);
            break;
        case QEvent::MouseButtonPress:
        case QEvent::MouseButtonRelease:
        case QEvent::MouseButtonDblClick: {
            // Stern: Favorit an/aus, ohne das Menü
            const QPoint pos = static_cast<QMouseEvent*>(event)->position().toPoint();
            QListWidgetItem* item = list->itemAt(pos);
            if (item && starRect(list, item).adjusted(-2, -2, 2, 2).contains(pos)) {
                if (event->type() == QEvent::MouseButtonRelease)
                    Usage::instance().toggleFavorite(QStringLiteral("vorlagen"), item->data(kPathRole).toString());
                return true;
            }
            break;
        }
        default:
            break;
        }
        break;
    }
    return QWidget::eventFilter(watched, event);
}

QRect TemplatesRegister::starRect(const QListWidget* list, const QListWidgetItem* item) const
{
    if (!list || !item)
        return {};
    return favoriteStarRect(tileImageRect(list->visualItemRect(item), item->data(kRatioRole).toDouble()));
}

int TemplatesRegister::shownPage(const QListWidgetItem* item) const
{
    return item ? item->data(kShownRole).toInt() : 0;
}

void TemplatesRegister::hoverItem(QListWidget* list, QListWidgetItem* item)
{
    QListWidgetItem* current = m_hoverList ? m_hoverList->item(m_hoverRow) : nullptr;
    if (current == item && list == m_hoverList)
        return;
    // Bisherige Kachel wieder auf die erste Seite
    if (current && current->data(kPathRole).toString() == m_hoverPath && current->data(kShownRole).toInt() != 0) {
        current->setData(kShownRole, 0);
        if (const auto it = m_firstIcons.constFind(m_hoverPath); it != m_firstIcons.constEnd())
            current->setIcon(*it);
    }
    m_hoverTimer->stop();
    m_hoverList = list;
    m_hoverRow = list && item ? list->row(item) : -1;
    m_hoverPath = item ? item->data(kPathRole).toString() : QString();
    if (!item)
        return;
    if (!item->data(kPagesRole).isValid())
        item->setData(kPagesRole, templates::pageCount(m_hoverPath));
    if (item->data(kPagesRole).toInt() > 1)
        m_hoverTimer->start();
}

void TemplatesRegister::stepHover()
{
    QListWidgetItem* item = m_hoverList ? m_hoverList->item(m_hoverRow) : nullptr;
    if (!item || item->data(kPathRole).toString() != m_hoverPath) {
        m_hoverTimer->stop();
        return;
    }
    const int pages = item->data(kPagesRole).toInt();
    if (pages < 2)
        return;
    const int index = item->data(kIndexRole).toInt();
    if (index < 0 || index >= m_all.size())
        return;
    if (!m_firstIcons.contains(m_hoverPath))
        m_firstIcons.insert(m_hoverPath, item->icon());
    const int page = (item->data(kShownRole).toInt() + 1) % pages;
    const QImage img = templates::pagePreview(m_all[index], page, 240);
    if (img.isNull())
        return;
    item->setIcon(templateTileIcon(img));
    item->setData(kShownRole, page);
}

void TemplatesRegister::reload()
{
    hoverItem(nullptr, nullptr);
    m_all = templates::scan();
    m_fields.clear();
    m_byPath.clear();
    m_firstIcons.clear();
    for (int i = 0; i < m_all.size(); ++i) {
        const TemplateInfo& t = m_all[i];
        m_fields << templates::searchFields(t.title, t.category, templates::categoryKeywords(t.category));
        m_byPath.insert(t.path, i);
    }
    m_loaded = true;
    // Kategorien als Chips: «Alle» und die der Vorlagen
    clearLayout(m_chipLayout);
    QStringList cats{SimpleSidebar::tr("Alle")};
    for (const TemplateInfo& t : std::as_const(m_all))
        if (!cats.contains(t.category))
            cats << t.category;
    if (m_category.isEmpty() || !cats.contains(m_category))
        m_category = cats.first();
    for (const QString& c : std::as_const(cats)) {
        auto* chip = new QToolButton(m_chips);
        chip->setProperty("chip", true);
        chip->setObjectName(QStringLiteral("simpleTemplateChip"));
        chip->setText(c);
        chip->setCheckable(true);
        chip->setChecked(c == m_category);
        chip->setCursor(Qt::PointingHandCursor);
        chip->setFixedHeight(ChipScroller::kChipHeight);
        connect(chip, &QToolButton::clicked, this, [this, c, chip] {
            setCategory(c);
            m_chipScroll->ensureWidgetVisible(chip, ChipArrow::kWidth, 0); // halb verdeckt am Rand: ganz hervor
        });
        m_chipLayout->addWidget(chip);
        chip->show();
    }
    m_chipLayout->addStretch(1);
    m_chipScroll->setVisible(cats.size() > 1);
    fill();
}

QStringList TemplatesRegister::categories() const
{
    QStringList out;
    for (QToolButton* chip : m_chips->findChildren<QToolButton*>(QStringLiteral("simpleTemplateChip"), Qt::FindDirectChildrenOnly))
        out << chip->text();
    return out;
}

QStringList TemplatesRegister::shownPaths() const
{
    QStringList out;
    for (const QListWidget* list : {m_matching, m_other})
        for (int i = 0; i < list->count(); ++i)
            out << list->item(i)->data(kPathRole).toString();
    return out;
}

void TemplatesRegister::setCategory(const QString& category)
{
    m_category = category;
    for (QToolButton* chip : m_chips->findChildren<QToolButton*>(QStringLiteral("simpleTemplateChip"), Qt::FindDirectChildrenOnly))
        chip->setChecked(chip->text() == category);
    fill();
}

QListWidgetItem* TemplatesRegister::addTile(QListWidget* list, int index)
{
    const TemplateInfo& t = m_all[index];
    const QSizeF size = templateSize(t.path);
    auto* item = new QListWidgetItem(templateTilePlaceholder(), t.title, list);
    item->setData(kPathRole, t.path);
    item->setData(kIndexRole, index);
    item->setData(kRatioRole, size.isEmpty() ? 0.0 : size.width() / size.height());
    item->setToolTip(QStringLiteral("%1\n%2 · %3").arg(t.title, t.category, pageformat::name(size)));
    item->setTextAlignment(Qt::AlignHCenter | Qt::AlignTop);
    m_pendingPreviews << item;
    return item;
}

void TemplatesRegister::fillUsage()
{
    hoverItem(nullptr, nullptr);
    // Ausstehende Vorschaubilder dieser beiden Listen weg, bevor ihre Einträge gelöscht werden
    m_pendingPreviews.removeIf([this](QListWidgetItem* item) { return item->listWidget() == m_favorites || item->listWidget() == m_recent; });
    m_favorites->clear();
    m_recent->clear();
    const bool plain = m_search->text().trimmed().isEmpty() && (m_category.isEmpty() || m_category == SimpleSidebar::tr("Alle"));
    if (plain) {
        for (const QString& path : Usage::instance().favorites(QStringLiteral("vorlagen")))
            if (const int i = m_byPath.value(path, -1); i >= 0)
                addTile(m_favorites, i);
        for (const QString& path : Usage::instance().recent(QStringLiteral("vorlagen")))
            if (const int i = m_byPath.value(path, -1); i >= 0 && m_recent->count() < 6)
                addTile(m_recent, i);
    }
    m_favoritesLabel->setVisible(m_favorites->count() > 0);
    m_favorites->setVisible(m_favorites->count() > 0);
    m_recentLabel->setVisible(m_recent->count() > 0);
    m_recent->setVisible(m_recent->count() > 0);
    fitHeight(m_favorites);
    fitHeight(m_recent);
    QTimer::singleShot(0, this, &TemplatesRegister::loadPreviews);
}

void TemplatesRegister::fill()
{
    hoverItem(nullptr, nullptr);
    const QSizeF page = m_bar.editor().currentPage().size();
    const QStringList words = templates::searchWords(m_search->text());
    const bool all = m_category.isEmpty() || m_category == SimpleSidebar::tr("Alle");
    m_matching->clear();
    m_other->clear();
    m_favorites->clear();
    m_recent->clear();
    m_pendingPreviews.clear();
    // Dieselbe Suche wie auf der Startseite: alle Wörter müssen vorkommen, mit Suchtext die besten zuerst
    QList<std::pair<int, int>> hits; // Punkte, Index
    for (int i = 0; i < m_all.size(); ++i) {
        if (!all && m_all[i].category != m_category)
            continue;
        if (const int score = templates::matchScore(words, m_fields.value(i)); score > 0)
            hits.append({score, i});
    }
    if (!words.isEmpty())
        std::stable_sort(hits.begin(), hits.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    int shown = 0;
    for (const auto& [score, i] : std::as_const(hits)) {
        addTile(sameProportions(templateSize(m_all[i].path), page) ? m_matching : m_other, i);
        ++shown;
    }
    m_matchingLabel->setText(SimpleSidebar::tr("Passend für %1").arg(pageformat::name(page)).toUpper());
    m_matchingLabel->setVisible(m_matching->count() > 0);
    m_matching->setVisible(m_matching->count() > 0);
    m_otherLabel->setVisible(m_other->count() > 0 && m_matching->count() > 0);
    m_other->setVisible(m_other->count() > 0);
    // Gar keine Vorlagen: Grund und Ausweg statt einer leeren Liste (ohne Suchfeld)
    const bool none = m_all.isEmpty();
    if (none)
        m_missing->refresh();
    m_missing->setVisible(none);
    m_search->setVisible(!none);
    if (auto* hint = findChild<QLabel*>(QStringLiteral("simpleTemplatesHint")))
        hint->setVisible(!none);
    m_empty->setVisible(shown == 0 && !none);
    m_empty->setText(SimpleSidebar::tr("Keine Vorlage gefunden. Versuchen Sie ein anderes Wort oder «Alle»."));
    fitHeight(m_matching);
    fitHeight(m_other);
    fillUsage(); // Favoriten und zuletzt verwendet zuoberst (Vorschaubilder zuerst)
}

void TemplatesRegister::loadPreviews()
{
    // Nach und nach und nur sichtbar: die Leiste bleibt bedienbar (beim nächsten Zeigen geht es weiter)
    if (m_pendingPreviews.isEmpty() || !isVisible())
        return;
    QListWidgetItem* item = m_pendingPreviews.takeFirst();
    const int index = item->data(kIndexRole).toInt();
    if (index >= 0 && index < m_all.size()) {
        const QImage img = templates::preview(m_all[index], 240);
        if (!img.isNull()) {
            item->setIcon(templateTileIcon(img));
            item->setData(kRatioRole, double(img.width()) / std::max(1, img.height())); // Stern auf dem Bild
            m_firstIcons.insert(m_all[index].path, item->icon());
        }
    }
    QTimer::singleShot(0, this, &TemplatesRegister::loadPreviews);
}

void TemplatesRegister::flushPreviews()
{
    while (!m_pendingPreviews.isEmpty()) {
        QListWidgetItem* item = m_pendingPreviews.takeFirst();
        const int index = item->data(kIndexRole).toInt();
        if (index >= 0 && index < m_all.size())
            if (const QImage img = templates::preview(m_all[index], 240); !img.isNull()) {
                item->setIcon(templateTileIcon(img));
                item->setData(kRatioRole, double(img.width()) / std::max(1, img.height()));
                m_firstIcons.insert(m_all[index].path, item->icon());
            }
    }
}

QMenu* TemplatesRegister::showMenu(const QString& path, const QPoint& globalPos, int shownPage)
{
    auto* menu = new QMenu(this);
    menu->setObjectName(QStringLiteral("simpleTemplateMenu"));
    menu->setAttribute(Qt::WA_DeleteOnClose);
    const int pages = std::max(1, templates::pageCount(path));
    const int index = m_byPath.value(path, -1);
    const TemplateInfo info = index >= 0 ? m_all[index] : TemplateInfo{path, templates::templateTitle(path), QString(), false};
    // Seiten zum Wählen: Untermenü mit kleinen Bildern (gerechnet, wenn es aufgeht)
    auto pageMenu = [&](const QString& title, const QString& name, Use how) {
        auto* sub = new QMenu(title, menu);
        sub->setObjectName(name + QStringLiteral("Menu"));
        sub->setProperty("vekMenuIconSize", 40); // TangentaStyle: grössere Bilder in diesem Menü
        for (int k = 0; k < pages; ++k) {
            QAction* a = sub->addAction(SimpleSidebar::tr("Seite %1").arg(k + 1));
            a->setObjectName(name + QStringLiteral("-%1").arg(k + 1));
            connect(a, &QAction::triggered, this, [this, path, how, k] { use(path, how, k); });
            if (k == shownPage)
                sub->setActiveAction(a);
        }
        connect(sub, &QMenu::aboutToShow, sub, [sub, info] {
            const QList<QAction*> actions = sub->actions();
            for (int k = 0; k < actions.size(); ++k)
                if (actions[k]->icon().isNull())
                    if (const QImage img = templates::pagePreview(info, k, 96); !img.isNull())
                        actions[k]->setIcon(QIcon(QPixmap::fromImage(img)));
        });
        return sub;
    };
    if (pages > 1) {
        QMenu* thisPage = pageMenu(SimpleSidebar::tr("Auf diese Seite anwenden"), QStringLiteral("simpleTemplateThisPage"), Use::ThisPage);
        thisPage->setIcon(icon(QStringLiteral("page-current")));
        menu->addMenu(thisPage)->setObjectName(QStringLiteral("simpleTemplateThisPage"));
        QMenu* newPages = pageMenu(SimpleSidebar::tr("Als neue Seite einfügen"), QStringLiteral("simpleTemplateNewPage"), Use::NewPages);
        newPages->setIcon(icon(QStringLiteral("page-insert")));
        newPages->addSeparator();
        QAction* allPages = newPages->addAction(icon(QStringLiteral("pages-multi")), SimpleSidebar::tr("Alle %1 Seiten").arg(pages));
        allPages->setObjectName(QStringLiteral("simpleTemplateNewPages"));
        connect(allPages, &QAction::triggered, this, [this, path] { use(path, Use::NewPages, -1); });
        menu->addMenu(newPages)->setObjectName(QStringLiteral("simpleTemplateNewPage"));
        QAction* replace = menu->addAction(icon(QStringLiteral("pages-all")), SimpleSidebar::tr("Alle Seiten durch diese %1 ersetzen …").arg(pages));
        replace->setObjectName(QStringLiteral("simpleTemplateReplaceAll"));
        replace->setStatusTip(SimpleSidebar::tr("Das Dokument bekommt alle Seiten der Vorlage; die bisherigen Seiten fallen weg"));
        connect(replace, &QAction::triggered, this, [this, path] { use(path, Use::ReplaceAll); });
    } else {
        QAction* page = menu->addAction(icon(QStringLiteral("page-current")), SimpleSidebar::tr("Auf diese Seite anwenden"));
        page->setObjectName(QStringLiteral("simpleTemplateThisPage"));
        page->setStatusTip(SimpleSidebar::tr("Ersetzt die Objekte dieser Seite durch die Vorlage, eingepasst und mittig"));
        connect(page, &QAction::triggered, this, [this, path] { use(path, Use::ThisPage, 0); });
        QAction* newPage = menu->addAction(icon(QStringLiteral("page-insert")), SimpleSidebar::tr("Als neue Seite einfügen"));
        newPage->setObjectName(QStringLiteral("simpleTemplateNewPages"));
        newPage->setStatusTip(SimpleSidebar::tr("Die Seite der Vorlage nach dieser Seite, in der Seitengrösse des Dokuments"));
        connect(newPage, &QAction::triggered, this, [this, path] { use(path, Use::NewPages, -1); });
    }
    QAction* document = menu->addAction(icon(QStringLiteral("doc-new")), SimpleSidebar::tr("Als neues Dokument öffnen"));
    document->setObjectName(QStringLiteral("simpleTemplateNewDocument"));
    connect(document, &QAction::triggered, this, [this, path] { use(path, Use::NewDocument); });
    menu->addSeparator();
    QAction* details = menu->addAction(icon(QStringLiteral("pages-grid")),
                                       pages > 1 ? SimpleSidebar::tr("Alle Seiten und ähnliche Vorlagen …") : SimpleSidebar::tr("Ansehen und ähnliche Vorlagen …"));
    details->setObjectName(QStringLiteral("simpleTemplateDetails"));
    connect(details, &QAction::triggered, this, [this, path, shownPage] { showDetail(path, shownPage); });
    const bool favorite = Usage::instance().isFavorite(QStringLiteral("vorlagen"), path);
    QAction* star = menu->addAction(favoriteText(favorite));
    star->setObjectName(QStringLiteral("simpleTemplateFavorite"));
    connect(star, &QAction::triggered, this, [path] { Usage::instance().toggleFavorite(QStringLiteral("vorlagen"), path); });
    menu->popup(globalPos);
    return menu;
}

void TemplatesRegister::showDetail(const QString& path, int page)
{
    hoverItem(nullptr, nullptr);
    const int index = m_byPath.value(path, -1);
    const TemplateInfo info = index >= 0 ? m_all[index] : TemplateInfo{path, templates::templateTitle(path), QString(), false};
    m_listPane->hide();
    m_detail->show();
    m_detail->showTemplate(info, page, m_all);
    setProperty("helpTopic", QStringLiteral("simple-vorlagen-details"));
    // Oben anfangen (die Schublade rollt das Register)
    for (QWidget* w = parentWidget(); w; w = w->parentWidget())
        if (auto* area = qobject_cast<QScrollArea*>(w)) {
            area->verticalScrollBar()->setValue(0);
            break;
        }
}

void TemplatesRegister::showList()
{
    m_detail->hide();
    m_listPane->show();
    setProperty("helpTopic", QVariant());
    QTimer::singleShot(0, this, [this] {
        for (QListWidget* list : lists())
            fitHeight(list);
        loadPreviews();
    });
}

bool TemplatesRegister::detailShown() const
{
    return m_detail->isVisible() || (!m_detail->isHidden() && m_listPane->isHidden());
}

bool TemplatesRegister::use(const QString& path, Use how, int page)
{
    if (how == Use::NewDocument) {
        if (m_bar.hooks().openTemplate)
            m_bar.hooks().openTemplate(path);
        Usage::instance().noteUsed(QStringLiteral("vorlagen"), path);
        return true;
    }
    QString error;
    std::unique_ptr<Document> doc = io::load(path, &error);
    if (!doc) {
        if (m_bar.hooks().message)
            m_bar.hooks().message(SimpleSidebar::tr("Die Vorlage lässt sich nicht lesen: %1").arg(error));
        return false;
    }
    Editor& ed = m_bar.editor();
    bool done = false;
    switch (how) {
    case Use::ThisPage:
        done = ed.applyTemplatePage(*doc, std::clamp(page, 0, doc->pageCount() - 1),
                                    doc->pageCount() > 1 ? SimpleSidebar::tr("Vorlagenseite %1 auf diese Seite").arg(std::max(0, page) + 1)
                                                         : SimpleSidebar::tr("Vorlage auf diese Seite"));
        break;
    case Use::NewPages:
        if (page >= 0)
            done = ed.insertTemplatePages(*doc, QList<int>{page}, SimpleSidebar::tr("Vorlagenseite %1 als neue Seite").arg(page + 1)) >= 0;
        else
            done = ed.insertTemplatePages(*doc, doc->pageCount() == 1 ? SimpleSidebar::tr("Vorlage als neue Seite")
                                                                      : SimpleSidebar::tr("Vorlage als neue Seiten")) >= 0;
        break;
    case Use::ReplaceAll: {
        // Rückfrage (wie «Replace all pages with templates?»), ausser «Nicht mehr fragen»
        QSettings settings;
        const QString noAsk = QStringLiteral("simple/vorlagen/replaceNoAsk");
        if (!settings.value(noAsk, false).toBool()) {
            QMessageBox box(window());
            box.setObjectName(QStringLiteral("simpleTemplateReplaceQuestion"));
            box.setProperty("helpTopic", QStringLiteral("simple-vorlagen-details"));
            box.setWindowTitle(SimpleSidebar::tr("Alle Seiten ersetzen"));
            box.setIconPixmap(icon(QStringLiteral("pages-all")).pixmap(48, 48));
            box.setTextFormat(Qt::RichText);
            box.setText(QStringLiteral("<b>%1</b>").arg(SimpleSidebar::tr("Alle Seiten durch die Vorlage ersetzen?").toHtmlEscaped()));
            box.setInformativeText(SimpleSidebar::tr("Das Dokument bekommt die %1 Seiten von «%2»; die bisherigen %3 Seiten fallen weg. "
                                                     "Rückgängig holt sie zurück.")
                                       .arg(doc->pageCount())
                                       .arg(templates::templateTitle(path).toHtmlEscaped())
                                       .arg(ed.document().pageCount()));
            QPushButton* yes = box.addButton(SimpleSidebar::tr("Alle Seiten ersetzen"), QMessageBox::AcceptRole);
            yes->setObjectName(QStringLiteral("simpleTemplateReplaceYes"));
            QPushButton* cancel = box.addButton(SimpleSidebar::tr("Abbrechen"), QMessageBox::RejectRole);
            cancel->setObjectName(QStringLiteral("simpleTemplateReplaceCancel"));
            box.setDefaultButton(cancel);
            box.setEscapeButton(cancel);
            auto* dontAsk = new QCheckBox(SimpleSidebar::tr("Nicht mehr fragen"), &box);
            dontAsk->setObjectName(QStringLiteral("simpleTemplateReplaceDontAsk"));
            box.setCheckBox(dontAsk);
            box.exec();
            if (box.clickedButton() != yes)
                return false;
            if (dontAsk->isChecked())
                settings.setValue(noAsk, true);
        }
        done = ed.replacePagesWithTemplate(*doc, SimpleSidebar::tr("Alle Seiten durch die Vorlage ersetzen"));
        break;
    }
    case Use::NewDocument:
        break;
    }
    if (done)
        Usage::instance().noteUsed(QStringLiteral("vorlagen"), path);
    return done;
}

// --- 3. Elemente ----------------------------------------------------------------------------------------------------

QWidget* createElementsRegister(SimpleSidebar& bar)
{
    return new ElementsRegister(bar);
}

// --- 4. Text --------------------------------------------------------------------------------------------------------

namespace {

class TextRegister : public QWidget {
public:
    explicit TextRegister(SimpleSidebar& bar)
        : m_bar(bar)
    {
        setObjectName(QStringLiteral("simpleText"));
        QVBoxLayout* box = registerLayout(this);
        auto add = [this, box](const QString& level, const QString& text, double scale, bool bold, const QString& id) {
            auto* b = new QPushButton(text, this);
            b->setObjectName(id);
            b->setCursor(Qt::PointingHandCursor);
            QFont f = b->font();
            f.setPointSizeF(f.pointSizeF() * scale);
            f.setBold(bold);
            b->setFont(f);
            b->setMinimumHeight(int(QFontMetrics(f).height() * 1.9));
            // Breite folgt der Seitenleiste: die Textbreite der grossen Schrift machte den Inhalt sonst breiter als die
            // Leiste, die Knöpfe liefen unter den Scrollbalken (Fehler F2 der Probe vom 26.12.2026)
            b->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
            b->setStyleSheet(theme::css(QStringLiteral("QPushButton { text-align: left; padding: 6px 12px; border: 1px solid @fieldBorder;"
                                                       " border-radius: 8px; background: @field; }"
                                                       "QPushButton:hover { background: @hover; border-color: @hoverBorder; }")));
            connect(b, &QPushButton::clicked, &m_bar, [this, level] { m_bar.insertText(level); });
            box->addWidget(b);
        };
        add(QStringLiteral("heading"), SimpleSidebar::tr("Überschrift hinzufügen"), 1.6, true, QStringLiteral("simpleTextHeading"));
        add(QStringLiteral("subtitle"), SimpleSidebar::tr("Untertitel hinzufügen"), 1.2, true, QStringLiteral("simpleTextSubtitle"));
        add(QStringLiteral("body"), SimpleSidebar::tr("Fliesstext hinzufügen"), 0.95, false, QStringLiteral("simpleTextBody"));
        auto* hint = new QLabel(SimpleSidebar::tr("Neuer Text kommt mitten auf die Seite; Doppelklick ändert ihn. Taste T fügt sofort Text ein."), this);
        hint->setWordWrap(true);
        hintStyled(hint);
        box->addWidget(hint);
        box->addWidget(sectionLabel(SimpleSidebar::tr("Absatzstile des Dokuments"), this));
        m_samples = new QVBoxLayout;
        m_samples->setSpacing(2);
        box->addLayout(m_samples);
        // Schriftkombinationen: fertige Textgestaltungen (SimpleFontCombos.h, ROKA 16.12.2026)
        box->addWidget(sectionLabel(SimpleSidebar::tr("Schriftkombinationen"), this));
        box->addWidget(new combos::CombosPane(m_bar, this));
        box->addStretch(1);
        // Nur sichtbar nachführen (in «Fortgeschritten» ruht die Leiste)
        connect(&m_bar.editor(), &Editor::documentChanged, this, [this] { refresh(); });
        connect(&m_bar.editor(), &Editor::documentReplaced, this, [this] { refresh(); });
        rebuild();
    }

protected:
    void showEvent(QShowEvent* event) override
    {
        QWidget::showEvent(event);
        if (std::exchange(m_dirty, false))
            rebuild();
    }

private:
    void refresh()
    {
        if (isVisible())
            rebuild();
        else
            m_dirty = true;
    }
    void rebuild()
    {
        const StyleSheet sheet = m_bar.editor().styles();
        const QByteArray key = QJsonDocument(sheet.toJson()).toJson(QJsonDocument::Compact);
        if (key == m_key && m_samples->count() > 0)
            return;
        m_key = key;
        clearLayout(m_samples);
        for (const ParagraphStyle& style : sheet.paragraphs) {
            QPushButton* b = styleSample(style, this);
            connect(b, &QPushButton::clicked, &m_bar, [this, name = style.name] { useParagraphStyle(m_bar, name); });
            m_samples->addWidget(b);
        }
        if (sheet.paragraphs.isEmpty()) {
            auto* none = new QLabel(SimpleSidebar::tr("Dieses Dokument hat noch keine Absatzstile. Mit einem CI-Paket (Register «Marke») kommen sie dazu."), this);
            none->setWordWrap(true);
            hintStyled(none);
            m_samples->addWidget(none);
        }
    }
    SimpleSidebar& m_bar;
    QVBoxLayout* m_samples = nullptr;
    QByteArray m_key;
    bool m_dirty = false;
};

} // namespace

QWidget* createTextRegister(SimpleSidebar& bar)
{
    return new TextRegister(bar);
}

// --- 5. Fotos -------------------------------------------------------------------------------------------------------

namespace {

// Bildschlüssel in o (auch in Gruppen und Fotorahmen) in Zeichenreihenfolge
void collectImages(const Node& node, QList<std::pair<QString, QString>>& out)
{
    if (const auto* image = node_cast<ImageObject>(&node)) {
        out.append({image->key(), image->name()});
        return;
    }
    for (int i = 0; i < node.childCount(); ++i)
        collectImages(*node.child(i), out);
}

} // namespace

PhotosRegister::PhotosRegister(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
{
    setObjectName(QStringLiteral("simplePhotos"));
    setAcceptDrops(true);
    QVBoxLayout* box = registerLayout(this);
    QPushButton* import = bigButton(SimpleSidebar::tr("Bild einfügen …"), SimpleSidebar::tr("Foto oder Grafik von diesem Computer"),
                                    icon(QStringLiteral("doc-import")), this);
    import->setObjectName(QStringLiteral("simpleImportImage"));
    connect(import, &QPushButton::clicked, &m_bar, [this] {
        if (m_bar.hooks().importImage)
            m_bar.hooks().importImage();
    });
    box->addWidget(import);
    auto* drop = new QLabel(SimpleSidebar::tr("Eigene Bilder hierher ziehen oder direkt auf die Seite"), this);
    drop->setWordWrap(true);
    drop->setObjectName(QStringLiteral("simpleDropZone"));
    drop->setAlignment(Qt::AlignCenter);
    drop->setMinimumHeight(54);
    box->addWidget(drop);
    // Weg zur Bildersuche
    m_searchLink = new QToolButton(this);
    m_searchLink->setObjectName(QStringLiteral("simplePhotosSearchLink"));
    m_searchLink->setText(SimpleSidebar::tr("Bilder im Internet suchen ›"));
    m_searchLink->setToolTip(SimpleSidebar::tr("Freie Fotos und Symbole aus Bildarchiven, mit Lizenz und Nachweis (Register «Bildersuche»)"));
    m_searchLink->setIcon(icon(QStringLiteral("image-search")));
    m_searchLink->setIconSize(QSize(18, 18));
    m_searchLink->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_searchLink->setCursor(Qt::PointingHandCursor);
    connect(m_searchLink, &QToolButton::clicked, &m_bar, [this] { m_bar.setCurrent(QStringLiteral("bildersuche")); });
    box->addWidget(m_searchLink, 0, Qt::AlignLeft);
    box->addWidget(sectionLabel(SimpleSidebar::tr("Bilder im Dokument"), this));
    m_images = new TileView(*this, 3, false, this);
    m_images->setObjectName(QStringLiteral("simplePhotosDocument"));
    connect(m_images, &TileView::elementActivated, this, [this](const QString& key) { insertDocumentImage(key); });
    box->addWidget(m_images);
    m_noImages = new QLabel(SimpleSidebar::tr("Noch keine Bilder in diesem Dokument. Eingefügte Bilder erscheinen hier und lassen sich wieder verwenden."), this);
    m_noImages->setWordWrap(true);
    hintStyled(m_noImages);
    box->addWidget(m_noImages);
    auto* hint = new QLabel(SimpleSidebar::tr("Klick fügt ein, Ziehen legt es an die Stelle; ein markierter Fotorahmen bekommt das Bild."), this);
    hint->setWordWrap(true);
    hintStyled(hint, QStringLiteral(" font-size: 11px;"));
    box->addWidget(hint);
    box->addStretch(1);
    theme::bind(this, [this] {
        setStyleSheet(registerStyleSheet() + theme::css(QStringLiteral(
                                                 "QToolButton#simplePhotosSearchLink { border: none; background: transparent; color: @accent;"
                                                 " padding: 2px 0px; font-weight: bold; }"
                                                 "QToolButton#simplePhotosSearchLink:hover { text-decoration: underline; }")));
        m_thumbs.clear();
        m_images->refresh();
    });
    // Nur sichtbar nachführen
    auto refresh = [this] {
        m_dirty = true;
        if (isVisible())
            QTimer::singleShot(0, this, [this] {
                if (m_dirty)
                    rebuild();
            });
    };
    connect(&m_bar.editor(), &Editor::documentChanged, this, refresh);
    connect(&m_bar.editor(), &Editor::documentReplaced, this, refresh);
    connect(&m_bar.editor(), &Editor::currentPageChanged, this, refresh);
    rebuild();
}

void PhotosRegister::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if (m_dirty)
        rebuild();
}

QStringList PhotosRegister::documentImageKeys() const
{
    QStringList keys;
    for (const Picture& p : m_pictures)
        keys << p.key;
    return keys;
}

void PhotosRegister::rebuild()
{
    m_dirty = false;
    const Document& doc = m_bar.editor().document();
    QList<std::pair<QString, QString>> found;
    collectImages(m_bar.editor().currentPage(), found); // die der aktuellen Seite zuerst
    for (int i = 0; i < doc.pageCount(); ++i)
        if (i != m_bar.editor().currentPageIndex())
            collectImages(doc.page(i), found);
    collectImages(doc.masterPage(), found);
    QList<Picture> pictures;
    QSet<QString> seen;
    for (const auto& [key, name] : std::as_const(found)) {
        if (key.isEmpty() || seen.contains(key) || !imagepool::contains(key))
            continue;
        seen.insert(key);
        pictures << Picture{key, name};
        if (pictures.size() >= 60)
            break;
    }
    const bool same = pictures.size() == m_pictures.size()
                      && std::equal(pictures.begin(), pictures.end(), m_pictures.begin(), [](const Picture& a, const Picture& b) {
                             return a.key == b.key && a.name == b.name;
                         });
    m_images->setVisible(!pictures.isEmpty());
    m_noImages->setVisible(pictures.isEmpty());
    if (same)
        return;
    m_pictures = pictures;
    QList<int> items;
    for (int i = 0; i < m_pictures.size(); ++i)
        items << i;
    m_images->setItems(items);
}

NodeId PhotosRegister::insertDocumentImage(const QString& key, std::optional<QPointF> at, NodeId frame)
{
    const QByteArray data = imagepool::encoded(key);
    if (data.isEmpty())
        return InvalidNodeId;
    QString name;
    for (const Picture& p : std::as_const(m_pictures))
        if (p.key == key)
            name = p.name;
    if (frame == InvalidNodeId && !at)
        frame = m_bar.selectedPhotoFrame();
    return m_bar.insertImage(data, name, at, frame);
}

QString PhotosRegister::tileId(int item) const
{
    return m_pictures.value(item).key;
}

QString PhotosRegister::tileName(int item) const
{
    const QString name = m_pictures.value(item).name;
    return name.isEmpty() ? SimpleSidebar::tr("Bild %1").arg(item + 1) : name;
}

QString PhotosRegister::tileToolTip(int item) const
{
    const QSize px = imagepool::size(m_pictures.value(item).key);
    return tileName(item) + QStringLiteral("\n%1 × %2 px").arg(px.width()).arg(px.height()) + QLatin1Char('\n')
           + SimpleSidebar::tr("Klick fügt es noch einmal ein");
}

QPixmap PhotosRegister::tileThumbnail(int item, const QSize& size, qreal dpr)
{
    const QString key = m_pictures.value(item).key;
    if (key.isEmpty() || size.isEmpty())
        return {};
    const QString cache = QStringLiteral("%1|%2x%3|%4").arg(key).arg(size.width()).arg(size.height()).arg(dpr);
    if (const auto it = m_thumbs.constFind(cache); it != m_thumbs.constEnd())
        return *it;
    // Bildausschnitt deckend in der Kachel, runde Ecken
    const QSize px(std::max(1, int(std::lround(size.width() * dpr))), std::max(1, int(std::lround(size.height() * dpr))));
    const QImage source = imagepool::displayImage(key, px);
    QImage img(px, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    if (!source.isNull()) {
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        QPainterPath round;
        round.addRoundedRect(QRectF(img.rect()), 4 * dpr, 4 * dpr);
        p.setClipPath(round);
        const QSize fill = source.size().scaled(px, Qt::KeepAspectRatioByExpanding);
        p.drawImage(QRect((px.width() - fill.width()) / 2, (px.height() - fill.height()) / 2, fill.width(), fill.height()), source);
    }
    img.setDevicePixelRatio(dpr);
    const QPixmap pm = QPixmap::fromImage(img);
    m_thumbs.insert(cache, pm);
    return pm;
}

QString PhotosRegister::tileDragData(int item) const
{
    return QStringLiteral("docimage:") + m_pictures.value(item).key;
}

void PhotosRegister::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasUrls() || event->mimeData()->hasImage())
        event->acceptProposedAction();
}

void PhotosRegister::dropEvent(QDropEvent* event)
{
    // Eigene Bilder: in den gewählten Fotorahmen bzw. mitten auf die Seite
    bool any = false;
    for (const QUrl& url : event->mimeData()->urls()) {
        QFile f(url.toLocalFile());
        if (url.isLocalFile() && f.open(QIODevice::ReadOnly))
            any = m_bar.insertImage(f.readAll(), QFileInfo(f.fileName()).fileName()) != InvalidNodeId || any;
    }
    if (!any && event->mimeData()->hasImage())
        any = m_bar.editor().importImage(qvariant_cast<QImage>(event->mimeData()->imageData())) != InvalidNodeId;
    if (any)
        event->acceptProposedAction();
}

// --- 6. Bildersuche --------------------------------------------------------------------------------------------------

ImageSearchRegister::ImageSearchRegister(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
{
    setObjectName(QStringLiteral("simpleImageSearch"));
    QVBoxLayout* box = registerLayout(this);
    // Dieselbe Bildersuche wie Bitmaps › Bildersuche, in der schmalen Form der Seitenleiste
    m_search = new ImageSearchPanel(ImageSearchPanel::Layout::Compact, this);
    m_search->setDragFormat(SimpleSidebar::mimeFormat());
    box->addWidget(m_search, 1);
    auto* hint = new QLabel(SimpleSidebar::tr("Klick fügt ein, Ziehen legt es an die Stelle; ein markierter Fotorahmen bekommt das Foto. "
                                              "Doppelklick zeigt es gross."),
                            this);
    hint->setObjectName(QStringLiteral("simpleImageSearchHint"));
    hint->setWordWrap(true);
    hintStyled(hint, QStringLiteral(" font-size: 11px;"));
    box->addWidget(hint);
    // Mit Treffern braucht die Liste den Platz: der Hinweis steht nur, solange die Liste leer ist
    auto syncHint = [this, hint] { hint->setVisible(m_search->list()->count() == 0); };
    connect(m_search->list()->model(), &QAbstractItemModel::rowsInserted, hint, syncHint);
    connect(m_search->list()->model(), &QAbstractItemModel::rowsRemoved, hint, syncHint);
    connect(m_search->list()->model(), &QAbstractItemModel::modelReset, hint, syncHint);
    connect(m_search, &ImageSearchPanel::hitClicked, this, [this](int row) { insertHit(row); });
    connect(m_search, &ImageSearchPanel::downloaded, this, [this](const imagesearch::Hit& hit, const QByteArray& data) {
        m_bar.insertImage(data, imagesearch::attribution(hit));
    });
    connect(m_search, &ImageSearchPanel::optionsRequested, this, [this] {
        if (m_bar.hooks().imageSearchOptions)
            m_bar.hooks().imageSearchOptions(this);
    });
}

void ImageSearchRegister::insertHit(int row, std::optional<QPointF> at, NodeId frame)
{
    if (!m_search->canInsert(row))
        return;
    if (frame == InvalidNodeId && !at)
        frame = m_bar.selectedPhotoFrame();
    QPointer<ImageSearchRegister> self(this);
    m_search->download(row, [self, at, frame](const imagesearch::Hit& hit, const QByteArray& data) {
        if (!self)
            return;
        SimpleSidebar& bar = self->m_bar;
        const QString name = imagesearch::attribution(hit);
        const QByteArray head = data.left(512);
        const bool svg = head.contains("<svg");
        NodeId id = InvalidNodeId;
        if (frame != InvalidNodeId && !svg)
            id = bar.editor().fillPhotoFrame(frame, data, name, SimpleSidebar::tr("Foto in den Rahmen"));
        if (id == InvalidNodeId && svg) {
            // Symbol als Vektor (bearbeitbare Kurven), dann an die Ablagestelle
            id = imagesearch::insert(bar.editor(), hit, data);
            if (id != InvalidNodeId && at) {
                const QPointF d = *at - bar.editor().selectionBounds().center();
                bar.editor().transformSelection(QTransform::fromTranslate(d.x(), d.y()), SimpleSidebar::tr("Verschieben"));
            }
        } else if (id == InvalidNodeId) {
            id = bar.editor().importImage(data, at, name);
        }
        if (id != InvalidNodeId && bar.hooks().message)
            bar.hooks().message(name + QStringLiteral(" – ") + hit.condition);
    });
}

// --- 7. Marke -------------------------------------------------------------------------------------------------------

namespace {

class BrandRegister : public QWidget {
public:
    explicit BrandRegister(SimpleSidebar& bar)
        : m_bar(bar)
    {
        setObjectName(QStringLiteral("simpleBrand"));
        QVBoxLayout* outer = registerLayout(this);
        m_box = new QVBoxLayout;
        m_box->setSpacing(8);
        outer->addLayout(m_box);
        // Stil des Dokuments (Farbrollen, Paletten, Schriftpaare; SimpleStyles.h): bleibt beim Neuaufbau des CI-Teils stehen
        outer->addWidget(new docstyle::StylesPane(m_bar, this));
        outer->addStretch(1);
        connect(&m_bar.editor(), &Editor::documentChanged, this, [this] { refresh(); });
        connect(&m_bar.editor(), &Editor::documentReplaced, this, [this] { refresh(); });
        rebuild();
    }

protected:
    void showEvent(QShowEvent* event) override
    {
        QWidget::showEvent(event);
        if (std::exchange(m_dirty, false))
            rebuild();
    }

private:
    void refresh()
    {
        if (isVisible())
            rebuild();
        else
            m_dirty = true;
    }

    QToolButton* swatch(const Color& c, const QString& name)
    {
        auto* b = new QToolButton(this);
        b->setFixedSize(34, 34);
        b->setCursor(Qt::PointingHandCursor);
        b->setToolTip(name.isEmpty() ? c.toHex().toUpper() : QStringLiteral("%1 (%2)").arg(name, c.toHex().toUpper()));
        b->setAccessibleName(name.isEmpty() ? c.toHex() : name);
        b->setStyleSheet(QStringLiteral("QToolButton { background: %1; border: 1px solid rgba(0,0,0,0.25); border-radius: 8px; }"
                                        "QToolButton:hover { border: 2px solid palette(highlight); }")
                             .arg(c.toQColor().name()));
        return b;
    }

    void rebuild()
    {
        const Editor& ed = m_bar.editor();
        const ci::Link link = ed.ciLink();
        const StyleSheet sheet = ed.styles();
        // Nur neu aufbauen, wenn sich CI oder Stile geändert haben
        QByteArray key = QJsonDocument(link.toJson()).toJson(QJsonDocument::Compact) + QJsonDocument(sheet.toJson()).toJson(QJsonDocument::Compact);
        if (key == m_key)
            return;
        m_key = key;
        clearLayout(m_box);
        // Ohne CI steht alles im Stil darunter (Karte «Aktueller Stil», «Im Dokument verwendet», «CI-Paket verknüpfen …»)
        if (link.isEmpty())
            return;
        auto* title = new QLabel(SimpleSidebar::tr("CI-Paket «%1»").arg(link.name), this);
        QFont f = title->font();
        f.setBold(true);
        title->setFont(f);
        title->setWordWrap(true);
        m_box->addWidget(title);
        // Hausfarben: als Verweis auf den Farbstil, so folgt das Objekt jeder Änderung des CI
        m_box->addWidget(sectionLabel(SimpleSidebar::tr("Hausfarben"), this));
        auto* explain = new QLabel(SimpleSidebar::tr("Ein Klick färbt das markierte Objekt; ändert sich das CI, zieht die Farbe nach."), this);
        explain->setWordWrap(true);
        hintStyled(explain, QStringLiteral(" font-size: 11px;"));
        m_box->addWidget(explain);
        auto* colors = new QWidget(this);
        auto* flow = new FlowLayout(colors, 6);
        for (const std::pair<QString, Color>& named : link.namedColors()) {
            const QString name = named.first;
            const Color c = named.second;
            QToolButton* b = swatch(c, name);
            b->setObjectName(QStringLiteral("simpleBrandColor"));
            b->setProperty("colorName", name);
            connect(b, &QToolButton::clicked, &m_bar, [this, c, name] { fill(c, name); });
            flow->addWidget(b);
        }
        m_box->addWidget(colors);
        if (const QStringList fonts = link.fonts(); !fonts.isEmpty()) {
            m_box->addWidget(sectionLabel(SimpleSidebar::tr("Schriften"), this));
            for (const QString& family : fonts) {
                auto* b = new QPushButton(family, this);
                b->setObjectName(QStringLiteral("simpleBrandFont"));
                b->setFlat(true);
                b->setCursor(Qt::PointingHandCursor);
                b->setStyleSheet(QStringLiteral("text-align: left; padding: 4px 6px;"));
                QFont ff = b->font();
                ff.setFamily(family);
                ff.setPixelSize(15);
                b->setFont(ff);
                b->setToolTip(SimpleSidebar::tr("Schrift der markierten Texte"));
                connect(b, &QPushButton::clicked, &m_bar, [this, family] {
                    if (m_bar.editor().selectedTexts().isEmpty()) {
                        if (m_bar.hooks().message)
                            m_bar.hooks().message(SimpleSidebar::tr("Zuerst einen Text markieren."));
                        return;
                    }
                    m_bar.editor().applyTextFormat([family](CharFormat& cf) { cf.family = family; }, SimpleSidebar::tr("Schrift"));
                });
                m_box->addWidget(b);
            }
        }
        QList<const ci::ResolvedElement*> logos;
        for (const ci::ResolvedElement& e : link.elements)
            if (e.element.kind == ci::Kind::Logo)
                logos << &e;
        if (!logos.isEmpty()) {
            m_box->addWidget(sectionLabel(SimpleSidebar::tr("Logos"), this));
            auto* holder = new QWidget(this);
            auto* g = new FlowLayout(holder, 8);
            for (const ci::ResolvedElement* e : std::as_const(logos)) {
                auto* b = new QToolButton(holder);
                b->setObjectName(QStringLiteral("simpleBrandLogo"));
                b->setFixedSize(78, 72);
                b->setIconSize(QSize(64, 56));
                const QJsonArray objects = e->element.value.value(QStringLiteral("objects")).toArray();
                const QImage img = ciui::renderObjects(objects, 128);
                if (!img.isNull())
                    b->setIcon(QIcon(QPixmap::fromImage(img)));
                b->setToolTip(SimpleSidebar::tr("%1 – klicken fügt das Logo ein").arg(e->element.name));
                b->setCursor(Qt::PointingHandCursor);
                b->setStyleSheet(theme::css(QStringLiteral("QToolButton { border: 1px solid @fieldBorder; border-radius: 8px; background: @field; }"
                                                           "QToolButton:hover { border-color: @accent; }")));
                connect(b, &QToolButton::clicked, &m_bar, [this, objects] {
                    m_bar.editor().insertObjects(objects, std::nullopt, SimpleSidebar::tr("Logo einfügen"));
                });
                g->addWidget(b);
            }
            m_box->addWidget(holder);
        }
        if (!sheet.paragraphs.isEmpty()) {
            m_box->addWidget(sectionLabel(SimpleSidebar::tr("Absatzstile"), this));
            for (const ParagraphStyle& style : sheet.paragraphs) {
                if (!link.find(ci::Kind::Paragraph, style.name))
                    continue; // nur die des CI
                QPushButton* b = styleSample(style, this);
                connect(b, &QPushButton::clicked, &m_bar, [this, name = style.name] { useParagraphStyle(m_bar, name); });
                m_box->addWidget(b);
            }
        }
    }

    // Füllung der Auswahl: CI-Farbe als Verweis auf den Farbstil (wenn es ihn gibt), sonst als Wert
    void fill(const Color& c, const QString& name)
    {
        Editor& ed = m_bar.editor();
        if (ed.selection().isEmpty()) {
            if (m_bar.hooks().message)
                m_bar.hooks().message(SimpleSidebar::tr("Zuerst ein Objekt markieren."));
            return;
        }
        if (!name.isEmpty() && ed.styles().color(name))
            ed.applyStyle(QStringLiteral("color"), name, true);
        else
            ed.setSelectionFill(Fill::solid(c));
    }

    SimpleSidebar& m_bar;
    QVBoxLayout* m_box = nullptr;
    QByteArray m_key;
    bool m_dirty = false;
};

} // namespace

QWidget* createBrandRegister(SimpleSidebar& bar)
{
    return new BrandRegister(bar);
}

// --- 9. Ebenen ------------------------------------------------------------------------------------------------------

namespace {

constexpr int kIdRole = Qt::UserRole;
constexpr int kHiddenRole = Qt::UserRole + 1;
constexpr int kLockedRole = Qt::UserRole + 2;
const char* const kLayerMime = "application/x-tangenta-simple-layer";

// Zeile: Vorschau, Name, rechts Auge und Schloss
class LayerDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    std::function<void(int row)> toggleHidden, toggleLocked;

    static QRect eye(const QRect& r) { return QRect(r.right() - 50, r.center().y() - 10, 20, 20); }
    static QRect lock(const QRect& r) { return QRect(r.right() - 26, r.center().y() - 10, 20, 20); }

    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        QSize s = QStyledItemDelegate::sizeHint(option, index);
        s.setHeight(std::max(s.height(), 34));
        return s;
    }

    void paint(QPainter* p, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        QStyleOptionViewItem o = option;
        o.rect.setRight(o.rect.right() - 56);
        if (index.data(kHiddenRole).toBool())
            o.palette.setColor(QPalette::Text, option.palette.color(QPalette::Disabled, QPalette::Text));
        // Auswahl über die ganze Zeile
        if (option.state & QStyle::State_Selected)
            p->fillRect(option.rect, option.palette.color(QPalette::Highlight).lighter(theme::isDark() ? 60 : 170));
        o.state &= ~QStyle::State_Selected;
        QStyledItemDelegate::paint(p, o, index);
        const bool hidden = index.data(kHiddenRole).toBool(), locked = index.data(kLockedRole).toBool();
        icon(hidden ? QStringLiteral("layer-hidden") : QStringLiteral("layer-visible")).paint(p, eye(option.rect));
        icon(locked ? QStringLiteral("lock") : QStringLiteral("unlock")).paint(p, lock(option.rect), Qt::AlignCenter,
                                                                                  locked ? QIcon::Normal : QIcon::Disabled);
    }

    bool editorEvent(QEvent* event, QAbstractItemModel* model, const QStyleOptionViewItem& option, const QModelIndex& index) override
    {
        if (event->type() == QEvent::MouseButtonRelease || event->type() == QEvent::MouseButtonPress
            || event->type() == QEvent::MouseButtonDblClick) {
            const QPoint pos = static_cast<QMouseEvent*>(event)->position().toPoint();
            const bool onEye = eye(option.rect).adjusted(-2, -2, 2, 2).contains(pos);
            const bool onLock = lock(option.rect).adjusted(-2, -2, 2, 2).contains(pos);
            if (onEye || onLock) {
                if (event->type() == QEvent::MouseButtonRelease)
                    (onEye ? toggleHidden : toggleLocked)(index.row());
                return true;
            }
        }
        return QStyledItemDelegate::editorEvent(event, model, option, index);
    }
};

// Liste mit eigenem Ziehen (Zeile als Text) und eigener Ablage (ordnet über den Editor, ein Rückgängig-Schritt)
class LayerList : public QListWidget {
public:
    using QListWidget::QListWidget;
    std::function<void(int from, int to, bool above)> moved;

protected:
    void startDrag(Qt::DropActions) override
    {
        QListWidgetItem* item = currentItem();
        if (!item)
            return;
        auto* mime = new QMimeData;
        mime->setData(QString::fromLatin1(kLayerMime), QByteArray::number(row(item)));
        simpledrag::start(this, mime, item->icon().pixmap(QSize(32, 32)));
    }
    void dragEnterEvent(QDragEnterEvent* e) override
    {
        if (e->mimeData()->hasFormat(QString::fromLatin1(kLayerMime)))
            e->acceptProposedAction();
    }
    void dragMoveEvent(QDragMoveEvent* e) override
    {
        if (e->mimeData()->hasFormat(QString::fromLatin1(kLayerMime)))
            e->acceptProposedAction();
    }
    void dropEvent(QDropEvent* e) override
    {
        if (!e->mimeData()->hasFormat(QString::fromLatin1(kLayerMime)))
            return;
        const int from = e->mimeData()->data(QString::fromLatin1(kLayerMime)).toInt();
        const QPoint pos = e->position().toPoint();
        QListWidgetItem* target = itemAt(pos);
        int to = target ? row(target) : count() - 1;
        bool above = target ? pos.y() < visualItemRect(target).center().y() : false;
        e->acceptProposedAction();
        if (moved && to >= 0)
            moved(from, to, above);
    }
};

// Kleine Vorschau eines Objekts (Umriss in seiner Füllfarbe)
QIcon objectIcon(const DrawObject& o)
{
    QPixmap pm(48, 48);
    pm.setDevicePixelRatio(2.0);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF box(2, 2, 20, 20);
    p.setPen(QPen(theme::pick(QColor(0xc6, 0xcb, 0xd2), QColor(0x55, 0x5b, 0x64)), 0.8));
    p.setBrush(theme::pick(QColor(255, 255, 255), QColor(0x30, 0x34, 0x3a)));
    p.drawRoundedRect(box, 3, 3);
    if (node_cast<ImageObject>(&o) || node_cast<SuperClipObject>(&o)) {
        QLinearGradient g(box.topLeft(), box.bottomRight());
        g.setColorAt(0, QColor(0x2d, 0x5f, 0x8b));
        g.setColorAt(1, QColor(0xf1, 0xb2, 0x6a));
        p.setBrush(g);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(box.adjusted(2, 2, -2, -2), 2, 2);
        return QIcon(pm);
    }
    if (node_cast<TextObject>(&o)) {
        QFont f;
        f.setPixelSize(14);
        f.setBold(true);
        p.setFont(f);
        const std::optional<Color> c = o.style().fill.representativeColor();
        const QColor ink = c ? c->toQColor() : theme::pick(QColor(40, 40, 40), QColor(220, 220, 220));
        // Weisser Text auf dem weissen Feld (bzw. dunkler im dunklen Schema) wäre unsichtbar: dann ein Grund in der
        // Gegenfarbe, die Textfarbe bleibt als Hinweis (Fehler F1 der Probe vom 26.12.2026)
        auto luminance = [](const QColor& q) { return 0.2126 * q.redF() + 0.7152 * q.greenF() + 0.0722 * q.blueF(); };
        const QColor paper = theme::pick(QColor(255, 255, 255), QColor(0x30, 0x34, 0x3a));
        if (std::abs(luminance(ink) - luminance(paper)) < 0.35) {
            p.setPen(Qt::NoPen);
            p.setBrush(luminance(ink) > 0.5 ? QColor(0x3a, 0x3f, 0x46) : QColor(0xf2, 0xf3, 0xf5));
            p.drawRoundedRect(box.adjusted(1.5, 1.5, -1.5, -1.5), 2.5, 2.5);
        }
        p.setPen(ink);
        p.drawText(box, Qt::AlignCenter, QStringLiteral("T"));
        return QIcon(pm);
    }
    const QPainterPath path = o.path();
    const QRectF b = path.boundingRect();
    if (b.isEmpty() && b.width() <= 0)
        return QIcon(pm);
    const QRectF inner = box.adjusted(3, 3, -3, -3);
    const double s = std::min(inner.width() / std::max(0.01, b.width()), inner.height() / std::max(0.01, b.height()));
    const QTransform m = QTransform::fromTranslate(-b.center().x(), -b.center().y()) * QTransform::fromScale(s, s)
                         * QTransform::fromTranslate(inner.center().x(), inner.center().y());
    const std::optional<Color> fill = o.style().fill.representativeColor();
    p.setBrush(fill ? QBrush(fill->toQColor()) : Qt::NoBrush);
    p.setPen(o.style().stroke ? QPen(o.style().stroke->toQColor(), 1.0) : QPen(Qt::NoPen));
    p.drawPath(m.map(path));
    return QIcon(pm);
}

} // namespace

LayersRegister::LayersRegister(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
{
    setObjectName(QStringLiteral("simpleLayers"));
    QVBoxLayout* box = registerLayout(this);
    m_hint = new QLabel(SimpleSidebar::tr("Oben liegt vorne. Ziehen ändert die Reihenfolge."), this);
    m_hint->setWordWrap(true);
    hintStyled(m_hint);
    box->addWidget(m_hint);
    auto* list = new LayerList(this);
    m_list = list;
    m_list->setObjectName(QStringLiteral("simpleLayerList"));
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    m_list->setDragEnabled(true);
    m_list->setAcceptDrops(true);
    m_list->setDropIndicatorShown(true);
    m_list->setDragDropMode(QAbstractItemView::DragDrop);
    m_list->setIconSize(QSize(24, 24));
    m_list->setFrameShape(QFrame::NoFrame);
    m_list->setStyleSheet(QStringLiteral("QListWidget { background: transparent; }"));
    auto* delegate = new LayerDelegate(m_list);
    delegate->toggleHidden = [this](int row) { toggleHidden(row); };
    delegate->toggleLocked = [this](int row) { toggleLocked(row); };
    m_list->setItemDelegate(delegate);
    list->moved = [this](int from, int to, bool above) { moveRow(from, to, above); };
    box->addWidget(m_list, 1);
    connect(m_list, &QListWidget::itemSelectionChanged, this, [this] {
        if (m_syncing)
            return;
        const QList<QListWidgetItem*> items = m_list->selectedItems();
        if (items.isEmpty())
            return;
        const NodeId id = items.first()->data(kIdRole).toULongLong();
        if (m_bar.canvas().toolId() != ToolId::Pick)
            m_bar.canvas().setTool(ToolId::Pick);
        m_bar.editor().setSelection({id});
    });
    // Nur sichtbar nachführen (in «Fortgeschritten» und in anderen Registern ruht die Liste)
    auto refresh = [this] {
        if (isVisible())
            rebuild();
        else
            m_dirty = true;
    };
    connect(&m_bar.editor(), &Editor::documentChanged, this, refresh);
    connect(&m_bar.editor(), &Editor::documentReplaced, this, refresh);
    connect(&m_bar.editor(), &Editor::currentPageChanged, this, refresh);
    connect(&m_bar.editor(), &Editor::selectionChanged, this, [this] {
        if (isVisible())
            syncSelection();
    });
    rebuild();
}

void LayersRegister::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if (std::exchange(m_dirty, false))
        rebuild();
    else
        syncSelection();
}

void LayersRegister::rebuild()
{
    m_syncing = true;
    m_list->clear();
    const Editor& ed = m_bar.editor();
    const Page& page = ed.currentPage();
    // Oberste Ebene, oberstes Objekt zuerst (oben = vorne)
    for (int l = page.childCount() - 1; l >= 0; --l) {
        const auto* layer = node_cast<Layer>(page.child(l));
        if (!layer || !layer->visible())
            continue;
        for (int i = layer->childCount() - 1; i >= 0; --i) {
            const auto* o = node_cast<DrawObject>(layer->child(i));
            if (!o)
                continue;
            auto* item = new QListWidgetItem(objectIcon(*o), displayName(*o), m_list);
            item->setData(kIdRole, QVariant::fromValue<qulonglong>(o->id()));
            item->setData(kHiddenRole, o->hidden());
            item->setData(kLockedRole, o->locked() || layer->locked());
            item->setToolTip(o->hidden() ? SimpleSidebar::tr("Ausgeblendet") : QString());
            if (layer->locked())
                item->setFlags(item->flags() & ~Qt::ItemIsDragEnabled);
        }
    }
    m_hint->setText(m_list->count() == 0 ? SimpleSidebar::tr("Auf dieser Seite liegt noch nichts. Fügen Sie links Elemente, Text oder Fotos ein.")
                                         : SimpleSidebar::tr("Oben liegt vorne. Ziehen ändert die Reihenfolge."));
    m_syncing = false;
    syncSelection();
}

void LayersRegister::syncSelection()
{
    m_syncing = true;
    const QList<NodeId>& sel = m_bar.editor().selection();
    for (int i = 0; i < m_list->count(); ++i)
        m_list->item(i)->setSelected(sel.contains(m_list->item(i)->data(kIdRole).toULongLong()));
    m_syncing = false;
}

NodeId LayersRegister::objectAt(int row) const
{
    if (row < 0 || row >= m_list->count())
        return InvalidNodeId;
    return m_list->item(row)->data(kIdRole).toULongLong();
}

void LayersRegister::moveRow(int from, int to, bool above)
{
    const NodeId id = objectAt(from), target = objectAt(to);
    if (id == InvalidNodeId || target == InvalidNodeId || id == target)
        return;
    // Liste oben = vorne: über einer Zeile ablegen heisst davor
    m_bar.editor().moveObjectRelativeTo(id, target, above);
}

void LayersRegister::toggleHidden(int row)
{
    const NodeId id = objectAt(row);
    if (const auto* o = m_bar.editor().document().findAs<DrawObject>(id))
        m_bar.editor().setObjectHidden(id, !o->hidden());
}

void LayersRegister::toggleLocked(int row)
{
    const NodeId id = objectAt(row);
    const auto* o = m_bar.editor().document().findAs<DrawObject>(id);
    if (!o)
        return;
    const bool lock = !o->locked();
    m_bar.editor().setSelection({id});
    m_bar.editor().setSelectionLocked(lock);
}

QRect LayersRegister::eyeRect(int row) const
{
    return row >= 0 && row < m_list->count() ? LayerDelegate::eye(m_list->visualItemRect(m_list->item(row))) : QRect();
}

QRect LayersRegister::lockRect(int row) const
{
    return row >= 0 && row < m_list->count() ? LayerDelegate::lock(m_list->visualItemRect(m_list->item(row))) : QRect();
}

} // namespace vek::simple
