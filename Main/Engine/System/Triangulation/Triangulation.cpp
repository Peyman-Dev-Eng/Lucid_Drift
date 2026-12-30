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

#include "Triangulation.h"
#include <stdfloat>
#include "Except.h"
#include "functions.h"

const char* LDDrift::Triangulation_S::SystemName = "Triangulation Shape System";

LDDrift::Triangulation_S::Triangulation_S() = default;

LDDrift::Triangulation_S::~Triangulation_S() = default;

bool LDDrift::Triangulation_S::Polygon_CW(const std::pmr::vector<LDDrift::VecPos2D>& geom) {
    const std::size_t pointCount = geom.size();
    using float32_t = std::float32_t;
    std::float32_t result = 0;
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& A = geom[point];
        const LDDrift::VecPos2D& B = geom[(point + 1) % pointCount];

        result += -(LDDrift::func::CrossProduct(A, B));
    }
    return ((result / 2) < 0);
}

bool LDDrift::Triangulation_S::Polygon_CCW(const std::pmr::vector<LDDrift::VecPos2D>& geom) {
    const std::size_t pointCount = geom.size();
    std::float32_t result = 0;
    for (std::size_t point = 0; point < pointCount; ++point) {
        result += -(LDDrift::func::CrossProduct(geom[point], geom[(point + 1) % pointCount]));
    }
    return ((result / 2) > 0);
}

// ear clipping algorithm
std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(
    std::pmr::vector<LDDrift::VecPos2D> PointsOfActor) {
    if (PointsOfActor.size() == 0) {
        throw LDDrift::Except("Engine", "Triangulation", "input geometry is not valid ( empty )");
    }
    if (PointsOfActor.size() == 3) {
        return PointsOfActor;
    }
    const bool CCW = Polygon_CCW(PointsOfActor);
    const bool CW = Polygon_CW(PointsOfActor);
    std::pmr::vector<LDDrift::VecPos2D> result;
    std::size_t pointCount = PointsOfActor.size();
    for (std::size_t pointNumber = 0; pointNumber < pointCount;) {
        const std::size_t p0 = pointNumber;
        const std::size_t p1 = (pointNumber + 1) % pointCount;
        const std::size_t p2 = (pointNumber + 2) % pointCount;

        const LDDrift::VecPos2D& A = PointsOfActor[p0];
        const LDDrift::VecPos2D& B = PointsOfActor[p1];
        const LDDrift::VecPos2D& C = PointsOfActor[p2];

        const std::pmr::vector<LDDrift::VecPos2D> triangle = {A, B, C};

        bool CanUseThisTriangle = true;

        for (std::size_t point = 0; point < pointCount; ++point) {
            if (point == p0 || point == p1 || point == p2) {
                continue;
            }
            if (LDDrift::PointHitTesting::pointHitTesting(PointsOfActor[point], triangle)) {
                CanUseThisTriangle = false;
                break;
            }
        }

        if (CanUseThisTriangle) {
            const std::float32_t cross = LDDrift::func::CrossProduct(A, B, C);
            if (const auto IsEar =
                (CW && cross > std::numeric_limits<std::float32_t>::epsilon()) ||
                (CCW && cross < -std::numeric_limits<std::float32_t>::epsilon()); IsEar) {
                result.push_back(A);
                result.push_back(B);
                result.push_back(C);
                PointsOfActor.erase(
                    PointsOfActor.begin() + static_cast<std::pmr::vector<LDDrift::VecPos2D>::difference_type>(p1));
                pointCount = PointsOfActor.size();
                pointNumber = 0;
                continue;
            }
        }
        ++pointNumber;
    }
    if (PointsOfActor.size() == 3) {
        result.push_back(PointsOfActor[0]);
        result.push_back(PointsOfActor[1]);
        result.push_back(PointsOfActor[2]);
    }
    return result;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::BevelTriangulation(
    const std::pmr::vector<LDDrift::VecPos2D>& points, const std::float32_t& Thick) {
    // extract data from geometry component
    const std::size_t pointCount = points.size();
    const std::float32_t HalfThick = Thick / 2;
    // end extract section
    std::pmr::vector<LDDrift::VecPos2D> result;
    // Creating holes in the shape
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& p0 = points[point];
        const LDDrift::VecPos2D& p1 = points[(point + 1) % pointCount];

        CMP_Geometry lineGeom = LDDrift::func::CreateLineGeometry(p0, p1, Thick);

        for (std::size_t lineGeomPoint = 0; lineGeomPoint < LINE_GEOMETRY_POINT_COUNT; ++lineGeomPoint) {
            result.push_back(lineGeom.GetPoint(lineGeomPoint));
        }
    }
    // End of shape construction section
    // Implementation of building a triangle in the shape cells
    for (std::size_t counter = 0; counter < pointCount; ++counter) {
        const LDDrift::VecPos2D& P00 = points[counter];
        const LDDrift::VecPos2D& P10 = points[(counter + 1) % pointCount];
        const LDDrift::VecPos2D& P01 = points[(counter + 2) % pointCount];

        const LDDrift::VecPos2D VectorLine_1 = P10 - P00;
        const LDDrift::VecPos2D VectorLine_2 = P01 - P10;

        const std::float32_t length_line_1 = VectorLine_1.Length();
        const std::float32_t length_line_2 = VectorLine_2.Length();

        const std::float32_t cross = LDDrift::func::CrossProduct(VectorLine_1, VectorLine_2);

        if (std::abs(cross) < std::numeric_limits<std::float32_t>::epsilon()) continue;

        const std::float32_t side = cross > 0.0f ? -1.0f : 1.0f; // cross > 0 = left | cross < 0 = right

        const LDDrift::VecPos2D NORMAL_1 = LDDrift::VecPos2D{-VectorLine_1.Y, VectorLine_1.X} / length_line_1;
        const LDDrift::VecPos2D NORMAL_2 = LDDrift::VecPos2D{-VectorLine_2.Y, VectorLine_2.X} / length_line_2;

        result.push_back(P10 + (NORMAL_1 * (HalfThick * side)));
        result.push_back(P10 + (NORMAL_2 * (HalfThick * side)));
        result.push_back(P10);
    }
    /* Stages of idea processing
     * Normals of each line are calculated relative to above and below, and checked to see if they are inside the shape, which we reject
     * If not, we move the point that needs to move to that normal size
     * Finally, we find the point and perform this task for two adjacent lines to get the points we want
     */
    return result;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::MiterTriangulation(
    const std::pmr::vector<LDDrift::VecPos2D>& points, const std::float32_t& Thick) {
    const auto GetLineIntersection = [](
        const VecPos2D& A,
        const VecPos2D& V1,
        const VecPos2D& B,
        const VecPos2D& V2
    ) -> VecPos2D
    {
        const std::float32_t denominator = func::CrossProduct(V1, V2);

        if (std::abs(denominator) < 1e-6f)
            return A;

        const std::float32_t t =
            func::CrossProduct(B - A, V2) / denominator;

        return A + (V1 * t);
    };
    // extract data from geometry component
    const std::size_t pointCount = points.size();
    const std::float32_t HalfThick = Thick / 2;
    // end extract section
    std::pmr::vector<LDDrift::VecPos2D> result;
    // Creating holes in the shape
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& p0 = points[point];
        const LDDrift::VecPos2D& p1 = points[(point + 1) % pointCount];

        CMP_Geometry lineGeom = LDDrift::func::CreateLineGeometry(p0, p1, Thick);

        for (std::size_t lineGeomPoint = 0; lineGeomPoint < LINE_GEOMETRY_POINT_COUNT; ++lineGeomPoint) {
            result.push_back(lineGeom.GetPoint(lineGeomPoint));
        }
    }
    for (std::size_t counter = 0; counter < pointCount; ++counter) {
        const LDDrift::VecPos2D& P00 = points[counter];
        const LDDrift::VecPos2D& P10 = points[(counter + 1) % pointCount];
        const LDDrift::VecPos2D& P01 = points[(counter + 2) % pointCount];

        const LDDrift::VecPos2D VectorLine_1 = P10 - P00;
        const LDDrift::VecPos2D VectorLine_2 = P01 - P10;

        const std::float32_t length_line_1 = VectorLine_1.Length();
        const std::float32_t length_line_2 = VectorLine_2.Length();

        const std::float32_t cross = LDDrift::func::CrossProduct(VectorLine_1, VectorLine_2);

        if (std::abs(cross) < std::numeric_limits<std::float32_t>::epsilon()) continue;

        const std::float32_t side = cross > 0.0f ? -1.0f : 1.0f; // cross > 0 = left | cross < 0 = right

        const LDDrift::VecPos2D NORMAL_1 = LDDrift::VecPos2D{-VectorLine_1.Y, VectorLine_1.X} / length_line_1;
        const LDDrift::VecPos2D NORMAL_2 = LDDrift::VecPos2D{-VectorLine_2.Y, VectorLine_2.X} / length_line_2;

        const VecPos2D Point_1_Line_1 = (P00 + (NORMAL_1 * (HalfThick * side)));
        const VecPos2D Point_2_Line_1 = (P10 + (NORMAL_1 * (HalfThick * side)));

        const VecPos2D Point_1_Line_2 = (P10 + (NORMAL_2 * (HalfThick * side)));
        const VecPos2D Point_2_Line_2 = (P01 + (NORMAL_2 * (HalfThick * side)));

        const VecPos2D intersect = GetLineIntersection(Point_2_Line_1, VectorLine_1, Point_1_Line_2, VectorLine_2);

        result.push_back(Point_2_Line_1);
        result.push_back(Point_1_Line_2);
        result.push_back(P10);

        result.push_back(Point_2_Line_1);
        result.push_back(Point_1_Line_2);
        result.push_back(intersect);
    }
    return result;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::CreateCircle(
    const LDDrift::VecPos2D& center, const std::float32_t radius, const int pointCount) {
    std::pmr::vector<LDDrift::VecPos2D> result;
    const float angleValueToUpdate = 360.0f / static_cast<float>(pointCount);
    float angle = 0;
    for (std::size_t counter = 0; counter < pointCount; ++counter) {
        const float rad = angle * std::numbers::pi_v<float> / 180.0f;
        const float x = center.X + radius * std::cos(rad);
        const float y = center.Y + radius * std::sin(rad);

        const float rad2 = (angle + angleValueToUpdate) * std::numbers::pi_v<float> / 180.0f;
        const float x2 = center.X + radius * std::cos(rad2);
        const float y2 = center.Y + radius * std::sin(rad2);

        angle += angleValueToUpdate;

        result.push_back(center);
        result.push_back({x, y});
        result.push_back({x2, y2});
    }
    return result;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::RoundTriangulation(
    const std::pmr::vector<LDDrift::VecPos2D>& points, const std::float32_t& Thick) {
    // extract data from geometry component
    const std::size_t pointCount = points.size();
    const float HalfThick = Thick / 2;
    // end extract section
    std::pmr::vector<LDDrift::VecPos2D> result;
    // Creating holes in the shape
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& p0 = points[point];
        const LDDrift::VecPos2D& p1 = points[(point + 1) % pointCount];

        CMP_Geometry lineGeom = LDDrift::func::CreateLineGeometry(p0, p1, Thick);

        for (std::size_t lineGeomPoint = 0; lineGeomPoint < LINE_GEOMETRY_POINT_COUNT; ++lineGeomPoint) {
            result.push_back(lineGeom.GetPoint(lineGeomPoint));
        }
    }
    for (const auto& point : points) {
        auto circlePoints = CreateCircle(point, HalfThick);
        for (const auto& circlePoint : circlePoints) {
            result.push_back(circlePoint);
        }
    }
    return result;
}

std::string LDDrift::Triangulation_S::GetSystemName() {
    return SystemName;
}
