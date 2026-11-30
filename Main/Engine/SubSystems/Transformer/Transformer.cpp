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

#include "Transformer.h"
#include <Actors/Shapes/MainShape/Shape.h>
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

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Transformer::TransformToNDC_Position(const LDDrift::Actors::Shape* shape) {
    std::pmr::vector<LDDrift::VecPos2D> NDC_pointPositon;
    for (const std::pmr::vector<LDDrift::VecPos2D>& points = shape->GetGlobalPoints();
         const LDDrift::VecPos2D& point : points) {
        NDC_pointPositon.push_back({
            (point.X - static_cast<std::float32_t>(halfWidthScreen)) / static_cast<std::float32_t>(halfWidthScreen),
            (point.Y - static_cast<std::float32_t>(halfHeightScreen)) / static_cast<std::float32_t>(halfHeightScreen)
        });
    }
    return NDC_pointPositon;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Transformer::TransformToGlobalPosition(const LDDrift::Actors::Shape* shape) {
    std::pmr::vector<LDDrift::VecPos2D> globalPosition;
    for (const std::pmr::vector<LDDrift::VecPos2D>& points = shape->GetGlobalPoints();
         const LDDrift::VecPos2D& point : points) {
        globalPosition.push_back({
            (point.X + 1.0f) * static_cast<std::float32_t>(halfWidthScreen),
            (point.Y + 1.0f) * static_cast<std::float32_t>(halfHeightScreen)
        });
    }
    return globalPosition;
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

std::pmr::vector<LDDrift::Actors::Line::PNT> LDDrift::Transformer::TransformToNDC_Position(
    const std::pmr::vector<LDDrift::Actors::Line::PNT>& points) {
    std::pmr::vector<LDDrift::Actors::Line::PNT> NDC_pointPositon;
    LDDrift::Actors::Line::PNT NDC_point;
    for (const auto& [Point_1, Point_2, Point_3] : points) {
        NDC_point.Point_1 = LDDrift::Transformer::TransformToNDC_Position(Point_1);
        NDC_point.Point_2 = LDDrift::Transformer::TransformToNDC_Position(Point_2);
        NDC_point.Point_3 = LDDrift::Transformer::TransformToNDC_Position(Point_3);

        NDC_pointPositon.push_back(NDC_point);
    }
    return NDC_pointPositon;
}

std::pmr::vector<LDDrift::Actors::Line::PNT> LDDrift::Transformer::TransformToGlobalPosition(
    const std::pmr::vector<LDDrift::Actors::Line::PNT>& points) {
    std::pmr::vector<LDDrift::Actors::Line::PNT> globalPosition;
    LDDrift::Actors::Line::PNT globalPoint;
    for (const auto& [Point_1, Point_2, Point_3] : points) {
        globalPoint.Point_1 = LDDrift::Transformer::TransformToGlobalPosition(Point_1);
        globalPoint.Point_2 = LDDrift::Transformer::TransformToGlobalPosition(Point_2);
        globalPoint.Point_3 = LDDrift::Transformer::TransformToGlobalPosition(Point_3);

        globalPosition.push_back(globalPoint);
    }
    return globalPosition;
}

std::pmr::vector<std::float32_t> LDDrift::Transformer::TransformToGlobalPosition(const std::pmr::vector<std::float32_t>& positions) {
    std::pmr::vector<std::float32_t> globalPosition;
    const std::size_t vertexCount = positions.size() / 3;
    for (std::size_t point = 0; point < vertexCount; ++point) {
        globalPosition.push_back((positions[point * 3 + 0] + 1.0f) * static_cast<std::float32_t>(halfWidthScreen));
        globalPosition.push_back((positions[point * 3 + 1] + 1.0f) * static_cast<std::float32_t>(halfHeightScreen));
        globalPosition.push_back(0.0f);
    }
    return globalPosition;
}

std::pmr::vector<std::float32_t> LDDrift::Transformer::TransformToNDC_Position(const std::pmr::vector<std::float32_t>& positions) {
    std::pmr::vector<std::float32_t> NDCPosition;
    const std::size_t vertexCount = positions.size() / 3;
    for (std::size_t point = 0; point < vertexCount; ++point) {
        NDCPosition.push_back(
            (positions[point * 3 + 0] - static_cast<std::float32_t>(halfWidthScreen)) / static_cast<std::float32_t>(halfWidthScreen));
        NDCPosition.push_back(
            (positions[point * 3 + 1] - static_cast<std::float32_t>(halfHeightScreen)) / static_cast<std::float32_t>(halfHeightScreen));
        NDCPosition.push_back(0.0f);
    }
    return NDCPosition;
}
