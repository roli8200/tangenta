// Eigenschaftsleiste eines Mockups (ROKA 15.12.2026): was die Flächen zeigen (Seite oder die beim Einfügen gewählten
// Objekte), Einpassen (Füllen oder ganz zeigen), «Foto wechseln …» und «In Bild umwandeln». Voll nach Lage und Grösse,
// kurz («Einfach») als Knöpfe mit Menüs.
#include "PropertyBar.h"

#include "Canvas.h"
#include "Document.h"
#include "Editor.h"
#include "Icons.h"
#include "MockupObject.h"
#include "Page.h"
#include "SimpleMockups.h"

#include <QActionGroup>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QToolButton>

namespace vek {

namespace {

const MockupObject* selectedMockup(const Editor& editor)
{
    const QList<const DrawObject*> objects = editor.selectedObjects();
    return objects.size() == 1 ? node_cast<MockupObject>(objects.first()) : nullptr;
}

QString pageLabel(const Document& doc, int index)
{
    const QString name = doc.originalPage(index).name();
    return name.isEmpty() ? PropertyBar::tr("Seite %1").arg(index + 1) : PropertyBar::tr("Seite %1: %2").arg(index + 1).arg(name);
}

} // namespace

void PropertyBar::buildMockupSection(bool compact)
{
    const MockupObject* m = selectedMockup(m_editor);
    if (!m)
        return;
    const int surfaces = int(m->surfaces().size());
    if (compact) {
        // Zeigt: Menü mit den Seiten (alle Flächen der Reihe nach ab dieser Seite)
        QToolButton* shows = addCompactButton(QStringLiteral("mockup"), tr("Zeigt"), tr("Was das Mockup zeigt"), {});
        shows->setObjectName(QStringLiteral("compactMockupSource"));
        shows->setPopupMode(QToolButton::InstantPopup);
        auto* menu = new QMenu(shows);
        connect(menu, &QMenu::aboutToShow, this, [this, menu] {
            menu->clear();
            const MockupObject* mm = selectedMockup(m_editor);
            if (!mm)
                return;
            const Document& doc = m_editor.document();
            const int current = mm->showsObjects() ? -1 : doc.pageIndex(mm->page(0));
            if (mm->showsObjects()) {
                QAction* a = menu->addAction(tr("Die beim Einfügen gewählten Objekte"));
                a->setCheckable(true);
                a->setChecked(true);
                a->setEnabled(false);
            }
            for (int i = 0; i < doc.originalPageCount(); ++i) {
                QAction* a = menu->addAction(pageLabel(doc, i));
                a->setCheckable(true);
                a->setChecked(i == current);
                a->setObjectName(QStringLiteral("compactMockupPage-%1").arg(i));
                const NodeId id = mm->id();
                connect(a, &QAction::triggered, this, [this, id, i] { simple::mockups::setSourcePage(m_editor, id, -1, i); });
            }
        });
        shows->setMenu(menu);
        m_refreshers.append([this, shows] {
            const MockupObject* mm = selectedMockup(m_editor);
            if (!mm)
                return;
            const Document& doc = m_editor.document();
            const int index = mm->showsObjects() ? -1 : doc.pageIndex(mm->page(0));
            shows->setText(mm->showsObjects() ? tr("Zeigt: Objekte") : index >= 0 ? tr("Zeigt: Seite %1").arg(index + 1) : tr("Zeigt: –"));
        });
        // Einpassen
        QToolButton* fit = addCompactButton(QString(), tr("Füllen"), tr("Wie das Design in der Fläche liegt"), {});
        fit->setObjectName(QStringLiteral("compactMockupFit"));
        fit->setPopupMode(QToolButton::InstantPopup);
        auto* fits = new QMenu(fit);
        auto* group = new QActionGroup(fits);
        const QStringList texts{tr("Füllen"), tr("Ganz zeigen")};
        for (int i = 0; i < 2; ++i) {
            QAction* a = fits->addAction(texts[i]);
            a->setCheckable(true);
            a->setData(i);
            group->addAction(a);
            connect(a, &QAction::triggered, this, [this, i] { m_editor.setObjectProperty(QStringLiteral("fit"), i, tr("Einpassen")); });
        }
        fit->setMenu(fits);
        m_refreshers.append([this, fit, fits, texts] {
            const MockupObject* mm = selectedMockup(m_editor);
            const int v = mm ? int(mm->fit()) : 0;
            fit->setText(texts.value(v));
            for (QAction* a : fits->actions())
                a->setChecked(a->data().toInt() == v);
        });
    } else {
        addSeparator();
        auto* label = new QLabel(tr("Zeigt:"), m_host);
        m_row->addWidget(label);
        for (int s = 0; s < std::min(surfaces, 4); ++s) {
            auto* combo = new QComboBox(m_host);
            combo->setObjectName(QStringLiteral("mockupSource-%1").arg(s));
            combo->setToolTip(surfaces > 1 ? tr("Fläche %1 des Mockups zeigt").arg(s + 1) : tr("Das Mockup zeigt"));
            combo->setMinimumWidth(110);
            m_row->addWidget(combo);
            connect(combo, &QComboBox::activated, this, [this, combo, s](int index) {
                const MockupObject* mm = selectedMockup(m_editor);
                const int page = combo->itemData(index).toInt();
                if (mm && page >= 0)
                    simple::mockups::setSourcePage(m_editor, mm->id(), s, page);
            });
            m_refreshers.append([this, combo, s] {
                const MockupObject* mm = selectedMockup(m_editor);
                if (!mm)
                    return;
                const QSignalBlocker block(combo);
                combo->clear();
                const Document& doc = m_editor.document();
                if (mm->showsObjects())
                    combo->addItem(tr("Gewählte Objekte"), -1);
                for (int i = 0; i < doc.originalPageCount(); ++i)
                    combo->addItem(pageLabel(doc, i), i);
                const int current = mm->showsObjects() ? -1 : doc.pageIndex(mm->page(s));
                combo->setCurrentIndex(std::max(0, combo->findData(current)));
            });
        }
        buildTypeSection(m->propertyDescriptors());
    }
    // Foto wechseln, In Bild umwandeln
    QToolButton* photo = compact ? addCompactButton(QStringLiteral("mockup"), tr("Foto wechseln"), tr("Anderes Foto für dieses Mockup"), {})
                                 : addButton(QStringLiteral("mockup"), tr("Foto wechseln …"), {});
    photo->setObjectName(QStringLiteral("mockupPhoto"));
    connect(photo, &QToolButton::clicked, this, [this] {
        if (const MockupObject* mm = selectedMockup(m_editor))
            simple::mockups::showDialog(window(), m_editor, mm->id());
    });
    QToolButton* freeze = compact ? addCompactButton(QStringLiteral("to-bitmap"), tr("In Bild umwandeln"),
                                                     tr("Das Mockup wird ein Foto und ändert sich nicht mehr mit dem Design"), {})
                                  : addButton(QStringLiteral("to-bitmap"), tr("In Bild umwandeln (ändert sich nicht mehr mit dem Design)"), {});
    freeze->setObjectName(QStringLiteral("mockupFreeze"));
    connect(freeze, &QToolButton::clicked, this, [this] {
        if (const MockupObject* mm = selectedMockup(m_editor))
            simple::mockups::freeze(m_editor, m_canvas, mm->id());
    });
    m_refreshers.append([this, photo, freeze] {
        const MockupObject* mm = selectedMockup(m_editor);
        const bool editable = mm && !m_editor.isLocked(mm->id());
        photo->setEnabled(editable);
        freeze->setEnabled(editable);
    });
}

} // namespace vek
