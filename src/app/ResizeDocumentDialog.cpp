#include "ResizeDocumentDialog.h"

#include "SimpleWidgets.h"

#include "Icons.h"
#include "Language.h"
#include "PageFormats.h"
#include "Theme.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>

namespace vek {

namespace {

constexpr int kIdRole = Qt::UserRole;
const QString kCustom = QStringLiteral("custom");

double pxInMm()
{
    return 25.4 / pageformat::kScreenDpi;
}

} // namespace

ResizeDocumentDialog::ResizeDocumentDialog(const QString& documentName, const QSizeF& current, QWidget* parent)
    : QDialog(parent), m_current(current)
{
    setWindowTitle(tr("Grösse ändern"));
    setLocale(uiLocale()); // Zahlen wie in den Anzeigen (Deutsch mit Komma)
    setMinimumWidth(460);
    theme::bind(this, [this] { setStyleSheet(simplestyle::radioSheet()); }); // Optionsfelder im dunklen Schema
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(8);

    auto* heading = new QLabel(tr("Neues Format für «%1»").arg(documentName), this);
    QFont big = heading->font();
    big.setPointSizeF(big.pointSizeF() * 1.15);
    big.setWeight(QFont::DemiBold);
    heading->setFont(big);
    layout->addWidget(heading);
    auto* now = new QLabel(tr("Jetzt: %1").arg(pageformat::describe(current)), this);
    now->setObjectName(QStringLiteral("currentFormat"));
    now->setStyleSheet(theme::hintStyle());
    layout->addWidget(now);

    // Formate: Papier, Bildschirm, eigene Grösse
    m_list = new QListWidget(this);
    m_list->setObjectName(QStringLiteral("resizeFormats"));
    m_list->setIconSize(QSize(20, 20));
    m_list->setMinimumHeight(260);
    auto header = [this](const QString& text) {
        auto* item = new QListWidgetItem(text, m_list);
        item->setFlags(Qt::NoItemFlags);
        QFont f = m_list->font();
        f.setWeight(QFont::DemiBold);
        item->setFont(f);
    };
    header(tr("Papier"));
    const QList<pageformat::Format> formats = pageformat::formats();
    for (const pageformat::Format& f : formats)
        if (!f.screen()) {
            auto* item = new QListWidgetItem(icon(QStringLiteral("page-portrait")), QStringLiteral("%1 · %2").arg(f.name, pageformat::sizeText(f.mm, false)), m_list);
            item->setData(kIdRole, f.id);
        }
    header(tr("Bildschirm und soziale Medien"));
    for (const pageformat::Format& f : formats)
        if (f.screen()) {
            auto* item = new QListWidgetItem(icon(QStringLiteral("doc-export")), QStringLiteral("%1 · %2").arg(f.name, pageformat::sizeText(f.mm, true)), m_list);
            item->setData(kIdRole, f.id);
        }
    auto* custom = new QListWidgetItem(icon(QStringLiteral("page-settings")), tr("Eigene Grösse …"), m_list);
    custom->setData(kIdRole, kCustom);
    layout->addWidget(m_list, 1);

    // Ausrichtung (Papier)
    auto* orientation = new QHBoxLayout;
    orientation->addWidget(new QLabel(tr("Ausrichtung:"), this));
    m_portrait = new QRadioButton(tr("Hochformat"), this);
    m_portrait->setObjectName(QStringLiteral("resizePortrait"));
    m_landscape = new QRadioButton(tr("Querformat"), this);
    m_landscape->setObjectName(QStringLiteral("resizeLandscape"));
    (current.width() > current.height() ? m_landscape : m_portrait)->setChecked(true);
    orientation->addWidget(m_portrait);
    orientation->addWidget(m_landscape);
    orientation->addStretch(1);
    layout->addLayout(orientation);

    // Eigene Grösse in mm oder Pixel
    auto* own = new QHBoxLayout;
    own->addWidget(new QLabel(tr("Eigene Grösse:"), this));
    auto spin = [this](const QString& name) {
        auto* s = new QDoubleSpinBox(this);
        s->setObjectName(name);
        s->setDecimals(1);
        s->setRange(1.0, 100000.0);
        s->setKeyboardTracking(false);
        return s;
    };
    m_width = spin(QStringLiteral("resizeWidth"));
    m_height = spin(QStringLiteral("resizeHeight"));
    m_width->setValue(current.width());
    m_height->setValue(current.height());
    m_unit = new QComboBox(this);
    m_unit->setObjectName(QStringLiteral("resizeUnit"));
    m_unit->addItem(tr("mm"));
    m_unit->addItem(tr("px"));
    own->addWidget(m_width);
    own->addWidget(new QLabel(QStringLiteral("×"), this));
    own->addWidget(m_height);
    own->addWidget(m_unit);
    own->addStretch(1);
    layout->addLayout(own);

    m_result = new QLabel(this);
    m_result->setObjectName(QStringLiteral("resizeResult"));
    layout->addWidget(m_result);

    m_inPlace = new QCheckBox(tr("Dieses Dokument ändern (sonst entsteht eine Kopie im neuen Format)"), this);
    m_inPlace->setObjectName(QStringLiteral("resizeInPlace"));
    layout->addWidget(m_inPlace);

    auto* hint = new QLabel(tr("Der Inhalt wird gleichmässig skaliert und mittig gesetzt. Passt das Seitenverhältnis nicht, bleibt am "
                               "Rand Platz: «Bild mit KI erweitern» (Bitmaps) ergänzt fehlendes Bild an den Rändern."),
                            this);
    hint->setObjectName(QStringLiteral("resizeHint"));
    hint->setWordWrap(true);
    hint->setStyleSheet(theme::hintStyle());
    layout->addWidget(hint);

    m_buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(m_buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(m_buttons);

    connect(m_list, &QListWidget::currentItemChanged, this, [this] { updateState(); });
    connect(m_list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) {
        if (item && (item->flags() & Qt::ItemIsSelectable))
            accept();
    });
    for (QRadioButton* r : {m_portrait, m_landscape})
        connect(r, &QRadioButton::toggled, this, [this](bool on) {
            if (!on)
                return; // das Abwählen des einen kommt vor dem Wählen des anderen; erst dessen Signal zählt
            // Eigene Grösse: die Ausrichtung tauscht Breite und Höhe (Querformat: die Breite ist die längere Seite)
            if (selectedFormat() == kCustom) {
                const double w = m_width->value(), h = m_height->value();
                if (w != h && (w > h) != m_landscape->isChecked()) {
                    const QSignalBlocker a(m_width), b(m_height);
                    m_width->setValue(h);
                    m_height->setValue(w);
                }
            }
            updateState();
        });
    for (QDoubleSpinBox* s : {m_width, m_height})
        connect(s, &QDoubleSpinBox::valueChanged, this, [this] { updateState(); });
    connect(m_unit, &QComboBox::currentIndexChanged, this, [this](int unit) {
        // Werte umrechnen, die Grösse bleibt
        const double f = unit == 1 ? 1.0 / pxInMm() : pxInMm();
        const QSignalBlocker a(m_width), b(m_height);
        m_width->setDecimals(unit == 1 ? 0 : 1);
        m_height->setDecimals(unit == 1 ? 0 : 1);
        m_width->setValue(m_width->value() * f);
        m_height->setValue(m_height->value() * f);
        updateState();
    });
    connect(m_inPlace, &QCheckBox::toggled, this, [this] { updateState(); });
    // Vorauswahl: ein anderes Format als das jetzige (A4 bzw. A3)
    const std::optional<pageformat::Format> match = pageformat::match(current);
    selectFormat(match && match->id == QLatin1String("a4") ? QStringLiteral("a3") : QStringLiteral("a4"));
    updateState();
}

QString ResizeDocumentDialog::selectedFormat() const
{
    const QListWidgetItem* item = m_list->currentItem();
    return item ? item->data(kIdRole).toString() : QString();
}

bool ResizeDocumentDialog::selectFormat(const QString& id)
{
    for (int i = 0; i < m_list->count(); ++i)
        if (m_list->item(i)->data(kIdRole).toString() == id) {
            m_list->setCurrentRow(i);
            updateState();
            return true;
        }
    return false;
}

void ResizeDocumentDialog::setLandscape(bool landscape)
{
    (landscape ? m_landscape : m_portrait)->setChecked(true);
}

void ResizeDocumentDialog::setCustomSize(const QSizeF& mm)
{
    selectFormat(kCustom);
    m_unit->setCurrentIndex(0);
    m_width->setValue(mm.width());
    m_height->setValue(mm.height());
}

void ResizeDocumentDialog::setChangeThisDocument(bool on)
{
    m_inPlace->setChecked(on);
}

bool ResizeDocumentDialog::changeThisDocument() const
{
    return m_inPlace->isChecked();
}

QSizeF ResizeDocumentDialog::chosenSize() const
{
    const QString id = selectedFormat();
    if (id == kCustom) {
        const double f = m_unit->currentIndex() == 1 ? pxInMm() : 1.0;
        return QSizeF(m_width->value() * f, m_height->value() * f);
    }
    for (const pageformat::Format& f : pageformat::formats())
        if (f.id == id) {
            QSizeF s = f.mm;
            // Papier: Ausrichtung nach Wahl; Bildschirmformate stehen fest
            if (!f.screen() && m_landscape->isChecked() != (s.width() > s.height()))
                s.transpose();
            return s;
        }
    return {};
}

QString ResizeDocumentDialog::formatName() const
{
    const QString id = selectedFormat();
    for (const pageformat::Format& f : pageformat::formats())
        if (f.id == id)
            return f.screen() ? f.name : QStringLiteral("%1 %2").arg(f.name, pageformat::orientationName(chosenSize()));
    return pageformat::sizeText(chosenSize(), m_unit->currentIndex() == 1);
}

void ResizeDocumentDialog::updateState()
{
    const QString id = selectedFormat();
    bool screen = false;
    for (const pageformat::Format& f : pageformat::formats())
        if (f.id == id)
            screen = f.screen();
    const bool custom = id == kCustom;
    if (custom && m_width->value() != m_height->value()) {
        // Eigene Grösse: die Wahl Hoch/Quer folgt den Massen (quadratisch: bleibt, wie sie ist)
        const QSignalBlocker a(m_portrait), b(m_landscape);
        (m_width->value() > m_height->value() ? m_landscape : m_portrait)->setChecked(true);
    }
    m_portrait->setEnabled(!screen);
    m_landscape->setEnabled(!screen);
    m_width->setEnabled(custom);
    m_height->setEnabled(custom);
    m_unit->setEnabled(custom);
    const QSizeF size = chosenSize();
    const bool valid = size.width() >= 1.0 && size.height() >= 1.0;
    m_result->setText(valid ? tr("Neu: %1").arg(pageformat::describe(size)) : QString());
    if (QPushButton* ok = m_buttons->button(QDialogButtonBox::Ok)) {
        ok->setText(m_inPlace->isChecked() ? tr("Grösse ändern") : tr("Kopie anlegen"));
        ok->setEnabled(valid);
    }
}

} // namespace vek
