/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "io_format.h"

namespace AudeX { class PropertyGroup; }

namespace AudeX {
namespace IO {

// Abstract mechanism to provide reader/writer parameters for a format
class ParametersProvider {
public:
    virtual const PropertyGroup* findReaderParameters(Format format) const = 0;
    virtual const PropertyGroup* findWriterParameters(Format format) const = 0;
};

} // namespace IO
} // namespace AudeX
