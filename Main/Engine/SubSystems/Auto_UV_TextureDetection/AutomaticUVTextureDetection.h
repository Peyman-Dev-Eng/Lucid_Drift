// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#ifndef LUCID_DRIFT_AUTOMATIC_UV_TEXTURE_DETECTION_H
#define LUCID_DRIFT_AUTOMATIC_UV_TEXTURE_DETECTION_H
#include <vector>
#include <cstdint>
#include "VecPos2D.h"
#include "Components/GeometryComponent/CMP_Geometry.h"
#define BOUNDING_BOX_STRING "Bounding Box"
#define RADIAL_STRING "Radial"
#define CENTER_EPSILON_STRING "Center Epsilon"
#define MANUAL_STRING "Manual"

namespace LDDrift
{
    enum class AutomaticUVTextureDetectionAlgorithm : std::uint16_t
    {
        BoundingBox,
        Radial,
        CenterEpsilon,
        Manual
    };

    struct UV_Struct
    {
        float u;
        float v;
    };

    class AutomaticUVTextureDetection final
    {
    private:
        static void BoundingBoxUVDetectionAlgorithm(std::pmr::vector<LDDrift::UV_Struct>& Output,
                                                    const std::pmr::vector<LDDrift::VecPos2D>& geo);
        static void RadialUVDetectionAlgorithm(std::pmr::vector<LDDrift::UV_Struct>& Output,
                                               const std::pmr::vector<LDDrift::VecPos2D>& geo);
        static void CenterEpsilonUVDetectionAlgorithm(std::pmr::vector<LDDrift::UV_Struct>& Output,
                                                      const std::pmr::vector<LDDrift::VecPos2D>& geo);

    public:
        AutomaticUVTextureDetection();
        ~AutomaticUVTextureDetection();
        static std::pmr::vector<UV_Struct> Detect(const std::pmr::vector<LDDrift::VecPos2D>& Data,
                                                  const AutomaticUVTextureDetectionAlgorithm& UVDetectionAlgorithm);
    };
}

#endif
