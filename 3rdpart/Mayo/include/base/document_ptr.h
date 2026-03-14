/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "occ_handle.h"
#include <TDocStd_Document.hxx>

namespace AudeX {

	class Document;
	DEFINE_STANDARD_HANDLE(Document, TDocStd_Document)
	using DocumentPtr = OccHandle<Document>;

} // namespace AudeX
