#include "BezierDialog.h"
#include "gui/gui_document.h"
#include "base/document.h"

#include <Geom_BezierCurve.hxx>
#include <Geom_BezierSurface.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColgp_Array2OfPnt.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <Precision.hxx>
#include <gp_Pnt.hxx>

#include <QTabWidget>
#include <QTableWidget>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QLocale>
#include <QDoubleSpinBox>

BezierDialog::BezierDialog(AudeX::GuiDocument* doc, QWidget* parent)
    : QDialog(parent), m_doc(doc)
{
    setWindowTitle("Bezier Curve & Surface Generator");
    resize(650, 520);

    auto* mainLayout = new QVBoxLayout(this);
    m_tabWidget = new QTabWidget(this);
    mainLayout->addWidget(m_tabWidget);

    setupCurveTab();
    setupSurfaceTab();
}

// ── Curve Tab ──────────────────────────────────────────────────────────

void BezierDialog::setupCurveTab()
{
    auto* tab = new QWidget();
    auto* layout = new QVBoxLayout(tab);

    // Top control bar
    auto* topBar = new QHBoxLayout();
    topBar->addWidget(new QLabel("Number of control points:"));
    m_curvePointCount = new QSpinBox();
    m_curvePointCount->setRange(2, 26);
    m_curvePointCount->setValue(4);
    topBar->addWidget(m_curvePointCount);

    auto* addBtn = new QPushButton("+");
    addBtn->setFixedWidth(30);
    topBar->addWidget(addBtn);

    auto* removeBtn = new QPushButton("-");
    removeBtn->setFixedWidth(30);
    topBar->addWidget(removeBtn);

    topBar->addStretch();
    layout->addLayout(topBar);

    // Table
    m_curveTable = new QTableWidget();
    m_curveTable->setColumnCount(4);
    m_curveTable->setHorizontalHeaderLabels({"Point", "X", "Y", "Z"});
    m_curveTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(m_curveTable);

    // Generate button
    m_curveGenerateBtn = new QPushButton("Generate Curve");
    layout->addWidget(m_curveGenerateBtn);

    m_tabWidget->addTab(tab, "Bezier Curve");

    // Connections
    connect(m_curvePointCount, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &BezierDialog::onCurvePointCountChanged);
    connect(addBtn, &QPushButton::clicked, this, [this]() {
        m_curvePointCount->setValue(m_curvePointCount->value() + 1);
    });
    connect(removeBtn, &QPushButton::clicked, this, [this]() {
        m_curvePointCount->setValue(m_curvePointCount->value() - 1);
    });
    connect(m_curveGenerateBtn, &QPushButton::clicked,
            this, &BezierDialog::onGenerateCurve);

    populateCurveTable(m_curvePointCount->value());
}

void BezierDialog::onCurvePointCountChanged(int n)
{
    populateCurveTable(n, true);
}

void BezierDialog::populateCurveTable(int rows, bool preserve)
{
    // Save existing values
    QVector<QVector<double>> oldData;
    if (preserve) {
        for (int r = 0; r < m_curveTable->rowCount(); ++r) {
            QVector<double> row;
            for (int c = 1; c <= 3; ++c) {
                auto* item = m_curveTable->item(r, c);
                row.append(item ? item->text().toDouble() : 0.0);
            }
            oldData.append(row);
        }
    }

    m_curveTable->blockSignals(true);
    m_curveTable->setRowCount(rows);
    for (int r = 0; r < rows; ++r) {
        // Point label (read-only)
        auto* labelItem = new QTableWidgetItem(QString::number(r + 1));
        labelItem->setFlags(labelItem->flags() & ~Qt::ItemIsEditable);
        m_curveTable->setItem(r, 0, labelItem);

        for (int c = 1; c <= 3; ++c) {
            double val = 0.0;
            if (preserve && r < oldData.size()) {
                val = oldData[r][c - 1];
            } else {
                // Default: evenly spaced along X
                if (c == 1)
                    val = (rows == 1) ? 0.0 : r * 100.0 / (rows - 1);
                else if (c == 2)
                    val = (r == rows / 2) ? 30.0 : 0.0;
                else
                    val = 0.0;
            }
            m_curveTable->setItem(r, c, new QTableWidgetItem(
                QLocale::c().toString(val, 'f', 2)));
        }
    }
    m_curveTable->blockSignals(false);
}

// ── Surface Tab ────────────────────────────────────────────────────────

void BezierDialog::setupSurfaceTab()
{
    auto* tab = new QWidget();
    auto* layout = new QVBoxLayout(tab);

    // Grid size controls
    auto* gridBar = new QHBoxLayout();
    gridBar->addWidget(new QLabel("U control points:"));
    m_surfaceUCount = new QSpinBox();
    m_surfaceUCount->setRange(2, 20);
    m_surfaceUCount->setValue(3);
    gridBar->addWidget(m_surfaceUCount);

    gridBar->addWidget(new QLabel("V control points:"));
    m_surfaceVCount = new QSpinBox();
    m_surfaceVCount->setRange(2, 20);
    m_surfaceVCount->setValue(3);
    gridBar->addWidget(m_surfaceVCount);

    gridBar->addStretch();
    layout->addLayout(gridBar);

    // Table: U, V, X, Y, Z
    m_surfaceTable = new QTableWidget();
    m_surfaceTable->setColumnCount(5);
    m_surfaceTable->setHorizontalHeaderLabels({"U", "V", "X", "Y", "Z"});
    m_surfaceTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(m_surfaceTable);

    // Generate button
    m_surfaceGenerateBtn = new QPushButton("Generate Surface");
    layout->addWidget(m_surfaceGenerateBtn);

    m_tabWidget->addTab(tab, "Bezier Surface");

    // Connections
    connect(m_surfaceUCount, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &BezierDialog::onSurfaceGridCountChanged);
    connect(m_surfaceVCount, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &BezierDialog::onSurfaceGridCountChanged);
    connect(m_surfaceGenerateBtn, &QPushButton::clicked,
            this, &BezierDialog::onGenerateSurface);

    populateSurfaceTable(m_surfaceUCount->value(), m_surfaceVCount->value());
}

void BezierDialog::onSurfaceGridCountChanged()
{
    populateSurfaceTable(m_surfaceUCount->value(), m_surfaceVCount->value(), true);
}

void BezierDialog::populateSurfaceTable(int numU, int numV, bool preserve)
{
    QVector<QVector<double>> oldData;
    if (preserve) {
        for (int r = 0; r < m_surfaceTable->rowCount(); ++r) {
            QVector<double> row;
            for (int c = 2; c <= 4; ++c) {
                auto* item = m_surfaceTable->item(r, c);
                row.append(item ? item->text().toDouble() : 0.0);
            }
            oldData.append(row);
        }
    }

    m_surfaceTable->blockSignals(true);
    int total = numU * numV;
    m_surfaceTable->setRowCount(total);

    for (int u = 1; u <= numU; ++u) {
        for (int v = 1; v <= numV; ++v) {
            int row = (u - 1) * numV + (v - 1);

            // U, V indices (read-only)
            auto* uItem = new QTableWidgetItem(QString::number(u));
            uItem->setFlags(uItem->flags() & ~Qt::ItemIsEditable);
            m_surfaceTable->setItem(row, 0, uItem);

            auto* vItem = new QTableWidgetItem(QString::number(v));
            vItem->setFlags(vItem->flags() & ~Qt::ItemIsEditable);
            m_surfaceTable->setItem(row, 1, vItem);

            // X, Y, Z
            double x = 0.0, y = 0.0, z = 0.0;
            if (preserve && row < oldData.size()) {
                x = oldData[row][0];
                y = oldData[row][1];
                z = oldData[row][2];
            } else {
                x = (numU == 1) ? 50.0 : (u - 1) * 100.0 / (numU - 1);
                y = (numV == 1) ? 50.0 : (v - 1) * 100.0 / (numV - 1);
                // Slight dome shape for interior points
                if (u > 1 && u < numU && v > 1 && v < numV)
                    z = 20.0;
            }
            m_surfaceTable->setItem(row, 2, new QTableWidgetItem(
                QLocale::c().toString(x, 'f', 2)));
            m_surfaceTable->setItem(row, 3, new QTableWidgetItem(
                QLocale::c().toString(y, 'f', 2)));
            m_surfaceTable->setItem(row, 4, new QTableWidgetItem(
                QLocale::c().toString(z, 'f', 2)));
        }
    }
    m_surfaceTable->blockSignals(false);
}

// ── Coordinate Reading ─────────────────────────────────────────────────

bool BezierDialog::readPointFromTableRow(QTableWidget* table, int row,
                                         double& x, double& y, double& z,
                                         int colOffset) const
{
    auto readCell = [&](int col, double& out, const QString& name) -> bool {
        auto* item = table->item(row, colOffset + col);
        if (!item || item->text().trimmed().isEmpty()) {
            QMessageBox::warning(const_cast<BezierDialog*>(this),
                "Invalid Input",
                QString("Row %1, column \"%2\" is empty.")
                    .arg(row + 1).arg(name));
            return false;
        }
        bool ok = false;
        out = QLocale::c().toDouble(item->text().trimmed(), &ok);
        if (!ok) {
            QMessageBox::warning(const_cast<BezierDialog*>(this),
                "Invalid Input",
                QString("Row %1, column \"%2\" is not a valid number: \"%3\"")
                    .arg(row + 1).arg(name).arg(item->text()));
            return false;
        }
        return true;
    };

    return readCell(0, x, "X") &&
           readCell(1, y, "Y") &&
           readCell(2, z, "Z");
}

// ── Generate Curve ─────────────────────────────────────────────────────

void BezierDialog::onGenerateCurve()
{
    int n = m_curvePointCount->value();
    if (n < 2) return;

    TColgp_Array1OfPnt poles(1, n);
    for (int i = 1; i <= n; ++i) {
        double x, y, z;
        if (!readPointFromTableRow(m_curveTable, i - 1, x, y, z))
            return;
        poles.SetValue(i, gp_Pnt(x, y, z));
    }

    Handle(Geom_BezierCurve) curve = new Geom_BezierCurve(poles);
    TopoDS_Shape edge = BRepBuilderAPI_MakeEdge(curve).Shape();

    auto label = m_doc->document()->addShape(edge, false);
    m_doc->document()->addEntityTreeNode(label);
    accept();
}

// ── Generate Surface ───────────────────────────────────────────────────

void BezierDialog::onGenerateSurface()
{
    int numU = m_surfaceUCount->value();
    int numV = m_surfaceVCount->value();

    TColgp_Array2OfPnt poles(1, numU, 1, numV);
    for (int u = 1; u <= numU; ++u) {
        for (int v = 1; v <= numV; ++v) {
            int row = (u - 1) * numV + (v - 1);
            double x, y, z;
            if (!readPointFromTableRow(m_surfaceTable, row, x, y, z, 2))
                return;
            poles.SetValue(u, v, gp_Pnt(x, y, z));
        }
    }

    Handle(Geom_BezierSurface) surf = new Geom_BezierSurface(poles);
    TopoDS_Shape face = BRepBuilderAPI_MakeFace(surf, Precision::Confusion()).Shape();

    auto label = m_doc->document()->addShape(face, false);
    m_doc->document()->addEntityTreeNode(label);
    accept();
}
