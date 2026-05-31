#pragma once

#include <QDialog>

class QTabWidget;
class QTableWidget;
class QSpinBox;
class QPushButton;

namespace AudeX {
class GuiDocument;
}

class BezierDialog : public QDialog {
    Q_OBJECT
public:
    explicit BezierDialog(AudeX::GuiDocument* doc, QWidget* parent = nullptr);

private slots:
    void onCurvePointCountChanged(int n);
    void onSurfaceGridCountChanged();
    void onGenerateCurve();
    void onGenerateSurface();

private:
    void setupCurveTab();
    void setupSurfaceTab();
    void populateCurveTable(int rows, bool preserve = false);
    void populateSurfaceTable(int numU, int numV, bool preserve = false);
    bool readPointFromTableRow(QTableWidget* table, int row,
                               double& x, double& y, double& z,
                               int colOffset = 1) const;

    AudeX::GuiDocument* m_doc;
    QTabWidget* m_tabWidget;

    QSpinBox*    m_curvePointCount;
    QTableWidget* m_curveTable;
    QPushButton* m_curveGenerateBtn;

    QSpinBox*    m_surfaceUCount;
    QSpinBox*    m_surfaceVCount;
    QTableWidget* m_surfaceTable;
    QPushButton* m_surfaceGenerateBtn;
};
