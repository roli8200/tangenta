#pragma once

#include <QToolButton>

class QMenu;

namespace vek {

class Document;

// Sprachwahl unten neben den Seitenreitern (mehrsprachige Dokumente, ROKA 30.11.: «ein schönes Dropdown»): Knopf
// als Pille mit Weltkugel, Kürzel und Name der aktiven Sprache; die Liste zeigt je Sprache den Namen und den Zustand
// der aktuellen Seite, die aktive mit Häkchen, darunter Vergleichen und Neue Sprache.
class LanguagePicker : public QToolButton {
    Q_OBJECT

public:
    explicit LanguagePicker(QWidget* parent = nullptr);
    void sync(const Document& doc, int pageIndex, bool comparing);
    QSize sizeHint() const override;

signals:
    void languageRequested(const QString& code);
    void addRequested();
    void compareToggled(bool on);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void fill();

    QMenu* m_menu = nullptr;
    QStringList m_codes;
    QList<int> m_states;
    QString m_active;
    int m_page = 0;
    bool m_comparing = false;
};

} // namespace vek
