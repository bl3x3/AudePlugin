/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include <QtGui/QColor>
#include <QtGui/QIcon>
#include <QtGui/QPixmap>
class QComboBox;

namespace AudeX {

	class Theme {
	public:
		enum class Color {
			Palette_Base,
			Palette_Window,
			Palette_Button,
			ButtonFlat_Background,
			ButtonFlat_Hover,
			ButtonFlat_Checked,
			ButtonView3d_Background,
			ButtonView3d_Hover,
			ButtonView3d_Checked,
			Graphic3d_AspectFillArea,
			View3d_BackgroundGradientStart,
			View3d_BackgroundGradientEnd,
			RubberBandView3d_Line,
			RubberBandView3d_Fill,
			MessageIndicator_InfoBackground,
			MessageIndicator_InfoText,
			MessageIndicator_ErrorBackground,
			MessageIndicator_ErrorText
		};

		enum class Icon {
			AddFile,
			NewFile,
			File,
			OpenFiles,
			RecentFiles,
			Import,
			Edit,
			Export,
			Expand,
			Cross,
			CloseAll,
			CloseExcept,
			QuitApp,
			Grid,
			Link,
			ToHome,
			ToDocuments,
			Back,
			Next,
			Multiple,
			Camera,
			LeftSidebar,
			BackSquare,
			IndicatorDown,
			Reload,
			Stop,
			Gear,
			Orthographic,
			Perspective,
			ShadeMode,
			Fullscreen,
			ZoomIn,
			ZoomOut,
			PerformStatistics,
			ClipPlane,
			Measure,
			View3dIso,
			View3dLeft,
			View3dRight,
			View3dTop,
			View3dBottom,
			View3dFront,
			View3dBack,
			TurnClockwise,
			TurnCounterClockwise,
			//
			ItemMesh,
			ItemXde,
			//
			XdeAssembly,
			XdeSimpleShape,
			//
			ReportBug,
			About,
			//
			SystemInfo,
			//
			BasicIntFeatPair,
			CompoundIntFeatPair,
			IntFeatPairInfo,
			//
			CreatePoint,
			CreateLine,
			CreateCurve,
			CreateSpline,
			//
			CreatePlane,
			CreateSurace,
			SurfaceOperators,
			//
			CreatePad,
			CreateSub,
			CreateRevolute,
			//
			CreateCoordinateSystem,
			//
			DefineTolerence,
			//
			LoadProducts,
			ExplodeProduct,
			AssembleProduct,
			//
			AdjacentRelation,
			ConnectRelation,
			SupportRelation,
			InterferenceRelation,
			//
			SubassemblyIdentify,
			//
			AssemblySequence,
			//
			AssemblyPath,
			//
			MechanismJoint,
			Mechanism,
			//
			TolerenceAnalysis,
			//
			ImportDTModel,
			DefineDTJoint,
			DefineMovingGroup,
			SignalMapping,
			DTSimulation
		};

		virtual ~Theme() = default;

		virtual const QIcon& icon(Icon icn) const = 0;
		virtual QColor color(Color role) const = 0;

		virtual void setup() = 0;
		virtual void setupHeaderComboBox(QComboBox* cb) = 0;

	protected:
		Theme() = default;
		friend Theme* audexTheme();
	};

	Theme* createTheme(const QString& key);
	Theme* audexTheme();

} // namespace AudeX
