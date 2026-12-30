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

#ifndef LUCID_DRIFT_TRIANGLE_H
#define LUCID_DRIFT_TRIANGLE_H
#define UPPER_BOUND 100
#define MITER 0
#define ROUND 1
#define BEVEL 2
#include <vector>
#include <algorithm>
#include <numbers>
#include <cmath>
#include <typeinfo>
#include <oneapi/tbb/info.h>
#include <SubSystems/PointHitTesting/PointHitTesting.h>
#include "Logger.h"
#include "Components/GeometryComponent/CMP_Geometry.h"
#define LINE_GEOMETRY_POINT_COUNT 6

namespace LDDrift
{
    class Triangulation_S final
    {
    private:
        static const char* SystemName;
        static std::pmr::vector<LDDrift::VecPos2D> CreateCircle(const LDDrift::VecPos2D& center, const std::float32_t radius, const int pointCount = 40);
        static bool Polygon_CCW(const std::pmr::vector<LDDrift::VecPos2D>& geom);
        static bool Polygon_CW(const std::pmr::vector<LDDrift::VecPos2D>& geom);

    public:
        Triangulation_S();
        ~Triangulation_S();

        // This function is used for triangulating convex and concave shapes and fills this shape.
        static std::pmr::vector<LDDrift::VecPos2D> TriangulateForConvexOrConcaveShapes(
            std::pmr::vector<LDDrift::VecPos2D> PointsOfActor);
        // This function clears the shape and removes the messages
        static std::pmr::vector<LDDrift::VecPos2D> BevelTriangulation(const std::pmr::vector<LDDrift::VecPos2D>& points, const std::float32_t& Thick);
        // This function clears the shape and collects the messages
        static std::pmr::vector<LDDrift::VecPos2D> RoundTriangulation(const std::pmr::vector<LDDrift::VecPos2D>& points, const std::float32_t& Thick);
        // This function clears the shapes and resets the messages
        static std::pmr::vector<LDDrift::VecPos2D> MiterTriangulation(const std::pmr::vector<LDDrift::VecPos2D>& points, const std::float32_t& Thick);
        static std::string GetSystemName();
    };
}

#endif
