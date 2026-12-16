// Release-Prüfung: alle Menübefehle, Dialoge und Werkzeuge im echten Hauptfenster.
// Läuft vor jedem Release (siehe docs/release-tests.md) und wächst mit jedem neuen Werkzeug oder Dialog.
//
// Geprüft wird je Dialog, der sich über das Menü öffnen lässt:
//  - die Hauptaktion (OK, Importieren …) steht ganz rechts, Abbrechen direkt davor, Zusatzknöpfe links davon
//  - kein Knopf ist schmaler als sein Text, kein Element ragt aus dem Dialog, der Dialog passt auf 1366 x 768
//  - Dialoge, die Objekte oder Bilder verändern, haben eine Vorschau (Knopf oder Schalter «Vorschau»), ausser
//    sie stehen in der begründeten Ausnahmeliste
//  - Escape schliesst den Dialog, ohne das Dokument zu ändern
// und je Werkzeug: der Klickpunkt des Mauszeigers liegt auf einem sichtbaren Teil des Zeigers, Ziehen auf der
// Seite stürzt nicht ab und lässt sich rückgängig machen.
//
// VEK_SCREENSHOT_DIR=<Ordner>: Bildschirmfoto jedes Dialogs. VEK_LIST_ACTIONS=1: nur alle Menübefehle auflisten.

#include "Canvas.h"
#include "Document.h"
#include "DocumentIO.h"
#include "Editor.h"
#include "Language.h"
#include "EllipseObject.h"
#include "ImageObject.h"
#include "MainWindow.h"
#include "RectangleObject.h"
#include "TableObject.h"
#include "TangentaStyle.h"
#include "Theme.h"
#include "Options.h"
#include "TextObject.h"

#include <QAbstractButton>
#include <QAbstractScrollArea>
#include <QApplication>
#include <QBuffer>
#include <QCheckBox>
#include <QDesktopServices>
#include <QDialog>
#include <QToolBar>
#include <QDockWidget>
#include <QElapsedTimer>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPainter>
#include <QPointer>
#include <QPushButton>
#include <QRegularExpression>
#include <QSet>
#include <QScreen>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QUrl>

#include <QImage>
#include <QKeyEvent>
#include <QRadioButton>
#include <QScopeGuard>
#include <QAbstractItemView>
#include <QComboBox>
#include <QGroupBox>
#include <QLineEdit>
#include <QStatusBar>
#include <QToolButton>

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <optional>

using namespace vek;

namespace {

// Fängt Links ab, die sonst den Browser oder ein Mailprogramm öffnen würden
class UrlCatcher : public QObject {
    Q_OBJECT
public:
    QList<QUrl> urls;
public slots:
    void open(const QUrl& url) { urls << url; }
};

struct MenuAction {
    QString path; // "Datei/Importieren …"
    QPointer<QAction> action;
};

QString clean(QString text)
{
    text.remove(QLatin1Char('&'));
    return text.trimmed();
}

void collect(QMenu* menu, const QString& prefix, QList<MenuAction>& out)
{
    for (QAction* a : menu->actions()) {
        if (a->isSeparator())
            continue;
        const QString path = prefix + QLatin1Char('/') + clean(a->text());
        if (a->menu()) {
            // Untermenüs füllen sich oft erst beim Öffnen
            emit a->menu()->aboutToShow();
            collect(a->menu(), path, out);
        } else {
            out << MenuAction{path, a};
        }
    }
}

// Griff auf dem Bildschirm: kleines, gefülltes Quadrat in der Werkzeugüberlagerung
struct Blob {
    QRect box;
    QPointF center() const { return QRectF(box).center(); }
};

// Griffe = Unterschied zwischen dem Bild mit Werkzeugüberlagerung und ohne. Ringe (weisser Griff mit dünnem Rand)
// werden gefüllt, dann schmilzt eine Erosion um 2 px dünne Linien (Verlaufslinie, Rahmen, Schrift) weg; übrig
// bleiben kompakte Flächen von 3 bis 20 px (nach der Erosion), mindestens 12 Pixel gross.
QList<Blob> handleBlobs(const QImage& on, const QImage& off)
{
    const int w = std::min(on.width(), off.width()), h = std::min(on.height(), off.height());
    auto at = [w](int x, int y) { return std::size_t(y) * w + x; };
    std::vector<uchar> mask(std::size_t(w) * h, 0);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const QRgb a = on.pixel(x, y), b = off.pixel(x, y);
            if (std::abs(qRed(a) - qRed(b)) + std::abs(qGreen(a) - qGreen(b)) + std::abs(qBlue(a) - qBlue(b)) > 60)
                mask[at(x, y)] = 1;
        }
    // Löcher füllen: von aussen nicht erreichbare Pixel gehören dazu
    std::vector<uchar> outside(mask.size(), 0);
    std::vector<int> stack;
    for (int x = 0; x < w; ++x)
        for (int y : {0, h - 1})
            if (!mask[at(x, y)] && !outside[at(x, y)]) {
                outside[at(x, y)] = 1;
                stack.push_back(int(at(x, y)));
            }
    for (int y = 0; y < h; ++y)
        for (int x : {0, w - 1})
            if (!mask[at(x, y)] && !outside[at(x, y)]) {
                outside[at(x, y)] = 1;
                stack.push_back(int(at(x, y)));
            }
    while (!stack.empty()) {
        const int i = stack.back();
        stack.pop_back();
        const int x = i % w, y = i / w;
        const int nb[4][2] = {{x - 1, y}, {x + 1, y}, {x, y - 1}, {x, y + 1}};
        for (const auto& n : nb)
            if (n[0] >= 0 && n[1] >= 0 && n[0] < w && n[1] < h && !mask[at(n[0], n[1])] && !outside[at(n[0], n[1])]) {
                outside[at(n[0], n[1])] = 1;
                stack.push_back(int(at(n[0], n[1])));
            }
    }
    for (std::size_t i = 0; i < mask.size(); ++i)
        if (!outside[i])
            mask[i] = 1;
    // Erosion um 3 px (7 x 7): Linien, umrandete Schrift und der schmale Regler verschwinden (den sucht
    // sliderOn); ein Griffquadrat (14 px) bleibt als Kern von 8 px
    const int r = 3;
    std::vector<uchar> core(mask.size(), 0);
    for (int y = r; y < h - r; ++y)
        for (int x = r; x < w - r; ++x) {
            bool all = true;
            for (int dy = -r; dy <= r && all; ++dy)
                for (int dx = -r; dx <= r && all; ++dx)
                    all = mask[at(x + dx, y + dy)];
            core[at(x, y)] = all;
        }
    std::vector<uchar> seen(mask.size(), 0);
    QList<Blob> out;
    for (int y0 = 0; y0 < h; ++y0)
        for (int x0 = 0; x0 < w; ++x0) {
            if (!core[at(x0, y0)] || seen[at(x0, y0)])
                continue;
            std::vector<int> st{int(at(x0, y0))};
            seen[at(x0, y0)] = 1;
            QRect box(x0, y0, 1, 1);
            int count = 0;
            while (!st.empty()) {
                const int i = st.back();
                st.pop_back();
                ++count;
                const int x = i % w, y = i / w;
                box = box.united(QRect(x, y, 1, 1));
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx) {
                        const int nx = x + dx, ny = y + dy;
                        if (nx >= 0 && ny >= 0 && nx < w && ny < h && core[at(nx, ny)] && !seen[at(nx, ny)]) {
                            seen[at(nx, ny)] = 1;
                            st.push_back(int(at(nx, ny)));
                        }
                    }
            }
            if (count < 9 || box.width() < 3 || box.height() < 3 || box.width() > 16 || box.height() > 16)
                continue;
            if (std::max(box.width(), box.height()) > 2 * std::min(box.width(), box.height()))
                continue;
            out << Blob{box.adjusted(-r, -r, r, r)};
        }
    return out;
}

// Regler auf der Linie a-b: die Stelle (ohne die Enden), an der die Überlagerung quer zur Linie am breitesten ist
std::optional<QPointF> sliderOn(const QImage& on, const QImage& off, const QPointF& a, const QPointF& b)
{
    const QPointF axis = b - a;
    const double len = std::hypot(axis.x(), axis.y());
    if (len < 30)
        return std::nullopt;
    const QPointF u = axis / len, n(-u.y(), u.x());
    auto differs = [&](const QPointF& p) {
        const QPoint q = p.toPoint();
        if (!on.rect().contains(q) || !off.rect().contains(q))
            return false;
        const QRgb x = on.pixel(q), y = off.pixel(q);
        return std::abs(qRed(x) - qRed(y)) + std::abs(qGreen(x) - qGreen(y)) + std::abs(qBlue(x) - qBlue(y)) > 60;
    };
    int best = 0;
    double bestAt = -1;
    for (double s = 11; s <= len - 11; s += 0.5) {
        int across = 0;
        for (int k = -9; k <= 9; ++k)
            if (differs(a + u * s + n * double(k)))
                ++across;
        if (across > best) {
            best = across;
            bestAt = s;
        }
    }
    // die Linie selbst ist 1 bis 3 px breit, der Regler etwa 10
    if (best < 7)
        return std::nullopt;
    return a + u * bestAt;
}

} // namespace

class TestRelease : public QObject {
    Q_OBJECT

private:
    std::unique_ptr<MainWindow> m_window;
    UrlCatcher m_urls;
    QStringList m_problems;          // gesammelte Befunde (Pfad: Befund)
    QSet<QWidget*> m_handled;        // schon geprüfte und geschlossene Fenster
    QString m_current;               // gerade ausgelöster Menübefehl / Werkzeug
    QStringList m_dialogsSeen;       // Pfade mit Dialog
    NodeId m_rect = 0, m_ellipse = 0, m_text = 0, m_image = 0, m_table = 0;

    // Befehle, die das Programm schliessen, drucken, ins Netz gehen, die Sprache oder Oberflächengrösse
    // umstellen (Neustart) oder Fenster schliessen: nicht automatisch auslösen
    static bool excluded(const QString& path)
    {
        static const QStringList prefixes{
            QStringLiteral("Datei/Neu"), QStringLiteral("Datei/Schliessen"), QStringLiteral("Datei/Alle schliessen"),
            QStringLiteral("Datei/Drucken"), QStringLiteral("Datei/Druckvorschau"), QStringLiteral("Datei/Beenden"),
            QStringLiteral("Datei/Bildersuche"), QStringLiteral("Bitmaps/Bildersuche"), QStringLiteral("Bitmaps/Bild mit KI"),
            QStringLiteral("Extras/KI-Assistent"),
            QStringLiteral("Ansicht/Sprache"), QStringLiteral("Ansicht/Oberflächengrösse"), QStringLiteral("Fenster/Schliessen"),
            QStringLiteral("Fenster/Alle schliessen"), QStringLiteral("Fenster/Andockfenster/KI"), QStringLiteral("Hilfe/TANGENTA im Web"),
            QStringLiteral("Hilfe/Nach neuer Version"), QStringLiteral("Ansicht/Ganzseitenvorschau"),
            QStringLiteral("Ansicht/Vorschau markierter Objekte")};
        for (const QString& pre : prefixes)
            if (path.startsWith(pre))
                return true;
        return false;
    }

    // Dialoge, die Objekte oder Bilder verändern und deshalb eine Vorschau brauchen
    static bool needsPreview(const QString& path)
    {
        static const QStringList noPreview{
            // ohne sichtbares Ergebnis im Bild: Umwandlung, Auswahl, Datei
            QStringLiteral("Bitmaps/In Bitmap konvertieren"), QStringLiteral("Bitmaps/Bitmap neu aufbauen"),
            QStringLiteral("Bitmaps/Freistellungs-Assistent"), // eigene Vorschau im Arbeitsbereich
        };
        for (const QString& n : noPreview)
            if (path.startsWith(n))
                return false;
        return path.startsWith(QStringLiteral("Effekte/Anpassen/")) || path.startsWith(QStringLiteral("Effekte/Korrektur/"))
               || path.startsWith(QStringLiteral("Bitmaps/"));
    }

    void problem(const QString& text) { m_problems << m_current + QStringLiteral(": ") + text; }

    // Verlauf auf eine Position zurückbringen (undoCount: Schritte, die sich rückgängig machen lassen)
    bool restore(int position)
    {
        Document& doc = editor().document();
        for (int guard = 0; guard < 60 && doc.undoCount() > position && doc.canUndo(); ++guard)
            doc.undo();
        for (int guard = 0; guard < 60 && doc.undoCount() < position && doc.canRedo(); ++guard)
            doc.redo();
        return doc.undoCount() == position;
    }

    // Fortschritt sofort in eine Datei (VEK_PROGRESS_FILE): bei einem Hänger steht dort der letzte Befehl
    static void progress(const QString& text)
    {
        const QString path = qEnvironmentVariable("VEK_PROGRESS_FILE");
        if (path.isEmpty())
            return;
        QFile f(path);
        if (f.open(QIODevice::Append | QIODevice::Text))
            f.write((text + QStringLiteral("\n")).toUtf8());
    }

    // Ein Fenster prüfen (Knöpfe, Platz, Vorschau), dann mit Escape schliessen
    void inspect(QWidget* w)
    {
        m_handled.insert(w);
        // Vorschauen rechnen kurz nach dem Öffnen
        QTest::qWait(400);
        // ein späteres Fenster kann an derselben Adresse entstehen: geschlossene sofort vergessen
        connect(w, &QObject::destroyed, this, [this, w] { m_handled.remove(w); });
        m_dialogsSeen << m_current;
        const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR");
        if (!dir.isEmpty()) {
            QString name = m_current;
            name.replace(QRegularExpression(QStringLiteral("[^A-Za-z0-9äöüÄÖÜ]+")), QStringLiteral("_"));
            if (theme::isDark())
                name.prepend(QStringLiteral("dunkel_"));
            w->grab().save(QDir(dir).filePath(name + QStringLiteral(".png")));
        }
        // Kontrast im dunklen Schema immer; im hellen auf Wunsch (VEK_CHECK_CONTRAST=1)
        if (theme::isDark() || qEnvironmentVariableIsSet("VEK_CHECK_CONTRAST"))
            checkScheme(w);
        if (w->windowTitle().trimmed().isEmpty() && !qobject_cast<QMessageBox*>(w))
            problem(QStringLiteral("Fenster ohne Titel"));
        if (w->windowTitle().contains(QStringLiteral("Corel"), Qt::CaseInsensitive))
            problem(QStringLiteral("«Corel» im Titel"));
        // Passt auf einen kleinen Bildschirm (1366 x 768, Taskleiste abgezogen)
        if (w->width() > 1366 || w->height() > 728)
            problem(QStringLiteral("zu gross für 1366 x 768: %1 x %2").arg(w->width()).arg(w->height()));
        // Knopfleisten: Hauptaktion ganz rechts, Abbrechen direkt davor (nicht im Dateidialog: dort zeigt das
        // System seinen eigenen)
        for (QDialogButtonBox* box : w->findChildren<QDialogButtonBox*>()) {
            if (qobject_cast<QFileDialog*>(w))
                break;
            if (!box->isVisibleTo(w))
                continue;
            QList<QAbstractButton*> buttons;
            for (QAbstractButton* b : box->buttons())
                if (b->isVisibleTo(w))
                    buttons << b;
            std::sort(buttons.begin(), buttons.end(), [w](QAbstractButton* a, QAbstractButton* b) {
                return a->mapTo(w, QPoint()).x() < b->mapTo(w, QPoint()).x();
            });
            auto role = [box](QAbstractButton* b) { return box->buttonRole(b); };
            int accept = -1, reject = -1;
            for (int i = 0; i < buttons.size(); ++i) {
                if (role(buttons[i]) == QDialogButtonBox::AcceptRole || role(buttons[i]) == QDialogButtonBox::YesRole)
                    accept = i;
                if (role(buttons[i]) == QDialogButtonBox::RejectRole || role(buttons[i]) == QDialogButtonBox::NoRole)
                    reject = std::max(reject, i);
            }
            if (accept >= 0 && accept != buttons.size() - 1)
                problem(QStringLiteral("Hauptaktion «%1» steht nicht ganz rechts").arg(clean(buttons[accept]->text())));
            if (accept >= 0 && reject >= 0 && reject != accept - 1)
                problem(QStringLiteral("«%1» steht nicht direkt vor der Hauptaktion").arg(clean(buttons[reject]->text())));
        }
        // Lose Knöpfe in einer Zeile: Abbrechen links von der Hauptaktion
        static const QStringList acceptWords{QStringLiteral("OK"), QStringLiteral("Übernehmen"), QStringLiteral("Importieren"),
                                             QStringLiteral("Exportieren"), QStringLiteral("Speichern"), QStringLiteral("Einfügen"),
                                             QStringLiteral("Erstellen"), QStringLiteral("Anwenden"), QStringLiteral("Drucken")};
        QList<QPushButton*> loose;
        for (QPushButton* b : w->findChildren<QPushButton*>())
            if (b->isVisibleTo(w) && !qobject_cast<QDialogButtonBox*>(b->parentWidget()))
                loose << b;
        for (QPushButton* cancel : loose) {
            if (clean(cancel->text()) != QLatin1String("Abbrechen"))
                continue;
            const int y = cancel->mapTo(w, cancel->rect().center()).y();
            for (QPushButton* other : loose)
                if (other != cancel && std::abs(other->mapTo(w, other->rect().center()).y() - y) < 8
                    && (other->isDefault() || acceptWords.contains(clean(other->text())))
                    && other->mapTo(w, QPoint()).x() < cancel->mapTo(w, QPoint()).x())
                    problem(QStringLiteral("«%1» steht links von «Abbrechen»").arg(clean(other->text())));
        }
        // Abgeschnittene Knopftexte, Elemente ausserhalb des Fensters
        for (QAbstractButton* b : w->findChildren<QAbstractButton*>()) {
            if (!b->isVisibleTo(w) || b->text().isEmpty() || !b->window()->isAncestorOf(b))
                continue;
            if (b->width() + 2 < b->sizeHint().width())
                problem(QStringLiteral("Text abgeschnitten: «%1» (%2 statt %3 px)").arg(clean(b->text())).arg(b->width()).arg(b->sizeHint().width()));
            // In einem Rollbereich (z. B. Bedienspalte des Freistellungs-Assistenten) erreicht man Elemente durch Rollen
            bool scrolled = false;
            for (QWidget* p = b->parentWidget(); p && p != w && !scrolled; p = p->parentWidget())
                if (auto* area = qobject_cast<QAbstractScrollArea*>(p->parentWidget()); area && area->viewport() == p)
                    scrolled = true;
            const QRect r(b->mapTo(w, QPoint()), b->size());
            if (!scrolled && !w->rect().adjusted(-1, -1, 1, 1).contains(r))
                problem(QStringLiteral("«%1» ragt aus dem Fenster").arg(clean(b->text())));
        }
        // Vorschau, wo ein Dialog das Bild verändert
        if (qobject_cast<QDialog*>(w) && !qobject_cast<QMessageBox*>(w) && !qobject_cast<QFileDialog*>(w) && needsPreview(m_current)) {
            // Knopf oder Schalter «Vorschau», Auswahl «Vorschau:» oder eine Live-Vorschau
            bool preview = false;
            for (QAbstractButton* b : w->findChildren<QAbstractButton*>())
                if (b->isVisibleTo(w) && clean(b->text()).contains(QStringLiteral("Vorschau")))
                    preview = true;
            for (QLabel* l : w->findChildren<QLabel*>())
                if (l->isVisibleTo(w) && clean(l->text()).startsWith(QStringLiteral("Vorschau")))
                    preview = true;
            for (QLabel* live : w->findChildren<QLabel*>(QStringLiteral("livePreview"))) {
                if (!live->isVisibleTo(w))
                    continue;
                preview = true;
                // die Vorschau muss auch etwas zeigen
                const QImage shown = live->pixmap().toImage();
                bool varied = false;
                for (int y = 0; !varied && y < shown.height(); y += 7)
                    for (int x = 0; x < shown.width(); x += 7)
                        if (shown.pixel(x, y) != shown.pixel(0, 0)) {
                            varied = true;
                            break;
                        }
                if (!varied)
                    problem(QStringLiteral("Vorschau bleibt leer"));
            }
            if (!preview)
                problem(QStringLiteral("keine Vorschau"));
        }
        // Escape schliesst
        QPointer<QWidget> guard(w);
        QKeyEvent esc(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
        QApplication::sendEvent(w, &esc);
        QKeyEvent escUp(QEvent::KeyRelease, Qt::Key_Escape, Qt::NoModifier);
        QApplication::sendEvent(w, &escUp);
        QApplication::processEvents();
        if (guard && guard->isVisible()) {
            if (!qobject_cast<QMessageBox*>(guard.data()))
                problem(QStringLiteral("Escape schliesst nicht"));
            if (auto* d = qobject_cast<QDialog*>(guard.data()))
                d->reject();
            else
                guard->close();
        }
    }

    // Neue Fenster prüfen und schliessen (läuft im Takt, auch während ein Dialog wartet)
    void sweep()
    {
        if (QWidget* modal = QApplication::activeModalWidget(); modal && !m_handled.contains(modal)) {
            inspect(modal);
            return;
        }
        for (QWidget* top : QApplication::topLevelWidgets())
            if (top != m_window.get() && top->isVisible() && !m_handled.contains(top) && top->isWindow()
                && (qobject_cast<QDialog*>(top) || top->windowFlags() & Qt::Window) && !qobject_cast<QMenu*>(top)
                && !top->inherits("QTipLabel") && !top->inherits("QComboBoxPrivateContainer"))
                inspect(top);
    }

    // Prüfobjekte: Rechteck, Ellipse, Grafiktext, Bild, Tabelle
    void prepareDocument()
    {
        Editor& ed = editor();
        auto add = [&](std::unique_ptr<DrawObject> o, const QPointF& at, const Color& fill) {
            o->setTransform(QTransform::fromTranslate(at.x(), at.y()));
            Style s;
            s.fill = Fill::solid(fill);
            s.stroke = Color(0, 0, 0);
            s.strokeWidth = 0.3;
            o->setStyle(s);
            return ed.addObject(std::move(o), QStringLiteral("Prüfobjekt"));
        };
        m_rect = add(std::make_unique<RectangleObject>(QSizeF(60, 40)), QPointF(20, 20), Color(220, 40, 40));
        m_ellipse = add(std::make_unique<EllipseObject>(QSizeF(40, 40)), QPointF(100, 20), Color(40, 80, 220));
        auto text = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        text->setPlainText(QStringLiteral("Liederbüchlein"), CharFormat(QStringLiteral("Arial"), 24));
        m_text = add(std::move(text), QPointF(20, 100), Color(0, 0, 0));
        QImage photo(240, 160, QImage::Format_RGB32);
        for (int y = 0; y < photo.height(); ++y)
            for (int x = 0; x < photo.width(); ++x)
                photo.setPixel(x, y, qRgb(x, y + 60, 255 - x));
        {
            // klare Kanten und Flächen, damit jeder Effekt etwas zu tun hat (Konturen, Farbmaske, Schärfe)
            QPainter p(&photo);
            p.setPen(QPen(Qt::black, 3));
            p.setBrush(Qt::white);
            p.drawEllipse(QRect(20, 20, 80, 80));
            p.setBrush(QColor(200, 30, 30));
            p.drawRect(QRect(130, 40, 70, 90));
            p.setPen(QPen(Qt::darkGreen, 6));
            p.drawLine(10, 140, 230, 110);
        }
        m_image = ed.importImage(photo, QPointF(70, 180));
        m_table = add(std::make_unique<TableObject>(QSizeF(60, 30), 3, 3), QPointF(20, 240), Color(255, 255, 255));
        QVERIFY(m_rect && m_ellipse && m_text && m_image && m_table);
        ed.document().setClean();
    }

    // Auswahl, mit der ein Befehl verfügbar ist (die erste passende)
    bool enableFor(QAction* action, const QString& path)
    {
        // Bildeffekte zuerst am Foto (am Rechteck wirkten sie als Effektstapel auf eine einfarbige Fläche)
        const bool imageFirst = path.startsWith(QStringLiteral("Bitmaps/")) || path.startsWith(QStringLiteral("Effekte/Anpassen/"))
                                || path.startsWith(QStringLiteral("Effekte/Korrektur/"));
        QList<QList<NodeId>> variants{{m_rect}, {m_rect, m_ellipse}, {m_image}, {m_text}, {m_table}, {}};
        if (imageFirst)
            variants.prepend({m_image});
        for (const QList<NodeId>& sel : variants) {
            editor().setSelection(sel);
            QApplication::processEvents();
            // wie ein Mensch: das Menü aufklappen (manche Befehle werden erst dann freigeschaltet)
            if (action)
                for (QObject* o : action->associatedObjects())
                    if (auto* menu = qobject_cast<QMenu*>(o)) {
                        for (QMenu* m = menu; m; m = qobject_cast<QMenu*>(m->parent()))
                            emit m->aboutToShow();
                    }
            if (action && action->isEnabled())
                return true;
        }
        return false;
    }

    Editor& editor() { return m_window->canvas()->editor(); }

    QList<MenuAction> allActions()
    {
        QList<MenuAction> out;
        for (QAction* top : m_window->menuBar()->actions())
            if (top->menu()) {
                emit top->menu()->aboutToShow();
                collect(top->menu(), clean(top->text()), out);
            }
        return out;
    }

private slots:
    void initTestCase()
    {
        QCoreApplication::setOrganizationName(QStringLiteral("VektoreditorReleaseTest"));
        QSettings().clear();
        QApplication::setStyle(new TangentaStyle);
        // wie das Programm: Deutsch samt Qt-eigenen Texten (Abbrechen, Ja/Nein)
        setLanguageSetting(QStringLiteral("de"));
        installTranslations();
        for (const char* scheme : {"http", "https", "mailto", "file"})
            QDesktopServices::setUrlHandler(QString::fromLatin1(scheme), &m_urls, "open");
        m_window = std::make_unique<MainWindow>();
        m_window->resize(1366, 768);
        m_window->show();
        QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    }

    void cleanupTestCase()
    {
        m_window.reset();
        QSettings().clear();
    }

    // Jeder Menübefehl: auslösen, entstandene Fenster prüfen und schliessen, Dokument zurücksetzen
    void everyMenuCommand()
    {
        prepareDocument();
        QTimer pump;
        pump.setInterval(40);
        connect(&pump, &QTimer::timeout, this, [this] { sweep(); });
        int triggered = 0, skipped = 0;
        const QStringList only = qEnvironmentVariable("VEK_ONLY").split(QLatin1Char(';'), Qt::SkipEmptyParts);
        for (const MenuAction& m : allActions()) {
            if (excluded(m.path) || !m.action) {
                ++skipped;
                continue;
            }
            if (!only.isEmpty() && std::none_of(only.begin(), only.end(), [&](const QString& o) { return m.path.startsWith(o); }))
                continue;
            QPointer<QAction> action = m.action;
            if (!enableFor(action, m.path) && action) {
                ++skipped;
                progress(QStringLiteral("NICHT VERFÜGBAR: ") + m.path);
                continue;
            }
            // Aufklappen baut manche Menüs neu (Skripte, Fenster): den Befehl über seinen Pfad neu suchen
            if (!action) {
                for (const MenuAction& again : allActions())
                    if (again.path == m.path)
                        action = again.action;
                if (!action || !action->isEnabled()) {
                    ++skipped;
                    continue;
                }
            }
            m_current = m.path;
            progress(m.path);
            // Schalter (Ansicht, Ausrichten …) merken, damit danach alles wieder so steht
            QList<std::pair<QPointer<QAction>, bool>> toggles;
            for (const MenuAction& other : allActions())
                if (other.action && other.action->isCheckable())
                    toggles << std::pair<QPointer<QAction>, bool>(other.action, other.action->isChecked());
            const int mark = editor().document().undoCount();
            const int docs = editor().documentCount();
            pump.start();
            action->trigger();
            QApplication::processEvents();
            sweep();
            pump.stop();
            ++triggered;
            progress(QStringLiteral("    Fenster: %1").arg(m_dialogsSeen.count(m.path)));
            // Dokument zurück auf den Ausgangsstand (Rückgängig im Menü: wiederherstellen)
            if (!restore(mark))
                problem(QStringLiteral("lässt sich nicht vollständig rückgängig machen"));
            if (editor().documentCount() != docs)
                problem(QStringLiteral("hat ein weiteres Dokument geöffnet"));
            // Prüfobjekte noch da? Sonst hat der Befehl etwas zerstört, das Rückgängig nicht zurückbringt
            QStringList lost;
            const QStringList names{QStringLiteral("Rechteck"), QStringLiteral("Ellipse"), QStringLiteral("Text"), QStringLiteral("Bild"),
                                    QStringLiteral("Tabelle")};
            const QList<NodeId> ids{m_rect, m_ellipse, m_text, m_image, m_table};
            for (int k = 0; k < ids.size(); ++k)
                if (!editor().document().findAs<DrawObject>(ids[k]))
                    lost << names[k];
            if (!lost.isEmpty()) {
                problem(QStringLiteral("nach Rückgängig fehlt: ") + lost.join(QStringLiteral(", ")));
                prepareDocument();
            }
            // Schalter zurück: zuerst die, die an waren (Gruppen wie die Ansichtsart), dann die übrigen umschalten
            pump.start();
            for (const auto& [a, was] : std::as_const(toggles))
                if (a && was && !a->isChecked())
                    a->trigger();
            for (const auto& [a, was] : std::as_const(toggles))
                if (a && !was && a->isChecked() && !a->actionGroup())
                    a->trigger();
            QApplication::processEvents();
            sweep();
            pump.stop();
            for (const auto& [a, was] : std::as_const(toggles))
                if (a && a->isChecked() != was)
                    problem(QStringLiteral("Schalter «%1» lässt sich nicht zurückstellen").arg(clean(a->text())));
            // Werkzeug zurück, Seite 1
            m_window->canvas()->setTool(ToolId::Pick);
            if (editor().document().pageCount() > 0)
                editor().setCurrentPageIndex(0);
        }
        qInfo("%d Befehle ausgelöst, %d übersprungen, %lld Dialoge geprüft, %lld Links abgefangen", triggered, skipped,
              qlonglong(m_dialogsSeen.size()), qlonglong(m_urls.urls.size()));
        if (only.isEmpty())
            QVERIFY(triggered > 150);
        // Abdeckung: jeder Menüpunkt mit «…» unter Effekte/Anpassen, Effekte/Korrektur und Bitmaps muss mit einem
        // Bild in der Auswahl verfügbar sein und ein Fenster öffnen; sonst prüft diese Reihe dort gar nichts
        if (only.isEmpty())
            for (const MenuAction& m : allActions()) {
                const bool group = m.path.startsWith(QStringLiteral("Effekte/Anpassen/")) || m.path.startsWith(QStringLiteral("Effekte/Korrektur/"))
                                   || m.path.startsWith(QStringLiteral("Bitmaps/"));
                if (group && m.path.endsWith(QStringLiteral("…")) && !excluded(m.path) && !m_dialogsSeen.contains(m.path))
                    m_problems << m.path + QStringLiteral(": öffnet keinen Dialog (oder war nicht verfügbar)");
            }
        QVERIFY2(m_problems.isEmpty(), qPrintable(QStringLiteral("\n") + m_problems.join(QLatin1Char('\n'))));
    }

    // Jedes Werkzeug: Klickpunkt des Zeigers sichtbar, Ziehen auf der Seite und über einem Objekt, Escape, Rückgängig
    void everyTool()
    {
        if (!m_rect)
            prepareDocument();
        Canvas* canvas = m_window->canvas();
        QTimer pump;
        pump.setInterval(40);
        connect(&pump, &QTimer::timeout, this, [this] { sweep(); });
        m_problems.clear();
        for (int i = 0; i < int(ToolId::Count); ++i) {
            const ToolId id = ToolId(i);
            m_current = QStringLiteral("Werkzeug %1").arg(i);
            editor().setSelection({m_rect});
            canvas->setTool(id);
            QApplication::processEvents();
            const QCursor c = canvas->cursor();
            // Bildzeiger: Pfeil mit Spitze am Klickpunkt (0, 0), oder ein Symbol mit echter Spitze bzw. Mitte
            // (Pipette, Farbeimer, Lupe). Ein Symbol ohne Spitze (Verlaufsquadrat) lässt den Benutzer daneben zielen.
            static const QList<ToolId> tipIcons{ToolId::ColorPipette, ToolId::AttributePipette, ToolId::Zoom};
            if (c.shape() == Qt::BitmapCursor && c.hotSpot() != QPoint(0, 0) && !tipIcons.contains(id))
                problem(QStringLiteral("Bildzeiger ohne Pfeilspitze (Klickpunkt %1, %2)").arg(c.hotSpot().x()).arg(c.hotSpot().y()));
            if (c.shape() == Qt::BitmapCursor) {
                const QImage img = c.pixmap().toImage();
                const qreal dpr = c.pixmap().devicePixelRatio();
                const QPoint hot = (QPointF(c.hotSpot()) * dpr).toPoint();
                bool visible = false;
                for (int dy = -2; dy <= 2; ++dy)
                    for (int dx = -2; dx <= 2; ++dx) {
                        const QPoint q = hot + QPoint(dx, dy);
                        if (img.rect().contains(q) && qAlpha(img.pixel(q)) > 40)
                            visible = true;
                    }
                if (!visible)
                    problem(QStringLiteral("Klickpunkt des Zeigers liegt auf keinem sichtbaren Teil (%1, %2)").arg(c.hotSpot().x()).arg(c.hotSpot().y()));
            }
            const int mark = editor().document().undoCount();
            pump.start();
            auto drag = [&](const QPointF& a, const QPointF& b) {
                const QPoint from = canvas->toScreen(a).toPoint(), to = canvas->toScreen(b).toPoint();
                QTest::mousePress(canvas, Qt::LeftButton, {}, from, 1000);
                for (int k = 1; k <= 4; ++k)
                    QTest::mouseMove(canvas, from + (to - from) * k / 4);
                QTest::mouseRelease(canvas, Qt::LeftButton, {}, to, 10);
                QApplication::processEvents();
            };
            drag(QPointF(140, 120), QPointF(170, 150)); // freie Stelle
            drag(QPointF(50, 40), QPointF(60, 48));     // über dem Rechteck
            QTest::keyClick(canvas, Qt::Key_Escape);
            QApplication::processEvents();
            pump.stop();
            if (!restore(mark))
                problem(QStringLiteral("lässt sich nicht rückgängig machen"));
            // nach Rückgängig sind die Prüfobjekte wieder da, mit derselben Kennung (Klone, Verknüpfungen hängen daran)
            QStringList lost;
            const QStringList names{QStringLiteral("Rechteck"), QStringLiteral("Ellipse"), QStringLiteral("Text"), QStringLiteral("Bild"),
                                    QStringLiteral("Tabelle")};
            const QList<NodeId> ids{m_rect, m_ellipse, m_text, m_image, m_table};
            for (int k = 0; k < ids.size(); ++k)
                if (!editor().document().findAs<DrawObject>(ids[k]))
                    lost << names[k];
            if (!lost.isEmpty()) {
                problem(QStringLiteral("nach Rückgängig fehlt (Kennung): ") + lost.join(QStringLiteral(", ")));
                restore(0);
                prepareDocument();
            }
        }
        canvas->setTool(ToolId::Pick);
        QVERIFY2(m_problems.isEmpty(), qPrintable(QStringLiteral("\n") + m_problems.join(QLatin1Char('\n'))));
    }

    // Werkzeuge mit Griffen (Anfang, Ende, Regler dazwischen): wie ein Mensch an jedem sichtbaren Griff ziehen.
    // Es muss genau dieser Griff der Maus folgen; die Enden, die nicht gezogen wurden, bleiben stehen.
    void handlesFollowTheMouse_data()
    {
        QTest::addColumn<int>("tool");
        QTest::addColumn<int>("ends");        // sichtbare Endgriffe (Quadrate)
        QTest::addColumn<bool>("slider");     // Regler auf der Linie
        QTest::addColumn<bool>("anchored");   // Anfang rastet an festen Punkten ein (darf stehen bleiben)
        QTest::newRow("Transparenz") << int(ToolId::Transparency) << 2 << true << false;
        QTest::newRow("Unschaerfe") << int(ToolId::Blur) << 2 << true << false;
        QTest::newRow("Interaktive Fuellung") << int(ToolId::InteractiveFill) << 2 << true << false;
        QTest::newRow("Schatten") << int(ToolId::DropShadow) << 2 << true << true; // flach: Ansatz Objektmitte
        QTest::newRow("Blockschatten") << int(ToolId::BlockShadow) << 1 << false << false; // Anfang = Ankerpunkt
        // Kontur hat nach dem Anlegen keine Griffe (Lücke, siehe docs/release-tests.md); Extrudieren zeigt den
        // Fluchtpunkt als X, das diese Erkennung (Quadrate) nicht findet
    }

    void handlesFollowTheMouse()
    {
        QFETCH(int, tool);
        QFETCH(int, ends);
        QFETCH(bool, slider);
        QFETCH(bool, anchored);
        const ToolId id = ToolId(tool);
        if (!m_rect)
            prepareDocument();
        m_problems.clear();
        m_current = QString::fromUtf8(QTest::currentDataTag());
        Canvas* canvas = m_window->canvas();
        canvas->fitPage();
        const QPointF objectCenter = canvas->toScreen(QPointF(50, 40));
        const QPointF pressAt = canvas->toScreen(QPointF(35, 40));
        struct State {
            QList<Blob> ends;
            std::optional<QPointF> slider;
        };
        auto grab = [&] {
            canvas->repaint();
            QApplication::processEvents();
            return canvas->grab().toImage().convertToFormat(QImage::Format_RGB32);
        };
        auto state = [&] {
            editor().setSelection({m_rect});
            canvas->setTool(id);
            const QImage on = grab();
            // gleiches Bild, nur ohne Griffe des Werkzeugs
            canvas->setToolOverlayVisible(false);
            const QImage off = grab();
            canvas->setToolOverlayVisible(true);
            QApplication::processEvents();
            if (const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR"); !dir.isEmpty()) {
                static int shot = 0;
                on.save(QDir(dir).filePath(QStringLiteral("griffe-%1-%2-mit.png").arg(m_current).arg(++shot)));
            }
            State s;
            s.ends = handleBlobs(on, off);
            if (qEnvironmentVariableIsSet("VEK_DEBUG_HANDLES")) {
                const auto* r = editor().document().findAs<DrawObject>(m_rect);
                qInfo("Werkzeug %d, Auswahl %lld, Rechteck %s, Dokumente %d, Seite %d, gesperrt %d, Verlauf %d", int(canvas->toolId()),
                      qlonglong(editor().selection().size()), r ? "da" : "fehlt", editor().documentCount(), editor().currentPageIndex(),
                      int(editor().isLocked(m_rect)), r ? int(r->transparency().isGradient()) : -1);
            }
            // Anfang zuerst: der Griff näher an der Stelle, an der das Ziehen begann
            if (s.ends.size() == 2 && QLineF(s.ends[1].center(), pressAt).length() < QLineF(s.ends[0].center(), pressAt).length())
                std::swap(s.ends[0], s.ends[1]);
            if (slider && !s.ends.isEmpty())
                s.slider = sliderOn(on, off, s.ends.size() == 2 ? s.ends[0].center() : objectCenter, s.ends.last().center());
            return s;
        };
        auto dragScreen = [&](const QPointF& from, const QPointF& to) {
            const QPoint a = from.toPoint(), b = to.toPoint();
            QTest::mousePress(canvas, Qt::LeftButton, {}, a, 1000);
            for (int k = 1; k <= 6; ++k)
                QTest::mouseMove(canvas, a + (b - a) * k / 6);
            QTest::mouseRelease(canvas, Qt::LeftButton, {}, b, 10);
            QApplication::processEvents();
        };
        auto at = [](const QPointF& p) { return QStringLiteral("%1, %2").arg(p.x(), 0, 'f', 0).arg(p.y(), 0, 'f', 0); };
        const int startMark = editor().document().undoCount();
        // Effekt anlegen: wie der Benutzer quer über das Rechteck ziehen
        editor().setSelection({m_rect});
        canvas->setTool(id);
        // Schatten wie ein Mensch nach aussen ziehen (das Ende liegt seit 26.11. genau unter der Maus; innerhalb des
        // Rechtecks verschmölze der Endgriff mit der Schattenkante)
        dragScreen(pressAt, canvas->toScreen(id == ToolId::DropShadow ? QPointF(92, 50) : QPointF(70, 45)));
        const State before = state();
        if (before.ends.size() != ends) {
            problem(QStringLiteral("nach dem Anlegen %1 Endgriffe sichtbar statt %2").arg(before.ends.size()).arg(ends));
        } else if (slider && !before.slider) {
            problem(QStringLiteral("kein Regler auf der Linie sichtbar"));
        } else {
            const QPointF a = ends == 2 ? before.ends[0].center() : objectCenter;
            const QPointF b = before.ends.last().center();
            QPointF dir = b - a;
            dir /= std::max(1.0, std::hypot(dir.x(), dir.y()));
            const QPointF step = dir * 16.0;
            struct Grip {
                QString name;
                QPointF at, move;
            };
            QList<Grip> grips;
            if (ends == 2)
                grips << Grip{QStringLiteral("Anfang"), a, -step};
            grips << Grip{QStringLiteral("Ende"), b, step};
            if (slider) {
                // höchstens ein Drittel des Wegs zum Ende: berührt der Regler den Endgriff, sieht die Erkennung beide als
                // einen Fleck (kleine Zeichenfläche, wenn viele Andockfenster offen sind)
                const double room = QLineF(*before.slider, b).length() / 3.0;
                grips << Grip{QStringLiteral("Regler"), *before.slider, dir * std::min(16.0, room)};
            }
            for (const Grip& g : std::as_const(grips)) {
                const int mark = editor().document().undoCount();
                dragScreen(g.at, g.at + g.move);
                const State after = state();
                auto endNear = [&](const QPointF& p, double tol) {
                    for (const Blob& bl : after.ends)
                        if (QLineF(bl.center(), p).length() <= tol)
                            return true;
                    return false;
                };
                const QPointF target = g.at + g.move;
                bool follows = false;
                if (g.name == QLatin1String("Regler"))
                    follows = after.slider && QLineF(*after.slider, target).length() <= 4.0;
                else
                    follows = endNear(target, 5.0) || (anchored && g.name == QLatin1String("Anfang") && endNear(g.at, 3.0));
                if (!follows)
                    problem(QStringLiteral("%1 (bei %2) folgt der Maus nicht (Ziel %3)").arg(g.name, at(g.at), at(target)));
                // die nicht gezogenen Enden bleiben stehen
                if (g.name != QLatin1String("Ende") && !endNear(b, 3.0))
                    problem(QStringLiteral("Ziehen am %1 bewegt das Ende").arg(g.name));
                if (ends == 2 && g.name != QLatin1String("Anfang") && !endNear(a, 3.0))
                    problem(QStringLiteral("Ziehen am %1 bewegt den Anfang").arg(g.name));
                restore(mark);
            }
        }
        restore(startMark);
        canvas->setTool(ToolId::Pick);
        QVERIFY2(m_problems.isEmpty(), qPrintable(QStringLiteral("\n") + m_problems.join(QLatin1Char('\n'))));
    }

    // Während ein Griff gezogen wird (Maustaste noch unten), bleibt das Objekt sichtbar und am Platz: die schnelle
    // Vorschau muss dieselbe Fläche bedecken wie das Ergebnis nach dem Loslassen (Fehler aus der Praxis: das Bild
    // schrumpfte beim Ziehen auf ein Viertel in die obere linke Ecke)
    void objectStaysWhileDragging_data()
    {
        QTest::addColumn<int>("tool");
        QTest::addColumn<int>("object"); // 0 Rechteck, 1 kleines Bild, 2 Foto in voller Grösse (4000 x 2700)
        for (const auto& [name, id] : {std::pair<const char*, ToolId>{"Transparenz", ToolId::Transparency},
                                       {"Unschaerfe", ToolId::Blur},
                                       {"Interaktive Fuellung", ToolId::InteractiveFill},
                                       {"Schatten", ToolId::DropShadow}}) {
            QTest::newRow(qPrintable(QStringLiteral("%1 Rechteck").arg(QLatin1String(name)))) << int(id) << 0;
            QTest::newRow(qPrintable(QStringLiteral("%1 Bild").arg(QLatin1String(name)))) << int(id) << 1;
            QTest::newRow(qPrintable(QStringLiteral("%1 Foto").arg(QLatin1String(name)))) << int(id) << 2;
        }
    }

    void objectStaysWhileDragging()
    {
        QFETCH(int, tool);
        QFETCH(int, object);
        const ToolId id = ToolId(tool);
        if (!m_rect)
            prepareDocument();
        m_problems.clear();
        m_current = QString::fromUtf8(QTest::currentDataTag());
        Canvas* canvas = m_window->canvas();
        const int docMark = editor().document().undoCount();
        NodeId photoId = 0;
        if (object == 2) {
            // wie ein Foto aus der Kamera: viele Bildpunkte, feine Struktur
            QImage photo(4000, 2700, QImage::Format_RGB32);
            for (int y = 0; y < photo.height(); ++y) {
                auto* line = reinterpret_cast<QRgb*>(photo.scanLine(y));
                for (int x = 0; x < photo.width(); ++x)
                    line[x] = qRgb((x * 7 + y) & 255, (y * 3) & 255, ((x ^ y) * 5) & 255);
            }
            photoId = editor().importImage(photo, QPointF(30, 150));
            QVERIFY(photoId);
            if (auto* o = editor().document().findAs<DrawObject>(photoId); o && o->boundingRect().width() > 120) {
                const double k = 120.0 / o->boundingRect().width();
                editor().setSelection({photoId});
                editor().scaleSelection(k, k);
            }
        }
        const NodeId target = object == 2 ? photoId : object == 1 ? m_image : m_rect;
        const auto* obj = editor().document().findAs<DrawObject>(target);
        QVERIFY(obj);
        const QRectF box = obj->boundingRect();
        canvas->setTool(ToolId::Pick);
        canvas->fitPage();
        // ganz ins Bild holen und gross genug zeigen
        canvas->zoomToRect(box.adjusted(-box.width() * 0.6, -box.height() * 0.6, box.width() * 0.6, box.height() * 0.6));
        QApplication::processEvents();
        auto grab = [&] {
            canvas->repaint();
            QApplication::processEvents();
            return canvas->grab().toImage().convertToFormat(QImage::Format_RGB32);
        };
        // Fläche, in der sich das Bild vom Grund (Objekt ausgeblendet) unterscheidet
        auto painted = [](const QImage& a, const QImage& b) {
            QRect r;
            const int w = std::min(a.width(), b.width()), h = std::min(a.height(), b.height());
            for (int y = 0; y < h; ++y) {
                const auto* pa = reinterpret_cast<const QRgb*>(a.constScanLine(y));
                const auto* pb = reinterpret_cast<const QRgb*>(b.constScanLine(y));
                for (int x = 0; x < w; ++x)
                    if (std::abs(qRed(pa[x]) - qRed(pb[x])) + std::abs(qGreen(pa[x]) - qGreen(pb[x])) + std::abs(qBlue(pa[x]) - qBlue(pb[x])) > 30)
                        r |= QRect(x, y, 1, 1);
            }
            return r;
        };
        const int startMark = editor().document().undoCount();
        editor().setSelection({target});
        canvas->setTool(id);
        const QPointF a = canvas->toScreen(box.center() - QPointF(box.width() * 0.3, 0));
        const QPointF b = canvas->toScreen(box.center() + QPointF(box.width() * 0.25, box.height() * 0.1));
        QTest::mousePress(canvas, Qt::LeftButton, {}, a.toPoint(), 1000);
        for (int k = 1; k <= 6; ++k)
            QTest::mouseMove(canvas, (a + (b - a) * k / 6.0).toPoint());
        QTest::mouseRelease(canvas, Qt::LeftButton, {}, b.toPoint(), 10);
        QApplication::processEvents();
        // Endgriff suchen: der Griff am weitesten weg vom Anfang des Ziehens
        const QImage on = grab();
        canvas->setToolOverlayVisible(false);
        const QImage off = grab();
        canvas->setHiddenObject(target);
        const QImage ground = grab();
        canvas->setHiddenObject(0);
        canvas->setToolOverlayVisible(true);
        const QList<Blob> blobs = handleBlobs(on, off);
        if (blobs.isEmpty()) {
            problem(QStringLiteral("nach dem Anlegen kein Griff sichtbar"));
        } else {
            Blob end = blobs.first();
            for (const Blob& bl : blobs)
                if (QLineF(bl.center(), a).length() > QLineF(end.center(), a).length())
                    end = bl;
            const QPointF from = end.center();
            const QPointF to = from + QPointF(14, 10);
            QTest::mousePress(canvas, Qt::LeftButton, {}, from.toPoint(), 1000);
            // jede Mausbewegung samt Neuzeichnen messen: der Griff soll ohne spürbare Verzögerung folgen
            qint64 slowest = 0;
            for (int k = 1; k <= 6; ++k) {
                QElapsedTimer t;
                t.start();
                QTest::mouseMove(canvas, (from + (to - from) * k / 6.0).toPoint());
                canvas->grab(); // wirklich neu zeichnen (repaint wirkt offscreen nicht immer)
                slowest = std::max(slowest, t.elapsed());
            }
            QApplication::processEvents();
            if (slowest > 120 && !qEnvironmentVariableIsSet("VEK_NO_TIMING")) // Paketbau auf ausgelasteten Maschinen: keine Zeitgrenzen
                problem(QStringLiteral("Griff ziehen zu träge: %1 ms je Mausbewegung").arg(slowest));
            if (qEnvironmentVariableIsSet("VEK_DEBUG_HANDLES"))
                qInfo("%s: langsamste Mausbewegung %lld ms", qPrintable(m_current), slowest);
            canvas->setToolOverlayVisible(false);
            const QImage during = grab();
            canvas->setToolOverlayVisible(true);
            QTest::mouseRelease(canvas, Qt::LeftButton, {}, to.toPoint(), 10);
            QApplication::processEvents();
            canvas->setToolOverlayVisible(false);
            const QImage after = grab();
            canvas->setToolOverlayVisible(true);
            if (const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR"); !dir.isEmpty()) {
                during.save(QDir(dir).filePath(QStringLiteral("ziehen-%1-waehrend.png").arg(m_current)));
                after.save(QDir(dir).filePath(QStringLiteral("ziehen-%1-danach.png").arg(m_current)));
            }
            const QRect rd = painted(during, ground), ra = painted(after, ground), r0 = painted(off, ground);
            const int tol = std::max(8, int(0.08 * std::max(ra.width(), ra.height())));
            auto rect = [](const QRect& r) { return QStringLiteral("%1,%2 %3x%4").arg(r.x()).arg(r.y()).arg(r.width()).arg(r.height()); };
            if (ra.isEmpty() || r0.isEmpty())
                problem(QStringLiteral("Objekt nach dem Loslassen nicht sichtbar"));
            else if (rd.isEmpty())
                problem(QStringLiteral("Objekt verschwindet beim Ziehen des Griffs"));
            else if (std::abs(rd.left() - ra.left()) > tol || std::abs(rd.top() - ra.top()) > tol || std::abs(rd.right() - ra.right()) > tol
                     || std::abs(rd.bottom() - ra.bottom()) > tol)
                problem(QStringLiteral("Objekt beim Ziehen an anderer Stelle oder Grösse: %1 statt %2").arg(rect(rd), rect(ra)));
        }
        restore(startMark);
        restore(docMark);
        canvas->setTool(ToolId::Pick);
        QVERIFY2(m_problems.isEmpty(), qPrintable(QStringLiteral("\n") + m_problems.join(QLatin1Char('\n'))));
    }

    // Datei > Zuletzt geöffnete: eine gespeicherte Zeichnung erscheint oben in der Liste und öffnet sich über das Menü
    void recentFilesMenu()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("Liederbüchlein.vek"));
        {
            Document doc;
            QString error;
            QVERIFY2(io::save(doc, path, &error), qPrintable(error));
        }
        QVERIFY(m_window->openFile(path));
        QCOMPARE(QFileInfo(editor().filePath()), QFileInfo(path));
        const int before = editor().documentCount();
        QCOMPARE(QFileInfo(MainWindow::recentFiles().value(0)), QFileInfo(path));
        QMenu* recent = m_window->findChild<QMenu*>(QStringLiteral("menu-recent"));
        QVERIFY2(recent, "Datei > Zuletzt geöffnete fehlt");
        // steht direkt unter «Öffnen»
        QMenu* file = qobject_cast<QMenu*>(recent->parent());
        QVERIFY(file);
        const QList<QAction*> items = file->actions();
        const qsizetype at = items.indexOf(recent->menuAction());
        QVERIFY(at > 0);
        QVERIFY2(clean(items[at - 1]->text()).startsWith(QStringLiteral("Öffnen")), qPrintable(items[at - 1]->text()));
        emit recent->aboutToShow();
        QAction* first = nullptr;
        for (QAction* a : recent->actions())
            if (!a->isSeparator()) {
                first = a;
                break;
            }
        QVERIFY(first && first->isEnabled());
        QVERIFY2(first->text().contains(QStringLiteral("Liederbüchlein.vek")), qPrintable(first->text()));
        QCOMPARE(QDir::fromNativeSeparators(first->toolTip()), path);
        // schon offen: holt das Fenster nach vorn, kein zweites Dokument
        first->trigger();
        QCOMPARE(editor().documentCount(), before);
        QCOMPARE(QFileInfo(editor().filePath()), QFileInfo(path));
        // Datei weg: Eintrag grau
        QFile::remove(path);
        emit recent->aboutToShow();
        for (QAction* a : recent->actions())
            if (a->toolTip() == QDir::toNativeSeparators(path))
                QVERIFY(!a->isEnabled());
    }

    // Andockfenster und Eigenschaftsleiste (je Werkzeug, mit Auswahl) bei 1366 x 768: kein Knopftext abgeschnitten
    void everyDockerAndPropertyBar()
    {
        if (!m_rect)
            prepareDocument();
        m_problems.clear();
        int checked = 0, docks = 0;
        auto clipped = [this, &checked](QWidget* area) {
            for (QAbstractButton* b : area->findChildren<QAbstractButton*>()) {
                if (!b->isVisible() || b->text().isEmpty() || b->inherits("QToolBarExtension"))
                    continue;
                ++checked;
                if (b->width() + 2 < b->sizeHint().width())
                    problem(QStringLiteral("Text abgeschnitten: «%1» (%2 statt %3 px)").arg(clean(b->text())).arg(b->width()).arg(b->sizeHint().width()));
            }
        };
        for (QDockWidget* dock : m_window->findChildren<QDockWidget*>()) {
            m_current = QStringLiteral("Andockfenster %1").arg(clean(dock->windowTitle()));
            editor().setSelection({m_rect});
            dock->show();
            dock->raise();
            QTest::qWait(50);
            ++docks;
            clipped(dock);
        }
        Canvas* canvas = m_window->canvas();
        // Auswahl wechseln (eins, zwei, Text, Bild, keins) darf die Zeichenfläche nicht verschieben: die
        // Eigenschaftsleiste bleibt gleich hoch, auch wenn sie seitlich überläuft
        canvas->setTool(ToolId::Pick);
        // auf kleinem und grossem Bildschirm (dort passt ein Objekt, zwei nicht)
        for (const QSize size : {QSize(1366, 768), QSize(1920, 1080)}) {
            m_window->resize(size);
            editor().setSelection({m_rect});
            QTest::qWait(60);
            const QPoint canvasAt = canvas->mapTo(m_window.get(), QPoint());
            for (const QList<NodeId>& sel : QList<QList<NodeId>>{{m_rect}, {m_rect, m_ellipse}, {m_text}, {m_image}, {m_table}, {}}) {
                editor().setSelection(sel);
                QTest::qWait(30);
                if (const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR"); !dir.isEmpty() && sel.size() == 2)
                    for (QToolBar* bar : m_window->findChildren<QToolBar*>())
                        if (bar->isVisible() && bar->findChild<QCheckBox*>(QStringLiteral("shapingMarginOn")))
                            bar->grab().save(dir + QStringLiteral("/eigenschaftsleiste-zwei-objekte-%1.png").arg(size.width()));
                if (canvas->mapTo(m_window.get(), QPoint()) != canvasAt) {
                    m_current = QStringLiteral("Eigenschaftsleiste %1 px").arg(size.width());
                    problem(QStringLiteral("Zeichenfläche springt beim Wechsel der Auswahl (%1 Objekte)").arg(sel.size()));
                    break;
                }
            }
        }
        m_window->resize(1366, 768);
        QTest::qWait(60);
        for (int i = 0; i < int(ToolId::Count); ++i) {
            m_current = QStringLiteral("Eigenschaftsleiste Werkzeug %1").arg(i);
            editor().setSelection({m_rect});
            canvas->setTool(ToolId(i));
            QTest::qWait(30);
            for (QToolBar* bar : m_window->findChildren<QToolBar*>())
                if (bar->isVisible())
                    clipped(bar);
        }
        canvas->setTool(ToolId::Pick);
        qInfo("%d Andockfenster, %d Knöpfe mit Text geprüft", docks, checked);
        // sonst hat die Prüfung gar nichts gesehen
        QVERIFY(docks >= 15);
        QVERIFY(checked >= 100);
        QVERIFY2(m_problems.isEmpty(), qPrintable(QStringLiteral("\n") + m_problems.join(QLatin1Char('\n'))));
    }

    void listActions()
    {
        if (!qEnvironmentVariableIsSet("VEK_LIST_ACTIONS"))
            QSKIP("nur mit VEK_LIST_ACTIONS");
        for (const MenuAction& m : allActions())
            qInfo("%s | %s | %s", qPrintable(m.path), qPrintable(m.action->objectName()),
                  m.action->isCheckable() ? "umschaltbar" : "");
    }

    // --- Dunkles Farbschema ---------------------------------------------------------------------------------------------

private:
    // Vorschauen der Zeichnung (Seite, Bild, Text wie auf dem Papier) behalten ihre echten Farben
    static bool isDocumentPreview(QWidget* x)
    {
        for (; x; x = x->parentWidget()) {
            if (x->property("documentPreview").toBool() || qobject_cast<Canvas*>(x)
                || x->objectName().contains(QLatin1String("preview"), Qt::CaseInsensitive))
                return true;
            if (auto* l = qobject_cast<QLabel*>(x); l && !l->pixmap().isNull())
                return true;
            if (auto* view = qobject_cast<QAbstractItemView*>(x); view && view->iconSize().height() >= 40)
                return true; // Seiten- und Vorlagenvorschauen als Kacheln
        }
        return false;
    }

    // Häufigste Farbe einer Fläche im Bildschirmfoto (= Hintergrund)
    static QColor backgroundIn(const QImage& shot, const QRect& r)
    {
        QHash<QRgb, int> counts;
        for (int y = r.top(); y <= r.bottom(); y += 2)
            for (int x = r.left(); x <= r.right(); x += 2)
                ++counts[shot.pixel(x, y) | 0xff000000u];
        QRgb best = 0;
        int most = -1;
        for (auto it = counts.cbegin(); it != counts.cend(); ++it)
            if (it.value() > most) {
                most = it.value();
                best = it.key();
            }
        return QColor::fromRgb(best);
    }

    // Schrift gegen ihre Fläche mindestens 4.5:1 (aus Palette und gezeichneten Pixeln); im dunklen Schema keine grosse
    // weisse Fläche ausser Vorschauen der Zeichnung
    void checkScheme(QWidget* w)
    {
        const QImage shot = w->grab().toImage().convertToFormat(QImage::Format_RGB32);
        const qreal dpr = shot.width() / std::max(1.0, double(w->width()));
        // nur der sichtbare Teil (in Rollbereichen verdeckte Felder liegen sonst scheinbar über fremden Flächen)
        auto onShot = [&](QWidget* c) {
            const QRect visible = c->visibleRegion().boundingRect();
            if (visible.isEmpty())
                return QRect();
            const QRect r(c->mapTo(w, visible.topLeft()) * dpr, visible.size() * dpr);
            return r & shot.rect();
        };
        for (QWidget* c : w->findChildren<QWidget*>()) {
            if (!c->isVisibleTo(w) || !c->isEnabled() || c->width() < 6 || c->height() < 6 || isDocumentPreview(c))
                continue;
            QString text;
            QPalette::ColorRole role = c->foregroundRole();
            bool rich = false;
            if (auto* l = qobject_cast<QLabel*>(c)) {
                text = l->text();
                rich = l->textFormat() == Qt::RichText || (l->textFormat() == Qt::AutoText && Qt::mightBeRichText(text));
            } else if (auto* b = qobject_cast<QAbstractButton*>(c)) {
                text = b->text();
                if (auto* t = qobject_cast<QToolButton*>(c); t && t->toolButtonStyle() == Qt::ToolButtonIconOnly)
                    text.clear();
            } else if (auto* e = qobject_cast<QLineEdit*>(c)) {
                text = e->text().isEmpty() ? e->placeholderText() : e->text();
                role = e->text().isEmpty() ? QPalette::PlaceholderText : QPalette::Text;
            } else if (auto* combo = qobject_cast<QComboBox*>(c)) {
                text = combo->currentText();
                role = combo->isEditable() ? QPalette::Text : QPalette::ButtonText;
            } else if (auto* g = qobject_cast<QGroupBox*>(c)) {
                text = g->title();
                role = QPalette::WindowText;
            } else if (auto* v = qobject_cast<QAbstractItemView*>(c)) {
                if (v->model() && v->model()->rowCount(v->rootIndex()) > 0)
                    text = QStringLiteral("x");
                role = QPalette::Text;
                c = v->viewport();
            }
            if (text.remove(QLatin1Char('&')).trimmed().isEmpty())
                continue;
            const QRect r = onShot(c);
            if (r.width() < 6 || r.height() < 6)
                continue;
            const QColor bg = backgroundIn(shot, qobject_cast<QGroupBox*>(c) ? r.adjusted(0, 0, 0, -(r.height() - int(20 * dpr))) & r : r);
            // Markierter Text füllt das Feld: die Fläche ist die Markierung (aktives oder inaktives Fenster), die Schrift
            // dann HighlightedText
            QPalette::ColorGroup group = QPalette::Active;
            if (role == QPalette::Text)
                for (const QPalette::ColorGroup g : {QPalette::Active, QPalette::Inactive})
                    if (bg == c->palette().color(g, QPalette::Highlight)) {
                        role = QPalette::HighlightedText;
                        group = g;
                        break;
                    }
            const QColor fg = c->palette().color(group, role);
            const double fromPalette = theme::contrast(fg, bg);
            // gezeichnete Schrift: der hellste bzw. dunkelste Pixel gegen den Hintergrund
            double ink = 1.0;
            if (qobject_cast<QLabel*>(c)) {
                static const std::array<double, 256> linear = [] {
                    std::array<double, 256> t{};
                    for (int i = 0; i < 256; ++i) {
                        const double v = i / 255.0;
                        t[std::size_t(i)] = v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
                    }
                    return t;
                }();
                auto lum = [](QRgb p) {
                    return 0.2126 * linear[std::size_t(qRed(p))] + 0.7152 * linear[std::size_t(qGreen(p))] + 0.0722 * linear[std::size_t(qBlue(p))];
                };
                double lo = 1.0, hi = 0.0;
                for (int y = r.top(); y <= r.bottom(); ++y) {
                    const auto* line = reinterpret_cast<const QRgb*>(shot.constScanLine(y));
                    for (int x = r.left(); x <= r.right(); ++x) {
                        const double l = lum(line[x]);
                        lo = std::min(lo, l);
                        hi = std::max(hi, l);
                    }
                }
                const double b = lum(bg.rgb());
                ink = std::max((std::max(hi, b) + 0.05) / (std::min(hi, b) + 0.05), (std::max(lo, b) + 0.05) / (std::min(lo, b) + 0.05));
            }
            const QString what = QStringLiteral("%1 «%2»").arg(QString::fromLatin1(c->metaObject()->className()), text.left(40));
            if ((!rich && fromPalette < 4.5) || (qobject_cast<QLabel*>(c) && ink < 4.5))
                problem(QStringLiteral("%1: zu wenig Kontrast %2: Schrift %3 auf %4 (%5:1, gezeichnet %6:1)")
                            .arg(theme::isDark() ? QStringLiteral("dunkel") : QStringLiteral("hell"))
                            .arg(what, fg.name(), bg.name())
                            .arg(fromPalette, 0, 'f', 2)
                            .arg(ink, 0, 'f', 2));
        }
        // Grosse weisse Flächen (nur im dunklen Schema): Raster aus 8-px-Zellen, zusammenhängende weisse Zellen ab etwa
        // 90 x 90 px
        if (!theme::isDark())
            return;
        const int cell = 8, cols = shot.width() / cell, rows = shot.height() / cell;
        std::vector<char> white(std::size_t(cols) * rows, 0), seen(white.size(), 0);
        for (int cy = 0; cy < rows; ++cy)
            for (int cx = 0; cx < cols; ++cx) {
                bool all = true;
                for (int y = cy * cell; y < (cy + 1) * cell && all; y += 2)
                    for (int x = cx * cell; x < (cx + 1) * cell && all; x += 2) {
                        const QRgb p = shot.pixel(x, y);
                        all = qRed(p) >= 245 && qGreen(p) >= 245 && qBlue(p) >= 245;
                    }
                white[std::size_t(cy) * cols + cx] = all;
            }
        for (int start = 0; start < int(white.size()); ++start) {
            if (!white[std::size_t(start)] || seen[std::size_t(start)])
                continue;
            std::vector<int> stack{start}, members;
            seen[std::size_t(start)] = 1;
            while (!stack.empty()) {
                const int i = stack.back();
                stack.pop_back();
                members.push_back(i);
                const int x = i % cols, y = i / cols;
                const int nb[4][2] = {{x - 1, y}, {x + 1, y}, {x, y - 1}, {x, y + 1}};
                for (const auto& n : nb)
                    if (n[0] >= 0 && n[1] >= 0 && n[0] < cols && n[1] < rows) {
                        const std::size_t j = std::size_t(n[1]) * cols + n[0];
                        if (white[j] && !seen[j]) {
                            seen[j] = 1;
                            stack.push_back(int(j));
                        }
                    }
            }
            if (members.size() < 120)
                continue;
            // Widget an der Mitte der Fläche (nächste weisse Zelle zum Schwerpunkt)
            double mx = 0, my = 0;
            for (int i : members) {
                mx += i % cols;
                my += i / cols;
            }
            mx /= double(members.size());
            my /= double(members.size());
            int best = members.front();
            double bestDist = 1e18;
            for (int i : members) {
                const double d = std::pow(i % cols - mx, 2) + std::pow(i / cols - my, 2);
                if (d < bestDist) {
                    bestDist = d;
                    best = i;
                }
            }
            const QPoint at(int(((best % cols) * cell + cell / 2) / dpr), int(((best / cols) * cell + cell / 2) / dpr));
            QWidget* hit = w->childAt(at);
            if (hit && isDocumentPreview(hit))
                continue;
            problem(QStringLiteral("dunkel: weisse Fläche (%1 Zellen) bei %2,%3 in %4 «%5»")
                        .arg(members.size())
                        .arg(at.x())
                        .arg(at.y())
                        .arg(hit ? QString::fromLatin1(hit->metaObject()->className()) : QStringLiteral("Fenster"),
                             hit ? hit->objectName() : QString()));
        }
    }

private slots:
    // Dunkles Farbschema über Optionen: Hauptfenster mit Dokument, Andockfenster, Startseite und jeder Dialog aus den
    // Menüs mit genug Kontrast und ohne grosse weisse Flächen (ausser Vorschauen der Zeichnung); zurück auf Hell stellt
    // Palette und Leisten genau wieder her. VEK_SCREENSHOT_DIR: Bildschirmfotos «dunkel-…».
    void darkSchemeEveryDialog()
    {
        if (!m_rect)
            prepareDocument();
        const QString key = QString::fromLatin1(theme::SettingKey);
        const QPalette before = QApplication::palette();
        const QString sheetBefore = m_window->styleSheet();
        const QString shots = qEnvironmentVariable("VEK_SCREENSHOT_DIR");
        const auto restore = qScopeGuard([key] { Options::instance().set(key, 1); });
        m_problems.clear();
        Options::instance().set(key, 2);
        QVERIFY(theme::isDark());
        m_window->resize(1366, 768);
        editor().setSelection({m_rect});
        QTest::qWait(150);
        m_current = QStringLiteral("Hauptfenster");
        if (!shots.isEmpty())
            m_window->grab().save(shots + QStringLiteral("/dunkel-hauptfenster.png"));
        checkScheme(m_window.get());
        // Viele Andockfenster: drei aus der Reitergruppe gelöst und untereinander, daneben die übrigen als Reiter
        {
            QList<QDockWidget*> chosen;
            for (const QString& title : {QStringLiteral("Objekt-Manager"), QStringLiteral("Objekteigenschaften"), QStringLiteral("Seiten")})
                for (QDockWidget* dock : m_window->findChildren<QDockWidget*>())
                    if (clean(dock->windowTitle()).startsWith(title) && !chosen.contains(dock)) {
                        chosen << dock;
                        break;
                    }
            for (QDockWidget* dock : std::as_const(chosen))
                m_window->removeDockWidget(dock);
            for (QDockWidget* dock : std::as_const(chosen)) {
                m_window->addDockWidget(Qt::RightDockWidgetArea, dock, Qt::Vertical);
                dock->show();
            }
            QTest::qWait(150);
            m_current = QStringLiteral("Andockfenster");
            if (!shots.isEmpty())
                m_window->grab().save(shots + QStringLiteral("/dunkel-andockfenster.png"));
            checkScheme(m_window.get());
            for (QDockWidget* dock : std::as_const(chosen))
                dock->hide();
        }
        // Startseite (ohne Dokument)
        m_window->setDocumentless(true);
        QTest::qWait(100);
        m_current = QStringLiteral("Startseite");
        if (!shots.isEmpty())
            m_window->grab().save(shots + QStringLiteral("/dunkel-startseite.png"));
        checkScheme(m_window.get());
        m_window->setDocumentless(false);
        QTest::qWait(50);
        // Jeder Dialog aus den Menüs (inspect prüft im dunklen Schema Kontrast und weisse Flächen)
        everyMenuCommand();
        if (QTest::currentTestFailed())
            return;
        // Zurück auf Hell: alles wie vorher
        Options::instance().set(key, 1);
        QVERIFY(!theme::isDark());
        QVERIFY(QApplication::palette() == before);
        QCOMPARE(m_window->styleSheet(), sheetBefore);
    }

    // Vorlagen in vier Sprachen in allen Paketen (ROKA 07.12.2026), Quelltext der Paketskripte: Windows installiert per
    // TEMPLATELANG bzw. Anzeigesprache nur ausgewählte Sprachen, Linux hat ein Paket je Sprache, Flatpak und macOS alle.
    void packagesTemplateLanguages()
    {
        const auto read = [](const char* path) {
            QFile file(QStringLiteral(VEK_SOURCE_DIR "/") + QLatin1String(path));
            return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QString();
        };
        const QStringList languages{QStringLiteral("de"), QStringLiteral("en"), QStringLiteral("fr"), QStringLiteral("it")};

        // Windows: Eigenschaft, Custom Action in beiden Abläufen vor CostFinalize, Bedingung je Sprachkomponente,
        // Weitergabe aus dem Setup, Ziel <Vorlagen>\<sprache>
        const QString win = read("tools/package-windows.ps1");
        QVERIFY(!win.isEmpty());
        QVERIFY(win.contains(QLatin1String("$tplLanguages = 'de', 'en', 'fr', 'it'")));
        QVERIFY(win.contains(QLatin1String("Join-Path $tplSource $lang")));
        QVERIFY(win.contains(QLatin1String("<Property Id=\"TEMPLATELANG\" Secure=\"yes\" />")));
        QVERIFY(win.contains(QLatin1String("TEMPLATELANG ~= `\"All`\" OR TEMPLATELANG ~>< `\"$lang`\"")));
        QVERIFY(win.contains(QLatin1String("<Component Id=`\"$cid`\" Condition=`\"$condition`\" DiskId=")));
        QVERIFY(win.contains(QLatin1String("DllEntry=\"DetectTemplateLanguage\" Execute=\"immediate\"")));
        QCOMPARE(win.count(QLatin1String("<Custom Action=\"DetectTemplateLanguage\" Before=\"CostFinalize\" Condition=\"NOT TEMPLATELANG\" />")), 2);
        const int ui = win.indexOf(QLatin1String("<InstallUISequence>"));
        QVERIFY(ui > 0 && win.indexOf(QLatin1String("DetectTemplateLanguage"), ui) < win.indexOf(QLatin1String("</InstallUISequence>"), ui));
        QVERIFY(win.contains(QLatin1String("Name=\"TemplateLanguages\" Type=\"string\" Value=\"[TEMPLATELANG]\"")));
        QVERIFY(win.contains(QLatin1String("<Variable Name=\"TemplateLang\" bal:Overridable=\"yes\" Persisted=\"yes\" />")));
        QVERIFY(win.contains(QLatin1String("<MsiProperty Name=\"TEMPLATELANG\" Value=\"[TemplateLang]\" Condition=\"TemplateLang\" />")));
        const QString action = read("packaging/windows/template-language.cpp");
        QVERIFY(action.contains(QLatin1String("GetUserDefaultUILanguage()")));
        QVERIFY(action.contains(QLatin1String("MsiSetPropertyW(install, L\"TEMPLATELANG\", language)")));
        for (const char* pair : {"LANG_GERMAN: return L\"de\"", "LANG_FRENCH: return L\"fr\"", "LANG_ITALIAN: return L\"it\"",
                                 "default: return L\"en\""})
            QVERIFY2(action.contains(QLatin1String(pair)), pair);

        // Linux: vier Sprachpakete, Übergang von tangenta-templates 0.94, Empfehlung und Probeinstallation je Sprache
        const QString info = read("packaging/linux/templates.sh");
        QVERIFY(info.contains(QLatin1String("TEMPLATE_LANGUAGES=\"de en fr it\"")));
        QVERIFY(info.contains(QLatin1String("\"$stage/usr/share/tangenta/vorlagen/$lang/{}\"")));
        const QString deb = read("packaging/linux/build-deb.sh");
        QVERIFY(deb.contains(QLatin1String("all_deb \"tangenta-templates-$lang\"")));
        QVERIFY(deb.contains(QLatin1String("\"Breaks: tangenta-templates (<< $TEMPLATES_SPLIT)\"")));
        QVERIFY(deb.contains(QLatin1String("all_deb tangenta-templates \"$S\"")));
        QVERIFY(deb.contains(QLatin1String("\"tangenta-templates-de | tangenta-templates-en | tangenta-templates-fr | tangenta-templates-it\"")));
        QVERIFY(deb.contains(QLatin1String("Recommends: libgs10 | libgs9, tangenta-templates-en | tangenta-templates-de | "
                                           "tangenta-templates-fr | tangenta-templates-it | tangenta-templates, tangenta-fonts, tangenta-models")));
        const QString rpm = read("packaging/linux/build-rpm.sh");
        QVERIFY(rpm.contains(QLatin1String("noarch_rpm \"tangenta-templates-$lang\"")));
        QVERIFY(rpm.contains(QLatin1String("Supplements: (tangenta and langpacks-$lang)")));
        QVERIFY(rpm.contains(QLatin1String("Provides: locale(tangenta:$lang)")));
        QVERIFY(rpm.contains(QLatin1String("[ \"$lang\" = de ] && tags=\"$tags\nObsoletes: tangenta-templates < $TEMPLATES_SPLIT\n"
                                           "Provides: tangenta-templates = %{version}-%{release}\"")));
        // ohne de/fr/it-Langpack en (ROKA 08.12.2026); keine Empfehlung mit Alternativen (libsolv nähme de)
        QVERIFY(rpm.contains(QLatin1String("[ \"$lang\" = en ] && tags=\"$tags\n"
                                           "Supplements: (tangenta unless (langpacks-de or langpacks-fr or langpacks-it))\"")));
        QVERIFY(!rpm.contains(QLatin1String("Recommends: (tangenta-templates-")));
        QVERIFY(!rpm.contains(QLatin1String("Recommends: tangenta-templates,")));
        const QString common = read("packaging/linux/common.sh");
        QVERIFY(common.contains(QLatin1String("printf 'tangenta-templates-%s ' \"$l\"")));
        for (const char* script : {"packaging/linux/package-linux.sh", "packaging/linux/package-rpm.sh"}) {
            const QString text = read(script);
            QVERIFY2(text.contains(QLatin1String("TPLCHECK=$(template_check)")) && text.contains(QLatin1String("        $TPLCHECK\n")), script);
            QVERIFY2(text.contains(QLatin1String("for p in $EXTRA_PACKAGES")), script);
        }
        QVERIFY(read("packaging/linux/package-all.sh").contains(QStringLiteral("grep -q 'Vorlagen: alle Sprachen vollständig'")));

        // Flatpak und macOS: alle vier Sprachordner mit ihrer Sprachebene
        QVERIFY(read("packaging/flatpak/ch.tangenta.Tangenta.yml")
                    .contains(QLatin1String("find de en fr it -name '*.vte' -exec install -Dm644 {} /app/share/tangenta/vorlagen/{} \\;")));
        const QString mac = read("packaging/macos/package-macos.sh");
        QVERIFY(mac.contains(QLatin1String("find de en fr it -name '*.vte' | while read -r f; do mkdir -p \"$S/$(dirname \"$f\")\"")));
        QVERIFY(mac.contains(QLatin1String("pkgutil --files ch.tangenta.vorlagen")));

        // Quelle: jede Sprache hat Vorlagen in Kategorie-Ordnern, die Pakete brechen sonst ab
        for (const QString& lang : languages) {
            const QDir dir(QStringLiteral(VEK_SOURCE_DIR "/packaging/templates/") + lang);
            int count = 0;
            for (const QString& category : dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
                count += QDir(dir.filePath(category)).entryList({QStringLiteral("*.vte")}, QDir::Files).size();
            QVERIFY2(count > 0, qPrintable(lang));
        }
    }
};

QTEST_MAIN(TestRelease)
#include "tst_release.moc"
