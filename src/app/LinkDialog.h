#pragma once

#include "Hyperlink.h"

#include <QDialog>
#include <QPixmap>
#include <QStringList>

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QStackedWidget;

namespace vek {

// Dialog «Link» (Kontextmenü «Link …», Strg+H; ROKA 15.12.2026): Art (Webseite, E-Mail, Telefon, Seite im Dokument)
// und Adresse; zeigt, was gespeichert wird, und lässt nur gültige Adressen zu. «Link entfernen» bei vorhandenem Link.
// forText: Link einer Textstelle (dann mit «Unterstreichen»), sonst für die markierten Objekte.
class LinkDialog final : public QDialog {
    Q_OBJECT

public:
    LinkDialog(const QString& current, const QStringList& pageNames, const QString& subject, bool forText, QWidget* parent = nullptr);

    // Gespeicherte Adresse (hyperlink::normalized), leer = entfernen
    QString url() const;
    bool removeRequested() const { return m_remove; }
    bool underline() const;

private:
    void setKind(hyperlink::Kind kind);
    hyperlink::Kind currentKind() const;
    void updateState();

    QButtonGroup* m_kinds = nullptr;
    QStackedWidget* m_stack = nullptr;
    QLineEdit* m_address = nullptr;
    QComboBox* m_page = nullptr;
    QLabel* m_result = nullptr;
    QCheckBox* m_underline = nullptr;
    QPushButton* m_ok = nullptr;
    bool m_remove = false;
};

// Dialog «Alternativtext» (Kontextmenü, Bearbeiten-Menü): kurze Beschreibung eines Bildes oder einer Grafik für
// Bildschirmleser; mit Vorschau des Objekts und Hinweis auf die empfohlene Länge
class AltTextDialog final : public QDialog {
    Q_OBJECT

public:
    AltTextDialog(const QString& current, const QPixmap& preview, QWidget* parent = nullptr);
    QString text() const;

    // Empfohlene Höchstlänge (Zeichen), darüber ein Hinweis
    static constexpr int kRecommended = 150;

private:
    void updateCount();

    QPlainTextEdit* m_edit = nullptr;
    QLabel* m_count = nullptr;
};

} // namespace vek
