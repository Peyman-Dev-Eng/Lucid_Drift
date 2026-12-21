// Copyright (c) 2026 Peyman
//
// Lucid Drift — source code
// SPDX-License-Identifier: MIT
//
// MIT permission summary:
// You may use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of this software, including for commercial purposes.
// When distributing copies or substantial portions, include the complete
// copyright and permission notice from LICENSE.
//
// Additional project requirements for redistribution:
// - Preserve attribution to Lucid Drift and its original author, Peyman.
// - Clearly identify modified versions and the party responsible for them;
//   do not present them as official releases or imply original-author approval.
//
// This software is provided "AS IS", without warranty. The full license
// contains the complete warranty and liability disclaimer.
//
// This header is a guide, not the complete legal terms. Read LICENSE and
// ADDITIONAL-TERMS.md for the full conditions, especially before redistribution.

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
