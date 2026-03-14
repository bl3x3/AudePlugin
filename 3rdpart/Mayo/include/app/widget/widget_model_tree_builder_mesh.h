/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "widget_model_tree_builder.h"

namespace AudeX {

	class WidgetModelTreeBuilder_Mesh : public WidgetModelTreeBuilder {
	public:
		bool supportsDocumentTreeNode(const DocumentTreeNode& node) const override;
		QTreeWidgetItem* createTreeItem(const DocumentTreeNode& node) override;
		std::unique_ptr<WidgetModelTreeBuilder> clone() const override;
	};

} // namespace AudeX
