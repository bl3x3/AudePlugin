/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "document.h"
#include "document_tree_node.h"

namespace AudeX {

	// Provides a common item that could be either a Document or some model tree node within a Document
	class ApplicationItem {
	public:
		ApplicationItem() = default;
		ApplicationItem(const DocumentPtr& doc);
		ApplicationItem(const DocumentTreeNode& node);

		bool isValid() const;
		bool isDocument() const;
		bool isDocumentTreeNode() const;

		DocumentPtr document() const;
		const DocumentTreeNode& documentTreeNode() const;

		bool operator==(const ApplicationItem& other) const;

	private:
		DocumentPtr m_doc;
		DocumentTreeNode m_docTreeNode;
	};

} // namespace AudeX
