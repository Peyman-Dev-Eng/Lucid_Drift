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

#include "Transformer.h"
int LDDrift::Transformer::widthScreen = 1920;
int LDDrift::Transformer::halfWidthScreen = (1920 / 2);
int LDDrift::Transformer::heightScreen = 1080;
int LDDrift::Transformer::halfHeightScreen = (1080 / 2);
std::float32_t LDDrift::Transformer::TransformToNDC_Position(const std::float32_t pointPos, const char posType) {
    if (posType == 'x' || posType == 'X') {
        return (pointPos - static_cast<std::float32_t>(halfWidthScreen)) / static_cast<std::float32_t>(halfWidthScreen);
    } else if (posType == 'y' || posType == 'Y') {
        return (pointPos - static_cast<std::float32_t>(halfHeightScreen)) / static_cast<std::float32_t>(halfHeightScreen);
    }
    constexpr bool posTypeInputArgumentFunctionIsNotAvailable = false;
    GLB_assert(posTypeInputArgumentFunctionIsNotAvailable);
}

std::float32_t LDDrift::Transformer::TransformToGlobalPosition(const std::float32_t pointPos, const char posType) {
    if (posType == 'x' || posType == 'X') {
        return (pointPos + 1.0f) * static_cast<std::float32_t>(halfWidthScreen);
    } else if (posType == 'y' || posType == 'Y') {
        return (pointPos + 1.0f) * static_cast<std::float32_t>(halfHeightScreen);
    }
    constexpr bool posTypeInputArgumentFunctionIsNotAvailable = false;
    GLB_assert(posTypeInputArgumentFunctionIsNotAvailable);
}

LDDrift::VecPos2D LDDrift::Transformer::TransformToNDC_Position(const LDDrift::VecPos2D& point) {
    return LDDrift::VecPos2D{
        (point.X - static_cast<std::float32_t>(halfWidthScreen)) / static_cast<std::float32_t>(halfWidthScreen),
        (point.Y - static_cast<std::float32_t>(halfHeightScreen)) / static_cast<std::float32_t>(halfHeightScreen)
    };
}

LDDrift::VecPos2D LDDrift::Transformer::TransformToGlobalPosition(const LDDrift::VecPos2D& point) {
    return LDDrift::VecPos2D{
        (point.X + 1.0f) * static_cast<std::float32_t>(halfWidthScreen),
        (point.Y + 1.0f) * static_cast<std::float32_t>(halfHeightScreen)
    };
}

std::pmr::vector<LDDrift::VecPos2D>
LDDrift::Transformer::TransformToNDC_Position(const std::pmr::vector<LDDrift::VecPos2D>& points) {
    std::pmr::vector<LDDrift::VecPos2D> NDC_pointPositon;
    for (const LDDrift::VecPos2D& point : points) {
        NDC_pointPositon.push_back(LDDrift::Transformer::TransformToNDC_Position(point));
    }
    return NDC_pointPositon;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Transformer::TransformToGlobalPosition(
    const std::pmr::vector<LDDrift::VecPos2D>& points) {
    std::pmr::vector<LDDrift::VecPos2D> globalPointPosition;
    for (const LDDrift::VecPos2D& point : points) {
        globalPointPosition.push_back(LDDrift::Transformer::TransformToGlobalPosition(point));
    }
    return globalPointPosition;
}

std::pmr::vector<std::float32_t> LDDrift::Transformer::TransformToGlobalPosition(const std::pmr::vector<std::float32_t>& positions) {
    std::pmr::vector<std::float32_t> globalPosition;
    const std::size_t vertexCount = positions.size() / 3;
    for (std::size_t point = 0; point < vertexCount; ++point) {
        globalPosition.push_back((positions[point * 3 + 0] + 1.0f) * static_cast<float>(halfWidthScreen));
        globalPosition.push_back((positions[point * 3 + 1] + 1.0f) * static_cast<float>(halfHeightScreen));
        globalPosition.push_back(0.0f);
    }
    return globalPosition;
}

std::pmr::vector<std::float32_t> LDDrift::Transformer::TransformToNDC_Position(const std::pmr::vector<std::float32_t>& positions) {
    std::pmr::vector<std::float32_t> NDCPosition;
    const std::size_t vertexCount = positions.size() / 3;
    for (std::size_t point = 0; point < vertexCount; ++point) {
        NDCPosition.push_back(
            (positions[point * 3 + 0] - static_cast<float>(halfWidthScreen)) / static_cast<float>(halfWidthScreen));
        NDCPosition.push_back(
            (positions[point * 3 + 1] - static_cast<float>(halfHeightScreen)) / static_cast<float>(halfHeightScreen));
        NDCPosition.push_back(0.0f);
    }
    return NDCPosition;
}
