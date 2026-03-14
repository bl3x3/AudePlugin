/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "property.h"
#include <memory>

namespace AudeX {

	class DocumentTreeNode;
	class PropertyGroupSignals;

	class DocumentTreeNodePropertiesProvider {
	public:
		virtual ~DocumentTreeNodePropertiesProvider() = default;
		virtual bool supports(const DocumentTreeNode& treeNode) const = 0;
		virtual std::unique_ptr<PropertyGroupSignals> properties(const DocumentTreeNode& treeNode) const = 0;
	};

} // namespace AudeX
