#pragma once

#include <QComboBox>
#include <QStringList>

class QFrame;
class QListView;
class QStandardItemModel;
class QStringListModel;

namespace vek {

class Document;
class Editor;

// Schriftliste der Eigenschaftsleiste nach Optionen > Text > Schriften: zuletzt benutzte
// Schriften oben, Symbolschriften und Dokumentschriften nach Wahl, Namen in der eigenen Schrift.
// Ins Feld tippen sucht (Teil des Namens genügt).
class FontBox final : public QComboBox {
    Q_OBJECT

public:
    FontBox(const Editor& editor, QWidget* parent = nullptr);

    QString currentFamily() const;
    // Wählt die Schrift; fehlt sie in der Liste (z.B. nicht installiert), wird sie oben eingefügt
    void setCurrentFamily(const QString& family);
    void rebuild();

    // Schrift als benutzt merken (Liste "kürzlich verwendet")
    static void noteUsed(const QString& family);
    static QStringList recentFamilies();
    // Gefilterte Schriftfamilien ohne die kürzlich verwendeten
    static QStringList families(const Document& document);
    static QStringList documentFamilies(const Document& document);
    // Schriftliste im Hintergrund vorbereiten (nach dem Programmstart), damit das Textwerkzeug sofort bereit ist
    static void prepareFamilies();
    // Eigene Liste (ROKA 27.11.): die zuletzt benutzten Schriften fest oben, darunter alle zum Rollen, grössere Schrift
    void showPopup() override;
    void hidePopup() override;
    // Für Tests: die beiden Listen der aufgeklappten Liste
    QListView* recentList() const { return m_recentView; }
    QListView* familyList() const { return m_allView; }

signals:
    void familyActivated(const QString& family);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    // Zuletzt benutzte Schriften, soweit das CI des Dokuments sie erlaubt
    QStringList allowedRecent() const;
    // Tippt oder blättert jemand gerade im Feld (Fokus im Feld, Liste oder Trefferliste offen)?
    bool interacting() const;
    // m_current im Feld zeigen und in der Liste wählen
    void showCurrent();
    void choose(const QString& family);
    void takeTyped();
    QString exactMatch(const QString& text) const;
    QString familyIgnoringCase(const QString& name) const;

    void buildPopup();
    void fillPopup();

    const Editor& m_editor;
    QStringListModel* m_names = nullptr; // alle wählbaren Namen, einmal, für die Suche
    QFrame* m_popup = nullptr;
    QListView* m_recentView = nullptr;
    QListView* m_allView = nullptr;
    QStandardItemModel* m_recentModel = nullptr;
    QStandardItemModel* m_allModel = nullptr;
    QString m_current;
};

} // namespace vek
