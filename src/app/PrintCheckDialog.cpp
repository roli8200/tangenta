#include "PrintCheckDialog.h"

#include "Canvas.h"
#include "Editor.h"
#include "Icons.h"
#include "Options.h"
#include "PageFormats.h"
#include "Theme.h"

#include <QCheckBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

#include <optional>

namespace vek {

namespace {

using printcheck::Finding;
using printcheck::Severity;

// Zeichen für die Schwere: Fehler roter Kreis, Warnung oranges Dreieck, Hinweis blaues «i», alles gut grüner Haken
QPixmap severityPixmap(std::optional<Severity> severity, int size, qreal dpr)
{
    QPixmap pm(QSize(size, size) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF r(1, 1, size - 2, size - 2);
    using theme::Ui;
    const QColor color = !severity ? theme::color(Ui::Success)
                         : *severity == Severity::Error ? theme::color(Ui::Error)
                         : *severity == Severity::Warning ? QColor(0xe0, 0x8a, 0x00)
                                                          : theme::color(Ui::Blue);
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    if (severity && *severity == Severity::Warning) {
        QPainterPath triangle;
        triangle.moveTo(r.center().x(), r.top() + 0.5);
        triangle.lineTo(r.right(), r.bottom() - 1);
        triangle.lineTo(r.left(), r.bottom() - 1);
        triangle.closeSubpath();
        p.setPen(QPen(color, size * 0.08, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPath(triangle);
    } else {
        p.drawEllipse(r);
    }
    p.setPen(QPen(Qt::white, std::max(1.6, size * 0.11), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    const double c = r.center().x();
    if (!severity) {
        p.drawPolyline(QPolygonF{QPointF(r.left() + size * 0.26, r.center().y() + size * 0.02), QPointF(c - size * 0.06, r.bottom() - size * 0.27),
                                 QPointF(r.right() - size * 0.24, r.top() + size * 0.3)});
    } else if (*severity == Severity::Info) {
        p.drawLine(QPointF(c, r.center().y() - size * 0.04), QPointF(c, r.bottom() - size * 0.24));
        p.drawPoint(QPointF(c, r.top() + size * 0.26));
    } else {
        const double top = *severity == Severity::Warning ? r.top() + size * 0.36 : r.top() + size * 0.24;
        p.drawLine(QPointF(c, top), QPointF(c, r.bottom() - size * (*severity == Severity::Warning ? 0.36 : 0.42)));
        p.drawPoint(QPointF(c, r.bottom() - size * (*severity == Severity::Warning ? 0.2 : 0.24)));
    }
    return pm;
}

} // namespace

PrintCheckDialog::PrintCheckDialog(Canvas& canvas, const QList<int>& pages, QWidget* parent)
    : QDialog(parent), m_canvas(canvas), m_pages(pages)
{
    setWindowTitle(tr("Vor dem Druck prüfen"));
    setMinimumSize(660, 480);
    static const QString kSheet = QStringLiteral(R"(
        QLabel#printCheckTitle { font-weight: 600; }
        QLabel#printCheckSummary, QLabel#printCheckDetail, QLabel#printCheckPage { color: @mutedText; }
        QScrollArea#printCheckScroll { border: 1px solid @barBorder; border-radius: 6px; background: @panel; }
        QWidget#printCheckList { background: @panel; }
        QFrame#printCheckItem { background: @menu; border: 1px solid @barBorder; border-radius: 6px; }
        QLabel#printCheckItemTitle { font-weight: 600; color: @text; }
    )");
    theme::bind(this, [this] {
        setStyleSheet(theme::css(kSheet));
        if (!m_findings.isEmpty() || m_listLayout)
            refresh();
    });

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(10);
    auto* head = new QHBoxLayout;
    head->setSpacing(12);
    m_icon = new QLabel(this);
    m_icon->setObjectName(QStringLiteral("printCheckIcon"));
    m_icon->setFixedSize(36, 36);
    head->addWidget(m_icon, 0, Qt::AlignTop);
    auto* texts = new QVBoxLayout;
    texts->setSpacing(2);
    auto* title = new QLabel(tr("Vor dem Druck prüfen"), this);
    title->setObjectName(QStringLiteral("printCheckTitle"));
    QFont big = title->font();
    big.setPointSizeF(big.pointSizeF() * 1.25);
    title->setFont(big);
    texts->addWidget(title);
    m_summary = new QLabel(this);
    m_summary->setObjectName(QStringLiteral("printCheckSummary"));
    m_summary->setWordWrap(true);
    texts->addWidget(m_summary);
    head->addLayout(texts, 1);
    layout->addLayout(head);

    m_safety = new QCheckBox(tr("Sicherheitsabstand auf der Seite anzeigen (%1 mm vom Schnitt)").arg(pageformat::number(printcheck::safetyDistance())), this);
    m_safety->setObjectName(QStringLiteral("printCheckSafety"));
    m_safety->setToolTip(tr("Eine gestrichelte Linie innen auf der Seite: Text und Wichtiges gehören innerhalb dieser Linie"));
    m_safety->setChecked(Options::instance().flag(QStringLiteral("ws/display/safetyMargin")));
    connect(m_safety, &QCheckBox::toggled, this, [this](bool on) {
        Options::instance().set(QStringLiteral("ws/display/safetyMargin"), on);
        m_canvas.update();
    });
    layout->addWidget(m_safety);

    m_scroll = new QScrollArea(this);
    m_scroll->setObjectName(QStringLiteral("printCheckScroll"));
    m_scroll->setWidgetResizable(true);
    m_scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_listBody = new QWidget(m_scroll);
    m_listBody->setObjectName(QStringLiteral("printCheckList"));
    m_listLayout = new QVBoxLayout(m_listBody);
    m_listLayout->setContentsMargins(8, 8, 8, 8);
    m_listLayout->setSpacing(6);
    m_scroll->setWidget(m_listBody);
    layout->addWidget(m_scroll, 1);

    auto* buttons = new QHBoxLayout;
    m_again = new QPushButton(icon(QStringLiteral("help-update")), tr("Erneut prüfen"), this);
    m_again->setObjectName(QStringLiteral("printCheckAgain"));
    buttons->addWidget(m_again);
    buttons->addStretch(1);
    m_cancel = new QPushButton(tr("Schliessen"), this);
    m_cancel->setObjectName(QStringLiteral("printCheckCancel"));
    m_proceed = new QPushButton(icon(QStringLiteral("download")), tr("PDF für die Druckerei herunterladen …"), this);
    m_proceed->setObjectName(QStringLiteral("printCheckProceed"));
    buttons->addWidget(m_cancel);
    buttons->addWidget(m_proceed);
    layout->addLayout(buttons);
    connect(m_again, &QPushButton::clicked, this, &PrintCheckDialog::refresh);
    connect(m_cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_proceed, &QPushButton::clicked, this, [this] {
        if (!m_download)
            emit downloadRequested();
        accept();
    });
    refresh();
    resize(720, 560);
}

void PrintCheckDialog::setDownloadMode(bool on)
{
    m_download = on;
    setWindowTitle(on ? tr("Vor dem Druck prüfen: PDF für die Druckerei") : tr("Vor dem Druck prüfen"));
    refresh();
}

void PrintCheckDialog::refresh()
{
    m_findings = printcheck::run(m_canvas, printcheck::settingsFor(m_pages));
    // Liste neu aufbauen
    while (QLayoutItem* item = m_listLayout->takeAt(0)) {
        if (QWidget* w = item->widget())
            w->deleteLater();
        delete item;
    }
    for (int i = 0; i < m_findings.size(); ++i)
        m_listLayout->addWidget(createItem(i, m_findings.at(i)));
    const int problems = printcheck::problemCount(m_findings);
    const int notes = int(m_findings.size()) - problems;
    if (m_findings.isEmpty()) {
        auto* ok = new QLabel(tr("Text und Wichtiges liegen im sicheren Bereich, randabfallende Objekte reichen in den Anschnitt, "
                                 "die Bilder haben genug Auflösung und es sind keine Platzhalter mehr da."),
                              m_listBody);
        ok->setObjectName(QStringLiteral("printCheckAllGood"));
        ok->setWordWrap(true);
        ok->setContentsMargins(8, 8, 8, 8);
        m_listLayout->addWidget(ok);
    }
    m_listLayout->addStretch(1);
    std::optional<Severity> worst;
    for (const Finding& f : std::as_const(m_findings))
        if (!worst || int(f.severity) > int(*worst))
            worst = f.severity;
    if (worst && *worst == Severity::Info && problems == 0)
        worst.reset(); // nur Hinweise: alles bereit
    m_icon->setPixmap(severityPixmap(worst, 36, devicePixelRatioF()));
    QString text;
    if (problems == 0)
        text = notes == 0   ? tr("Alles bereit für die Druckerei.")
               : notes == 1 ? tr("Alles bereit für die Druckerei. Ein Hinweis zum Nachlesen:")
                            : tr("Alles bereit für die Druckerei. %1 Hinweise zum Nachlesen:").arg(notes);
    else
        text = (problems == 1 ? tr("1 Punkt vor dem Druck ansehen.") : tr("%1 Punkte vor dem Druck ansehen.").arg(problems)) + QLatin1Char(' ')
               + tr("«Gehe zu» zeigt die Stelle, «Beheben» korrigiert sie mit einem Klick; «Rückgängig» nimmt es zurück.");
    m_summary->setText(text);
    if (m_download) {
        m_cancel->setText(tr("Abbrechen"));
        m_proceed->setText(problems > 0 ? tr("Trotzdem herunterladen") : tr("Herunterladen"));
    } else {
        m_cancel->setText(tr("Schliessen"));
        m_proceed->setText(tr("PDF für die Druckerei herunterladen …"));
    }
    m_proceed->setDefault(problems == 0);
}

QWidget* PrintCheckDialog::createItem(int index, const Finding& f)
{
    auto* item = new QFrame(m_listBody);
    item->setObjectName(QStringLiteral("printCheckItem"));
    item->setProperty("findingIndex", index);
    auto* grid = new QGridLayout(item);
    grid->setContentsMargins(10, 8, 10, 8);
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(2);
    auto* mark = new QLabel(item);
    mark->setPixmap(severityPixmap(f.severity, 18, devicePixelRatioF()));
    mark->setFixedSize(18, 18);
    mark->setToolTip(f.severity == Severity::Error ? tr("Fehler") : f.severity == Severity::Warning ? tr("Warnung") : tr("Hinweis"));
    grid->addWidget(mark, 0, 0, Qt::AlignTop);
    auto* title = new QLabel(f.title, item);
    title->setObjectName(QStringLiteral("printCheckItemTitle"));
    title->setWordWrap(true);
    title->setTextFormat(Qt::PlainText);
    grid->addWidget(title, 0, 1);
    if (f.page >= 0) {
        auto* page = new QLabel(tr("Seite %1").arg(f.page + 1), item);
        page->setObjectName(QStringLiteral("printCheckPage"));
        grid->addWidget(page, 0, 2, Qt::AlignTop);
    }
    auto* row = new QHBoxLayout;
    row->setSpacing(6);
    if (f.object != InvalidNodeId) {
        auto* go = new QPushButton(icon(QStringLiteral("zoom-selection")), tr("Gehe zu"), item);
        go->setObjectName(QStringLiteral("printCheckGoTo-%1").arg(index));
        go->setToolTip(tr("Seite zeigen und das Objekt auswählen"));
        connect(go, &QPushButton::clicked, this, [this, index] { goTo(index); });
        row->addWidget(go);
    }
    if (f.fix != printcheck::Fix::None) {
        auto* repair = new QPushButton(icon(QStringLiteral("fx-adjust-auto")), tr("Beheben"), item);
        repair->setObjectName(QStringLiteral("printCheckFix-%1").arg(index));
        repair->setToolTip(f.fixText);
        connect(repair, &QPushButton::clicked, this, [this, index] { fix(index); });
        row->addWidget(repair);
    }
    if (row->count() > 0)
        grid->addLayout(row, 0, 3, Qt::AlignTop);
    else
        delete row;
    QString detail = f.detail;
    if (!f.fixText.isEmpty())
        detail += QLatin1Char(' ') + f.fixText;
    auto* text = new QLabel(detail, item);
    text->setObjectName(QStringLiteral("printCheckDetail"));
    text->setWordWrap(true);
    text->setTextFormat(Qt::PlainText);
    grid->addWidget(text, 1, 1, 1, 3);
    grid->setColumnStretch(1, 1);
    return item;
}

QPushButton* PrintCheckDialog::goToButton(int index) const
{
    return m_listBody->findChild<QPushButton*>(QStringLiteral("printCheckGoTo-%1").arg(index));
}

QPushButton* PrintCheckDialog::fixButton(int index) const
{
    return m_listBody->findChild<QPushButton*>(QStringLiteral("printCheckFix-%1").arg(index));
}

bool PrintCheckDialog::goTo(int index)
{
    if (index < 0 || index >= m_findings.size())
        return false;
    const Finding f = m_findings.at(index);
    Editor& editor = m_canvas.editor();
    const auto* object = editor.document().findAs<DrawObject>(f.object);
    if (!object)
        return false;
    if (m_download) {
        // Vor dem Herunterladen: erst schliessen, das Herunterladen unterbleibt; das Objekt ist danach zum Korrigieren gewählt
        m_goToCancelled = true;
        reject();
    }
    if (f.page >= 0 && f.page != editor.currentPageIndex())
        editor.setCurrentPageIndex(f.page);
    editor.setSelection({f.object});
    // Liegt es ausserhalb des sichtbaren Teils: ganze Seite zeigen
    const QRectF visible = m_canvas.viewTransform().inverted().mapRect(QRectF(m_canvas.rect()));
    if (!visible.contains(object->boundingRect()))
        m_canvas.fitPage();
    m_canvas.update();
    return true;
}

bool PrintCheckDialog::fix(int index)
{
    if (index < 0 || index >= m_findings.size())
        return false;
    const Finding f = m_findings.at(index);
    if (f.fix == printcheck::Fix::Upscale) {
        Editor& editor = m_canvas.editor();
        if (!editor.document().find(f.object))
            return false;
        if (f.page >= 0 && f.page != editor.currentPageIndex())
            editor.setCurrentPageIndex(f.page);
        editor.setSelection({f.object});
        if (m_upscale)
            m_upscale();
        refresh();
        return true;
    }
    if (!printcheck::apply(m_canvas.editor(), f))
        return false;
    refresh();
    return true;
}

} // namespace vek
