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

#include "AutomaticUVTextureDetection.h"
#include <ranges>
#include <System/Triangulation/Triangulation.h>
#include <algorithm>

LDDrift::AutomaticUVTextureDetection::AutomaticUVTextureDetection() = default;

LDDrift::AutomaticUVTextureDetection::~AutomaticUVTextureDetection() = default;

void LDDrift::AutomaticUVTextureDetection::BoundingBoxUVDetectionAlgorithm(
    std::pmr::vector<LDDrift::UV_Struct>& Output, const std::pmr::vector<LDDrift::VecPos2D>& geo) {
    // initialize
    const std::pmr::vector<LDDrift::VecPos2D> triangulated =
        LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(geo);
    const std::size_t geoSize = triangulated.size();
    Output.reserve(geoSize);
    // Find the smallest character and the largest value of x and y
    constexpr std::size_t FirstIndex = 0;
    const std::size_t LastIndex = geoSize - 1;
    float min_x = triangulated[FirstIndex].X;
    float min_y = triangulated[FirstIndex].Y;
    float max_x = triangulated[LastIndex].X;
    float max_y = triangulated[LastIndex].Y;
    for (const auto& point : triangulated) {
        min_x = std::ranges::min(min_x, point.X);
        min_y = std::ranges::min(min_y, point.Y);
        max_x = std::ranges::max(max_x, point.X);
        max_y = std::ranges::max(max_y, point.Y);
    }
    /*                    End                        */

    for (const auto& point : triangulated) {
        UV_Struct newUV;
        newUV.u = (point.X - min_x) / (max_x - min_x);
        newUV.v = (point.Y - min_y) / (max_y - min_y);
        Output.push_back(newUV);
    }
}

void LDDrift::AutomaticUVTextureDetection::CenterEpsilonUVDetectionAlgorithm(
    std::pmr::vector<LDDrift::UV_Struct>& Output, const std::pmr::vector<LDDrift::VecPos2D>& geo) {
    LDDrift::VecPos2D CenterPos;
    const std::size_t pointCount = geo.size();
    // calculate center position
    for (const VecPos2D& point : geo) {
        CenterPos += point;
    }
    CenterPos /= static_cast<float>(pointCount);
    /*                    End                        */

    // calculate radius
    LDDrift::VecPos2D radius;
    for (const VecPos2D& point : geo) {
        radius.X = std::ranges::max(radius.X, std::abs(point.X - CenterPos.X));
        radius.Y = std::ranges::max(radius.Y, std::abs(point.Y - CenterPos.Y));
    }

    const std::pmr::vector<LDDrift::VecPos2D> triangulated =
        LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(geo);
    for (const VecPos2D& point : triangulated) {
        UV_Struct newUV;
        newUV.u = 0.5f + (point.X - CenterPos.X) * (2.0f * radius.X);
        newUV.v = 0.5f + (point.Y - CenterPos.Y) * (2.0f * radius.Y);
        Output.push_back(newUV);
    }
}

void LDDrift::AutomaticUVTextureDetection::RadialUVDetectionAlgorithm(std::pmr::vector<LDDrift::UV_Struct>& Output,
                                                                      const std::pmr::vector<LDDrift::VecPos2D>& geo) {
    // calculate center pos
    LDDrift::VecPos2D centerPos;
    const std::size_t pointCount = geo.size();
    for (const auto& point : geo) {
        centerPos += point;
    }
    centerPos /= static_cast<float>(pointCount);

    const std::pmr::vector<LDDrift::VecPos2D> triangulated =
        LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(geo);
    // calculate max distance from {0, 0} pos
    float MaxDis = 0.0f;
    for (const auto& point : geo) {
        const float dx = point.X - centerPos.X;
        const float dy = point.Y - centerPos.Y;
        MaxDis = std::ranges::max(MaxDis, std::sqrt(dx * dx + dy * dy));
    }
    for (const auto& point : triangulated) {
        const float dx = point.X - centerPos.X;
        const float dy = point.Y - centerPos.Y;
        const float angle = std::atan2(dx, dy);
        const float dis = std::sqrt(dx * dx + dy * dy);
        UV_Struct newUV;
        newUV.u = (angle * std::numbers::pi_v<float>) / (2.0f * std::numbers::pi_v<float>);
        newUV.v = dis / MaxDis;
        Output.push_back(newUV);
    }
}

std::pmr::vector<LDDrift::UV_Struct> LDDrift::AutomaticUVTextureDetection::Detect(
    const LDDrift::CMP_Geometry& geometry,
    const AutomaticUVTextureDetectionAlgorithm& UVDetectionAlgorithm) {
    std::pmr::vector<UV_Struct> DetectedUVs;
    if (UVDetectionAlgorithm == AutomaticUVTextureDetectionAlgorithm::BoundingBox) {
        BoundingBoxUVDetectionAlgorithm(DetectedUVs, geometry.GetPoints());
    } else if (UVDetectionAlgorithm == AutomaticUVTextureDetectionAlgorithm::CenterEpsilon) {
        CenterEpsilonUVDetectionAlgorithm(DetectedUVs, geometry.GetPoints());
    } else if (UVDetectionAlgorithm == AutomaticUVTextureDetectionAlgorithm::Radial) {
        RadialUVDetectionAlgorithm(DetectedUVs, geometry.GetPoints());
    }
    return DetectedUVs;
}
