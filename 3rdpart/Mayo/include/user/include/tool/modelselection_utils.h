#pragma once

class QLineEdit;

#include "signal.h"
#include "../base/span.h"
#include "../graphics/graphics_object_ptr.h"
#include "../graphics/graphics_owner_ptr.h"
#include "../graphics/graphics_scene.h"


#include <vector>


namespace AudeX {

	class GuiDocument;

	enum class SelectEntityType {
		None,
		Part,
		Face,
		Edge,
		Face_Edge
	};

	class modelselection_utils
	{
	public:
		modelselection_utils(GuiDocument* guiDoc);

	private:
		GuiDocument* m_guiDoc = nullptr;

	public:
		void setSelectionMode(const GraphicsScene::SelectionMode iSelMode, const SelectEntityType iSelEntType);
		
	    std::vector<GraphicsOwnerPtr> getCurrentSelectedOwners();
		std::vector<GraphicsOwnerPtr> getNewSelectedOwners(const  std::vector<GraphicsOwnerPtr>& vecLastSelected);
		std::vector<GraphicsOwnerPtr> getDeleteSelectedOwners(const  std::vector<GraphicsOwnerPtr>& vecLastSelected);

		static const TopoDS_Shape getSelectedShape(const GraphicsOwnerPtr& owner);

		void disConnectGfxSelDataChanged(SelectEntityType &selEntityType,SignalConnectionHandle &connGfxSelChanged);

	private:
		static Span<const GraphicsObjectSelectionMode> selectionModes(SelectEntityType type) ;

		

	};
}//namespace OMEAsm



