/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/occ_handle.h"
#include <AIS_InteractiveObject.hxx>

namespace AudeX {

	using GraphicsObjectPtr = OccHandle<AIS_InteractiveObject>;
	using GraphicsObjectSelectionMode = int;

} // namespace AudeX
