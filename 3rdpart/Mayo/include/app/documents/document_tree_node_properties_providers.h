/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/document_tree_node_properties_provider.h"
#include "../base/property_builtins.h"

#include <TDF_Label.hxx>

namespace AudeX {

	// Provides relevant properties for tree node pointing to XCAF data
	class XCaf_DocumentTreeNodePropertiesProvider : public DocumentTreeNodePropertiesProvider {
	public:
		bool supports(const DocumentTreeNode& treeNode) const override;
		std::unique_ptr<PropertyGroupSignals> properties(const DocumentTreeNode& treeNode) const override;

	private:
		class Properties;
	};

	// Provides relevant properties for tree node pointing to mesh data
	class Mesh_DocumentTreeNodePropertiesProvider : public DocumentTreeNodePropertiesProvider {
	public:
		bool supports(const DocumentTreeNode& treeNode) const override;
		std::unique_ptr<PropertyGroupSignals> properties(const DocumentTreeNode& treeNode) const override;

	private:
		class Properties;
	};

	class PointCloud_DocumentTreeNodePropertiesProvider : public DocumentTreeNodePropertiesProvider {
	public:
		bool supports(const DocumentTreeNode& treeNode) const override;
		std::unique_ptr<PropertyGroupSignals> properties(const DocumentTreeNode& treeNode) const override;

	private:
		class Properties;
	};

} // namespace AudeX
