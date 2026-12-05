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

#include "Triangulation.h"
#include <stdfloat>
#include "Except.h"
#include "functions.h"

LDDrift::Triangulation_S::Triangulation_S() = default;

LDDrift::Triangulation_S::~Triangulation_S() = default;

bool LDDrift::Triangulation_S::Polygon_CW(const std::pmr::vector<LDDrift::VecPos2D>& geom) {
    const std::size_t pointCount = geom.size();
    using float32_t = float;
    float32_t result = 0;
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& A = geom[point];
        const LDDrift::VecPos2D& B = geom[(point + 1) % pointCount];

        result += -(LDDrift::func::CrossProduct(A, B));
    }
    return ((result / 2) < 0);
}

bool LDDrift::Triangulation_S::Polygon_CCW(const std::pmr::vector<LDDrift::VecPos2D>& geom) {
    const std::size_t pointCount = geom.size();
    using float32_t = float;
    float32_t result = 0;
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
            const float cross = LDDrift::func::CrossProduct(A, B, C);
            if (const auto IsEar =
                (CW && cross > std::numeric_limits<float>::epsilon()) ||
                (CCW && cross < -std::numeric_limits<float>::epsilon()); IsEar) {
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

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::BevelTriangulation(const LDDrift::CMP_Geometry& geom) {
    // extract data from geometry component
    const std::pmr::vector<LDDrift::VecPos2D> points = geom.GetPoints();
    const std::size_t pointCount = points.size();
    const float thick = geom.GetThickness();
    const float HalfThick = thick / 2;
    // end extract section
    std::pmr::vector<LDDrift::VecPos2D> result;
    // Creating holes in the shape
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& p0 = points[point];
        const LDDrift::VecPos2D& p1 = points[(point + 1) % pointCount];

        CMP_Geometry lineGeom = LDDrift::func::CreateLineGeometry(p0, p1, thick);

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

        const float length_line_1 = VectorLine_1.Length();
        const float length_line_2 = VectorLine_2.Length();

        const float cross = LDDrift::func::CrossProduct(VectorLine_1, VectorLine_2);

        if (std::abs(cross) < std::numeric_limits<float>::epsilon()) continue;

        const float side = cross > 0.0f ? -1.0f : 1.0f; // cross > 0 = left | cross < 0 = right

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

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::MiterTriangulation(const LDDrift::CMP_Geometry& geom) {
    // extract data from geometry component
    const std::pmr::vector<LDDrift::VecPos2D> points = geom.GetPoints();
    const std::size_t pointCount = points.size();
    const float thick = geom.GetThickness();
    const float HalfThick = thick / 2;
    // end extract section
    std::pmr::vector<LDDrift::VecPos2D> result;
    // Creating holes in the shape
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& p0 = points[point];
        const LDDrift::VecPos2D& p1 = points[(point + 1) % pointCount];

        CMP_Geometry lineGeom = LDDrift::func::CreateLineGeometry(p0, p1, thick);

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

        const float length_line_1 = VectorLine_1.Length();
        const float length_line_2 = VectorLine_2.Length();

        const float cross = LDDrift::func::CrossProduct(VectorLine_1, VectorLine_2);

        if (std::abs(cross) < std::numeric_limits<float>::epsilon()) continue;

        const float side = cross > 0.0f ? -1.0f : 1.0f; // cross > 0 = left | cross < 0 = right

        const LDDrift::VecPos2D NORMAL_1 = LDDrift::VecPos2D{-VectorLine_1.Y, VectorLine_1.X} / length_line_1;
        const LDDrift::VecPos2D NORMAL_2 = LDDrift::VecPos2D{-VectorLine_2.Y, VectorLine_2.X} / length_line_2;

        const VecPos2D Point_1_Line_1 = (P00 + (NORMAL_1 * (HalfThick * side)));
        const VecPos2D Point_2_Line_1 = (P10 + (NORMAL_1 * (HalfThick * side)));

        const VecPos2D Point_1_Line_2 = (P10 + (NORMAL_2 * (HalfThick * side)));
        const VecPos2D Point_2_Line_2 = (P01 + (NORMAL_2 * (HalfThick * side)));

        PointMath::EquationOfaLine line1;

        line1.a = PointMath::GetLineSlope(Point_1_Line_1, Point_2_Line_1);
        line1.b = PointMath::GetVerticalIntercept(Point_1_Line_1, Point_2_Line_1);

        PointMath::EquationOfaLine line2;

        line2.a = PointMath::GetLineSlope(Point_1_Line_2, Point_2_Line_2);
        line2.b = PointMath::GetVerticalIntercept(Point_1_Line_2, Point_2_Line_2);

        const VecPos2D intersect = GetIntersectPointWithLines(line1, line2);

        result.push_back(Point_2_Line_1);
        result.push_back(Point_1_Line_2);
        result.push_back(P10);

        result.push_back(Point_2_Line_1);
        result.push_back(Point_1_Line_2);
        result.push_back(intersect);
    }
    return result;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Triangulation_S::RoundTriangulation(const LDDrift::CMP_Geometry& geom) {
    // extract data from geometry component
    const std::pmr::vector<LDDrift::VecPos2D> points = geom.GetPoints();
    const std::size_t pointCount = points.size();
    const float thick = geom.GetThickness();
    const float HalfThick = thick / 2;
    // end extract section
    std::pmr::vector<LDDrift::VecPos2D> result;
    // Creating holes in the shape
    for (std::size_t point = 0; point < pointCount; ++point) {
        const LDDrift::VecPos2D& p0 = points[point];
        const LDDrift::VecPos2D& p1 = points[(point + 1) % pointCount];

        CMP_Geometry lineGeom = LDDrift::func::CreateLineGeometry(p0, p1, thick);

        for (std::size_t lineGeomPoint = 0; lineGeomPoint < LINE_GEOMETRY_POINT_COUNT; ++lineGeomPoint) {
            result.push_back(lineGeom.GetPoint(lineGeomPoint));
        }
    }
    constexpr float AngleValueToUpdate = 360.0f / 15;
    float angle = 0.0f;
    for (std::size_t point = 0; point < pointCount; ++point) {
        const float rad1 = angle * std::numbers::pi_v<float> / 180.0f;
        const float rad2 = (angle + AngleValueToUpdate) * std::numbers::pi_v<float> / 180.0f;
        const float x1 = points[point].X + HalfThick * std::cos(rad1);
        const float y1 = points[point].Y + HalfThick * std::sin(rad1);

        const float x2 = points[point].X + HalfThick * std::cos(rad2);
        const float y2 = points[point].Y + HalfThick * std::sin(rad2);

        result.push_back(LDDrift::VecPos2D{x1, y1});
        result.push_back(LDDrift::VecPos2D{x2, y2});
        result.push_back(points[point]);

        angle += (AngleValueToUpdate * 2);
    }
    return result;
}
