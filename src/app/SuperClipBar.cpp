#include "SuperClipBar.h"
#include "Theme.h"

#include "Canvas.h"
#include "Editor.h"
#include "Icons.h"

#include <QHBoxLayout>
#include <QMenu>
#include <QSignalBlocker>
#include <QToolButton>

namespace vek {

SuperClipBar::SuperClipBar(Canvas& canvas)
    : QFrame(&canvas), m_canvas(canvas)
{
    setObjectName(QStringLiteral("superClipBar"));
    setFrameShape(QFrame::StyledPanel);
    setAutoFillBackground(true);
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral("#superClipBar{background:@{#f4f4f4|#303338};border:1px solid @{#9a9a9a|#5a5f67};border-radius:3px;}")));
    });
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(3, 2, 3, 2);
    row->setSpacing(1);
    Editor& ed = canvas.editor();
    auto button = [&](const QString& iconName, const QString& tip, const std::function<void()>& fn) {
        auto* b = new QToolButton(this);
        b->setIcon(icon(iconName));
        b->setToolTip(tip);
        b->setAutoRaise(true);
        if (fn)
            connect(b, &QToolButton::clicked, this, fn);
        row->addWidget(b);
        return b;
    };
    m_edit = button(QStringLiteral("clip-edit"), tr("SuperClip bearbeiten"), [&ed] {
        // Ein Inhalt bleibt gewählt (wie im Menü und in der Hilfe; Bitmap-Befehle gleich verfügbar, Video 58);
        // bei mehreren wählt man den gewünschten selbst
        if (ed.selectSuperClipContents() && ed.selection().size() > 1)
            ed.clearSelection();
    });
    m_select = button(QStringLiteral("clip-select"), tr("SuperClip-Inhalt auswählen"), [&ed] { ed.selectSuperClipContents(); });
    m_extract = button(QStringLiteral("clip-extract"), tr("Inhalt extrahieren"), [&ed] { ed.extractContents(); });
    m_lock = button(QStringLiteral("clip-lock"), tr("Inhalt sperren (bewegt sich mit dem Rahmen)"), {});
    m_lock->setCheckable(true);
    connect(m_lock, &QToolButton::toggled, this, [&ed](bool on) { ed.setSuperClipContentsLocked(on); });
    m_fit = button(QStringLiteral("clip-fit"), tr("Inhalt einpassen"), {});
    m_fit->setPopupMode(QToolButton::InstantPopup);
    auto* fitMenu = new QMenu(m_fit);
    using Fit = Editor::ClipFit;
    for (const auto& [fit, text] : {std::pair{Fit::Center, tr("Inhalt &zentrieren")}, std::pair{Fit::FitProportional, tr("Inhalt proportional &einpassen")},
                                    std::pair{Fit::FillProportional, tr("Rahmen proportional &füllen")}, std::pair{Fit::Stretch, tr("Inhalt auf Rahmengrösse &strecken")}})
        fitMenu->addAction(text, this, [&ed, f = fit] { ed.fitSuperClipContents(f); });
    m_fit->setMenu(fitMenu);
    m_cutOut = button(QStringLiteral("clip-cutout"), tr("Aussen zeigen: die Rahmenform aus dem Inhalt ausstanzen"), {});
    m_cutOut->setCheckable(true);
    connect(m_cutOut, &QToolButton::toggled, this, [&ed](bool on) { ed.setSuperClipCutOut(on); });
    m_frameHidden = button(QStringLiteral("clip-frame-hidden"), tr("Rahmen ausblenden (nur als Maske)"), {});
    m_frameHidden->setCheckable(true);
    connect(m_frameHidden, &QToolButton::toggled, this, [&ed](bool on) { ed.setSuperClipFrameHidden(on); });
    m_finish = new QToolButton(this);
    m_finish->setIcon(icon(QStringLiteral("clip-finish")));
    m_finish->setText(tr("Fertig"));
    m_finish->setToolTip(tr("SuperClip-Bearbeitung beenden (Esc)"));
    m_finish->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_finish->setAutoRaise(true);
    connect(m_finish, &QToolButton::clicked, this, [&ed] { ed.endSuperClipEdit(); });
    row->addWidget(m_finish);
    hide();
}

void SuperClipBar::sync(bool editing, bool locked, bool cutOut, bool frameHidden)
{
    for (QToolButton* b : {m_edit, m_select, m_extract, m_lock, m_fit, m_cutOut, m_frameHidden})
        b->setVisible(!editing);
    m_finish->setVisible(editing);
    const QSignalBlocker block(m_lock), blockCut(m_cutOut), blockFrame(m_frameHidden);
    m_lock->setChecked(locked);
    m_cutOut->setChecked(cutOut);
    m_frameHidden->setChecked(frameHidden);
    adjustSize();
}

} // namespace vek
