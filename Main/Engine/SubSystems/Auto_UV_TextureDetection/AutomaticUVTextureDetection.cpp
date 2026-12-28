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

#include "AutomaticUVTextureDetection.h"
#include <ranges>
#include <System/Triangulation/Triangulation.h>
#include <algorithm>

LDDrift::AutomaticUVTextureDetection::AutomaticUVTextureDetection() = default;

LDDrift::AutomaticUVTextureDetection::~AutomaticUVTextureDetection() = default;

void LDDrift::AutomaticUVTextureDetection::BoundingBoxUVDetectionAlgorithm(
    std::pmr::vector<LDDrift::UV_Struct>& Output, const std::pmr::vector<LDDrift::VecPos2D>& geo) {
    // initialize
    const std::size_t geoSize = geo.size();
    Output.reserve(geoSize);
    // Find the smallest character and the largest value of x and y
    constexpr std::size_t FirstIndex = 0;
    const std::size_t LastIndex = geoSize - 1;
    std::float32_t min_x = geo[FirstIndex].X;
    std::float32_t min_y = geo[FirstIndex].Y;
    std::float32_t max_x = geo[LastIndex].X;
    std::float32_t max_y = geo[LastIndex].Y;
    for (const auto& point : geo) {
        min_x = std::ranges::min(min_x, point.X);
        min_y = std::ranges::min(min_y, point.Y);
        max_x = std::ranges::max(max_x, point.X);
        max_y = std::ranges::max(max_y, point.Y);
    }
    /*                    End                        */

    for (const auto& point : geo) {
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
    for (const VecPos2D& point : geo) {
        UV_Struct newUV;
        newUV.u = 0.5f + (point.X - CenterPos.X) / (2.0f * radius.X);
        newUV.v = 0.5f + (point.Y - CenterPos.Y) / (2.0f * radius.Y);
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

    // calculate max distance from {0, 0} pos
    float MaxDis = 0.0f;
    for (const auto& point : geo) {
        const float dx = point.X - centerPos.X;
        const float dy = point.Y - centerPos.Y;
        MaxDis = std::ranges::max(MaxDis, std::sqrt(dx * dx + dy * dy));
    }
    for (const auto& point : geo) {
        const float dx = point.X - centerPos.X;
        const float dy = point.Y - centerPos.Y;
        const float angle = std::atan2(dy, dx);
        const float dis = std::sqrt(dx * dx + dy * dy);
        UV_Struct newUV;
        newUV.u = (angle + std::numbers::pi_v<float>) / (2.0f * std::numbers::pi_v<float>);
        newUV.v = dis / MaxDis;
        Output.push_back(newUV);
    }
}

std::pmr::vector<LDDrift::UV_Struct> LDDrift::AutomaticUVTextureDetection::Detect(
    const std::pmr::vector<LDDrift::VecPos2D>& Data,
    const AutomaticUVTextureDetectionAlgorithm& UVDetectionAlgorithm) {
    std::pmr::vector<UV_Struct> DetectedUVs;
    if (UVDetectionAlgorithm == AutomaticUVTextureDetectionAlgorithm::BoundingBox) {
        BoundingBoxUVDetectionAlgorithm(DetectedUVs, Data);
    } else if (UVDetectionAlgorithm == AutomaticUVTextureDetectionAlgorithm::CenterEpsilon) {
        CenterEpsilonUVDetectionAlgorithm(DetectedUVs, Data);
    } else if (UVDetectionAlgorithm == AutomaticUVTextureDetectionAlgorithm::Radial) {
        RadialUVDetectionAlgorithm(DetectedUVs, Data);
    }
    return DetectedUVs;
}
