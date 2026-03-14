/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/property_builtins.h"
#include "../base/document.h"

namespace AudeX {

	// Provides relevant properties for a Document object
	// TODO Connect to Document "changed" signals to update the properties
	class DocumentPropertyGroup : public PropertyGroup {
		AUDEX_DECLARE_TEXT_ID_FUNCTIONS(AudeX::DocumentPropertyGroup)
	public:
		DocumentPropertyGroup(const DocumentPtr& doc);

		PropertyFilePath filePath{ this, textId("filepath") };
		PropertyString strFileSize{ this, textId("fileSize") };
		PropertyString strCreatedDateTime{ this, textId("createdDateTime") };
		PropertyString strModifiedDateTime{ this, textId("modifiedDateTime") };
		PropertyString strOwner{ this, textId("owner") };
		PropertyInt entityCount{ this, textId("entityCount") };
	};

} // namespace AudeX
