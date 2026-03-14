/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "io_occ_base_mesh.h"
#include <RWObj_CafReader.hxx>

namespace AudeX {
namespace IO {

// OpenCascade-based reader for Wavefront OBJ format
// Requires OpenCascade >= v7.4.0
class OccObjReader : public OccBaseMeshReader {
public:
    OccObjReader();

    static std::unique_ptr<PropertyGroup> createProperties(PropertyGroup* parentGroup);
    void applyProperties(const PropertyGroup* params) override;

    // Parameters

    struct Parameters : public OccBaseMeshReader::Parameters {
        bool singlePrecisionVertexCoords = false;
    };
    OccObjReader::Parameters& parameters() override { return m_params; }
    const OccObjReader::Parameters& constParameters() const override { return m_params; }

protected:
    void applyParameters() override;

private:
    class Properties;
    Parameters m_params;
    RWObj_CafReader m_reader;
};

} // namespace IO
} // namespace AudeX
