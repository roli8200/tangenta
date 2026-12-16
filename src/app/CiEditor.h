#pragma once

#include "CiCascade.h"

#include <QDialog>

#include <memory>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QTabWidget;
class QToolBar;
class QTreeWidget;
class QTreeWidgetItem;

namespace vek {

class Editor;
class CiElementPage;

// CI-Editor (ROKA 07.12.2026): CI-Pakete (.vci) anlegen und pflegen, für Designer bzw. Intake.
//  - Leiste: Neu, Öffnen, Speichern, Speichern unter, Aus aktuellem Dokument übernehmen, Signiert speichern
//  - Kopf: Name, Ebene, Version, Signatur und übergeordnetes CI
//  - Register Allgemein (Name, Ebene, übergeordnetes CI, fremde Farben/Schriften, Signatur, vertrauenswürdige
//    Schlüssel), Farben, Stile, Schriften, Logos, Textvariablen, Seite (Seitenformat/Satzspiegel, Masterseite, Vorlagen)
//  - Je Element Name, Wert, Herkunft und Sperre; geerbte Elemente erscheinen grau mit ihrer Herkunft und lassen sich
//    übersteuern, sofern oben nicht gesperrt. Rechts eine Vorschau.
class CiEditorDialog : public QDialog {
    Q_OBJECT
public:
    // editor: das aktive Dokument (Aus aktuellem Dokument übernehmen, Logo aus der Auswahl)
    explicit CiEditorDialog(Editor& editor, QWidget* parent = nullptr);
    ~CiEditorDialog() override;

    bool openPackage(const QString& path);
    void newPackage(ci::Level level = ci::Level::Customer);
    bool savePackage(const QString& path = {}, const QString& keyFile = {});

    const ci::Package& package() const { return m_package; }
    ci::Package& editablePackage() { return m_package; }
    QString path() const { return m_path; }
    // Elemente des Pakets und der Ebenen darüber, wie die Kaskade sie zusammenführt
    const ci::Resolved& parentResolved() const { return m_parent; }
    // Übergeordnetes CI setzen (Pfad relativ zum Paket gespeichert, wenn möglich)
    bool setParentPackage(const QString& path);
    // Nach Änderungen am Paket von aussen (Tests): Anzeige neu aufbauen
    void reload();

    // Aus aktuellem Dokument übernehmen: was übernommen wird
    enum Capture { Colors = 1, Styles = 2, Fonts = 4, PageSetup = 8, MasterPage = 16, SelectionAsLogo = 32 };
    static QList<ci::Element> captureFromDocument(const Editor& editor, int what, const QString& logoName = {});
    void takeOverFromDocument(int what, const QString& logoName = {});

    // Farben des CI samt Ebenen darüber (Name, Farbe), für Verweise aus Stilen und Logos
    QList<std::pair<QString, Color>> ciColors() const;
    // Element mit aufgelösten Farbverweisen (Vorschau wie im Dokument)
    ci::Element effectiveElement(const ci::Element& element) const;

    QTabWidget* tabs() const { return m_tabs; }
    QTreeWidget* list(ci::Kind kind) const;
    QLabel* header() const { return m_title; }
    // Schliessen: bei Änderungen erst fragen
    void reject() override;

signals:
    // Gespeichert (Pfad): das Hauptfenster prüft offene Dokumente, die dieses CI verwenden
    void saved(const QString& path);

private:
    void buildGeneralTab();
    void syncGeneral();
    void updateHeader();
    void refreshPages();
    void markDirty();
    bool maybeSave();
    void chooseParent();
    void generateKeyPair();
    void signAndSave();
    void addTrustedKey();
    QList<ci::Package> chainWithPackage() const;

    Editor& m_editor;
    std::unique_ptr<Editor> m_scratch; // Stil- und Schriftdialoge ohne die Einschränkungen des Dokuments
    ci::Package m_package;
    ci::Resolved m_parent;
    QString m_path;
    bool m_dirty = false;
    bool m_syncing = false;

    QToolBar* m_toolbar = nullptr;
    QLabel* m_badge = nullptr;
    QLabel* m_title = nullptr;
    QLabel* m_subtitle = nullptr;
    QTabWidget* m_tabs = nullptr;
    // Allgemein
    QLineEdit* m_name = nullptr;
    QComboBox* m_level = nullptr;
    QPlainTextEdit* m_description = nullptr;
    QLabel* m_parentLabel = nullptr;
    QPushButton* m_clearParent = nullptr;
    QCheckBox* m_foreignColors = nullptr;
    QCheckBox* m_foreignFonts = nullptr;
    QComboBox* m_baseStyle = nullptr;
    QLabel* m_signature = nullptr;
    QListWidget* m_trusted = nullptr;
    QLabel* m_id = nullptr;
    QList<CiElementPage*> m_pages;

    friend class CiElementPage;
};

} // namespace vek
