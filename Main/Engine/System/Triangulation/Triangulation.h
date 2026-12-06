// Copyright (C) 2026 Peyman
//
// This file is part of Lucid Drift.
// Lucid Drift is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published
// by the Free Software Foundation, either version 3 of the License,
// or (at your option) any later version.
// This software is distributed without any warranty.
// See the LICENSE file for the full license text.
// See ADDITIONAL-TERMS.md for additional terms under GPL-3.0 Section 7.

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
#include <Actors/Texture/Texture.h>
#include "Logger.h"
#include "Components/GeometryComponent/CMP_Geometry.h"
#define LINE_GEOMETRY_POINT_COUNT 6

namespace LDDrift
{
    class Triangulation_S final
    {
    private:
        static std::pmr::vector<LDDrift::VecPos2D> CreateCircle(const LDDrift::VecPos2D& center, const float radius, const int pointCount = 40);
        static bool Polygon_CCW(const std::pmr::vector<LDDrift::VecPos2D>& geom);
        static bool Polygon_CW(const std::pmr::vector<LDDrift::VecPos2D>& geom);

    public:
        Triangulation_S();
        ~Triangulation_S();

        // This function is used for triangulating convex and concave shapes and fills this shape.
        static std::pmr::vector<LDDrift::VecPos2D> TriangulateForConvexOrConcaveShapes(
            std::pmr::vector<LDDrift::VecPos2D> PointsOfActor);
        // This function clears the shape and removes the messages
        static std::pmr::vector<LDDrift::VecPos2D> BevelTriangulation(const std::pmr::vector<LDDrift::VecPos2D>& points, const float& Thick);
        // This function clears the shape and collects the messages
        static std::pmr::vector<LDDrift::VecPos2D> RoundTriangulation(const std::pmr::vector<LDDrift::VecPos2D>& points, const float& Thick);
        // This function clears the shapes and resets the messages
        static std::pmr::vector<LDDrift::VecPos2D> MiterTriangulation(const std::pmr::vector<LDDrift::VecPos2D>& points, const float& Thick);
    };
}

#endif
