#pragma once

#include <QDialog>
#include <QSizeF>

class QCheckBox;
class QComboBox;
class QDialogButtonBox;
class QDoubleSpinBox;
class QLabel;
class QListWidget;
class QRadioButton;

namespace vek {

// «Grösse ändern …» der Perspektive «Einfach» (ROKA 14.12.2026, Etappe B2): neues Format wählen (A-Reihe, Letter,
// Visitenkarte, soziale Medien in Pixel, eigene Grösse). Vorgabe: eine Kopie des Dokuments im neuen Format, der Inhalt
// gleichmässig eingepasst und mittig; «Dieses Dokument ändern» ändert das Dokument selbst (ein Rückgängig-Schritt).
// Die Arbeit macht Editor::scaleDocumentToPageSize, das Anlegen der Kopie das Hauptfenster.
class ResizeDocumentDialog : public QDialog {
    Q_OBJECT

public:
    ResizeDocumentDialog(const QString& documentName, const QSizeF& current, QWidget* parent = nullptr);

    QSizeF chosenSize() const;
    bool changeThisDocument() const;
    // Name des gewählten Formats für den Namen der Kopie («A4», «Instagram-Beitrag», «100 × 50 mm»)
    QString formatName() const;

    // Bedienung (auch Tests): Format nach Kennung aus pageformat::formats(), "custom" = eigene Grösse
    bool selectFormat(const QString& id);
    QString selectedFormat() const;
    void setLandscape(bool landscape);
    void setCustomSize(const QSizeF& mm);
    void setChangeThisDocument(bool on);
    QListWidget* formatList() const { return m_list; }

private:
    void updateState();

    QSizeF m_current;
    QListWidget* m_list = nullptr;
    QRadioButton* m_portrait = nullptr;
    QRadioButton* m_landscape = nullptr;
    QDoubleSpinBox* m_width = nullptr;
    QDoubleSpinBox* m_height = nullptr;
    QComboBox* m_unit = nullptr;
    QLabel* m_result = nullptr;
    QCheckBox* m_inPlace = nullptr;
    QDialogButtonBox* m_buttons = nullptr;
};

} // namespace vek
