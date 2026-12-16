// Perspektiven für Umsteiger «Adobe® Illustrator®» und «Adobe® InDesign®» im Hauptfenster (ROKA 15.12.2026): Anordnung
// ab Werk (Leisten und Andockfenster wie im Vorbild) und Tastenkürzel (Tabelle in PerspectiveShortcuts.cpp). Alle Befehle
// bleiben die von «Fortgeschritten». Der Konstruktor des Hauptfensters ruft nur setupSwitcherPerspectives().
#include "MainWindow.h"

#include "Canvas.h"
#include "Icons.h"
#include "Options.h"
#include "PerspectiveShortcuts.h"

#include <QAction>
#include <QDockWidget>
#include <QHash>
#include <QLayout>
#include <QPointer>
#include <QToolBar>

#include <algorithm>
#include <memory>
#include <utility>

namespace vek {

void MainWindow::setupSwitcherPerspectives()
{
    // --- Befehle ohne Menüeintrag, die nur die Kürzel der Umsteiger brauchen -------------------------------------
    // Bedienfeld ein/aus wie im Vorbild (F7 Ebenen, F12 Seiten …): zeigt das Andockfenster vorn oder blendet es aus
    for (QDockWidget* dock : {m_firstDocker, m_pagesDock, m_textPropsDock, m_stylesDock, m_mediaDock}) {
        auto* a = new QAction(dock->windowTitle(), this);
        a->setObjectName(QStringLiteral("dock:") + dock->objectName());
        a->setProperty("helpAction", QVariant::fromValue<QObject*>(dock->toggleViewAction())); // Hilfe: Fenster › Andockfenster › …
        connect(a, &QAction::triggered, dock, [this, dock] {
            if (perspective::dockInFront(this, dock)) {
                dock->close();
                return;
            }
            dock->show();
            dock->raise();
        });
        addAction(a);
    }
    // Originalgrösse (Zoom 100 %)
    auto* actual = new QAction(icon(QStringLiteral("zoom-in")), tr("Zoom 100 %"), this);
    actual->setObjectName(QStringLiteral("viewActualSize"));
    actual->setProperty("helpCommand", QStringLiteral("Zoom auf 100 %")); // Text der deutschen Hilfe (Tabelle der Kürzel)
    connect(actual, &QAction::triggered, this, [this] { m_canvas->setZoomPercent(100); });
    addAction(actual);
    // Pfadansicht / Vorschau: Ansicht › Umriss ein und wieder zurück zur vorigen Darstellung
    auto* outline = new QAction(tr("Umriss ein/aus"), this);
    outline->setObjectName(QStringLiteral("viewOutlineToggle"));
    outline->setProperty("helpCommand", QStringLiteral("**Ansicht > Umriss** ein und wieder aus (zurück zur vorigen Darstellung)"));
    connect(outline, &QAction::triggered, this, [outline] {
        constexpr int kOutline = 3; // doc/general/viewMode: Umriss
        const QString key = QStringLiteral("doc/general/viewMode");
        Options& o = Options::instance();
        const int mode = o.integer(key);
        if (mode == kOutline) {
            o.set(key, outline->property("previousMode").isValid() ? outline->property("previousMode").toInt() : 4); // 4 Normal
            return;
        }
        outline->setProperty("previousMode", mode);
        o.set(key, kOutline);
    });
    addAction(outline);

    // --- Anordnung ab Werk ---------------------------------------------------------------------------------------
    // Werkzeuge links in einer Spalte, Steuerung (Eigenschaftsleiste) oben, keine Standardleiste (das Vorbild hat
    // keine), Bedienfelder rechts in zwei Gruppen mit Reitern, die Farbpalette als Farbfelder-Spalte ganz rechts
    auto arrange = [this](Perspective p) {
        if (m_standardBar)
            m_standardBar->hide();
        m_propertyBar->show();
        m_toolbox->show();
        if (auto* documentColors = findChild<QToolBar*>(QStringLiteral("documentPaletteBar")))
            documentColors->hide(); // keine Leiste unten: die Farbfelder stehen rechts
        if (auto* colors = findChild<QToolBar*>(QStringLiteral("palette")))
            colors->show();
        const bool illustrator = p == Perspective::Illustrator;
        // Illustrator: Eigenschaften, Ebenen, Zeichenflächen (Seiten) | Transformieren, Pathfinder, Symbole
        // InDesign: Seiten, Ebenen (Objekt-Manager, Masterseite zuoberst) | Absatz- und Zeichenformate,
        //           Zeichen/Absatz/Textumfluss, Kontur/Farbe
        const QList<QDockWidget*> top = illustrator ? QList<QDockWidget*>{m_propertiesDock, m_firstDocker, m_pagesDock}
                                                    : QList<QDockWidget*>{m_pagesDock, m_firstDocker};
        const QList<QDockWidget*> bottom = illustrator ? QList<QDockWidget*>{m_transformDock, m_shapingDock, m_symbolDock}
                                                       : QList<QDockWidget*>{m_stylesDock, m_textPropsDock, m_propertiesDock};
        // Andockfenster von «Einfach» bleiben, wo sie sind (ausgeblendet)
        const QList<QWidget*> others = m_perspectives->registeredWidgets(Perspective::Simple);
        QList<QDockWidget*> rest;
        for (QDockWidget* d : findChildren<QDockWidget*>(Qt::FindDirectChildrenOnly)) {
            if (others.contains(d))
                continue;
            removeDockWidget(d);
            if (!top.contains(d) && !bottom.contains(d))
                rest << d;
        }
        // Erst teilen, dann die Reiter: in eine Gruppe mit Reitern teilt splitDockWidget nicht, es legt einen Reiter an
        addDockWidget(Qt::RightDockWidgetArea, top.first());
        top.first()->show();
        splitDockWidget(top.first(), bottom.first(), Qt::Vertical);
        bottom.first()->show();
        for (QDockWidget* d : top.mid(1)) {
            tabifyDockWidget(top.first(), d);
            d->show();
        }
        for (QDockWidget* d : bottom.mid(1)) {
            tabifyDockWidget(bottom.first(), d);
            d->show();
        }
        // Die übrigen ausgeblendet in der unteren Gruppe: über Fenster › Andockfenster erscheinen sie dort als Reiter
        for (QDockWidget* d : std::as_const(rest)) {
            tabifyDockWidget(bottom.first(), d);
            d->hide();
        }
        top.first()->raise();
        bottom.first()->raise();
        layout()->setGeometry(QRect(QPoint(0, 0), size()));
        // Höhen: Illustrator oben etwas mehr (Eigenschaften), InDesign unten mehr (Stile und Texteigenschaften; die
        // Reiter sollen auch bei 768 Pixel Höhe ungekürzt bleiben)
        const int height = std::max(400, this->height() - 140);
        const int upper = illustrator ? height * 11 / 20 : height * 2 / 5;
        resizeDocks({top.first(), bottom.first()}, {upper, height - upper}, Qt::Vertical);
        resizeDocks({top.first()}, {290}, Qt::Horizontal);
    };
    m_perspectives->setDefaultLayout(Perspective::Illustrator, [arrange] { arrange(Perspective::Illustrator); });
    m_perspectives->setDefaultLayout(Perspective::InDesign, [arrange] { arrange(Perspective::InDesign); });

    // --- Tastenkürzel aus der Tabelle ------------------------------------------------------------------------------
    // Tasten ohne Strg/Alt (Buchstaben, Bild↑ …) als eigene Aktion, die nie beim Schreiben greift (registerShortcut);
    // die übrigen direkt am Befehl, damit die Menüs sie zeigen (assignShortcut)
    auto proxies = std::make_shared<QList<std::pair<QPointer<QAction>, QPointer<QAction>>>>(); // Kürzel-Aktion, Befehl
    for (const perspective::ShortcutEntry& e : perspective::shortcutTable()) {
        QAction* target = findChild<QAction*>(QString::fromLatin1(e.command));
        if (!target) {
            qWarning("Perspektive %s: Befehl %s fehlt", qPrintable(perspective::key(e.perspective)), e.command);
            continue;
        }
        const QKeySequence key = perspective::entryKey(e);
        if (!perspective::isTypingKey(key)) {
            m_perspectives->assignShortcut(target, e.perspective, {key});
            continue;
        }
        auto* proxy = new QAction(target->icon(), target->text(), this);
        proxy->setObjectName(QStringLiteral("perspectiveKey-%1-%2").arg(perspective::key(e.perspective), QString::fromLatin1(e.command)));
        proxy->setShortcut(key);
        connect(proxy, &QAction::triggered, target, [target] {
            if (target->isEnabled())
                target->trigger();
        });
        m_perspectives->registerShortcut(proxy, e.perspective);
        proxies->append(std::make_pair(QPointer<QAction>(proxy), QPointer<QAction>(target)));
    }
    // Kurzinfo der Werkzeuge mit dem Kürzel, das gerade gilt (in Illustrator «Rechteck (M)» statt F6)
    auto toolTips = [this, proxies] {
        QHash<QAction*, QKeySequence> viaProxy;
        for (const auto& [proxy, target] : std::as_const(*proxies))
            if (proxy && target && !proxy->shortcut().isEmpty() && !viaProxy.contains(target))
                viaProxy.insert(target, proxy->shortcut());
        for (QAction* a : std::as_const(m_toolActions)) {
            const QString name = a->property("toolName").toString();
            if (name.isEmpty())
                continue;
            const QKeySequence k = viaProxy.value(a, a->shortcut());
            const QString key = k.isEmpty() ? a->property("toolHint").toString() : k.toString(QKeySequence::NativeText);
            const QString tip = key.isEmpty() ? name : tr("%1 (%2)").arg(name, key);
            if (a->toolTip() != tip)
                a->setToolTip(tip);
        }
    };
    connect(m_perspectives, &PerspectiveManager::shortcutsRefreshed, this, toolTips);
}

} // namespace vek
