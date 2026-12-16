#pragma once

#include "CiCascade.h"
#include "Project.h"

#include <QDialog>
#include <QFrame>
#include <QImage>
#include <QJsonArray>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QTreeWidget;

namespace vek {

class Editor;

// Kleine Bausteine rund ums CI (ROKA 07.12.2026)
namespace ciui {
// Objekte (JSON wie in der Zwischenablage) als Bild, höchstens maxSide Pixel an der langen Seite, durchsichtig
QImage renderObjects(const QJsonArray& objects, int maxSide);
// Symbol eines Elements: Farbfeld, Schriftprobe, Logo, Schloss … (16 bzw. size Pixel)
QIcon elementIcon(const ci::Element& element, int size = 16);
// Symbol einer Art (Register, Gruppen im Andockfenster)
QIcon kindIcon(ci::Kind kind);
// Signaturzustand als kurzer Text mit Fingerabdruck
QString signatureText(const ci::Package& package, ci::Trust trust);
} // namespace ciui

// Hinweisleiste über der Zeichenfläche: «CI aktualisiert – übernehmen?» (bzw. eine Warnung, wenn das Paket fehlt
// oder abgelehnt wurde)
class CiNoticeBar : public QFrame {
    Q_OBJECT
public:
    explicit CiNoticeBar(QWidget* parent = nullptr);
    // Neuer Stand vorhanden: welche CIs der Kette sich geändert haben («Rösterei Talwind (Kunde), Version 1 → 2»),
    // die Zahl der Änderungen und die drei Knöpfe
    void showUpdate(const QStringList& changedLevels, int changes);
    // Nur eine Meldung (Paket fehlt, abgelehnt), mit «Schliessen»
    void showWarning(const QString& text);
    QString text() const;
    QPushButton* applyButton() const { return m_apply; }
    QPushButton* detailsButton() const { return m_details; }

signals:
    void applyRequested();
    void detailsRequested();
    void dismissed();

private:
    QLabel* m_icon = nullptr;
    QLabel* m_text = nullptr;
    QPushButton* m_apply = nullptr;
    QPushButton* m_details = nullptr;
    QPushButton* m_close = nullptr;
};

// Übersicht der Änderungen (neu / geändert / entfernt) mit «Übernehmen» und «Später»
class CiUpdateDialog : public QDialog {
    Q_OBJECT
public:
    // linkName: das verknüpfte CI; changedLevels: die geänderten CIs der Kette mit ihren Versionen
    CiUpdateDialog(const QString& linkName, const QStringList& changedLevels, const QList<ci::Change>& changes, QWidget* parent = nullptr);
    QTreeWidget* list() const { return m_list; }
    QLabel* header() const { return m_head; }

private:
    QTreeWidget* m_list = nullptr;
    QLabel* m_head = nullptr;
};

// CI-Prüfung: Verstösse gegen CI-fremde Farben und Schriften, «Gehe zu» wählt das Objekt und zeigt seine Seite
class CiCheckDialog : public QDialog {
    Q_OBJECT
public:
    CiCheckDialog(Editor& editor, QWidget* parent = nullptr);
    // Vor dem PDF-Export: Warnung mit «Trotzdem exportieren»
    void setExportMode(bool on);
    void refresh();
    QTreeWidget* list() const { return m_list; }
    int violationCount() const { return int(m_violations.size()); }
    // Zeigt das Objekt; vor dem Export schliesst das die Prüfung, der Export unterbleibt (exportCancelledByGoTo)
    void goTo(int row);
    bool exportCancelledByGoTo() const { return m_exportCancelled; }

signals:
    void goToRequested(quint64 object, int page);

private:
    Editor& m_editor;
    QList<ci::Violation> m_violations;
    QLabel* m_summary = nullptr;
    QTreeWidget* m_list = nullptr;
    QPushButton* m_goTo = nullptr;
    QPushButton* m_export = nullptr;
    bool m_exportCancelled = false;
};

// Datei › CI verknüpfen …: Pakete im globalen CI-Ordner oder eine Datei, mit Vorschau der Kette
class CiLinkDialog : public QDialog {
    Q_OBJECT
public:
    explicit CiLinkDialog(QWidget* parent = nullptr);
    QString selectedPath() const;
    void selectPath(const QString& path); // für Tests
    QTreeWidget* packages() const { return m_packages; }

private:
    void showChain();
    QTreeWidget* m_packages = nullptr;
    QLabel* m_chain = nullptr;
    QPushButton* m_ok = nullptr;
};

// Datei › Neues Projekt …: Name, Ort, Kunden-CI
class NewProjectDialog : public QDialog {
    Q_OBJECT
public:
    explicit NewProjectDialog(QWidget* parent = nullptr);
    QString name() const;
    QString location() const;
    QString customerCi() const; // leer = ohne
    QLineEdit* nameEdit() const { return m_name; }
    QLineEdit* locationEdit() const { return m_location; }
    QComboBox* ciBox() const { return m_ci; }

private:
    void updateOk();
    QLineEdit* m_name = nullptr;
    QLineEdit* m_location = nullptr;
    QComboBox* m_ci = nullptr;
    QLabel* m_preview = nullptr;
    QPushButton* m_ok = nullptr;
};

} // namespace vek
