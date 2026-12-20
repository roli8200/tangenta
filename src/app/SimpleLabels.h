#pragma once

#include "LabelPurposes.h"
#include "Labels.h"

#include <QDialog>
#include <QVariantMap>

class QAbstractButton;
class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class QToolButton;

namespace vek {

class LabelCatalogWidget;
class LabelSheetPreview;

// Wahl im Dialog «Etiketten»: wofür (Zweck) und auf welchem Bogen
struct LabelChoice {
    LabelPurpose purpose = LabelPurpose::Custom;
    LabelStock stock;
};

// Dokument-Optionen (doc/label/*) einer Wahl: Etikettenmodus an, Bogen, Zweck, bei «Absender» füllt das Etikett den ganzen
// Bogen, sonst eine Seite je Etikett mit der Liste des Zwecks (doc/label/table, mit einer leeren Zeile zum Anfangen)
QVariantMap labelChoiceOptions(const LabelChoice& choice);
// Nur der Bogen (Etikettenbogen … im offenen Dokument)
QVariantMap labelStockChangeOptions(const LabelStock& stock);
// Wahl aus den Optionen des offenen Dokuments (leerer Bogen, wenn kein Etikettendokument)
LabelChoice labelChoiceFromOptions();

// «Einfach»: Etiketten in zwei Schritten (ROKA 20.12.2026). 1. «Wofür brauchen Sie Etiketten?»: Kacheln mit kleinem
// Beispieletikett (Absender, Adressen, Beschriftungen …). 2. «Welcher Bogen?»: Suchfeld für die Nummer auf der Packung,
// zuletzt benutzte Bögen, passende Bögen für den Zweck als grosse Kacheln, «Alle Hersteller» zugeklappt; rechts die
// Vorschau. Als «Etikettenbogen …» im offenen Dokument zeigt derselbe Dialog nur den zweiten Schritt (anderen Bogen wählen).
class SimpleLabelDialog : public QDialog {
    Q_OBJECT

public:
    enum class Mode { Create, Edit };
    SimpleLabelDialog(Mode mode, const LabelChoice& initial, QWidget* parent = nullptr);

    LabelChoice choice() const;
    // Zweck wählen und zum Bogen weitergehen (auch Tests)
    void setPurpose(LabelPurpose purpose);
    // Bogen wählen (auch Tests)
    void setStock(const LabelStock& stock);
    bool hasStock() const { return m_hasStock; }
    // 0 = Zweck, 1 = Bogen
    int step() const;

    QList<QAbstractButton*> purposeTiles() const { return m_purposeTiles; }
    // Kacheln der zuletzt benutzten und der passenden Bögen
    QList<QAbstractButton*> recentTiles() const { return m_recentTiles; }
    QList<QAbstractButton*> stockTiles() const { return m_stockTiles; }
    QLineEdit* searchEdit() const { return m_search; }
    LabelCatalogWidget* catalog() const { return m_catalog; }
    LabelSheetPreview* preview() const { return m_preview; }
    QPushButton* acceptButton() const { return m_accept; }
    QPushButton* backButton() const { return m_back; }
    QToolButton* allToggle() const { return m_all; }

private:
    void applyFilter(const QString& query);
    void showStock();
    void buildStockTiles();
    void goToStep(int step);
    QToolButton* makeStockTile(const LabelStock& stock, const QString& title);

    Mode m_mode;
    LabelPurpose m_purpose = LabelPurpose::Custom;
    LabelStock m_stock;
    bool m_hasStock = false;
    QStackedWidget* m_pages = nullptr;
    QList<QAbstractButton*> m_purposeTiles;
    QLabel* m_stepTitle = nullptr;
    QLineEdit* m_search = nullptr;
    QWidget* m_tileHost = nullptr;
    QList<QAbstractButton*> m_recentTiles;
    QList<QAbstractButton*> m_stockTiles;
    QList<LabelStock> m_tileStocks;
    QToolButton* m_all = nullptr;
    LabelCatalogWidget* m_catalog = nullptr;
    LabelSheetPreview* m_preview = nullptr;
    QLabel* m_name = nullptr;
    QLabel* m_info = nullptr;
    QPushButton* m_back = nullptr;
    QPushButton* m_accept = nullptr;
};

// «Meine Adresse» einmal erfragen (Absender): Name, Strasse, PLZ und Ort, mit «Merken» für alle weiteren Etiketten
class LabelMyAddressDialog : public QDialog {
    Q_OBJECT

public:
    explicit LabelMyAddressDialog(QWidget* parent = nullptr);
    QStringList lines() const;
    // Speichert die Angaben als «Meine Adresse», wenn «Merken» gesetzt ist
    void remember() const;
    QLineEdit* nameEdit() const { return m_name; }
    QLineEdit* streetEdit() const { return m_street; }
    QLineEdit* zipEdit() const { return m_zip; }
    QLineEdit* townEdit() const { return m_town; }
    QAbstractButton* rememberBox() const { return m_remember; }

private:
    QLineEdit* m_name = nullptr;
    QLineEdit* m_street = nullptr;
    QLineEdit* m_zip = nullptr;
    QLineEdit* m_town = nullptr;
    QAbstractButton* m_remember = nullptr;
};

} // namespace vek
