#pragma once

#include "Node.h"

#include <QDialog>
#include <QTransform>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;

namespace vek {

class Editor;
class DrawObject;

// Kachel-Klone (Bearbeiten > Kachel-Klone …): ein Objekt als Muster aus Zeilen und Spalten, mit
// Symmetrie, Abstand, Versatz und je Zeile/Spalte wachsender Drehung und Grösse. Verknüpft (Klone, die
// dem Original folgen) oder als Kopien, dann auch mit wanderndem Farbton.
struct TileSettings {
    enum class Symmetry { Shift, MirrorColumns, MirrorBoth, Rotate180, Rotate90 };
    int rows = 3;
    int columns = 3;
    Symmetry symmetry = Symmetry::Shift;
    double gapX = 0.0;      // % der Breite
    double gapY = 0.0;      // % der Höhe
    double rowShift = 0.0;  // % der Breite je Zeile (Ziegelverband: 50)
    double rotateColumn = 0.0; // Grad je Spalte
    double rotateRow = 0.0;    // Grad je Zeile
    double scaleColumn = 0.0;  // % je Spalte
    double scaleRow = 0.0;     // % je Zeile
    bool linked = true;        // Klone statt Kopien
    double hueColumn = 0.0;    // Grad Farbton je Spalte (nur Kopien)
    double hueRow = 0.0;
};

namespace tiles {
// Transformation der Kachel (Zeile r, Spalte c) für ein Original mit dem Rahmen box
QTransform tileTransform(const TileSettings& s, const QRectF& box, int row, int column);
} // namespace tiles

class TiledClonesDialog final : public QDialog {
    Q_OBJECT

public:
    TiledClonesDialog(const DrawObject& original, QWidget* parent = nullptr);
    TileSettings settings() const;
    void setSettings(const TileSettings& s);

private:
    const DrawObject& m_original;
    QSpinBox* m_rows = nullptr;
    QSpinBox* m_columns = nullptr;
    QComboBox* m_symmetry = nullptr;
    QDoubleSpinBox* m_gapX = nullptr;
    QDoubleSpinBox* m_gapY = nullptr;
    QDoubleSpinBox* m_rowShift = nullptr;
    QDoubleSpinBox* m_rotC = nullptr;
    QDoubleSpinBox* m_rotR = nullptr;
    QDoubleSpinBox* m_scaleC = nullptr;
    QDoubleSpinBox* m_scaleR = nullptr;
    QCheckBox* m_linked = nullptr;
    QDoubleSpinBox* m_hueC = nullptr;
    QDoubleSpinBox* m_hueR = nullptr;
    QWidget* m_preview = nullptr;
};

} // namespace vek
