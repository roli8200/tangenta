#pragma once

#include "TemplateLibrary.h"

#include <QDialog>

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

namespace vek {

// Neu aus Vorlage (ROKA 03.12.2026): Vorlagen aus dem globalen und dem lokalen Ordner, links nach Kategorien
// («Alle», die Kategorien, «Eigene Vorlagen»), rechts als Kacheln mit Vorschaubild; Suche nach Titel.
// Doppelklick oder «Neues Dokument» öffnet die gewählte Vorlage als neues, unbenanntes Dokument.
class TemplateDialog : public QDialog {
    Q_OBJECT

public:
    explicit TemplateDialog(QWidget* parent = nullptr);

    // Gewählte Vorlage (Pfad), leer = keine
    QString selectedPath() const;
    // Für Tests
    QListWidget* categories() const { return m_categories; }
    QListWidget* tiles() const { return m_tiles; }
    QLineEdit* search() const { return m_search; }
    void reload();

private:
    void fillTiles();
    void loadPreviews();

    QList<TemplateInfo> m_all;
    QListWidget* m_categories = nullptr;
    QListWidget* m_tiles = nullptr;
    QLineEdit* m_search = nullptr;
    QLabel* m_empty = nullptr;
    QLabel* m_folders = nullptr;
    QPushButton* m_open = nullptr;
    QString m_browsed; // über «Durchsuchen …» gewählt
    int m_previewNext = 0;
};

} // namespace vek
