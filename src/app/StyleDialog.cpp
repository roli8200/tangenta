#include "StyleDialog.h"
#include "Theme.h"

#include "ColorDialog.h"
#include "Icons.h"
#include "Editor.h"
#include "FontBox.h"
#include "TextFlow.h"
#include "TextObject.h"

#include <QButtonGroup>
#include <functional>
#include <QTabWidget>
#include <QMenu>
#include <QFrame>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QSpinBox>
#include <QTextDocument>
#include <QToolButton>
#include <QVBoxLayout>

#include "BaselineGrid.h"
#include "Document.h"
#include "Page.h"

#include <QFontMetricsF>

namespace vek {

namespace {

QDoubleSpinBox* spin(QWidget* parent, double lo, double hi, int decimals, const QString& suffix)
{
    // Breite nach Inhalt: Wert und Einheit vollständig sichtbar, auch im Windows-11-Stil (Pfeile nebeneinander)
    auto* s = new QDoubleSpinBox(parent);
    s->setMinimumWidth(118);
    s->setRange(lo, hi);
    s->setDecimals(decimals);
    s->setSuffix(suffix);
    s->setKeyboardTracking(false);
    return s;
}

// Symbol 40 x 40 im Grau der übrigen Programmsymbole (text-bold, align-left …)
QIcon painted(const std::function<void(QPainter&)>& draw)
{
    QPixmap pm(40, 40);
    pm.fill(Qt::transparent);
    QPainter painter(&pm);
    painter.setRenderHint(QPainter::Antialiasing);
    const QColor ink = theme::pick(QColor(87, 87, 87), QColor(0xc8, 0xcc, 0xd2));
    painter.setPen(QPen(ink, 3.0, Qt::SolidLine, Qt::FlatCap));
    painter.setBrush(ink);
    draw(painter);
    painter.end();
    return QIcon(pm);
}

// Zeilen eines Absatzes als Striche
void lines(QPainter& p, double x0, double x1, const QList<double>& ys)
{
    for (double y : ys)
        p.drawLine(QPointF(x0, y), QPointF(x1, y));
}

// Pfeil senkrecht (up = nach oben) bzw. waagrecht (right = nach rechts)
void arrowV(QPainter& p, double x, double y0, double y1, bool up)
{
    p.drawLine(QPointF(x, y0), QPointF(x, y1));
    const double tip = up ? y0 : y1, d = up ? 5 : -5;
    p.drawPolygon(QPolygonF{QPointF(x, tip - (up ? 1 : -1)), QPointF(x - 5, tip + d), QPointF(x + 5, tip + d)});
}

void arrowH(QPainter& p, double y, double x0, double x1, bool right)
{
    p.drawLine(QPointF(x0, y), QPointF(x1, y));
    const double tip = right ? x1 : x0, d = right ? -5 : 5;
    p.drawPolygon(QPolygonF{QPointF(tip + (right ? 1 : -1), y), QPointF(tip + d, y - 5), QPointF(tip + d, y + 5)});
}

QWidget* section(QWidget* parent, const QString& title)
{
    // Abschnittstitel wie in Word: fette Zeile mit feiner Linie, ohne schweren Rahmen
    auto* w = new QWidget(parent);
    auto* h = new QHBoxLayout(w);
    h->setContentsMargins(0, 4, 0, 0);
    h->setSpacing(8);
    auto* l = new QLabel(title, w);
    QFont f = l->font();
    f.setBold(true);
    l->setFont(f);
    auto* line = new QFrame(w);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Plain);
    line->setStyleSheet(QStringLiteral("color: palette(mid);"));
    h->addWidget(l);
    h->addWidget(line, 1);
    return w;
}

} // namespace

StyleDialog::StyleDialog(const Editor& editor, const QString& kind, const QString& original, const CharFormat& chars,
                         const TextParagraph& paragraph, QWidget* parent)
    : QDialog(parent), m_editor(editor), m_kind(kind), m_original(original)
{
    const bool para = kind == QLatin1String("paragraph");
    setWindowTitle(para ? (original.isEmpty() ? tr("Neuer Absatzstil") : tr("Absatzstil ändern"))
                        : (original.isEmpty() ? tr("Neuer Zeichenstil") : tr("Zeichenstil ändern")));
    setObjectName(QStringLiteral("styleDialog"));
    const StyleSheet sheet = editor.styles();
    setMinimumWidth(820);
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(14);
    layout->setContentsMargins(16, 16, 16, 14);

    // ---- Eigenschaften ----------------------------------------------------------------------------------------
    layout->addWidget(section(this, tr("Eigenschaften")));
    auto* props = new QWidget(this);
    auto* pf = new QFormLayout(props);
    pf->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    pf->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    pf->setHorizontalSpacing(12);
    pf->setVerticalSpacing(10);
    pf->setContentsMargins(8, 0, 0, 0);
    m_name = new QLineEdit(original, props);
    m_name->setObjectName(QStringLiteral("styleName"));
    m_name->setPlaceholderText(para ? tr("z. B. Überschrift 1") : tr("z. B. Hervorhebung"));
    pf->addRow(tr("Name:"), m_name);
    m_basedOn = new QComboBox(props);
    m_basedOn->addItem(icon(QStringLiteral("docker-styles")), tr("(keiner – Werte unten)"), QString());
    if (para)
        for (const ParagraphStyle& s : sheet.paragraphs)
            if (s.name != original)
                m_basedOn->addItem(icon(QStringLiteral("docker-styles")), s.name, s.name);
    if (!para)
        for (const CharacterStyle& s : sheet.characters)
            if (s.name != original)
                m_basedOn->addItem(icon(QStringLiteral("docker-styles")), s.name, s.name);
    m_basedOn->setToolTip(tr("Übernimmt die Werte eines bestehenden Stils als Ausgangspunkt"));
    pf->addRow(tr("Ausgehend von:"), m_basedOn);
    if (para) {
        m_next = new QComboBox(props);
        m_next->setObjectName(QStringLiteral("nextStyle"));
        m_next->addItem(icon(QStringLiteral("docker-styles")), tr("(derselbe Stil)"), QString());
        for (const ParagraphStyle& s : sheet.paragraphs)
            if (s.name != original)
                m_next->addItem(icon(QStringLiteral("docker-styles")), s.name, s.name);
        if (const ParagraphStyle* self = sheet.paragraph(original))
            m_next->setCurrentIndex(std::max(0, m_next->findData(self->next)));
        m_next->setToolTip(tr("Nach Enter am Ende eines Absatzes mit diesem Stil geht es in diesem Stil weiter"));
        pf->addRow(tr("Stil für folgenden Absatz:"), m_next);
    }
    layout->addWidget(props);

    // ---- Formatierung: zwei Symbolleisten wie in der Textverarbeitung ------------------------------------------
    layout->addWidget(section(this, tr("Formatierung")));
    auto* format = new QWidget(this);
    auto* fv = new QVBoxLayout(format);
    fv->setSpacing(10);
    fv->setContentsMargins(8, 0, 0, 0);
    const QSize iconSize(20, 20);
    auto toolButton = [&](QWidget* parent, const QIcon& ic, const QString& tip) {
        auto* b = new QToolButton(parent);
        b->setIcon(ic);
        b->setIconSize(iconSize);
        b->setToolTip(tip);
        b->setAccessibleName(tip);
        b->setCheckable(true);
        b->setAutoRaise(true);
        b->setFixedSize(32, 30);
        return b;
    };
    auto separator = [&](QWidget* parent) {
        auto* line = new QFrame(parent);
        line->setFrameShape(QFrame::VLine);
        line->setFrameShadow(QFrame::Sunken);
        line->setFixedHeight(22);
        return line;
    };
    // Zeile 1: Schrift, Grösse | fett kursiv unterstrichen | Farbe
    auto* row1 = new QHBoxLayout;
    row1->setSpacing(6);
    m_font = new FontBox(editor, format);
    m_font->setMinimumWidth(210);
    m_size = spin(format, 1, 500, 1, QStringLiteral(" pt"));
    m_size->setObjectName(QStringLiteral("styleSize"));
    m_size->setToolTip(tr("Schriftgrösse"));
    m_bold = toolButton(format, icon(QStringLiteral("text-bold")), tr("Fett"));
    m_italic = toolButton(format, icon(QStringLiteral("text-italic")), tr("Kursiv"));
    {
        // Symbol «U» unterstrichen im Stil der übrigen Symbole gezeichnet
        QPixmap pm(40, 40);
        pm.fill(Qt::transparent);
        QPainter painter(&pm);
        painter.setRenderHint(QPainter::Antialiasing);
        QFont f = font();
        f.setPixelSize(28);
        f.setBold(true);
        painter.setFont(f);
        // im Grau der übrigen Symbole (text-bold, text-italic)
        const QColor ink = theme::pick(QColor(87, 87, 87), QColor(0xc8, 0xcc, 0xd2));
        painter.setPen(ink);
        painter.drawText(QRect(0, -2, 40, 36), Qt::AlignCenter, QStringLiteral("U"));
        painter.fillRect(QRectF(9, 34, 22, 3), ink);
        painter.end();
        m_underline = toolButton(format, QIcon(pm), tr("Unterstrichen"));
    }
    m_colorButton = new QToolButton(format);
    m_colorButton->setToolTip(tr("Schriftfarbe"));
    m_colorButton->setPopupMode(QToolButton::MenuButtonPopup);
    m_colorButton->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_colorButton->setIconSize(QSize(44, 16));
    m_colorButton->setFixedSize(70, 30);
    auto* colorMenu = new QMenu(m_colorButton);
    m_objectColor = new QCheckBox(tr("Farbe des Objekts"), format); // Zustand; im Menü als Eintrag bedient
    m_objectColor->setToolTip(tr("Ohne eigene Farbe: der Text nimmt die Füllung des Textobjekts"));
    m_objectColor->hide();
    colorMenu->addAction(icon(QStringLiteral("color-palettes")), tr("Farbe wählen …"), this, [this] { m_colorButton->click(); });
    colorMenu->addAction(icon(QStringLiteral("text-frame")), tr("Farbe des Objekts"), this, [this] { m_objectColor->setChecked(true); });
    // Farbstile (ROKA 08.12.2026): der Stil verweist auf die Farbe und folgt jeder Änderung des Farbstils
    if (const StyleSheet colors = editor.styles(); !colors.colors.isEmpty()) {
        colorMenu->addSeparator();
        for (const ColorStyle& c : colors.colors) {
            QPixmap swatch(16, 16);
            swatch.fill(c.color.toQColor());
            colorMenu->addAction(QIcon(swatch), tr("Farbstil «%1»").arg(c.name), this, [this, c] {
                m_color = c.color;
                m_colorStyle = c.name;
                m_objectColor->setChecked(false);
                updatePreview();
            });
        }
    }
    m_colorButton->setMenu(colorMenu);
    row1->addWidget(m_font, 1);
    row1->addWidget(m_size);
    row1->addSpacing(4);
    row1->addWidget(separator(format));
    row1->addWidget(m_bold);
    row1->addWidget(m_italic);
    row1->addWidget(m_underline);
    row1->addWidget(separator(format));
    row1->addWidget(m_colorButton);
    fv->addLayout(row1);
    m_tracking = spin(format, -500, 1000, 0, QStringLiteral(" ‰"));
    m_tracking->setToolTip(tr("Zeichenabstand in Tausendstel der Schriftgrösse"));

    // Zeile 2 (Absatzstile): Ausrichtung | Zeilenabstand | Abstand vor/nach
    if (para) {
        auto* row2 = new QHBoxLayout;
        row2->setSpacing(6);
        m_align = new QButtonGroup(format);
        m_align->setExclusive(true);
        const QStringList alignNames{tr("Links"), tr("Zentriert"), tr("Rechts"), tr("Blocksatz")};
        const QStringList alignIcons{QStringLiteral("align-left"), QStringLiteral("align-center"), QStringLiteral("align-right"),
                                     QStringLiteral("align-justify")};
        for (int i = 0; i < 4; ++i) {
            QToolButton* b = toolButton(format, icon(alignIcons[i]), alignNames[i]);
            m_align->addButton(b, i);
            row2->addWidget(b);
        }
        row2->addWidget(separator(format));
        // Zeilenabstand 1 / 1,5 / 2 (das genaue Mass im Register «Abstände und Einzüge»)
        m_spacingPreset = new QButtonGroup(format);
        m_spacingPreset->setExclusive(true);
        const QList<std::pair<double, QString>> presets{{100.0, tr("Zeilenabstand einfach")}, {150.0, tr("Zeilenabstand 1,5")},
                                                        {200.0, tr("Zeilenabstand doppelt")}};
        for (int i = 0; i < presets.size(); ++i) {
            const double gap = 7.0 + 3.5 * i;
            QToolButton* b = toolButton(format, painted([gap](QPainter& p) {
                                            lines(p, 14, 36, {20 - gap, 20.0, 20 + gap});
                                            arrowV(p, 6, 6, 34, true);
                                            p.drawPolygon(QPolygonF{QPointF(6, 35), QPointF(1, 29), QPointF(11, 29)});
                                        }),
                                        presets[i].second);
            m_spacingPreset->addButton(b, int(presets[i].first));
            row2->addWidget(b);
        }
        row2->addWidget(separator(format));
        // Abstand oben/unten in Schritten von 6 pt, Einzug links in Schritten von 5 mm (wie in der Textverarbeitung)
        auto stepButton = [&](const QIcon& ic, const QString& tip, const std::function<void()>& fn) {
            QToolButton* b = toolButton(format, ic, tip);
            b->setCheckable(false);
            connect(b, &QToolButton::clicked, this, fn);
            row2->addWidget(b);
        };
        stepButton(painted([](QPainter& p) {
                       lines(p, 14, 36, {24.0, 32.0});
                       arrowV(p, 7, 4, 20, true);
                       p.drawLine(QPointF(14, 10), QPointF(36, 10));
                   }),
                   tr("Abstand oben vergrössern (+6 pt)"), [this] { m_before->setValue(m_before->value() + 6.0); });
        stepButton(painted([](QPainter& p) {
                       lines(p, 14, 36, {24.0, 32.0});
                       arrowV(p, 7, 4, 20, false);
                       p.drawLine(QPointF(14, 10), QPointF(36, 10));
                   }),
                   tr("Abstand oben verkleinern (−6 pt)"), [this] { m_before->setValue(std::max(0.0, m_before->value() - 6.0)); });
        row2->addWidget(separator(format));
        stepButton(painted([](QPainter& p) {
                       lines(p, 20, 36, {10.0, 20.0, 30.0});
                       arrowH(p, 20, 2, 14, false);
                   }),
                   tr("Einzug verkleinern (−5 mm)"), [this] { m_left->setValue(std::max(0.0, m_left->value() - 5.0)); });
        stepButton(painted([](QPainter& p) {
                       lines(p, 20, 36, {10.0, 20.0, 30.0});
                       arrowH(p, 20, 2, 14, true);
                   }),
                   tr("Einzug vergrössern (+5 mm)"), [this] { m_left->setValue(m_left->value() + 5.0); });
        row2->addStretch(1);
        fv->addLayout(row2);
    }
    layout->addWidget(format);

    // ---- Weitere Einstellungen in Registern ---------------------------------------------------------------------
    auto* tabs = new QTabWidget(this);
    tabs->setDocumentMode(true);
    auto page = [&](const QString& title, const QString& iconName) {
        auto* w = new QWidget(tabs);
        auto* f = new QFormLayout(w);
        f->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
        f->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint); // Zahlenfelder nicht über die ganze Breite
        f->setHorizontalSpacing(12);
        f->setVerticalSpacing(10);
        f->setContentsMargins(14, 12, 14, 12);
        tabs->addTab(w, icon(iconName), title);
        return f;
    };
    if (para) {
        {
            auto* w = new QWidget(tabs);
            auto* grid = new QGridLayout(w);
            grid->setContentsMargins(14, 12, 14, 12);
            grid->setHorizontalSpacing(12);
            grid->setVerticalSpacing(10);
            m_lineSpacing = spin(tabs, 50, 500, 0, QStringLiteral(" %"));
            m_lineSpacing->setToolTip(tr("Abstand der Zeilen in % der normalen Zeilenhöhe"));
            m_before = spin(tabs, 0, 500, 1, QStringLiteral(" pt"));
            m_before->setObjectName(QStringLiteral("styleSpaceBefore"));
            m_before->setToolTip(tr("Leerraum über dem Absatz (zum vorherigen Text oder Objekt)"));
            m_after = spin(tabs, 0, 500, 1, QStringLiteral(" pt"));
            m_after->setToolTip(tr("Leerraum unter dem Absatz (zum nächsten Text oder Objekt)"));
            m_left = spin(tabs, 0, 1000, 1, QStringLiteral(" mm"));
            m_right = spin(tabs, 0, 1000, 1, QStringLiteral(" mm"));
            m_first = spin(tabs, -1000, 1000, 1, QStringLiteral(" mm"));
            m_first->setToolTip(tr("Negativer Wert: hängender Einzug"));
            auto label = [&](const QString& text, QWidget* buddy) {
                auto* l = new QLabel(text, w);
                l->setBuddy(buddy);
                l->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
                return l;
            };
            auto heading = [&](const QString& text) {
                auto* l = new QLabel(text, w);
                QFont f = l->font();
                f.setBold(true);
                l->setFont(f);
                return l;
            };
            grid->addWidget(heading(tr("Abstände")), 0, 0, 1, 2);
            grid->addWidget(label(tr("Abstand oben:"), m_before), 1, 0);
            grid->addWidget(m_before, 1, 1);
            grid->addWidget(label(tr("Abstand unten:"), m_after), 2, 0);
            grid->addWidget(m_after, 2, 1);
            grid->addWidget(label(tr("Zeilenabstand:"), m_lineSpacing), 3, 0);
            grid->addWidget(m_lineSpacing, 3, 1);
            grid->setColumnMinimumWidth(2, 36);
            grid->addWidget(heading(tr("Einzüge")), 0, 3, 1, 2);
            grid->addWidget(label(tr("Links:"), m_left), 1, 3);
            grid->addWidget(m_left, 1, 4);
            grid->addWidget(label(tr("Rechts:"), m_right), 2, 3);
            grid->addWidget(m_right, 2, 4);
            grid->addWidget(label(tr("Erste Zeile:"), m_first), 3, 3);
            grid->addWidget(m_first, 3, 4);
            // Grundlinienraster des Dokuments je Absatzstil (ROKA 03.12., wie InDesign)
            m_gridAlign = new QComboBox(w);
            m_gridAlign->setObjectName(QStringLiteral("styleGridAlign"));
            m_gridAlign->addItem(tr("Alle Zeilen"), int(TextParagraph::GridAlign::AllLines));
            m_gridAlign->addItem(tr("Nur erste Zeile"), int(TextParagraph::GridAlign::FirstLine));
            m_gridAlign->addItem(tr("Nicht ausrichten"), int(TextParagraph::GridAlign::None));
            m_gridAlign->setToolTip(tr("Alle Zeilen: Fliesstext. Nur erste Zeile: Überschriften (weitere Zeilen im eigenen "
                                       "Zeilenabstand). Nicht ausrichten: Legenden, Fussnoten, Zitate. Der nächste Absatz "
                                       "mit «Alle Zeilen» rastet wieder ein."));
            grid->addWidget(label(tr("Grundlinienraster:"), m_gridAlign), 4, 0);
            grid->addWidget(m_gridAlign, 4, 1);
            auto* fit = new QPushButton(tr("Zeilenabstand = Raster"), w);
            fit->setObjectName(QStringLiteral("styleFitGrid"));
            fit->setToolTip(tr("Zeilenabstand so wählen, dass jede Zeile genau einen Rasterschritt hoch ist"));
            connect(fit, &QPushButton::clicked, this, &StyleDialog::fitLineSpacingToGrid);
            grid->addWidget(fit, 4, 3, 1, 2, Qt::AlignLeft);
            m_gridHint = new QLabel(w);
            m_gridHint->setWordWrap(true);
            m_gridHint->setStyleSheet(theme::hintStyle());
            grid->addWidget(m_gridHint, 5, 0, 1, 6);
            grid->setColumnStretch(5, 1);
            grid->setRowStretch(6, 1);
            tabs->addTab(w, icon(QStringLiteral("text-frame")), tr("Abstände und Einzüge"));
        }

        QFormLayout* flow = page(tr("Textfluss"), QStringLiteral("text-link"));
        m_keep = new QCheckBox(tr("Hurenkinder und Schusterjungen vermeiden"), tabs);
        m_keepLines = new QSpinBox(tabs);
        m_keepLines->setRange(2, 5);
        m_keepLines->setSuffix(tr(" Zeilen"));
        m_keepLines->setMinimumWidth(118);
        flow->addRow(m_keep);
        flow->addRow(tr("Mindestens:"), m_keepLines);
        m_rightTab = new QCheckBox(tr("Letzter Tabulator rechtsbündig am Rand"), tabs);
        m_leader = new QComboBox(tabs);
        m_leader->addItem(tr("Keine"), QString());
        m_leader->addItem(tr("Punkte ……"), QStringLiteral("."));
        m_leader->addItem(tr("Linie ____"), QStringLiteral("_"));
        m_leader->addItem(tr("Striche – – –"), QStringLiteral("-"));
        m_leader->setFixedWidth(150);
        flow->addRow(m_rightTab);
        flow->addRow(tr("Füllzeichen:"), m_leader);

        QFormLayout* list = page(tr("Aufzählung und Initiale"), QStringLiteral("text-bullets"));
        m_bullet = new QCheckBox(tr("Aufzählungszeichen"), tabs);
        m_dropCap = new QSpinBox(tabs);
        m_dropCap->setRange(0, 6);
        m_dropCap->setSpecialValueText(tr("keine"));
        m_dropCap->setSuffix(tr(" Zeilen"));
        m_dropCap->setMinimumWidth(118);
        list->addRow(m_bullet);
        list->addRow(tr("Initiale über:"), m_dropCap);
    }
    QFormLayout* charPage = page(tr("Zeichen"), QStringLiteral("docker-text"));
    charPage->addRow(tr("Zeichenabstand:"), m_tracking);
    // Platz für den zweizeiligen Hinweis unter «Grundlinienraster» (sonst abgeschnitten)
    tabs->setMaximumHeight(para ? 290 : 100);
    layout->addWidget(tabs);

    // Knöpfe: gedrückt hellblau mit feinem Rand, damit das Symbol sichtbar bleibt (Windows 11 füllt sonst kräftig blau)
    setStyleSheet(theme::css(QStringLiteral(
        "QToolButton { border: 1px solid transparent; border-radius: 4px; padding: 2px; background: transparent; }"
        "QToolButton:hover { background: @{#e8f1fb|#3b4556}; border-color: @{#b9d4ef|#56678a}; }"
        "QToolButton:checked { background: @{#d5e7f8|#2c4466}; border-color: @{#7fb0e0|#4f78b0}; }"
        "QToolButton:pressed { background: @{#c4ddf4|#34507a}; }"
        "QToolButton[popupMode=\"1\"] { padding-right: 16px; }"
        "QToolButton::menu-button { border: none; width: 14px; }")));
    // ---- Vorschau und Beschreibung -------------------------------------------------------------------------------
    m_preview = new QLabel(this);
    m_preview->setObjectName(QStringLiteral("stylePreview"));
    m_preview->setMinimumSize(560, 170);
    m_preview->setAlignment(Qt::AlignCenter);
    // Vorschau wie auf dem Papier: bleibt auch im dunklen Farbschema weiss
    m_preview->setProperty("documentPreview", true);
    m_preview->setStyleSheet(QStringLiteral("QLabel#stylePreview { background: #ffffff; border: 1px solid #c8c8c8; border-radius: 3px; }"));
    layout->addWidget(m_preview, 1);
    m_summary = new QLabel(this);
    m_summary->setObjectName(QStringLiteral("styleSummary"));
    m_summary->setWordWrap(true);
    m_summary->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_summary->setStyleSheet(QStringLiteral("QLabel#styleSummary { background: palette(alternate-base); border: 1px solid palette(mid); "
                                            "border-radius: 3px; padding: 6px 8px; color: palette(text); }"));
    layout->addWidget(m_summary);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, [this] {
        if (!name().isEmpty())
            accept();
        else
            m_name->setFocus();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    auto okEnabled = [this, buttons] { buttons->button(QDialogButtonBox::Ok)->setEnabled(!name().isEmpty()); };
    connect(m_name, &QLineEdit::textChanged, this, okEnabled);

    load(chars, paragraph);
    okEnabled();

    // Ausgehend von: Werte des gewählten Stils übernehmen
    connect(m_basedOn, &QComboBox::currentIndexChanged, this, [this, para] {
        const QString base = m_basedOn->currentData().toString();
        const StyleSheet sheet = m_editor.styles();
        if (para) {
            if (const ParagraphStyle* s = sheet.paragraph(base))
                load(s->chars, s->paragraph);
        } else if (const CharacterStyle* s = sheet.character(base)) {
            load(s->chars, this->paragraph());
        }
    });
    connect(m_colorButton, &QToolButton::clicked, this, [this] {
        if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Schriftfarbe"), m_color.value_or(Color(0, 0, 0)))) {
            m_color = *c;
            // Gleiche Farbe wie ein Farbstil (z. B. eine CI-Farbe): als Verweis, damit der Stil ihr folgt
            m_colorStyle.clear();
            for (const ColorStyle& s : m_editor.styles().colors)
                if (s.color == *c) {
                    m_colorStyle = s.name;
                    break;
                }
            m_objectColor->setChecked(false);
            updatePreview();
        }
    });
    connect(m_objectColor, &QCheckBox::toggled, this, [this](bool on) {
        if (on)
            m_color.reset();
        else if (!m_color)
            m_color = Color(0, 0, 0);
        updatePreview();
    });
    // jede Änderung: Vorschau und Beschreibung
    for (QDoubleSpinBox* s : findChildren<QDoubleSpinBox*>())
        connect(s, &QDoubleSpinBox::valueChanged, this, &StyleDialog::updatePreview);
    for (QSpinBox* s : findChildren<QSpinBox*>())
        connect(s, &QSpinBox::valueChanged, this, &StyleDialog::updatePreview);
    for (QCheckBox* c : findChildren<QCheckBox*>())
        connect(c, &QCheckBox::toggled, this, &StyleDialog::updatePreview);
    for (QToolButton* b : findChildren<QToolButton*>())
        connect(b, &QToolButton::toggled, this, &StyleDialog::updatePreview);
    connect(m_font, &FontBox::familyActivated, this, &StyleDialog::updatePreview);
    if (m_leader)
        connect(m_leader, &QComboBox::currentIndexChanged, this, &StyleDialog::updatePreview);
    if (m_gridAlign) {
        connect(m_gridAlign, &QComboBox::currentIndexChanged, this, &StyleDialog::updatePreview);
        for (QDoubleSpinBox* s : {m_before, m_after, m_lineSpacing, m_size})
            connect(s, &QDoubleSpinBox::valueChanged, this, &StyleDialog::updateGridHint);
        connect(m_gridAlign, &QComboBox::currentIndexChanged, this, &StyleDialog::updateGridHint);
        updateGridHint();
    }
    if (m_spacingPreset) {
        connect(m_spacingPreset, &QButtonGroup::idClicked, this, [this](int id) { m_lineSpacing->setValue(id); });
        auto sync = [this] {
            const int v = int(std::lround(m_lineSpacing->value()));
            if (QAbstractButton* b = m_spacingPreset->button(v))
                b->setChecked(true);
            else if (QAbstractButton* c = m_spacingPreset->checkedButton()) {
                m_spacingPreset->setExclusive(false);
                c->setChecked(false);
                m_spacingPreset->setExclusive(true);
            }
        };
        connect(m_lineSpacing, &QDoubleSpinBox::valueChanged, this, sync);
        sync();
    }
    updatePreview();

    // Gesperrt durch das CI (ROKA 07.12.2026): ansehen ja, ändern nein
    if (QString by; !original.isEmpty() && editor.isStyleCiLocked(kind, original, &by)) {
        m_ciLocked = true;
        const QString tip = Editor::ciLockedText(by);
        auto* banner = new QWidget(this);
        banner->setObjectName(QStringLiteral("ciLockBanner"));
        auto* row = new QHBoxLayout(banner);
        row->setContentsMargins(10, 6, 10, 6);
        auto* lockIcon = new QLabel(banner);
        lockIcon->setPixmap(icon(QStringLiteral("lock")).pixmap(18, 18));
        row->addWidget(lockIcon);
        auto* text = new QLabel(tr("%1. Der Stil lässt sich in diesem Dokument nicht ändern; Änderungen macht, wer das CI pflegt.").arg(tip), banner);
        text->setWordWrap(true);
        row->addWidget(text, 1);
        theme::bind(banner, [banner] {
            banner->setStyleSheet(theme::css(QStringLiteral("QWidget#ciLockBanner { background: @{#fff6e5|#3a3020}; border: 1px solid @{#e6c88a|#6b5a35}; "
                                                            "border-radius: 3px; } QWidget#ciLockBanner QLabel { color: @text; background: transparent; border: none; }")));
        });
        layout->insertWidget(0, banner);
        for (QWidget* w : findChildren<QWidget*>()) {
            if (w == buttons || buttons->isAncestorOf(w) || w == m_preview || w == m_summary || banner->isAncestorOf(w))
                continue;
            if (qobject_cast<QLineEdit*>(w) || qobject_cast<QComboBox*>(w) || qobject_cast<QAbstractSpinBox*>(w)
                || qobject_cast<QAbstractButton*>(w)) {
                w->setEnabled(false);
                w->setToolTip(tip);
            }
        }
        buttons->button(QDialogButtonBox::Ok)->setEnabled(false);
        buttons->button(QDialogButtonBox::Ok)->setToolTip(tip);
        buttons->button(QDialogButtonBox::Cancel)->setText(tr("Schliessen"));
    }
}

void StyleDialog::load(const CharFormat& c, const TextParagraph& p)
{
    const QSignalBlocker b1(m_size);
    m_font->setCurrentFamily(c.family);
    m_size->setValue(c.sizePt);
    m_bold->setChecked(c.bold);
    m_italic->setChecked(c.italic);
    m_underline->setChecked(c.underline);
    m_color = c.color;
    m_colorStyle = c.colorStyle;
    m_objectColor->setChecked(!c.color);
    m_tracking->setValue(c.tracking);
    m_rest = p;
    if (m_align) {
        if (QAbstractButton* b = m_align->button(int(p.align)))
            b->setChecked(true);
        m_lineSpacing->setValue(p.lineSpacing);
        m_before->setValue(p.spaceBefore);
        m_after->setValue(p.spaceAfter);
        m_left->setValue(p.indentLeft);
        m_right->setValue(p.indentRight);
        m_first->setValue(p.indentFirst);
        m_bullet->setChecked(p.bullet);
        m_dropCap->setValue(p.dropCap);
        m_keep->setChecked(std::max(p.keepFirst, p.keepLast) > 1);
        if (m_gridAlign)
            m_gridAlign->setCurrentIndex(std::max(0, m_gridAlign->findData(int(p.gridAlign))));
        m_keepLines->setValue(std::max(2, std::max(p.keepFirst, p.keepLast)));
        m_rightTab->setChecked(p.rightTab);
        m_leader->setCurrentIndex(std::max(0, m_leader->findData(p.tabLeader)));
    }
    updatePreview();
}

QString StyleDialog::name() const
{
    return m_name->text().trimmed();
}

QString StyleDialog::nextStyle() const
{
    return m_next ? m_next->currentData().toString() : QString();
}

CharFormat StyleDialog::chars() const
{
    CharFormat c;
    c.family = m_font->currentFamily().isEmpty() ? QStringLiteral("Arial") : m_font->currentFamily();
    c.sizePt = m_size->value();
    c.bold = m_bold->isChecked();
    c.italic = m_italic->isChecked();
    c.underline = m_underline->isChecked();
    c.color = m_objectColor->isChecked() ? std::nullopt : m_color;
    if (c.color)
        c.colorStyle = m_colorStyle;
    c.tracking = m_tracking->value();
    return c;
}

TextParagraph StyleDialog::paragraph() const
{
    TextParagraph p = m_rest;
    p.runs.clear();
    if (!m_align)
        return p;
    p.align = TextParagraph::Align(std::max(0, m_align->checkedId()));
    p.lineSpacing = m_lineSpacing->value();
    p.spaceBefore = m_before->value();
    p.spaceAfter = m_after->value();
    p.indentLeft = m_left->value();
    p.indentRight = m_right->value();
    p.indentFirst = m_first->value();
    p.bullet = m_bullet->isChecked();
    p.dropCap = m_dropCap->value();
    p.keepFirst = p.keepLast = m_keep->isChecked() ? m_keepLines->value() : 1;
    p.rightTab = m_rightTab->isChecked();
    p.tabLeader = p.rightTab ? m_leader->currentData().toString() : QString();
    if (m_gridAlign)
        p.gridAlign = TextParagraph::GridAlign(m_gridAlign->currentData().toInt());
    m_keepLines->setEnabled(m_keep->isChecked());
    m_leader->setEnabled(m_rightTab->isChecked());
    return p;
}

QString StyleDialog::summary() const
{
    const CharFormat c = chars();
    QStringList parts;
    parts << tr("Schrift: %1, %2 pt").arg(c.family).arg(QLocale().toString(c.sizePt, 'f', c.sizePt == std::floor(c.sizePt) ? 0 : 1));
    if (c.bold)
        parts << tr("fett");
    if (c.italic)
        parts << tr("kursiv");
    if (c.underline)
        parts << tr("unterstrichen");
    if (c.color && !c.colorStyle.isEmpty())
        parts << tr("Farbe «%1» (%2)").arg(c.colorStyle, c.color->toHex());
    else
        parts << (c.color ? tr("Farbe %1").arg(c.color->toHex()) : tr("Farbe des Objekts"));
    if (c.tracking != 0.0)
        parts << tr("Zeichenabstand %1 ‰").arg(c.tracking);
    if (m_align) {
        const TextParagraph p = paragraph();
        const QStringList align{tr("linksbündig"), tr("zentriert"), tr("rechtsbündig"), tr("Blocksatz")};
        parts << align.value(int(p.align));
        parts << tr("Zeilenabstand %1 %").arg(p.lineSpacing);
        parts << tr("Abstand oben %1 pt, unten %2 pt").arg(p.spaceBefore).arg(p.spaceAfter);
        if (p.indentLeft != 0.0 || p.indentRight != 0.0 || p.indentFirst != 0.0)
            parts << tr("Einzug links %1 mm, rechts %2 mm, erste Zeile %3 mm").arg(p.indentLeft).arg(p.indentRight).arg(p.indentFirst);
        if (p.bullet)
            parts << tr("Aufzählung");
        if (p.dropCap > 0)
            parts << tr("Initiale über %1 Zeilen").arg(p.dropCap);
        if (p.keepFirst > 1)
            parts << tr("Hurenkinder/Schusterjungen: mind. %1 Zeilen").arg(p.keepFirst);
        if (p.rightTab)
            parts << tr("rechter Tabulator%1").arg(p.tabLeader.isEmpty() ? QString() : tr(" mit Füllzeichen"));
        if (p.gridAlign == TextParagraph::GridAlign::FirstLine)
            parts << tr("Raster: nur erste Zeile");
        else if (p.gridAlign == TextParagraph::GridAlign::None)
            parts << tr("Raster: nicht ausrichten");
        if (!nextStyle().isEmpty())
            parts << tr("folgender Absatz: %1").arg(nextStyle());
    }
    return parts.join(QStringLiteral(" · "));
}

void StyleDialog::updatePreview()
{
    if (!m_preview || !m_summary)
        return;
    if (m_colorButton) {
        // Farbfeld als Symbol; «Farbe des Objekts» schraffiert
        QPixmap pm(44, 16);
        pm.fill(Qt::transparent);
        QPainter painter(&pm);
        painter.setRenderHint(QPainter::Antialiasing);
        const QRectF box(0.5, 0.5, 43, 15);
        if (m_color) {
            painter.setBrush(m_color->toQColor());
        } else {
            painter.setBrush(QBrush(QColor(150, 150, 150), Qt::BDiagPattern));
        }
        painter.setPen(QPen(QColor(110, 110, 110), 1));
        painter.drawRoundedRect(box, 2, 2);
        painter.end();
        m_colorButton->setIcon(QIcon(pm));
        m_colorButton->setToolTip(m_color ? tr("Schriftfarbe %1").arg(m_color->toHex()) : tr("Schriftfarbe: Farbe des Objekts"));
    }
    // Vorschau wie im Satz: grauer Absatz davor, Beispieltext im Stil, grauer Absatz danach
    const double width = 120.0; // mm
    TextObject t(TextObject::Kind::Paragraph, QSizeF(width, 200));
    const CharFormat grey(QStringLiteral("Arial"), 7, false, false, false, Color(170, 170, 170));
    QList<TextParagraph> ps;
    auto plain = [&](const QString& text) {
        TextParagraph p;
        p.runs << TextRun{text, grey};
        p.spaceAfter = 4;
        return p;
    };
    ps << plain(tr("Vorhergehender Absatz Vorhergehender Absatz Vorhergehender Absatz Vorhergehender Absatz"));
    TextParagraph sample = m_align ? paragraph() : TextParagraph{};
    CharFormat c = chars();
    if (!c.color)
        c.color = Color(30, 30, 30);
    QString text = tr("Beispieltext Beispieltext Beispieltext Beispieltext Beispieltext Beispieltext Beispieltext");
    if (sample.rightTab)
        text = tr("Beispieltext") + QLatin1Char('\t') + QStringLiteral("12");
    sample.runs = {TextRun{text, c}};
    ps << sample;
    ps << plain(tr("Folgender Absatz Folgender Absatz Folgender Absatz Folgender Absatz Folgender Absatz"));
    t.setParagraphs(ps);
    const std::unique_ptr<QTextDocument> doc = t.toDocument(true);
    const TextFlow flow(*doc, {QSizeF(width, 200)}, true);
    const QRectF extent = flow.extent();
    const QSize size = m_preview->size().expandedTo(QSize(520, 150));
    QPixmap pm(size);
    pm.fill(Qt::white);
    QPainter painter(&pm);
    painter.setRenderHint(QPainter::Antialiasing);
    // natürliche Grösse (96 dpi), nur verkleinern, wenn es nicht passt
    const double scale = std::min({96.0 / 25.4, (size.width() - 28.0) / width, (size.height() - 20.0) / std::max(10.0, extent.height())});
    painter.translate(14, 10);
    painter.scale(scale, scale);
    for (const TextPiece& piece : flow.pieces(0))
        painter.fillPath(piece.path, piece.color ? piece.color->toQColor() : QColor(Qt::black));
    painter.end();
    m_preview->setPixmap(pm);
    m_summary->setText(summary());
}

namespace {
// Natürliche Zeilenhöhe der Schrift in mm (wie TextFlow: Zeilenhöhe samt Durchschuss)
double naturalLineMm(const QString& family, double sizePt)
{
    QFont f(family);
    f.setPixelSize(1000);
    const double em = QFontMetricsF(f).lineSpacing() / 1000.0;
    return em * sizePt * 25.4 / 72.0;
}
} // namespace

void StyleDialog::fitLineSpacingToGrid()
{
    const BaselineGrid grid = BaselineGrid::fromJson(m_editor.document().masterPage().options());
    const QString family = m_font->currentFamily().isEmpty() ? QStringLiteral("Arial") : m_font->currentFamily();
    const double natural = naturalLineMm(family, m_size->value());
    if (natural <= 0.0 || grid.step <= 0.0)
        return;
    // ganze Rasterschritte: grosse Schrift bekommt zwei (oder mehr), nie eine Zeile, die nicht hineinpasst
    const int steps = std::max(1, int(std::ceil(natural / grid.step - 0.05)));
    m_lineSpacing->setValue(std::round(steps * grid.step / natural * 1000.0) / 10.0);
}

void StyleDialog::updateGridHint()
{
    if (!m_gridHint)
        return;
    const QJsonObject options = m_editor.document().masterPage().options();
    const BaselineGrid grid = BaselineGrid::fromJson(options);
    const double stepPt = grid.step * 72.0 / 25.4;
    if (!BaselineGrid::alignsText(options)) {
        m_gridHint->setText(tr("Das Dokument richtet Mengentext zurzeit nicht am Grundlinienraster aus "
                               "(Extras › Optionen › Dokument › Gitter). Die Einstellung wirkt, sobald es das tut."));
        return;
    }
    if (m_gridAlign->currentIndex() == 2) {
        m_gridHint->setText(tr("Dieser Absatz folgt dem Raster nicht; der nächste Absatz mit «Alle Zeilen» rastet wieder ein."));
        return;
    }
    auto rows = [&](double pt) { return pt <= 0.0 ? 0 : int(std::ceil(pt / stepPt - 0.01)); };
    m_gridHint->setText(tr("Raster %1 mm (%2 pt): Abstand oben %3 pt ergibt %4, unten %5 pt ergibt %6 Rasterzeile(n).")
                            .arg(QLocale().toString(grid.step, 'f', 1), QLocale().toString(stepPt, 'f', 1))
                            .arg(QLocale().toString(m_before->value(), 'f', 1))
                            .arg(rows(m_before->value()))
                            .arg(QLocale().toString(m_after->value(), 'f', 1))
                            .arg(rows(m_after->value())));
}

} // namespace vek
