/****************************************************************************
** Copyright (c) 2023, Fougue Ltd. <http://www.fougue.pro>
** All rights reserved.

****************************************************************************/

#pragma once

#include "graphics_object_driver.h"

namespace AudeX {

	// Pre-declarations
	class GraphicsPointCloudObjectDriver;
	DEFINE_STANDARD_HANDLE(GraphicsPointCloudObjectDriver, GraphicsObjectDriver)
		using GraphicsPointCloudObjectDriverPtr = OccHandle<GraphicsPointCloudObjectDriver>;

	// Provides creation and configuration of graphics objects for point clouds
	class GraphicsPointCloudObjectDriver : public GraphicsObjectDriver {
	public:
		GraphicsPointCloudObjectDriver();

		Support supportStatus(const TDF_Label& label) const override;
		GraphicsObjectPtr createObject(const TDF_Label& label) const override;
		void applyDisplayMode(GraphicsObjectPtr object, Enumeration::Value mode) const override;
		Enumeration::Value currentDisplayMode(const GraphicsObjectPtr& object) const override;
		std::unique_ptr<PropertyGroupSignals> properties(Span<const GraphicsObjectPtr> spanObject) const override;

		static Support pointCloudSupportStatus(const TDF_Label& label);

		DEFINE_STANDARD_RTTI_INLINE(GraphicsPointCloudObjectDriver, GraphicsObjectDriver)
	};

} // namespace AudeX
