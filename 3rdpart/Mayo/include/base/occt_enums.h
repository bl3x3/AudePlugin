/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "property_enumeration.h"
#include <Aspect_HatchStyle.hxx>
#include <Graphic3d_NameOfMaterial.hxx>

namespace AudeX {

	class OcctEnums {
	public:
		static const Enumeration& Graphic3d_NameOfMaterial();
		static const Enumeration& Aspect_HatchStyle();
	};

} // namespace AudeX
