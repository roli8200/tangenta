#pragma once

#include "PrintCheck.h"

#include <QDialog>
#include <QList>

#include <functional>

class QCheckBox;
class QLabel;
class QPushButton;
class QScrollArea;
class QVBoxLayout;

namespace vek {

class Canvas;

// «Vor dem Druck prüfen» (ROKA 15.12.2026, Teil C): die Befunde von printcheck::run als Liste; je Befund «Gehe zu»
// (Seite und Objekt wählen) und, wo es geht, «Beheben» (ein Rückgängig-Schritt, danach neu geprüft). Vor «PDF für die
// Druckerei» mit «Trotzdem herunterladen»; «Gehe zu» bricht dann das Herunterladen ab (wie die CI-Prüfung vor dem
// PDF-Export). Allein aufgerufen mit «PDF für die Druckerei herunterladen …».
class PrintCheckDialog : public QDialog {
    Q_OBJECT

public:
    PrintCheckDialog(Canvas& canvas, const QList<int>& pages, QWidget* parent = nullptr);

    // Vor dem Herunterladen: «Trotzdem herunterladen» (OK) und «Abbrechen»
    void setDownloadMode(bool on);
    // «Beheben» bei zu kleinen Bildern: das Bild ist gewählt, der Aufrufer öffnet «Auflösung mit KI erhöhen»
    void setUpscaleHandler(std::function<void()> handler) { m_upscale = std::move(handler); }
    void refresh();

    const QList<printcheck::Finding>& findings() const { return m_findings; }
    // Seite zeigen und Objekt wählen; vor dem Herunterladen schliesst das die Liste (cancelledByGoTo)
    bool goTo(int index);
    bool fix(int index);
    bool cancelledByGoTo() const { return m_goToCancelled; }

    QLabel* summary() const { return m_summary; }
    QCheckBox* safetyBox() const { return m_safety; }
    QPushButton* proceedButton() const { return m_proceed; }
    // Knöpfe eines Befunds (Tests): «Gehe zu» bzw. «Beheben», nullptr = keiner
    QPushButton* goToButton(int index) const;
    QPushButton* fixButton(int index) const;

signals:
    // Allein aufgerufen: «PDF für die Druckerei herunterladen …»
    void downloadRequested();

private:
    QWidget* createItem(int index, const printcheck::Finding& finding);

    Canvas& m_canvas;
    QList<int> m_pages;
    QList<printcheck::Finding> m_findings;
    std::function<void()> m_upscale;
    bool m_download = false;
    bool m_goToCancelled = false;
    QLabel* m_icon = nullptr;
    QLabel* m_summary = nullptr;
    QCheckBox* m_safety = nullptr;
    QScrollArea* m_scroll = nullptr;
    QWidget* m_listBody = nullptr;
    QVBoxLayout* m_listLayout = nullptr;
    QPushButton* m_again = nullptr;
    QPushButton* m_cancel = nullptr;
    QPushButton* m_proceed = nullptr;
};

} // namespace vek
