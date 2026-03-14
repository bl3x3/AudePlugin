/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/io_reader.h"
#include "../base/io_single_format_factory.h"

#include <vector>

namespace AudeX {
namespace IO {

// Reader for PLY file format based on miniply library
class PlyReader : public Reader {
public:
    bool readFile(const FilePath& filepath, TaskProgress* progress) override;
    TDF_LabelSequence transfer(DocumentPtr doc, TaskProgress* progress) override;
    void applyProperties(const PropertyGroup*) override {}

    static std::unique_ptr<PropertyGroup> createProperties(PropertyGroup*)  { return {}; }

private:
    TDF_Label transferMesh(DocumentPtr doc, TaskProgress* progress);
    TDF_Label transferPointCloud(DocumentPtr doc, TaskProgress* progress);

    FilePath m_baseFilename;
    uint32_t m_nodeCount = 0;
    std::vector<float> m_vecNodeCoord;
    std::vector<int> m_vecIndex;
    std::vector<float> m_vecNormalCoord;
    std::vector<uint8_t> m_vecColorComponent;
};

// Provides factory to create PlyReader objects
class PlyFactoryReader : public SingleFormatFactoryReader<Format_PLY, PlyReader> {};

} // namespace IO
} // namespace AudeX
