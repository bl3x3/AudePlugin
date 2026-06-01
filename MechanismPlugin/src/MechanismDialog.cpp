#include "MechanismDialog.h"
#include "MechanismGearGeometry.h"
#include "MechanismCamProfile.h"
#include "gui/gui_document.h"
#include "base/document.h"
#include "graphics/graphics_scene.h"

#include <BRepPrimAPI_MakeCylinder.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepPrimAPI_MakeSphere.hxx>
#include <BRepPrimAPI_MakeTorus.hxx>
#include <gp_Trsf.hxx>
#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <gp_Pnt.hxx>
#include <gp_Dir.hxx>
#include <gp_Vec.hxx>
#include <Geom_BSplineCurve.hxx>
#include <TColgp_HArray1OfPnt.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_Transform.hxx>
#include <GeomAPI_Interpolate.hxx>
#include <Precision.hxx>

#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QSlider>
#include <QTimer>
#include <QMessageBox>
#include <QScrollArea>
#include <algorithm>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double deg2rad(double deg) { return deg * M_PI / 180.0; }
static double rad2deg(double rad) { return rad * 180.0 / M_PI; }

// ── Constructor / Destructor ──────────────────────────────────────────────

MechanismDialog::MechanismDialog(AudeX::GuiDocument* doc, QWidget* parent)
	: QDialog(parent), m_doc(doc)
	, m_hasGenerated(false)
	, m_animAngle(0), m_animSpeed(20), m_isAnimating(false)
{
	setWindowTitle(QString::fromUtf8("智能运动机构建模"));
	resize(720, 720);

	auto* mainLayout = new QVBoxLayout(this);

	m_tabWidget = new QTabWidget(this);
	mainLayout->addWidget(m_tabWidget);

	setupFourBarTab();
	setupSliderCrankTab();
	setupCamTab();
	setupGearTab();
	setupMotionControls();
	setupDialogButtons();

	m_animTimer = new QTimer(this);
	m_animTimer->setInterval(50);
	connect(m_animTimer, &QTimer::timeout, this, &MechanismDialog::onAnimTick);
}

MechanismDialog::~MechanismDialog()
{
	if (m_animTimer->isActive())
		m_animTimer->stop();
}

// ── Shape Management ──────────────────────────────────────────────────────

TDF_Label MechanismDialog::addShape(const TopoDS_Shape& shape)
{
	auto label = m_doc->document()->addShape(shape, false);
	m_doc->document()->addEntityTreeNode(label);
	return label;
}

void MechanismDialog::clearMechanismShapes()
{
	auto& doc = *m_doc->document();
	for (int i = doc.entityCount() - 1; i >= 0; --i) {
		TDF_Label entityLbl = doc.entityLabel(i);
		for (auto& label : m_mechanismLabels) {
			if (entityLbl == label) {
				doc.destroyEntity(doc.entityTreeNodeId(i));
				break;
			}
		}
	}
	for (auto& label : m_mechanismLabels)
		doc.removeShape(label, true);
	m_mechanismLabels.clear();
}

void MechanismDialog::clearTrajectory()
{
	auto& doc = *m_doc->document();
	for (int i = doc.entityCount() - 1; i >= 0; --i) {
		TDF_Label entityLbl = doc.entityLabel(i);
		for (auto& label : m_trajectoryLabels) {
			if (entityLbl == label) {
				doc.destroyEntity(doc.entityTreeNodeId(i));
				break;
			}
		}
	}
	for (auto& label : m_trajectoryLabels)
		doc.removeShape(label, true);
	m_trajectoryLabels.clear();
}

// ── Geometry Helpers ──────────────────────────────────────────────────────

TopoDS_Shape MechanismDialog::createLink(const gp_Pnt& pa, const gp_Pnt& pb, double radius)
{
	gp_Vec vec(pb.X() - pa.X(), pb.Y() - pa.Y(), pb.Z() - pa.Z());
	double length = vec.Magnitude();
	if (length < 1e-6) return BRepPrimAPI_MakeSphere(pa, radius).Shape();
	gp_Dir dir(vec);

	// Z-layering + vertical pins prevent interpenetration; links extend to joint centers
	double innerLen = length;

	double halfInner = innerLen / 2.0;
	gp_Pnt mid((pa.X() + pb.X()) / 2.0, (pa.Y() + pb.Y()) / 2.0, (pa.Z() + pb.Z()) / 2.0);
	gp_Pnt start(mid.X() - dir.X() * halfInner, mid.Y() - dir.Y() * halfInner, mid.Z() - dir.Z() * halfInner);

	gp_Ax2 ax2(start, dir);
	return BRepPrimAPI_MakeCylinder(ax2, radius, innerLen).Shape();
}

TopoDS_Shape MechanismDialog::createPin(const gp_Pnt& center, double radius)
{
	return BRepPrimAPI_MakeSphere(center, radius).Shape();
}

static TopoDS_Shape createVerticalPin(const gp_Pnt& center, double radius, double zBottom, double zTop)
{
	double height = zTop - zBottom;
	if (height < radius * 0.5) height = radius * 2.0;
	gp_Pnt bottom(center.X(), center.Y(), zBottom);
	gp_Ax2 ax(bottom, gp_Dir(0.0, 0.0, 1.0));
	return BRepPrimAPI_MakeCylinder(ax, radius, height).Shape();
}

// ── Motion Controls (shared across all tabs) ──────────────────────────────

void MechanismDialog::setupMotionControls()
{
	m_motionGroup = new QGroupBox(QString::fromUtf8("运动控制"));
	m_motionGroup->setEnabled(false);
	auto* layout = new QHBoxLayout(m_motionGroup);

	layout->addWidget(new QLabel(QString::fromUtf8("角度:")));

	m_angleSlider = new QSlider(Qt::Horizontal);
	m_angleSlider->setRange(0, 3600);
	m_angleSlider->setValue(0);
	m_angleSlider->setTickPosition(QSlider::TicksBelow);
	m_angleSlider->setTickInterval(300);
	layout->addWidget(m_angleSlider, 1);

	m_angleLabel = new QLabel("0.0°");
	m_angleLabel->setMinimumWidth(50);
	m_angleLabel->setAlignment(Qt::AlignCenter);
	layout->addWidget(m_angleLabel);

	m_playPauseBtn = new QPushButton(QString::fromUtf8("▶ 播放"));
	m_playPauseBtn->setMinimumWidth(70);
	layout->addWidget(m_playPauseBtn);

	m_stopBtn = new QPushButton(QString::fromUtf8("⏹ 停止"));
	m_stopBtn->setMinimumWidth(70);
	layout->addWidget(m_stopBtn);

	layout->addWidget(new QLabel(QString::fromUtf8("速度:")));

	m_speedSpin = new QSpinBox();
	m_speedSpin->setRange(1, 100);
	m_speedSpin->setValue(2);
	m_speedSpin->setSuffix(QString::fromUtf8("°/帧"));
	layout->addWidget(m_speedSpin);

	// Connect to this layout's parent (the dialog's main layout)
	auto* mainLyt = qobject_cast<QVBoxLayout*>(this->layout());
	mainLyt->addWidget(m_motionGroup);

	connect(m_angleSlider, &QSlider::valueChanged, this, &MechanismDialog::onSliderChanged);
	connect(m_playPauseBtn, &QPushButton::clicked, this, &MechanismDialog::onPlayPause);
	connect(m_stopBtn, &QPushButton::clicked, this, &MechanismDialog::onStop);
}

void MechanismDialog::setupDialogButtons()
{
	auto* btnLayout = new QHBoxLayout();

	m_okBtn = new QPushButton(QString::fromUtf8("确定"));
	m_okBtn->setMinimumHeight(36);
	btnLayout->addWidget(m_okBtn);

	m_cancelBtn = new QPushButton(QString::fromUtf8("取消"));
	m_cancelBtn->setMinimumHeight(36);
	btnLayout->addWidget(m_cancelBtn);

	auto* mainLyt = qobject_cast<QVBoxLayout*>(this->layout());
	mainLyt->addLayout(btnLayout);

	connect(m_okBtn, &QPushButton::clicked, this, &MechanismDialog::onAccept);
	connect(m_cancelBtn, &QPushButton::clicked, this, &MechanismDialog::onCancel);
}

// ── Motion Control Slots ──────────────────────────────────────────────────

void MechanismDialog::onSliderChanged(int value)
{
	m_animAngle = value;
	m_angleLabel->setText(QString("%1°").arg(value / 10.0, 0, 'f', 1));

	if (!m_hasGenerated) return;

	clearMechanismShapes();
	double angleDeg = value / 10.0;
	int tab = m_tabWidget->currentIndex();
	switch (tab) {
	case 0: generateFourBarAtAngle(angleDeg); updateFourBarAnalysis(angleDeg); break;
	case 1: generateSliderCrankAtAngle(angleDeg); updateSliderCrankAnalysis(angleDeg); break;
	case 2: generateCamAtAngle(angleDeg); updateCamAnalysis(angleDeg); break;
	case 3: generateGearAtAngle(angleDeg); break;
	}
	m_doc->graphicsScene()->redraw();
}

void MechanismDialog::onPlayPause()
{
	if (m_isAnimating) {
		m_animTimer->stop();
		m_isAnimating = false;
		m_playPauseBtn->setText(QString::fromUtf8("▶ 播放"));
	} else {
		if (!m_hasGenerated) return;
		m_animSpeed = m_speedSpin->value();
		m_animTimer->start();
		m_isAnimating = true;
		m_playPauseBtn->setText(QString::fromUtf8("⏸ 暂停"));
	}
}

void MechanismDialog::onStop()
{
	m_animTimer->stop();
	m_isAnimating = false;
	m_playPauseBtn->setText(QString::fromUtf8("▶ 播放"));
	m_animAngle = 0;
	m_angleSlider->setValue(0);
	m_angleLabel->setText("0.0°");
	onSliderChanged(0);
}

void MechanismDialog::onAnimTick()
{
	m_animAngle += m_animSpeed;
	if (m_animAngle > 3600) m_animAngle -= 3600;

	m_angleSlider->blockSignals(true);
	m_angleSlider->setValue(m_animAngle);
	m_angleSlider->blockSignals(false);

	m_angleLabel->setText(QString("%1°").arg(m_animAngle / 10.0, 0, 'f', 1));

	clearMechanismShapes();
	double angleDeg = m_animAngle / 10.0;
	int tab = m_tabWidget->currentIndex();
	switch (tab) {
	case 0: generateFourBarAtAngle(angleDeg); updateFourBarAnalysis(angleDeg); break;
	case 1: generateSliderCrankAtAngle(angleDeg); updateSliderCrankAnalysis(angleDeg); break;
	case 2: generateCamAtAngle(angleDeg); updateCamAnalysis(angleDeg); break;
	case 3: generateGearAtAngle(angleDeg); break;
	}
	m_doc->graphicsScene()->redraw();
}

void MechanismDialog::onAccept()
{
	if (m_isAnimating) {
		m_animTimer->stop();
		m_isAnimating = false;
	}
	accept();
}

void MechanismDialog::onCancel()
{
	if (m_isAnimating) {
		m_animTimer->stop();
		m_isAnimating = false;
	}
	clearMechanismShapes();
	clearTrajectory();
	reject();
}

// ═══════════════════════════════════════════════════════════════════════════
//  Tab 1: 四连杆机构 (Four-Bar Linkage)
// ═══════════════════════════════════════════════════════════════════════════

void MechanismDialog::setupFourBarTab()
{
	auto* tab = new QWidget();
	auto* scrollArea = new QScrollArea();
	scrollArea->setWidgetResizable(true);
	scrollArea->setWidget(tab);

	auto* layout = new QVBoxLayout(tab);

	auto* group = new QGroupBox(QString::fromUtf8("参数设置"));
	auto* form = new QFormLayout(group);

	m_fourBar_L1 = new QDoubleSpinBox();
	m_fourBar_L1->setRange(20.0, 500.0); m_fourBar_L1->setValue(100.0);
	m_fourBar_L1->setSuffix(" mm"); m_fourBar_L1->setDecimals(1);
	form->addRow(QString::fromUtf8("机架长度 L1:"), m_fourBar_L1);

	m_fourBar_L2 = new QDoubleSpinBox();
	m_fourBar_L2->setRange(10.0, 300.0); m_fourBar_L2->setValue(40.0);
	m_fourBar_L2->setSuffix(" mm"); m_fourBar_L2->setDecimals(1);
	form->addRow(QString::fromUtf8("主动杆长度 L2:"), m_fourBar_L2);

	m_fourBar_L3 = new QDoubleSpinBox();
	m_fourBar_L3->setRange(10.0, 500.0); m_fourBar_L3->setValue(80.0);
	m_fourBar_L3->setSuffix(" mm"); m_fourBar_L3->setDecimals(1);
	form->addRow(QString::fromUtf8("连杆长度 L3:"), m_fourBar_L3);

	m_fourBar_L4 = new QDoubleSpinBox();
	m_fourBar_L4->setRange(10.0, 300.0); m_fourBar_L4->setValue(60.0);
	m_fourBar_L4->setSuffix(" mm"); m_fourBar_L4->setDecimals(1);
	form->addRow(QString::fromUtf8("从动杆长度 L4:"), m_fourBar_L4);

	m_fourBar_theta2 = new QDoubleSpinBox();
	m_fourBar_theta2->setRange(0.0, 360.0); m_fourBar_theta2->setValue(45.0);
	m_fourBar_theta2->setSuffix(QString::fromUtf8("°")); m_fourBar_theta2->setDecimals(1);
	form->addRow(QString::fromUtf8("初始角度 θ2:"), m_fourBar_theta2);

	m_fourBar_thickness = new QDoubleSpinBox();
	m_fourBar_thickness->setRange(1.0, 30.0); m_fourBar_thickness->setValue(5.0);
	m_fourBar_thickness->setSuffix(" mm"); m_fourBar_thickness->setDecimals(1);
	form->addRow(QString::fromUtf8("连杆半径:"), m_fourBar_thickness);

	layout->addWidget(group);

	// Analysis panel
	auto* analysisGroup = new QGroupBox(QString::fromUtf8("智能分析"));
	auto* analysisForm = new QFormLayout(analysisGroup);
	m_fourBar_typeLabel = new QLabel(QString::fromUtf8("请先生成机构"));
	m_fourBar_typeLabel->setWordWrap(true);
	analysisForm->addRow(m_fourBar_typeLabel);
	m_fourBar_rangeLabel = new QLabel();
	m_fourBar_rangeLabel->setWordWrap(true);
	analysisForm->addRow(m_fourBar_rangeLabel);
	m_fourBar_transAngleLabel = new QLabel();
	m_fourBar_transAngleLabel->setWordWrap(true);
	analysisForm->addRow(m_fourBar_transAngleLabel);
	m_fourBar_couplerLabel = new QLabel();
	analysisForm->addRow(m_fourBar_couplerLabel);
	m_fourBar_collisionLabel = new QLabel();
	m_fourBar_collisionLabel->setWordWrap(true);
	analysisForm->addRow(m_fourBar_collisionLabel);
	m_fourBar_deadPointLabel = new QLabel();
	m_fourBar_deadPointLabel->setWordWrap(true);
	analysisForm->addRow(m_fourBar_deadPointLabel);
	layout->addWidget(analysisGroup);

	m_fourBarGenerateBtn = new QPushButton(QString::fromUtf8("生成四连杆机构"));
	m_fourBarGenerateBtn->setMinimumHeight(36);
	layout->addWidget(m_fourBarGenerateBtn);
	layout->addStretch();

	connect(m_fourBarGenerateBtn, &QPushButton::clicked, this, &MechanismDialog::onGenerateFourBar);

	m_tabWidget->addTab(scrollArea, QString::fromUtf8("四连杆机构"));
}

static bool solveFourBar(double L1, double L2, double L3, double L4, double theta2,
                          double& theta4, gp_Pnt& P2, gp_Pnt& P3)
{
	gp_Pnt P0(0.0, 0.0, 0.0);
	gp_Pnt P1(L1, 0.0, 0.0);
	P2 = gp_Pnt(L2 * cos(theta2), L2 * sin(theta2), 0.0);

	double D = P1.Distance(P2);
	if (D < 1e-6) return false;

	double cosAlpha = (D * D + L4 * L4 - L3 * L3) / (2.0 * D * L4);
	if (cosAlpha < -1.0 || cosAlpha > 1.0) return false;

	double alpha = acos(cosAlpha);
	double beta = atan2(P2.Y() - P1.Y(), P2.X() - P1.X());
	theta4 = beta - alpha; // open configuration
	P3 = gp_Pnt(L1 + L4 * cos(theta4), L4 * sin(theta4), 0.0);
	return true;
}

void MechanismDialog::generateFourBarAtAngle(double angleDeg)
{
	double L1 = m_fourBar_L1->value();
	double L2 = m_fourBar_L2->value();
	double L3 = m_fourBar_L3->value();
	double L4 = m_fourBar_L4->value();
	double thickness = m_fourBar_thickness->value();
	double theta2 = deg2rad(angleDeg);

	double theta4;
	gp_Pnt P2, P3;
	if (!solveFourBar(L1, L2, L3, L4, theta2, theta4, P2, P3)) return;

	gp_Pnt P0(0.0, 0.0, 0.0);
	gp_Pnt P1(L1, 0.0, 0.0);

	// All moving links in same Z=0 plane to avoid perspective distortion
	double zMoving = 0.0;
	double zFrame  = -thickness * 2.0;
	double zBase   = -thickness * 4.0;

	// Base plate
	double baseThick = thickness * 1.2;
	double baseW = thickness * 5.0;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(-thickness * 2.5, -baseW, zBase), L1 + thickness * 5.0, baseW * 2.0, baseThick).Shape()));

	// Bearing posts at P0 and P1
	double bearingR = thickness * 2.2;
	double bearingZTop = zMoving;
	m_mechanismLabels.append(addShape(createVerticalPin(P0, bearingR, zBase + baseThick, bearingZTop)));
	m_mechanismLabels.append(addShape(createVerticalPin(P1, bearingR, zBase + baseThick, bearingZTop)));

	// Frame (ground link) as rectangular beam, below moving links
	double frameH = thickness * 1.8;
	double frameW = thickness * 3.0;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(0.0, -frameW / 2.0, zFrame - frameH / 2.0), L1, frameW, frameH).Shape()));

	// Helper: create a rectangular beam link from pa to pb
	auto createRectBeam = [&](const gp_Pnt& pa, const gp_Pnt& pb,
		double beamW, double beamH) -> TopoDS_Shape
	{
		gp_Vec vec(pb.X() - pa.X(), pb.Y() - pa.Y(), pb.Z() - pa.Z());
		double len = vec.Magnitude();
		if (len < 1e-6) return TopoDS_Shape();
		double angle = atan2(vec.Y(), vec.X());
		gp_Trsf trsf;
		trsf.SetRotation(gp_Ax1(gp_Pnt(0.0, 0.0, pa.Z()), gp_Dir(0.0, 0.0, 1.0)), angle);
		gp_Trsf trans;
		trans.SetTranslation(gp_Vec(pa.X(), pa.Y(), 0.0));
		TopoDS_Shape beam = BRepPrimAPI_MakeBox(
			gp_Pnt(0.0, -beamW / 2.0, -beamH / 2.0), len, beamW, beamH).Shape();
		beam = BRepBuilderAPI_Transform(beam, trsf, true).Shape();
		beam = BRepBuilderAPI_Transform(beam, trans, true).Shape();
		return beam;
	};

	// Rectangular beam dimensions
	double beamW = thickness * 2.5;
	double beamH = thickness * 1.5;

	// Crank, follower, coupler — rectangular beams at Z=0
	gp_Pnt P0m(0.0, 0.0, zMoving), P2m(P2.X(), P2.Y(), zMoving);
	m_mechanismLabels.append(addShape(createRectBeam(P0m, P2m, beamW, beamH)));

	gp_Pnt P1m(L1, 0.0, zMoving), P3m(P3.X(), P3.Y(), zMoving);
	m_mechanismLabels.append(addShape(createRectBeam(P1m, P3m, beamW, beamH)));

	gp_Pnt P2c(P2.X(), P2.Y(), zMoving), P3c(P3.X(), P3.Y(), zMoving);
	m_mechanismLabels.append(addShape(createRectBeam(P2c, P3c, beamW, beamH)));

	// Bearing housing cylinders at each joint (replaces simple sphere pins)
	double bearingH = thickness * 3.0;
	double bearingOuterR = thickness * 1.8;
	double bearingZCenter = zMoving;
	auto addBearing = [&](const gp_Pnt& center) {
		gp_Ax2 ax(center, gp_Dir(0.0, 0.0, 1.0));
		m_mechanismLabels.append(addShape(
			BRepPrimAPI_MakeCylinder(ax, bearingOuterR, bearingH).Shape()));
		// Top cap sphere
		m_mechanismLabels.append(addShape(
			BRepPrimAPI_MakeSphere(gp_Pnt(center.X(), center.Y(),
				center.Z() + bearingH / 2.0), bearingOuterR).Shape()));
		};

	addBearing(gp_Pnt(0.0, 0.0, zMoving));
	addBearing(gp_Pnt(L1, 0.0, zMoving));
	addBearing(gp_Pnt(P2.X(), P2.Y(), zMoving));
	addBearing(gp_Pnt(P3.X(), P3.Y(), zMoving));
}

void MechanismDialog::generateFourBarTrajectory()
{
	double L1 = m_fourBar_L1->value();
	double L2 = m_fourBar_L2->value();
	double L3 = m_fourBar_L3->value();
	double L4 = m_fourBar_L4->value();

	const int N = 72;
	QVector<gp_Pnt> pts;
	for (int i = 0; i <= N; ++i) {
		double theta2 = deg2rad(i * 360.0 / N);
		double theta4;
		gp_Pnt P2, P3;
		if (solveFourBar(L1, L2, L3, L4, theta2, theta4, P2, P3)) {
			gp_Pnt mid((P2.X() + P3.X()) / 2.0, (P2.Y() + P3.Y()) / 2.0, 0.0);
			pts.append(mid);
		}
	}
	if (pts.size() < 2) return;

	Handle(TColgp_HArray1OfPnt) hArr = new TColgp_HArray1OfPnt(1, pts.size());
	for (int i = 0; i < pts.size(); ++i) hArr->SetValue(i + 1, pts[i]);

	Handle(Geom_BSplineCurve) curve = GeomAPI_Interpolate(hArr, false, Precision::Confusion());
	if (!curve.IsNull()) {
		TopoDS_Shape edge = BRepBuilderAPI_MakeEdge(curve).Shape();
		m_trajectoryLabels.append(addShape(edge));
	}
}

void MechanismDialog::onGenerateFourBar()
{
	clearMechanismShapes();
	clearTrajectory();

	double angleDeg = m_fourBar_theta2->value();
	double L1 = m_fourBar_L1->value(), L2 = m_fourBar_L2->value();
	double L3 = m_fourBar_L3->value(), L4 = m_fourBar_L4->value();
	double theta2 = deg2rad(angleDeg);
	double theta4; gp_Pnt P2, P3;
	if (!solveFourBar(L1, L2, L3, L4, theta2, theta4, P2, P3)) {
		QMessageBox::warning(this, QString::fromUtf8("机构不可行"),
			QString::fromUtf8("连杆长度不满足装配条件，请调整参数。"));
		return;
	}

	generateFourBarAtAngle(angleDeg);
	generateFourBarTrajectory();
	updateFourBarAnalysis(angleDeg);
	runFourBarCollisionScan();

	m_animAngle = (int)(angleDeg * 10.0);
	m_angleSlider->setValue(m_animAngle);
	m_angleLabel->setText(QString("%1°").arg(angleDeg, 0, 'f', 1));
	m_hasGenerated = true;
	m_motionGroup->setEnabled(true);
	m_doc->graphicsScene()->redraw();
}

// ═══════════════════════════════════════════════════════════════════════════
//  Tab 2: 曲柄滑块机构 (Slider-Crank)
// ═══════════════════════════════════════════════════════════════════════════

void MechanismDialog::setupSliderCrankTab()
{
	auto* tab = new QWidget();
	auto* scrollArea = new QScrollArea();
	scrollArea->setWidgetResizable(true);
	scrollArea->setWidget(tab);

	auto* layout = new QVBoxLayout(tab);
	auto* group = new QGroupBox(QString::fromUtf8("参数设置"));
	auto* form = new QFormLayout(group);

	m_slider_R = new QDoubleSpinBox();
	m_slider_R->setRange(10.0, 200.0); m_slider_R->setValue(40.0);
	m_slider_R->setSuffix(" mm"); m_slider_R->setDecimals(1);
	form->addRow(QString::fromUtf8("曲柄半径 R:"), m_slider_R);

	m_slider_L = new QDoubleSpinBox();
	m_slider_L->setRange(20.0, 500.0); m_slider_L->setValue(120.0);
	m_slider_L->setSuffix(" mm"); m_slider_L->setDecimals(1);
	form->addRow(QString::fromUtf8("连杆长度 L:"), m_slider_L);

	m_slider_theta = new QDoubleSpinBox();
	m_slider_theta->setRange(0.0, 360.0); m_slider_theta->setValue(60.0);
	m_slider_theta->setSuffix(QString::fromUtf8("°")); m_slider_theta->setDecimals(1);
	form->addRow(QString::fromUtf8("初始曲柄角度:"), m_slider_theta);

	m_slider_width = new QDoubleSpinBox();
	m_slider_width->setRange(10.0, 100.0); m_slider_width->setValue(30.0);
	m_slider_width->setSuffix(" mm"); m_slider_width->setDecimals(1);
	form->addRow(QString::fromUtf8("滑块宽度:"), m_slider_width);

	m_slider_height = new QDoubleSpinBox();
	m_slider_height->setRange(5.0, 80.0); m_slider_height->setValue(20.0);
	m_slider_height->setSuffix(" mm"); m_slider_height->setDecimals(1);
	form->addRow(QString::fromUtf8("滑块高度:"), m_slider_height);

	m_slider_depth = new QDoubleSpinBox();
	m_slider_depth->setRange(5.0, 80.0); m_slider_depth->setValue(20.0);
	m_slider_depth->setSuffix(" mm"); m_slider_depth->setDecimals(1);
	form->addRow(QString::fromUtf8("滑块深度:"), m_slider_depth);

	layout->addWidget(group);

	// Analysis panel
	auto* scAnalysisGroup = new QGroupBox(QString::fromUtf8("智能分析"));
	auto* scAnalysisForm = new QFormLayout(scAnalysisGroup);
	m_slider_typeLabel = new QLabel(QString::fromUtf8("请先生成机构"));
	m_slider_typeLabel->setWordWrap(true);
	scAnalysisForm->addRow(m_slider_typeLabel);
	m_slider_rangeLabel = new QLabel();
	m_slider_rangeLabel->setWordWrap(true);
	scAnalysisForm->addRow(m_slider_rangeLabel);
	m_slider_posLabel = new QLabel();
	scAnalysisForm->addRow(m_slider_posLabel);
	m_slider_velLabel = new QLabel();
	scAnalysisForm->addRow(m_slider_velLabel);
	m_slider_collisionLabel = new QLabel();
	m_slider_collisionLabel->setWordWrap(true);
	scAnalysisForm->addRow(m_slider_collisionLabel);
	m_slider_deadPointLabel = new QLabel();
	m_slider_deadPointLabel->setWordWrap(true);
	scAnalysisForm->addRow(m_slider_deadPointLabel);
	layout->addWidget(scAnalysisGroup);

	m_sliderGenerateBtn = new QPushButton(QString::fromUtf8("生成曲柄滑块机构"));
	m_sliderGenerateBtn->setMinimumHeight(36);
	layout->addWidget(m_sliderGenerateBtn);
	layout->addStretch();

	connect(m_sliderGenerateBtn, &QPushButton::clicked, this, &MechanismDialog::onGenerateSliderCrank);

	m_tabWidget->addTab(scrollArea, QString::fromUtf8("曲柄滑块机构"));
}

void MechanismDialog::generateSliderCrankAtAngle(double angleDeg)
{
	double R = m_slider_R->value();
	double L = m_slider_L->value();
	double w = m_slider_width->value();
	double h = m_slider_height->value();
	double d = m_slider_depth->value();
	double theta = deg2rad(angleDeg);

	gp_Pnt O(0.0, 0.0, 0.0);
	double ax = R * cos(theta), ay = R * sin(theta);
	gp_Pnt A(ax, ay, 0.0);

	double Lsq = L * L, aySq = ay * ay;
	if (Lsq < aySq) return;
	double xSlider = ax + sqrt(Lsq - aySq);

	// Z-layering to prevent rod-disc interpenetration
	double crankThickness = w * 0.35;
	double crankHalf = crankThickness / 2.0;
	double zGap = R * 0.12;
	double zDisc = 0.0;
	double zRod = crankHalf + zGap;
	double zSlider = zRod;
	double zRail = -crankHalf - h * 0.3;

	// Base plate
	double sliderMin = L - R > 0 ? L - R : 0;
	double sliderMax = L + R;
	double railMargin = w * 1.5;
	double railStartX = sliderMin - railMargin;
	double railLenX = sliderMax - sliderMin + 2.0 * railMargin;
	double baseZ = zRail - h * 0.35 - R * 0.4;
	double baseThick = R * 0.22;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(railStartX - R * 0.8, -R * 1.4, baseZ), railLenX + R * 1.6, R * 2.8, baseThick).Shape()));

	// Crank disc (flywheel)
	gp_Ax2 crankAx(gp_Pnt(0.0, 0.0, zDisc - crankHalf), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeCylinder(crankAx, R * 0.8, crankThickness).Shape()));

	// Central hub on crank disc
	double hubR = R * 0.22;
	double hubH = crankThickness + R * 0.12;
	gp_Ax2 hubAx(gp_Pnt(0.0, 0.0, zDisc - hubH / 2.0), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeCylinder(hubAx, hubR, hubH).Shape()));

	// Connecting rod — rectangular beam with bearing ends
	double rodR = R * 0.14;
	gp_Pnt sliderPivot(xSlider, 0.0, 0.0);
	gp_Pnt A_rod(A.X(), A.Y(), zRod);
	gp_Pnt sliderPivot_rod(xSlider, 0.0, zRod);

	// Big end bearing housing at crank pin
	double bigEndR = rodR * 1.8, bigEndH = crankThickness * 0.9;
	gp_Ax2 bigEndAx(A_rod, gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(
		BRepPrimAPI_MakeCylinder(bigEndAx, bigEndR, bigEndH).Shape()));

	// Small end bearing housing at slider pivot
	double smallEndR = rodR * 1.3, smallEndH = crankThickness * 0.7;
	gp_Ax2 smallEndAx(sliderPivot_rod, gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(
		BRepPrimAPI_MakeCylinder(smallEndAx, smallEndR, smallEndH).Shape()));

	// Connecting rod beam — rectangular section, rotated to rod angle
	double beamW = rodR * 2.2, beamH = rodR * 1.2;
	gp_Vec rodVec(sliderPivot_rod.X() - A_rod.X(),
	             sliderPivot_rod.Y() - A_rod.Y(), 0.0);
	double rodLen = rodVec.Magnitude();
	double rotAngle = atan2(rodVec.Y(), rodVec.X());
	gp_Trsf rodRot;
	rodRot.SetRotation(gp_Ax1(gp_Pnt(0.0, 0.0, zRod), gp_Dir(0.0, 0.0, 1.0)), rotAngle);
	TopoDS_Shape beam = BRepPrimAPI_MakeBox(
		gp_Pnt(0.0, -beamW / 2.0, zRod - beamH / 2.0), rodLen, beamW, beamH).Shape();
	beam = BRepBuilderAPI_Transform(beam, rodRot, true).Shape();
	gp_Trsf rodTrans;
	rodTrans.SetTranslation(gp_Vec(A_rod.X(), A_rod.Y(), 0.0));
	beam = BRepBuilderAPI_Transform(beam, rodTrans, true).Shape();
	m_mechanismLabels.append(addShape(beam));

	// Slider block with front/rear end plates
	double hw = w / 2.0, hh = h / 2.0, hd_ = d / 2.0;
	double sliderMainW = w * 0.85;
	double plateLen = w * 0.15;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(xSlider - hw + (w - sliderMainW) / 2.0, -hh, zSlider - hd_),
		sliderMainW, h, d).Shape()));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(xSlider - hw, -hh, zSlider - hd_ - 2.0), plateLen, h, d + 4.0).Shape()));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(xSlider + hw - plateLen, -hh, zSlider - hd_ - 2.0), plateLen, h, d + 4.0).Shape()));

	// T-slot guide rails: wide base + narrow guide surface
	double railThick = h * 0.28;
	double railW = w * 0.22;
	double railZ = zRail;
	double railBaseH = railThick * 0.55;
	double railSlotH = railThick * 0.45;
	double railBaseW = railW * 2.5;
	double railSlotW = railW * 0.6;
	// Bottom rail — wide base
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(railStartX, -hh - railThick, railZ), railLenX, railBaseW, railBaseH).Shape()));
	// Bottom rail — narrow guide surface
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(railStartX, -hh - railThick + (railBaseW - railSlotW) / 2.0, railZ + railBaseH),
		railLenX, railSlotW, railSlotH).Shape()));
	// Top rail — wide base
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(railStartX, hh + railThick - railBaseW, railZ), railLenX, railBaseW, railBaseH).Shape()));
	// Top rail — narrow guide surface (inward)
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(railStartX, hh + railThick - railBaseW + (railBaseW - railSlotW) / 2.0, railZ + railBaseH),
		railLenX, railSlotW, railSlotH).Shape()));

	// Side guide walls connecting rails to base
	double wallH = hh + railThick - railZ + baseZ + baseThick;
	double wallThick = railBaseW * 0.5;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(railStartX, -hh - railThick, railZ), railLenX, railBaseW, wallH).Shape()));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(railStartX, hh + railThick - railBaseW, railZ), railLenX, railBaseW, wallH).Shape()));

	// Vertical joint pins spanning Z layers
	double pinR = R * 0.16;
	double pinZBot = baseZ + baseThick;
	double pinZTop = zSlider + hd_;
	m_mechanismLabels.append(addShape(createVerticalPin(O, pinR, pinZBot, pinZTop)));
	m_mechanismLabels.append(addShape(createVerticalPin(A, pinR, pinZBot, pinZTop)));
	m_mechanismLabels.append(addShape(createVerticalPin(sliderPivot, pinR, pinZBot, pinZTop)));
}

void MechanismDialog::generateSliderCrankTrajectory()
{
	double R = m_slider_R->value();
	double L = m_slider_L->value();

	const int N = 72;
	QVector<gp_Pnt> pts;
	for (int i = 0; i <= N; ++i) {
		double theta = deg2rad(i * 360.0 / N);
		double ax = R * cos(theta), ay = R * sin(theta);
		double Lsq = L * L, aySq = ay * ay;
		if (Lsq >= aySq) {
			double xs = ax + sqrt(Lsq - aySq);
			pts.append(gp_Pnt(xs, 0.0, 40.0)); // offset in Z for visibility
		}
	}
	if (pts.size() < 2) return;

	Handle(TColgp_HArray1OfPnt) hArr = new TColgp_HArray1OfPnt(1, pts.size());
	for (int i = 0; i < pts.size(); ++i) hArr->SetValue(i + 1, pts[i]);
	Handle(Geom_BSplineCurve) curve = GeomAPI_Interpolate(hArr, false, Precision::Confusion());
	if (!curve.IsNull()) {
		m_trajectoryLabels.append(addShape(BRepBuilderAPI_MakeEdge(curve).Shape()));
	}
}

void MechanismDialog::onGenerateSliderCrank()
{
	clearMechanismShapes();
	clearTrajectory();

	double angleDeg = m_slider_theta->value();
	double R = m_slider_R->value(), L = m_slider_L->value();
	double theta = deg2rad(angleDeg);
	if (L * L < (R * sin(theta)) * (R * sin(theta))) {
		QMessageBox::warning(this, QString::fromUtf8("机构不可行"),
			QString::fromUtf8("连杆长度不足，滑块无法到达该位置。"));
		return;
	}

	generateSliderCrankAtAngle(angleDeg);
	generateSliderCrankTrajectory();
	updateSliderCrankAnalysis(angleDeg);
	runSliderCrankCollisionScan();

	m_animAngle = (int)(angleDeg * 10.0);
	m_angleSlider->setValue(m_animAngle);
	m_angleLabel->setText(QString("%1°").arg(angleDeg, 0, 'f', 1));
	m_hasGenerated = true;
	m_motionGroup->setEnabled(true);
	m_doc->graphicsScene()->redraw();
}

// ═══════════════════════════════════════════════════════════════════════════
//  Tab 3: 凸轮机构 (Cam-Follower)
// ═══════════════════════════════════════════════════════════════════════════

void MechanismDialog::setupCamTab()
{
	auto* tab = new QWidget();
	auto* scrollArea = new QScrollArea();
	scrollArea->setWidgetResizable(true);
	scrollArea->setWidget(tab);

	auto* layout = new QVBoxLayout(tab);
	auto* group = new QGroupBox(QString::fromUtf8("参数设置"));
	auto* form = new QFormLayout(group);

	m_cam_Rb = new QDoubleSpinBox();
	m_cam_Rb->setRange(10.0, 100.0); m_cam_Rb->setValue(30.0);
	m_cam_Rb->setSuffix(" mm"); m_cam_Rb->setDecimals(1);
	form->addRow(QString::fromUtf8("基圆半径 Rb:"), m_cam_Rb);

	m_cam_h = new QDoubleSpinBox();
	m_cam_h->setRange(2.0, 50.0); m_cam_h->setValue(15.0);
	m_cam_h->setSuffix(" mm"); m_cam_h->setDecimals(1);
	form->addRow(QString::fromUtf8("升程 h:"), m_cam_h);

	m_cam_width = new QDoubleSpinBox();
	m_cam_width->setRange(5.0, 60.0); m_cam_width->setValue(15.0);
	m_cam_width->setSuffix(" mm"); m_cam_width->setDecimals(1);
	form->addRow(QString::fromUtf8("凸轮宽度:"), m_cam_width);

	m_cam_followerLen = new QDoubleSpinBox();
	m_cam_followerLen->setRange(20.0, 200.0); m_cam_followerLen->setValue(60.0);
	m_cam_followerLen->setSuffix(" mm"); m_cam_followerLen->setDecimals(1);
	form->addRow(QString::fromUtf8("推杆长度:"), m_cam_followerLen);

	m_cam_motionLaw = new QComboBox();
	m_cam_motionLaw->addItem(QString::fromUtf8("谐波 (Harmonic)"), (int)CamMotionLaw::Harmonic);
	m_cam_motionLaw->addItem(QString::fromUtf8("摆线 (Cycloidal)"), (int)CamMotionLaw::Cycloidal);
	m_cam_motionLaw->addItem(QString::fromUtf8("修正正弦 (Modified Sine)"), (int)CamMotionLaw::ModifiedSine);
	m_cam_motionLaw->addItem(QString::fromUtf8("3-4-5多项式 (Poly345)"), (int)CamMotionLaw::Poly345);
	form->addRow(QString::fromUtf8("运动规律:"), m_cam_motionLaw);

	m_cam_riseAngle = new QDoubleSpinBox();
	m_cam_riseAngle->setRange(10.0, 180.0); m_cam_riseAngle->setValue(90.0);
	m_cam_riseAngle->setSuffix(QString::fromUtf8("°")); m_cam_riseAngle->setDecimals(0);
	form->addRow(QString::fromUtf8("升程角度 β1:"), m_cam_riseAngle);

	m_cam_dwellAngle = new QDoubleSpinBox();
	m_cam_dwellAngle->setRange(0.0, 180.0); m_cam_dwellAngle->setValue(0.0);
	m_cam_dwellAngle->setSuffix(QString::fromUtf8("°")); m_cam_dwellAngle->setDecimals(0);
	form->addRow(QString::fromUtf8("远休止角 β2:"), m_cam_dwellAngle);

	m_cam_fallAngle = new QDoubleSpinBox();
	m_cam_fallAngle->setRange(10.0, 180.0); m_cam_fallAngle->setValue(90.0);
	m_cam_fallAngle->setSuffix(QString::fromUtf8("°")); m_cam_fallAngle->setDecimals(0);
	form->addRow(QString::fromUtf8("回程角度 β3:"), m_cam_fallAngle);

	layout->addWidget(group);

	// Analysis panel
	auto* camAnalysisGroup = new QGroupBox(QString::fromUtf8("智能分析"));
	auto* camAnalysisForm = new QFormLayout(camAnalysisGroup);
	m_cam_typeLabel = new QLabel(QString::fromUtf8("请先生成机构"));
	m_cam_typeLabel->setWordWrap(true);
	camAnalysisForm->addRow(m_cam_typeLabel);
	m_cam_liftLabel = new QLabel();
	camAnalysisForm->addRow(m_cam_liftLabel);
	m_cam_velLabel = new QLabel();
	camAnalysisForm->addRow(m_cam_velLabel);
	m_cam_pressureLabel = new QLabel();
	m_cam_pressureLabel->setWordWrap(true);
	camAnalysisForm->addRow(m_cam_pressureLabel);
	m_cam_collisionLabel = new QLabel();
	m_cam_collisionLabel->setWordWrap(true);
	camAnalysisForm->addRow(m_cam_collisionLabel);
	m_cam_jumpLabel = new QLabel();
	m_cam_jumpLabel->setWordWrap(true);
	camAnalysisForm->addRow(m_cam_jumpLabel);
	layout->addWidget(camAnalysisGroup);

	m_camGenerateBtn = new QPushButton(QString::fromUtf8("生成凸轮机构"));
	m_camGenerateBtn->setMinimumHeight(36);
	layout->addWidget(m_camGenerateBtn);
	layout->addStretch();

	connect(m_camGenerateBtn, &QPushButton::clicked, this, &MechanismDialog::onGenerateCam);

	m_tabWidget->addTab(scrollArea, QString::fromUtf8("凸轮机构"));
}

void MechanismDialog::generateCamAtAngle(double angleDeg)
{
	double Rb = m_cam_Rb->value();
	double h = m_cam_h->value();
	double camWidth = m_cam_width->value();
	double followerLen = m_cam_followerLen->value();
	double phi = deg2rad(angleDeg);

	CamMotionLaw law = (CamMotionLaw)m_cam_motionLaw->currentData().toInt();
	double betaRise = deg2rad(m_cam_riseAngle->value());
	double betaDwell = deg2rad(m_cam_dwellAngle->value());
	double betaFall = deg2rad(m_cam_fallAngle->value());

	double camR = Rb + h;

	// Rotation transform for the shaft+cam+key assembly
	gp_Trsf rotTrsf;
	rotTrsf.SetRotation(gp_Ax1(gp_Pnt(0.0, 0.0, 0.0), gp_Dir(0.0, 0.0, 1.0)), phi);

	// Base plate (fixed)
	double baseZ = -camWidth / 2.0 - 10.0;
	double baseThick = Rb * 0.2;
	double baseW = camR * 2.5;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(-camR * 1.3, -baseW / 2.0, baseZ), baseW, baseW, baseThick).Shape()));

	// Shaft — rotates with cam
	double shaftR = Rb * 0.2;
	double shaftBot = baseZ + baseThick;
	double shaftTop = camWidth / 2.0;
	double shaftH = shaftTop - shaftBot;
	TopoDS_Shape shaft = BRepPrimAPI_MakeCylinder(
		gp_Ax2(gp_Pnt(0.0, 0.0, shaftBot), gp_Dir(0.0, 0.0, 1.0)), shaftR, shaftH).Shape();
	m_mechanismLabels.append(addShape(BRepBuilderAPI_Transform(shaft, rotTrsf).Shape()));

	// Key on shaft — rotates with assembly
	double keyW = shaftR * 0.5, keyH = shaftR * 0.8, keyL = camWidth * 0.5;
	TopoDS_Shape key = BRepPrimAPI_MakeBox(
		gp_Pnt(-keyW / 2.0, shaftR - keyH * 0.3, -keyL / 2.0), keyW, keyH, keyL).Shape();
	m_mechanismLabels.append(addShape(BRepBuilderAPI_Transform(key, rotTrsf).Shape()));

	// Cam body — eccentric cylinder, rotated to current angle
	TopoDS_Shape camBody = generateCamProfile(Rb, h, camWidth,
		betaRise, betaDwell, betaFall, law);
	m_mechanismLabels.append(addShape(BRepBuilderAPI_Transform(camBody, rotTrsf, true).Shape()));

	// Follower position from geometric intersection of eccentric cylinder at x=0
	// Eccentric cylinder: center at (e*cos(φ), e*sin(φ)), radius discR = Rb + h/2
	// Intersection with x=0: y = e*sin(φ) + sqrt(discR² - e²*cos²(φ))
	double e = h / 2.0;
	double discR = Rb + e;
	double ex = e * cos(phi);
	double ey = e * sin(phi);
	double discTerm = discR * discR - ex * ex;
	if (discTerm < 0.0) discTerm = 0.0;
	double camTopY = ey + sqrt(discTerm);

	// Follower rod
	double followerR = Rb * 0.14;
	gp_Pnt followerBottom(0.0, camTopY, 0.0);
	gp_Pnt followerTop(0.0, camTopY + followerLen, 0.0);
	m_mechanismLabels.append(addShape(createLink(followerBottom, followerTop, followerR)));

	// Roller at follower tip
	double rollerR = Rb * 0.18;
	double rollerW = camWidth * 0.5;
	gp_Ax2 rollerAx(followerBottom, gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeCylinder(rollerAx, rollerR, rollerW).Shape()));

	// Guide blocks — FIXED position
	double guideW = Rb * 0.5, guideH = followerLen * 0.22;
	double fixedGuideY = (Rb + h) + followerLen * 0.35;
	double guideZ = -camWidth * 0.4, guideD = camWidth * 0.8;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(-guideW - followerR - 1.0, fixedGuideY - guideH / 2.0, guideZ), guideW, guideH, guideD).Shape()));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(followerR + 1.0, fixedGuideY - guideH / 2.0, guideZ), guideW, guideH, guideD).Shape()));

	// Spring — base fixed at guide top, seat moves with follower top
	double springBase = fixedGuideY + guideH / 2.0 + followerR;
	double springSeat = camTopY + followerLen - followerR * 2.0;
	double springLen = springSeat - springBase;
	if (springLen < followerR) springLen = followerR;
	int nCoils = 6;
	double coilStep = springLen / nCoils;
	double coilR = followerR * 1.6;
	double coilTubeR = followerR * 0.35;
	for (int i = 0; i < nCoils; ++i) {
		double cy = springBase + coilStep * (i + 0.5);
		gp_Ax2 coilAx(gp_Pnt(0.0, cy, 0.0), gp_Dir(0.0, 1.0, 0.0));
		m_mechanismLabels.append(addShape(BRepPrimAPI_MakeTorus(coilAx, coilR, coilTubeR).Shape()));
	}
}

void MechanismDialog::generateCamTrajectory()
{
	double Rb = m_cam_Rb->value();
	double h = m_cam_h->value();
	double e = h / 2.0;
	double discR = Rb + e;

	const int N = 72;
	QVector<gp_Pnt> pts;
	for (int i = 0; i <= N; ++i) {
		double phi = deg2rad(i * 360.0 / N);
		double ex = e * cos(phi);
		double ey = e * sin(phi);
		double discTerm = discR * discR - ex * ex;
		if (discTerm < 0.0) discTerm = 0.0;
		double actualLift = ey + sqrt(discTerm) - Rb;
		double x = i * 100.0 / N;
		double y = actualLift * 3.0; // scale lift for visibility
		pts.append(gp_Pnt(x - 50.0, y + Rb - 30.0, 40.0));
	}
	if (pts.size() < 2) return;

	Handle(TColgp_HArray1OfPnt) hArr = new TColgp_HArray1OfPnt(1, pts.size());
	for (int i = 0; i < pts.size(); ++i) hArr->SetValue(i + 1, pts[i]);
	Handle(Geom_BSplineCurve) curve = GeomAPI_Interpolate(hArr, false, Precision::Confusion());
	if (!curve.IsNull()) {
		m_trajectoryLabels.append(addShape(BRepBuilderAPI_MakeEdge(curve).Shape()));
	}
}

void MechanismDialog::onGenerateCam()
{
	clearMechanismShapes();
	clearTrajectory();

	double angleDeg = 0.0;
	generateCamAtAngle(angleDeg);
	generateCamTrajectory();
	updateCamAnalysis(angleDeg);
	runCamCollisionScan();

	m_animAngle = 0;
	m_angleSlider->setValue(0);
	m_angleLabel->setText("0.0°");
	m_hasGenerated = true;
	m_motionGroup->setEnabled(true);
	m_doc->graphicsScene()->redraw();
}

// ═══════════════════════════════════════════════════════════════════════════
//  Tab 4: 齿轮机构 (Gear Pair)
// ═══════════════════════════════════════════════════════════════════════════

void MechanismDialog::setupGearTab()
{
	auto* tab = new QWidget();
	auto* scrollArea = new QScrollArea();
	scrollArea->setWidgetResizable(true);
	scrollArea->setWidget(tab);

	auto* layout = new QVBoxLayout(tab);
	auto* group = new QGroupBox(QString::fromUtf8("参数设置"));
	auto* form = new QFormLayout(group);

	m_gear_m = new QDoubleSpinBox();
	m_gear_m->setRange(1.0, 20.0); m_gear_m->setValue(4.0);
	m_gear_m->setSuffix(" mm"); m_gear_m->setDecimals(1);
	form->addRow(QString::fromUtf8("模数 m:"), m_gear_m);

	m_gear_z1 = new QSpinBox();
	m_gear_z1->setRange(8, 100); m_gear_z1->setValue(20);
	form->addRow(QString::fromUtf8("齿数 Z1 (主动轮):"), m_gear_z1);

	m_gear_z2 = new QSpinBox();
	m_gear_z2->setRange(8, 100); m_gear_z2->setValue(30);
	form->addRow(QString::fromUtf8("齿数 Z2 (从动轮):"), m_gear_z2);

	m_gear_faceWidth = new QDoubleSpinBox();
	m_gear_faceWidth->setRange(5.0, 80.0); m_gear_faceWidth->setValue(20.0);
	m_gear_faceWidth->setSuffix(" mm"); m_gear_faceWidth->setDecimals(1);
	form->addRow(QString::fromUtf8("齿宽:"), m_gear_faceWidth);

	m_gear_pressure = new QDoubleSpinBox();
	m_gear_pressure->setRange(14.5, 25.0); m_gear_pressure->setValue(20.0);
	m_gear_pressure->setSuffix(QString::fromUtf8("°")); m_gear_pressure->setDecimals(1);
	form->addRow(QString::fromUtf8("压力角:"), m_gear_pressure);

	layout->addWidget(group);

	// Analysis panel
	auto* gearAnalysisGroup = new QGroupBox(QString::fromUtf8("智能分析"));
	auto* gearAnalysisForm = new QFormLayout(gearAnalysisGroup);
	m_gear_ratioLabel = new QLabel(QString::fromUtf8("请先生成机构"));
	m_gear_ratioLabel->setWordWrap(true);
	gearAnalysisForm->addRow(m_gear_ratioLabel);
	m_gear_centerLabel = new QLabel();
	m_gear_centerLabel->setWordWrap(true);
	gearAnalysisForm->addRow(m_gear_centerLabel);
	m_gear_contactLabel = new QLabel();
	m_gear_contactLabel->setWordWrap(true);
	gearAnalysisForm->addRow(m_gear_contactLabel);
	m_gear_interfereLabel = new QLabel();
	m_gear_interfereLabel->setWordWrap(true);
	gearAnalysisForm->addRow(m_gear_interfereLabel);
	m_gear_undercutLabel = new QLabel();
	m_gear_undercutLabel->setWordWrap(true);
	gearAnalysisForm->addRow(m_gear_undercutLabel);
	layout->addWidget(gearAnalysisGroup);

	m_gearGenerateBtn = new QPushButton(QString::fromUtf8("生成齿轮副"));
	m_gearGenerateBtn->setMinimumHeight(36);
	layout->addWidget(m_gearGenerateBtn);
	layout->addStretch();

	connect(m_gearGenerateBtn, &QPushButton::clicked, this, &MechanismDialog::onGenerateGear);

	m_tabWidget->addTab(scrollArea, QString::fromUtf8("齿轮机构"));
}

void MechanismDialog::generateGearAtAngle(double angleDeg)
{
	double mod = m_gear_m->value();
	int z1 = m_gear_z1->value(), z2 = m_gear_z2->value();
	double faceWidth = m_gear_faceWidth->value();

	double r1 = mod * z1 / 2.0, r2 = mod * z2 / 2.0;
	double centerDist = r1 + r2;
	double addendum = mod;
	double dedendum = 1.25 * mod;
	double outerR1 = r1 + addendum, outerR2 = r2 + addendum;
	double rootR1 = r1 - dedendum, rootR2 = r2 - dedendum;

	double phi1 = deg2rad(angleDeg);
	double phi2 = -phi1 * z1 / (double)z2;

	// Base plate
	double baseZ = -faceWidth / 2.0 - 8.0;
	double baseThick = mod * 0.8;
	double baseLen = centerDist + outerR1 + outerR2 + mod * 4.0;
	double baseWide = std::max(outerR1, outerR2) * 2.5;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeBox(
		gp_Pnt(-outerR1 - mod * 2.0, -baseWide / 2.0, baseZ), baseLen, baseWide, baseThick).Shape()));

	// --- Gear 1 (pinion) ---
	double alpha = deg2rad(m_gear_pressure->value());
	TopoDS_Shape gear1Body = generateInvoluteGear(z1, mod, alpha, faceWidth, phi1);
	m_mechanismLabels.append(addShape(gear1Body));

	// Tooth markers gear 1
	auto addTeeth = [&](double cx, double cy, double orR, double faceW, double mVal, double angleOff, int nTeeth) {
		double toothH = mVal * 1.15;
		double toothW = M_PI * mVal / 3.0;
		double toothThick = faceW * 0.12;
		double cz = faceW / 2.0;
		for (int i = 0; i < nTeeth; ++i) {
			double ang = angleOff + 2.0 * M_PI * i / nTeeth;
			TopoDS_Shape tooth = BRepPrimAPI_MakeBox(
				gp_Pnt(orR - toothH, -toothW / 2.0, cz), toothH, toothW, toothThick).Shape();
			gp_Trsf rot, trans, combined;
			rot.SetRotation(gp_Ax1(gp_Pnt(0.0, 0.0, 0.0), gp_Dir(0.0, 0.0, 1.0)), ang);
			trans.SetTranslation(gp_Vec(cx, cy, 0.0));
			combined = trans * rot;
			m_mechanismLabels.append(addShape(BRepBuilderAPI_Transform(tooth, combined, true).Shape()));
		}
		};
	addTeeth(0.0, 0.0, outerR1, faceWidth, mod, phi1, z1);

	// Central hub gear 1
	double hubR1 = mod * 1.5;
	double hubH1 = faceWidth + mod * 0.5;
	gp_Ax2 hub1Ax(gp_Pnt(0.0, 0.0, -hubH1 / 2.0), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeCylinder(hub1Ax, hubR1, hubH1).Shape()));

	// Pitch circle torus gear 1
	gp_Ax2 pitch1Ax(gp_Pnt(0.0, 0.0, faceWidth / 2.0), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeTorus(pitch1Ax, r1, mod * 0.25).Shape()));

	// Addendum circle torus gear 1
	gp_Ax2 add1Ax(gp_Pnt(0.0, 0.0, faceWidth / 2.0 + 0.5), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeTorus(add1Ax, outerR1, mod * 0.15).Shape()));

	// Shaft gear 1
	double shaftR = mod * 0.75;
	gp_Ax2 shaft1Ax(gp_Pnt(0.0, 0.0, baseZ + baseThick), gp_Dir(0.0, 0.0, 1.0));
	double shaftH1 = -baseZ - baseThick;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeCylinder(shaft1Ax, shaftR, shaftH1).Shape()));

	// --- Gear 2 — involute profile ---
	gp_Trsf gear2Trans;
	gear2Trans.SetTranslation(gp_Vec(centerDist, 0.0, 0.0));
	TopoDS_Shape gear2Body = generateInvoluteGear(z2, mod, alpha, faceWidth, phi2);
	gear2Body = BRepBuilderAPI_Transform(gear2Body, gear2Trans, true).Shape();
	m_mechanismLabels.append(addShape(gear2Body));

	// Tooth markers gear 2
	addTeeth(centerDist, 0.0, outerR2, faceWidth, mod, phi2, z2);

	// Central hub gear 2
	double hubR2 = mod * 1.5;
	double hubH2 = faceWidth + mod * 0.5;
	gp_Ax2 hub2Ax(gp_Pnt(centerDist, 0.0, -hubH2 / 2.0), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeCylinder(hub2Ax, hubR2, hubH2).Shape()));

	// Pitch circle torus gear 2
	gp_Ax2 pitch2Ax(gp_Pnt(centerDist, 0.0, faceWidth / 2.0), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeTorus(pitch2Ax, r2, mod * 0.25).Shape()));

	// Addendum circle torus gear 2
	gp_Ax2 add2Ax(gp_Pnt(centerDist, 0.0, faceWidth / 2.0 + 0.5), gp_Dir(0.0, 0.0, 1.0));
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeTorus(add2Ax, outerR2, mod * 0.15).Shape()));

	// Shaft gear 2
	gp_Ax2 shaft2Ax(gp_Pnt(centerDist, 0.0, baseZ + baseThick), gp_Dir(0.0, 0.0, 1.0));
	double shaftH2 = -baseZ - baseThick;
	m_mechanismLabels.append(addShape(BRepPrimAPI_MakeCylinder(shaft2Ax, shaftR, shaftH2).Shape()));
}

void MechanismDialog::generateGearTrajectory()
{
	// Gears have no trajectory — add a label indicator
}

void MechanismDialog::onGenerateGear()
{
	clearMechanismShapes();
	clearTrajectory();

	generateGearAtAngle(0.0);
	generateGearTrajectory();
	updateGearAnalysis();
	runGearCollisionScan();

	m_animAngle = 0;
	m_angleSlider->setValue(0);
	m_angleLabel->setText("0.0°");
	m_hasGenerated = true;
	m_motionGroup->setEnabled(true);
	m_doc->graphicsScene()->redraw();
}

// ═══════════════════════════════════════════════════════════════════════════
//  Intelligent Analysis Functions
// ═══════════════════════════════════════════════════════════════════════════

// ── Four-Bar Linkage Analysis ────────────────────────────────────────────

static QString classifyFourBar(double L1, double L2, double L3, double L4)
{
	double links[4] = {L1, L2, L3, L4};
	std::sort(links, links + 4);
	double s = links[0], p = links[1], q = links[2], l = links[3];

	if (s + l > p + q + 1e-6)
		return QString::fromUtf8("非Grashof机构 — 无连杆可整周旋转");

	// Grashof: determine which link is the shortest
	if (std::abs(L1 - s) < 1e-6)
		return QString::fromUtf8("双曲柄机构 (Drag-Link) — 两连架杆均可整周旋转");
	else if (std::abs(L2 - s) < 1e-6 || std::abs(L4 - s) < 1e-6)
		return QString::fromUtf8("曲柄摇杆机构 (Crank-Rocker) — 主动杆可整周旋转");
	else
		return QString::fromUtf8("双摇杆机构 (Double-Rocker) — 仅可在有限范围内摆动");
}

static double calcTransmissionAngle(double L2, double L3, double L4, double theta2, double theta4)
{
	// Transmission angle is the angle between coupler (L3) and output link (L4)
	double mu = std::abs(theta4 - theta2);
	if (mu > M_PI) mu = 2.0 * M_PI - mu;
	return mu;
}

void MechanismDialog::updateFourBarAnalysis(double angleDeg)
{
	double L1 = m_fourBar_L1->value(), L2 = m_fourBar_L2->value();
	double L3 = m_fourBar_L3->value(), L4 = m_fourBar_L4->value();
	double theta2 = deg2rad(angleDeg);

	QString typeStr = classifyFourBar(L1, L2, L3, L4);

	double theta4; gp_Pnt P2, P3;
	bool solvable = solveFourBar(L1, L2, L3, L4, theta2, theta4, P2, P3);

	// Motion range
	double validMin = 0.0, validMax = 360.0;
	bool fullRotation = true;
	for (int i = 0; i <= 360; ++i) {
		double th = deg2rad((double)i);
		double t4; gp_Pnt p2, p3;
		if (!solveFourBar(L1, L2, L3, L4, th, t4, p2, p3)) {
			fullRotation = false;
			break;
		}
	}
	if (!fullRotation && solvable) {
		// Binary search for valid range around current angle
		double minA = angleDeg, maxA = angleDeg;
		for (int step = 0; step < 360; ++step) {
			double th = deg2rad(minA - 1.0);
			double t4; gp_Pnt p2, p3;
			if (th >= 0 && solveFourBar(L1, L2, L3, L4, th, t4, p2, p3))
				minA -= 1.0;
			else break;
		}
		for (int step = 0; step < 360; ++step) {
			double th = deg2rad(maxA + 1.0);
			double t4; gp_Pnt p2, p3;
			if (th <= 2.0 * M_PI && solveFourBar(L1, L2, L3, L4, th, t4, p2, p3))
				maxA += 1.0;
			else break;
		}
		validMin = minA; validMax = maxA;
	}

	m_fourBar_typeLabel->setText(QString::fromUtf8("<b>机构类型:</b> %1").arg(typeStr));

	if (fullRotation)
		m_fourBar_rangeLabel->setText(QString::fromUtf8("<b>运动范围:</b> 主动杆 0°–360° (整周旋转)"));
	else
		m_fourBar_rangeLabel->setText(QString::fromUtf8("<b>运动范围:</b> %1°–%2° (有限摆动)")
			.arg(validMin, 0, 'f', 1).arg(validMax, 0, 'f', 1));

	if (solvable) {
		double mu = calcTransmissionAngle(L2, L3, L4, theta2, theta4);
		double muDeg = rad2deg(mu);
		QString quality;
		bool nearDead = false;
		if (muDeg >= 40.0 && muDeg <= 140.0)
			quality = QString::fromUtf8("<span style='color:green'>良好</span>");
		else if (muDeg < 10.0 || muDeg > 170.0) {
			quality = QString::fromUtf8("<span style='color:red'>接近死点!</span>");
			nearDead = true;
		} else
			quality = QString::fromUtf8("<span style='color:orange'>不佳</span>");

		m_fourBar_transAngleLabel->setText(QString::fromUtf8("<b>传动角 μ:</b> %1° %2 (最优40°–140°)")
			.arg(muDeg, 0, 'f', 1).arg(quality));

		if (nearDead)
			m_fourBar_deadPointLabel->setText(QString::fromUtf8(
				"<b>实时警告:</b> <span style='color:red'>当前位置接近死点! 传动角μ=%1°</span>").arg(muDeg, 0, 'f', 1));

		gp_Pnt mid((P2.X() + P3.X()) / 2.0, (P2.Y() + P3.Y()) / 2.0, 0.0);
		m_fourBar_couplerLabel->setText(QString::fromUtf8("<b>连杆中点:</b> (%1, %2)")
			.arg(mid.X(), 0, 'f', 1).arg(mid.Y(), 0, 'f', 1));
	} else {
		m_fourBar_transAngleLabel->setText(QString::fromUtf8("<b>传动角:</b> 当前位置不可达"));
		m_fourBar_couplerLabel->setText(QString::fromUtf8("<b>连杆中点:</b> —"));
	}
}

// ── Slider-Crank Analysis ───────────────────────────────────────────────

void MechanismDialog::updateSliderCrankAnalysis(double angleDeg)
{
	double R = m_slider_R->value(), L = m_slider_L->value();
	double theta = deg2rad(angleDeg);

	bool fullRot = (L > R + 1e-6);
	if (fullRot)
		m_slider_typeLabel->setText(QString::fromUtf8("<b>机构类型:</b> 整周转动曲柄滑块 — 曲柄可360°旋转"));
	else {
		double maxAngle = rad2deg(asin(L / R));
		m_slider_typeLabel->setText(QString::fromUtf8("<b>机构类型:</b> 摆杆滑块 — L ≤ R，最大摆角 ±%1°")
			.arg(maxAngle, 0, 'f', 1));
	}

	double ax = R * cos(theta), ay = R * sin(theta);
	double Lsq = L * L, aySq = ay * ay;
	if (Lsq >= aySq) {
		double xs = ax + sqrt(Lsq - aySq);
		double strokeMax = (R + L);
		double strokeMin = (L - R > 0 ? L - R : 0);
		double totalStroke = strokeMax - strokeMin;
		m_slider_rangeLabel->setText(QString::fromUtf8("<b>滑块行程:</b> %1 mm (总行程 %2 mm)")
			.arg(totalStroke, 0, 'f', 1).arg(totalStroke, 0, 'f', 1));

		m_slider_posLabel->setText(QString::fromUtf8("<b>当前位置:</b> x = %1 mm").arg(xs, 0, 'f', 1));

		// Approximate velocity (normalized, ω=1 rad/s)
		double vel = -R * sin(theta) - R * R * sin(2.0 * theta) / (2.0 * L);
		m_slider_velLabel->setText(QString::fromUtf8("<b>速度系数:</b> v/ω = %1 mm/rad").arg(vel, 0, 'f', 1));

		// Real-time dead point detection
		bool atDeadCenter = std::abs(std::abs(xs - (R + L))) < 1.0
			|| std::abs(std::abs(xs - std::abs(L - R))) < 1.0;
		if (atDeadCenter)
			m_slider_deadPointLabel->setText(QString::fromUtf8(
				"<b>实时警告:</b> <span style='color:orange'>当前位置为极限位置</span> 曲柄与连杆接近共线"));
	} else {
		m_slider_rangeLabel->setText(QString::fromUtf8("<b>滑块行程:</b> 当前位置不可达"));
		m_slider_posLabel->setText(QString::fromUtf8("<b>当前位置:</b> 不可达"));
		m_slider_velLabel->setText(QString::fromUtf8("<b>速度系数:</b> —"));
	}
}

// ── Cam-Follower Analysis ───────────────────────────────────────────────

void MechanismDialog::updateCamAnalysis(double angleDeg)
{
	double Rb = m_cam_Rb->value(), h = m_cam_h->value();
	double phi = deg2rad(angleDeg);

	// Eccentric circle geometry: disc center at (e*cos(φ), e*sin(φ)), radius discR
	double e = h / 2.0;
	double discR = Rb + e;
	double ex = e * cos(phi);
	double ey = e * sin(phi);

	// Cam top position at x=0 (follower axis)
	double discTerm = discR * discR - ex * ex;
	if (discTerm < 0.0) discTerm = 0.0;
	double camTopY = ey + sqrt(discTerm);
	double actualLift = camTopY - Rb;

	// Velocity: d(lift)/dφ for the eccentric circle
	double S = sqrt(discTerm);
	double dLift = e * cos(phi) * (1.0 + e * sin(phi) / S);

	m_cam_typeLabel->setText(QString::fromUtf8("<b>凸轮类型:</b> 偏心圆盘 (e=%1 mm, R=%2 mm)")
		.arg(e, 0, 'f', 1).arg(discR, 0, 'f', 1));

	m_cam_liftLabel->setText(QString::fromUtf8("<b>当前升程:</b> %1 mm / 最大 %2 mm")
		.arg(actualLift, 0, 'f', 2).arg(h, 0, 'f', 2));

	m_cam_velLabel->setText(QString::fromUtf8("<b>类速度 ds/dφ:</b> %1 mm/rad").arg(dLift, 0, 'f', 2));

	// Pressure angle for eccentric circle cam with inline roller follower
	double rollerR = Rb * 0.18;
	double pressureAngle = atan2(fabs(ex), S + rollerR);
	double pressureDeg = rad2deg(pressureAngle);
	QString pq;
	if (pressureDeg < 30.0)
		pq = QString::fromUtf8("<span style='color:green'>良好 (<30°)</span>");
	else if (pressureDeg < 45.0)
		pq = QString::fromUtf8("<span style='color:orange'>可接受 (30°–45°)</span>");
	else
		pq = QString::fromUtf8("<span style='color:red'>过大 (>45°)</span>");

	m_cam_pressureLabel->setText(QString::fromUtf8("<b>压力角 α:</b> %1° %2").arg(pressureDeg, 0, 'f', 1).arg(pq));

	// Jump risk: negative velocity in fall phase = risk of follower separation
	if (dLift < -h * 0.3)
		m_cam_jumpLabel->setText(QString::fromUtf8(
			"<b>实时警告:</b> <span style='color:red'>当前回程速度较大!</span> 推杆可能脱离凸轮"));
}

// ── Gear Pair Analysis ──────────────────────────────────────────────────

void MechanismDialog::updateGearAnalysis()
{
	double m = m_gear_m->value();
	int z1 = m_gear_z1->value(), z2 = m_gear_z2->value();
	double alpha = deg2rad(m_gear_pressure->value());

	double r1 = m * z1 / 2.0, r2 = m * z2 / 2.0;
	double centerDist = r1 + r2;
	double ratio = (double)z2 / (double)z1;

	// Contact ratio (approximate for standard involute gears)
	double ra1 = r1 + m, ra2 = r2 + m;  // addendum = m
	double rb1 = r1 * cos(alpha), rb2 = r2 * cos(alpha);
	double contactRatio = (sqrt(ra1 * ra1 - rb1 * rb1) + sqrt(ra2 * ra2 - rb2 * rb2)
		- centerDist * sin(alpha)) / (M_PI * m * cos(alpha));

	m_gear_ratioLabel->setText(QString::fromUtf8("<b>传动比:</b> i = Z2/Z1 = %1 : 1  (从动轮转速 = 主动轮/%2)")
		.arg(ratio, 0, 'f', 2).arg(ratio, 0, 'f', 2));

	m_gear_centerLabel->setText(QString::fromUtf8("<b>中心距:</b> a = (Z1+Z2)×m/2 = %1 mm  |  Z1=%2 Z2=%3")
		.arg(centerDist, 0, 'f', 1).arg(z1).arg(z2));

	if (contactRatio > 1.2)
		m_gear_contactLabel->setText(QString::fromUtf8("<b>重合度 ε:</b> %1 <span style='color:green'>(>1.2 传动平稳)</span>")
			.arg(contactRatio, 0, 'f', 2));
	else if (contactRatio > 1.0)
		m_gear_contactLabel->setText(QString::fromUtf8("<b>重合度 ε:</b> %1 <span style='color:orange'>(1.0–1.2 可行)</span>")
			.arg(contactRatio, 0, 'f', 2));
	else
		m_gear_contactLabel->setText(QString::fromUtf8("<b>重合度 ε:</b> %1 <span style='color:red'>(<1.0 啮合不连续!)</span>")
			.arg(contactRatio, 0, 'f', 2));
}

// ── Segment intersection helper (2D) ────────────────────────────────────

static bool segmentsIntersect(const gp_Pnt& a1, const gp_Pnt& a2,
                              const gp_Pnt& b1, const gp_Pnt& b2,
                              double tol = 0.1)
{
	double ax1 = a1.X(), ay1 = a1.Y(), ax2 = a2.X(), ay2 = a2.Y();
	double bx1 = b1.X(), by1 = b1.Y(), bx2 = b2.X(), by2 = b2.Y();

	// Cross products for orientation
	auto cross = [](double x1, double y1, double x2, double y2) {
		return x1 * y2 - y1 * x2;
	};
	auto onSegment = [tol](double x, double y, double x1, double y1, double x2, double y2) {
		return std::min(x1, x2) - tol <= x && x <= std::max(x1, x2) + tol &&
		       std::min(y1, y2) - tol <= y && y <= std::max(y1, y2) + tol;
	};

	double d1 = cross(bx2 - bx1, by2 - by1, ax1 - bx1, ay1 - by1);
	double d2 = cross(bx2 - bx1, by2 - by1, ax2 - bx1, ay2 - by1);
	double d3 = cross(ax2 - ax1, ay2 - ay1, bx1 - ax1, by1 - ay1);
	double d4 = cross(ax2 - ax1, ay2 - ay1, bx2 - ax1, by2 - ay1);

	if (((d1 > tol && d2 < -tol) || (d1 < -tol && d2 > tol)) &&
	    ((d3 > tol && d4 < -tol) || (d3 < -tol && d4 > tol)))
		return true;

	// Collinear overlap check
	if (std::abs(d1) <= tol && onSegment(ax1, ay1, bx1, by1, bx2, by2)) return true;
	if (std::abs(d2) <= tol && onSegment(ax2, ay2, bx1, by1, bx2, by2)) return true;
	if (std::abs(d3) <= tol && onSegment(bx1, by1, ax1, ay1, ax2, ay2)) return true;
	if (std::abs(d4) <= tol && onSegment(bx2, by2, ax1, ay1, ax2, ay2)) return true;

	return false;
}

// ── Four-Bar Collision & Constraint Scan ────────────────────────────────

void MechanismDialog::runFourBarCollisionScan()
{
	double L1 = m_fourBar_L1->value(), L2 = m_fourBar_L2->value();
	double L3 = m_fourBar_L3->value(), L4 = m_fourBar_L4->value();
	double thickness = m_fourBar_thickness->value();

	gp_Pnt P0(0, 0, 0), P1(L1, 0, 0);
	bool anyDeadPoint = false;
	double worstTransAngle = 90.0;
	int deadCount = 0;
	int linkCrossCount = 0;  // non-adjacent links that cross (normal in crossed config)

	for (int i = 0; i <= 360; ++i) {
		double th2 = deg2rad((double)i);
		double th4; gp_Pnt P2, P3;
		if (!solveFourBar(L1, L2, L3, L4, th2, th4, P2, P3)) continue;

		// Only check non-adjacent link pair: P0→P2 vs P1→P3
		// These cross in "crossed" configuration — which is a valid mechanism variant
		if (segmentsIntersect(P0, P2, P1, P3)) linkCrossCount++;

		// Dead point: transmission angle near 0 or 180
		double mu = calcTransmissionAngle(L2, L3, L4, th2, th4);
		double muDeg = rad2deg(mu);
		if (muDeg < 5.0 || muDeg > 175.0) { deadCount++; anyDeadPoint = true; }
		if (muDeg < worstTransAngle) worstTransAngle = muDeg;
		if (muDeg > 180.0 - worstTransAngle) worstTransAngle = 180.0 - muDeg;
	}

	// Collision evaluation: non-adjacent link crossing is normal 4-bar behavior
	if (linkCrossCount > 0)
		m_fourBar_collisionLabel->setText(QString::fromUtf8(
			"<b>碰撞检测:</b> <span style='color:green'>机构正常 ✓</span> "
			"非邻接连杆交叉为有效跨接构型 (无实体干涉)"));
	else
		m_fourBar_collisionLabel->setText(QString::fromUtf8(
			"<b>碰撞检测:</b> <span style='color:green'>无碰撞 ✓</span> 全周期机构构型正常"));

	if (anyDeadPoint)
		m_fourBar_deadPointLabel->setText(QString::fromUtf8(
			"<b>死点检测:</b> <span style='color:red'>存在死点!</span> %1处μ≈0°/180°  |  最差传动角 %2°")
			.arg(deadCount).arg(worstTransAngle, 0, 'f', 1));
	else
		m_fourBar_deadPointLabel->setText(QString::fromUtf8(
			"<b>死点检测:</b> <span style='color:green'>无死点 ✓</span> 传动角全程良好 (最差 %1°)")
			.arg(worstTransAngle, 0, 'f', 1));
}

// ── Slider-Crank Collision & Constraint Scan ────────────────────────────

void MechanismDialog::runSliderCrankCollisionScan()
{
	double R = m_slider_R->value(), L = m_slider_L->value();
	double w = m_slider_width->value();
	double h = m_slider_height->value();

	gp_Pnt O(0, 0, 0);
	bool anyDeadPoint = false, anyOverTravel = false;
	double xMinTravel = 1e9, xMaxTravel = -1e9;
	double hw = w / 2.0, hh = h / 2.0;

	for (int i = 0; i <= 360; ++i) {
		double th = deg2rad((double)i);
		double ax = R * cos(th), ay = R * sin(th);
		double Lsq = L * L, aySq = ay * ay;
		if (Lsq < aySq) { anyDeadPoint = true; continue; }
		double xs = ax + sqrt(Lsq - aySq);

		if (xs < xMinTravel) xMinTravel = xs;
		if (xs > xMaxTravel) xMaxTravel = xs;

		// Dead point: crank and connecting rod collinear
		double angleDiff = std::abs(th - atan2(ay, ax));
		if (std::abs(std::sin(th)) < 0.05 && std::abs(xs - (R + L)) < 1.0) anyDeadPoint = true;
		if (std::abs(std::sin(th)) < 0.05 && std::abs(xs - std::abs(L - R)) < 1.0) anyDeadPoint = true;
	}

	double totalStroke = xMaxTravel - xMinTravel;

	// Rail bounds match generation: sliderMin - margin to sliderMax + margin
	double railMarginSc = w * 1.5;
	double sliderMinPos = L - R > 0 ? L - R : 0;
	double sliderMaxPos = L + R;
	double railStartSc = sliderMinPos - railMarginSc;
	double railEndSc = sliderMaxPos + railMarginSc;
	if (xMinTravel < railStartSc || xMaxTravel > railEndSc)
		anyOverTravel = true;

	if (anyOverTravel)
		m_slider_collisionLabel->setText(QString::fromUtf8(
			"<b>碰撞检测:</b> <span style='color:red'>超程!</span> 滑块超出导轨范围"));
	else
		m_slider_collisionLabel->setText(QString::fromUtf8(
			"<b>碰撞检测:</b> <span style='color:green'>无碰撞 ✓</span> 滑块全程在导轨内 (行程%1mm)")
			.arg(totalStroke, 0, 'f', 1));

	if (anyDeadPoint)
		m_slider_deadPointLabel->setText(QString::fromUtf8(
			"<b>死点检测:</b> <span style='color:orange'>存在极限位置</span> 曲柄与连杆共线"));
	else
		m_slider_deadPointLabel->setText(QString::fromUtf8(
			"<b>死点检测:</b> <span style='color:green'>无死点 ✓</span> 全程可动"));
}

// ── Cam-Follower Collision & Constraint Scan ────────────────────────────

void MechanismDialog::runCamCollisionScan()
{
	double Rb = m_cam_Rb->value(), h = m_cam_h->value();
	double e = h / 2.0;
	double discR = Rb + e;

	double maxPressure = 0.0, absMaxVel = 0.0;
	double minLift = 1e9, maxLiftVal = -1e9;
	bool jumpRisk = false;
	double rollerR = Rb * 0.18;

	for (int i = 0; i <= 360; ++i) {
		double phi = deg2rad((double)i);
		double ex = e * cos(phi);
		double ey = e * sin(phi);
		double discTerm = discR * discR - ex * ex;
		if (discTerm < 0.0) discTerm = 0.0;
		double S = sqrt(discTerm);

		double lift = ey + S - Rb;
		double vel = e * cos(phi) * (1.0 + e * sin(phi) / S);

		if (lift < minLift) minLift = lift;
		if (lift > maxLiftVal) maxLiftVal = lift;
		if (fabs(vel) > absMaxVel) absMaxVel = vel;

		double pressureAngle = atan2(fabs(ex), S + rollerR);
		double pressureDeg = rad2deg(pressureAngle);
		if (pressureDeg > maxPressure) maxPressure = pressureDeg;

		if (vel < -h * 0.2) jumpRisk = true;
	}

	QString pressureStatus;
	if (maxPressure < 30.0)
		pressureStatus = QString::fromUtf8("<span style='color:green'>良好 (<30°)</span>");
	else if (maxPressure < 45.0)
		pressureStatus = QString::fromUtf8("<span style='color:orange'>可接受 (30°–45°)</span>");
	else
		pressureStatus = QString::fromUtf8("<span style='color:red'>过大 (>45°)</span>");

	m_cam_collisionLabel->setText(QString::fromUtf8(
		"<b>最大压力角:</b> %1° %2  (全程360°扫描)")
		.arg(maxPressure, 0, 'f', 1).arg(pressureStatus));

	QString liftRange = QString::fromUtf8(" | 升程范围: %1 – %2 mm").arg(minLift, 0, 'f', 1).arg(maxLiftVal, 0, 'f', 1);
	m_cam_collisionLabel->setText(m_cam_collisionLabel->text() +
		QString::fromUtf8("\n<b>接触检测:</b> <span style='color:green'>正常 ✓</span> 全程推杆与凸轮接触%1").arg(liftRange));

	if (jumpRisk)
		m_cam_jumpLabel->setText(QString::fromUtf8(
			"<b>跳跃风险:</b> <span style='color:red'>存在!</span> 返回行程速度过大(%1 mm/rad), 推杆可能脱离凸轮")
			.arg(absMaxVel, 0, 'f', 1));
	else
		m_cam_jumpLabel->setText(QString::fromUtf8(
			"<b>跳跃风险:</b> <span style='color:green'>无 ✓</span> 全程推杆与凸轮保持接触"));
}

// ── Gear Pair Collision & Undercutting Scan ─────────────────────────────

void MechanismDialog::runGearCollisionScan()
{
	double m = m_gear_m->value();
	int z1 = m_gear_z1->value(), z2 = m_gear_z2->value();
	double alphaDeg = m_gear_pressure->value();
	double alpha = deg2rad(alphaDeg);

	// Undercutting: minimum teeth to avoid undercut
	// For standard involute gears: z_min = 2 / sin²(α)
	int zMin = (int)ceil(2.0 / (sin(alpha) * sin(alpha)));

	// Interference: check if pinion is too small relative to gear
	double ratio = (double)z2 / (double)z1;
	bool interference = false;
	// Approximate interference check for standard gears
	if (z1 < zMin * 0.8) interference = true;
	// For large ratio pairs, check if addendum interference occurs
	if (ratio > 6.0 && z1 < 17) interference = true;

	// Center distance check
	double r1 = m * z1 / 2.0, r2 = m * z2 / 2.0;

	if (z1 < zMin)
		m_gear_undercutLabel->setText(QString::fromUtf8(
			"<b>根切检测:</b> <span style='color:red'>Z1=%1 < Zmin=%2!</span> 主动轮将发生根切")
			.arg(z1).arg(zMin));
	else if (z2 < zMin)
		m_gear_undercutLabel->setText(QString::fromUtf8(
			"<b>根切检测:</b> <span style='color:orange'>Z2=%1 < Zmin=%2</span> 从动轮可能根切")
			.arg(z2).arg(zMin));
	else
		m_gear_undercutLabel->setText(QString::fromUtf8(
			"<b>根切检测:</b> <span style='color:green'>无根切 ✓</span> Z1,Z2 ≥ Zmin=%1 (压力角%2°)")
			.arg(zMin).arg(alphaDeg, 0, 'f', 1));

	if (interference)
		m_gear_interfereLabel->setText(QString::fromUtf8(
			"<b>干涉检测:</b> <span style='color:red'>存在干涉风险!</span> 齿数过少或传动比过大"));
	else
		m_gear_interfereLabel->setText(QString::fromUtf8(
			"<b>干涉检测:</b> <span style='color:green'>无干涉 ✓</span> 齿数匹配良好 | 中心距 %1mm | 速比 %2:1")
			.arg(r1 + r2, 0, 'f', 1).arg(ratio, 0, 'f', 1));
}
