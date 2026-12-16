#pragma once

#include "BundledFonts.h"

#include <QDialog>

class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;
class QSpinBox;
class QTreeWidget;
class QTreeWidgetItem;
class QVBoxLayout;

namespace vek {

// Extras > Schriften installieren (ROKA 06.12.2026): die mitgelieferten Schriften nach Kategorien mit Haken,
// Vorschau aller Schnitte (direkt aus der Datei, ohne sie zu installieren), Suche, Installation für alle Benutzer
// (fragt nach Administratorrechten) oder nur für den angemeldeten Benutzer. Das Windows-Setup ab 0.95 öffnet ihn nicht
// mehr: es installiert die gewählten Schriften selbst (tangenta --fonts-dialog gibt es weiterhin).
class FontInstallDialog : public QDialog {
    Q_OBJECT

public:
    explicit FontInstallDialog(QWidget* parent = nullptr);

    // Gibt es mitgelieferte Schriften im Programmordner (fonts\)? Unter Windows ab dem Setup 0.95 nicht mehr: dort
    // installiert das Setup die Schriften (Ändern in «Apps»), der Menüeintrag zeigt dann showSetupHint
    static bool available();
    static void showSetupHint(QWidget* parent);
    // Setup im Zwischenspeicher (%ProgramData%\TANGENTA-Setup), leer = keines
    static QString setupProgram();

    // Für Tests und den Prüfstand
    QTreeWidget* tree() const { return m_tree; }
    QTreeWidgetItem* familyItem(const QString& family) const;
    void setAll(bool checked);
    // Haken wie die empfohlenen Familien (Knopf «Empfohlen»)
    void setRecommended();
    bool forAllUsers() const;
    void setForAllUsers(bool on);
    QString summaryText() const;
    // Auswahl ausführen; false bei Fehlern (Meldung nur mit showMessages)
    bool applySelection(bool showMessages = true);

    // Probe eines Schnitts aus der Schriftdatei (QRawFont, nichts wird installiert)
    static QPixmap sample(const QString& path, const QString& text, int pixelSize, const QColor& color, qreal dpr = 1.0);

private:
    void fill();
    void filter(const QString& text);
    void updateStatus();
    void showPreview();
    bool wanted(const QTreeWidgetItem* item) const;

    QString m_folder;
    QList<bundledfonts::Family> m_families;
    QTreeWidget* m_tree = nullptr;
    QLineEdit* m_search = nullptr;
    QLabel* m_previewTitle = nullptr;
    QLabel* m_previewInfo = nullptr;
    QLineEdit* m_sampleText = nullptr;
    QSpinBox* m_sampleSize = nullptr;
    QVBoxLayout* m_samples = nullptr;
    QRadioButton* m_allUsers = nullptr;
    QRadioButton* m_onlyMe = nullptr;
    QLabel* m_summary = nullptr;
    QPushButton* m_apply = nullptr;
    bool m_filling = false;
};

} // namespace vek
