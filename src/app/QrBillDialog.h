#pragma once

#include "QrBillObject.h"

#include <QDialog>
#include <QMap>

#include <functional>

class QAction;
class QCheckBox;
class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;
class QTabWidget;
class QToolButton;

namespace vek {

class Document;
class TableObject;

// Zelle einer Tabelle des Dokuments wählen («Aus Tabelle …»): Tabelle, dann die Zelle in einer Übersicht der
// angezeigten Werte. Für den Betrag ist die unterste Zahl der rechten Spalte vorgewählt (meist das Total).
class TableCellPicker : public QDialog {
    Q_OBJECT

public:
    TableCellPicker(const Document& doc, const std::optional<QrBillObject::CellLink>& current, bool preferTotal, QWidget* parent = nullptr);

    // Tabellen des Dokuments (Seitenreihenfolge, auch in Gruppen)
    static QList<const TableObject*> tables(const Document& doc);
    static QString tableName(const Document& doc, const TableObject& table);

    QComboBox* tableBox() const { return m_tableBox; }
    QTableWidget* cells() const { return m_cells; }
    void select(int row, int column);
    std::optional<QrBillObject::CellLink> link() const;

private:
    void showTable(int index);
    void updateInfo();

    const Document& m_doc;
    QList<const TableObject*> m_tables;
    bool m_preferTotal = false;
    QComboBox* m_tableBox = nullptr;
    QTableWidget* m_cells = nullptr;
    QLabel* m_info = nullptr;
};

// Schweizer QR-Rechnung einfügen oder bearbeiten, Registerkarten mit Gruppen: Zahlungsempfänger (Konto und Adresse,
// wahlweise aus Extras › Optionen › Global › QR-Rechnung), Zahlungspflichtiger, Betrag und Referenz, Mitteilung,
// Darstellung. Jedes Feld lässt sich mit einer Tabellenzelle verknüpfen und wird beim Tippen geprüft (roter Rahmen,
// Zeichen am Feldende mit den Gründen). Rechts die Vorschau des Zahlteils mit allen Befunden der Prüfung.
class QrBillDialog : public QDialog {
    Q_OBJECT

public:
    // pageLanguage: Sprache der Seite für «Sprache der Seite» in der Vorschau
    QrBillDialog(const QrBillObject& initial, const Document& doc, const QString& pageLanguage, bool inserting, QWidget* parent = nullptr);

    void applyTo(QrBillObject& object) const;

    // Knopf «In den Optionen eintragen …» (das Hauptfenster öffnet Extras › Optionen › Global › QR-Rechnung); ohne
    // Aufruf bleibt er verborgen. Danach zeigt der Dialog die neuen Angaben.
    void setOptionsOpener(std::function<void()> open);

    QLineEdit* field(const QString& id) const { return m_edits.value(id); }
    QToolButton* linkButton(const QString& id) const { return m_linkButtons.value(id); }
    // Zeichen am Ende eines Felds: Fehler (rot, Gründe als Kurzinfo) bzw. gültige IBAN (grün)
    QAction* fieldMark(const QString& id) const { return m_marks.value(id); }
    QComboBox* currencyBox() const { return m_currency; }
    QComboBox* referenceTypeBox() const { return m_referenceType; }
    QComboBox* languageBox() const { return m_language; }
    QTabWidget* tabs() const { return m_tabs; }
    // Zahlungsempfänger: «Zahlungsempfänger aus den Optionen», «Aus den Optionen übernehmen», «In den Optionen
    // speichern», «In den Optionen eintragen …» und der Hinweis zur Herkunft der Angaben
    QCheckBox* fromOptionsBox() const { return m_fromOptions; }
    QPushButton* loadOptionsButton() const { return m_loadOptions; }
    QPushButton* saveOptionsButton() const { return m_saveOptions; }
    QPushButton* openOptionsButton() const { return m_openOptions; }
    QLabel* optionsNote() const { return m_optionsNote; }
    // Feld mit einer Tabellenzelle verknüpfen bzw. lösen (wie über «Aus Tabelle …»)
    void setLink(const QString& id, const std::optional<QrBillObject::CellLink>& link);
    // Befunde unter der Vorschau, leer = gültig
    QStringList problems() const { return m_problemTexts; }
    QImage previewImage() const { return m_previewImage; }
    // Vorschau eines Objekts in px je mm
    static QImage render(const QrBillObject& bill, double pxPerMm);

private:
    QWidget* fieldRow(const QString& id, const QString& placeholder, QWidget* parent);
    void pickCell(const QString& id);
    void updateLinkRow(const QString& id);
    void completeReference();
    void refresh();
    // Zahlungsempfänger aus den Optionen: Felder zeigen die verwendeten Angaben und sind gesperrt
    bool usesOptions() const;
    void showCreditor();
    void setFromOptions(bool on);
    void loadFromOptions();
    void saveToOptions();
    qrbill::Creditor typedCreditor() const;
    void updateOptionsRow();

    const Document& m_doc;
    QString m_pageLanguage;
    QMap<QString, QString> m_values; // Text der verknüpften Felder vor dem Verknüpfen
    QMap<QString, QrBillObject::CellLink> m_links;
    QMap<QString, QLineEdit*> m_edits;
    QMap<QString, QToolButton*> m_linkButtons;
    QMap<QString, QAction*> m_marks;
    // Eigene Felder des Zahlungsempfängers, solange die Angaben aus den Optionen kommen (Kopie für andere Rechner)
    QMap<QString, QString> m_ownCreditor;
    std::function<void()> m_openOptionsFn;
    QTabWidget* m_tabs = nullptr;
    QCheckBox* m_fromOptions = nullptr;
    QFrame* m_optionsFrame = nullptr;
    QLabel* m_optionsNote = nullptr;
    QPushButton* m_loadOptions = nullptr;
    QPushButton* m_saveOptions = nullptr;
    QPushButton* m_openOptions = nullptr;
    QComboBox* m_currency = nullptr;
    QComboBox* m_referenceType = nullptr;
    QComboBox* m_language = nullptr;
    QComboBox* m_font = nullptr;
    QComboBox* m_separator = nullptr;
    QCheckBox* m_background = nullptr;
    QLabel* m_preview = nullptr;
    QLabel* m_status = nullptr;
    QImage m_previewImage;
    QStringList m_problemTexts;
};

} // namespace vek
