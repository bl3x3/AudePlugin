#pragma once

#include <QDialog>
#include <QVector>

#include <TDF_Label.hxx>

enum class CamMotionLaw {
    Harmonic,      // Simple harmonic — smooth but high accel at ends
    Cycloidal,     // Zero accel at ends, moderate peak accel
    ModifiedSine,  // Lowest peak acceleration, industry standard
    Poly345        // 3-4-5 polynomial, zero accel + zero jerk at ends
};

class QTabWidget;
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;
class QPushButton;
class QSlider;
class QLabel;
class QTimer;
class QGroupBox;

namespace AudeX {
class GuiDocument;
}

class MechanismDialog : public QDialog {
	Q_OBJECT
public:
	explicit MechanismDialog(AudeX::GuiDocument* doc, QWidget* parent = nullptr);
	~MechanismDialog() override;

private slots:
	// Generate buttons
	void onGenerateFourBar();
	void onGenerateSliderCrank();
	void onGenerateCam();
	void onGenerateGear();

	// Motion control
	void onSliderChanged(int value);
	void onPlayPause();
	void onStop();
	void onAnimTick();

	// Dialog actions
	void onAccept();
	void onCancel();

private:
	void setupFourBarTab();
	void setupSliderCrankTab();
	void setupCamTab();
	void setupGearTab();
	void setupMotionControls();
	void setupDialogButtons();

	// Shape management
	void clearMechanismShapes();
	void clearTrajectory();
	TDF_Label addShape(const class TopoDS_Shape& shape);

	// Geometry helpers
	class TopoDS_Shape createLink(const class gp_Pnt& pa, const class gp_Pnt& pb, double radius);
	class TopoDS_Shape createPin(const class gp_Pnt& center, double radius);

	// Per-mechanism generation at a specific angle
	void generateFourBarAtAngle(double angleDeg);
	void generateSliderCrankAtAngle(double angleDeg);
	void generateCamAtAngle(double angleDeg);
	void generateGearAtAngle(double angleDeg);

	// Trajectory generation
	void generateFourBarTrajectory();
	void generateSliderCrankTrajectory();
	void generateCamTrajectory();
	void generateGearTrajectory();

	// Intelligent analysis
	void updateFourBarAnalysis(double angleDeg);
	void updateSliderCrankAnalysis(double angleDeg);
	void updateCamAnalysis(double angleDeg);
	void updateGearAnalysis();

	// Collision & constraint checks (full-cycle scan)
	void runFourBarCollisionScan();
	void runSliderCrankCollisionScan();
	void runCamCollisionScan();
	void runGearCollisionScan();

	// --- Members ---
	AudeX::GuiDocument* m_doc;
	QTabWidget* m_tabWidget;

	// Shape tracking (using TDF_Label for removeShape)
	QVector<TDF_Label> m_mechanismLabels;
	QVector<TDF_Label> m_trajectoryLabels;
	bool m_hasGenerated;

	// Animation
	QTimer* m_animTimer;
	int    m_animAngle;     // current angle in tenths of degrees (0-3600)
	int    m_animSpeed;     // tenths of degrees per tick
	bool   m_isAnimating;

	// Motion controls (shared, applies to active tab)
	QGroupBox*     m_motionGroup;
	QSlider*       m_angleSlider;
	QLabel*        m_angleLabel;
	QPushButton*   m_playPauseBtn;
	QPushButton*   m_stopBtn;
	QSpinBox*      m_speedSpin;

	// Dialog buttons
	QPushButton*   m_okBtn;
	QPushButton*   m_cancelBtn;

	// --- Tab 1: 四连杆机构 ---
	QDoubleSpinBox* m_fourBar_L1;
	QDoubleSpinBox* m_fourBar_L2;
	QDoubleSpinBox* m_fourBar_L3;
	QDoubleSpinBox* m_fourBar_L4;
	QDoubleSpinBox* m_fourBar_theta2;
	QDoubleSpinBox* m_fourBar_thickness;
	QPushButton*    m_fourBarGenerateBtn;
	// Analysis labels
	QLabel* m_fourBar_typeLabel;
	QLabel* m_fourBar_rangeLabel;
	QLabel* m_fourBar_transAngleLabel;
	QLabel* m_fourBar_couplerLabel;
	QLabel* m_fourBar_collisionLabel;
	QLabel* m_fourBar_deadPointLabel;

	// --- Tab 2: 曲柄滑块机构 ---
	QDoubleSpinBox* m_slider_R;
	QDoubleSpinBox* m_slider_L;
	QDoubleSpinBox* m_slider_theta;
	QDoubleSpinBox* m_slider_width;
	QDoubleSpinBox* m_slider_height;
	QDoubleSpinBox* m_slider_depth;
	QPushButton*    m_sliderGenerateBtn;
	// Analysis labels
	QLabel* m_slider_typeLabel;
	QLabel* m_slider_rangeLabel;
	QLabel* m_slider_posLabel;
	QLabel* m_slider_velLabel;
	QLabel* m_slider_collisionLabel;
	QLabel* m_slider_deadPointLabel;

	// --- Tab 3: 凸轮机构 ---
	QDoubleSpinBox* m_cam_Rb;
	QDoubleSpinBox* m_cam_h;
	QDoubleSpinBox* m_cam_width;
	QDoubleSpinBox* m_cam_followerLen;
	QComboBox*      m_cam_motionLaw;
	QDoubleSpinBox* m_cam_riseAngle;
	QDoubleSpinBox* m_cam_dwellAngle;
	QDoubleSpinBox* m_cam_fallAngle;
	QPushButton*    m_camGenerateBtn;
	// Analysis labels
	QLabel* m_cam_typeLabel;
	QLabel* m_cam_liftLabel;
	QLabel* m_cam_velLabel;
	QLabel* m_cam_pressureLabel;
	QLabel* m_cam_collisionLabel;
	QLabel* m_cam_jumpLabel;

	// --- Tab 4: 齿轮机构 ---
	QDoubleSpinBox* m_gear_m;
	QSpinBox*       m_gear_z1;
	QSpinBox*       m_gear_z2;
	QDoubleSpinBox* m_gear_faceWidth;
	QDoubleSpinBox* m_gear_pressure;
	QPushButton*    m_gearGenerateBtn;
	// Analysis labels
	QLabel* m_gear_ratioLabel;
	QLabel* m_gear_centerLabel;
	QLabel* m_gear_contactLabel;
	QLabel* m_gear_interfereLabel;
	QLabel* m_gear_undercutLabel;
};
