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

#include "Shape.h"
#include "SubSystems/Transformer/Transformer.h"

LDDrift::Actors::Shape::Shape() : joinLineAlgorithm(LDDrift::JoinLineType::Null), screenSize(0, 0), OriginalPosition(0, 0),
                                  PointCount(0), Speed(0.01),
                                  SpeedNDC_X(0), SpeedNDC_Y(0), FillShape(true), Thickness(0), HaveThickness(false) {}

void LDDrift::Actors::Shape::MoveUp() {
    for (LDDrift::VecPos2D& point : Points) {
        point.Y += Speed;
    }
    OriginalPosition.Y += Speed;
}

void LDDrift::Actors::Shape::MoveDown() {
    for (VecPos2D& point : Points) {
        point.Y -= Speed;
    }
    OriginalPosition.Y -= Speed;
}

void LDDrift::Actors::Shape::MoveLeft() {
    for (VecPos2D& point : Points) {
        point.X -= Speed;
    }
    OriginalPosition.X -= Speed;
}

void LDDrift::Actors::Shape::MoveRight() {
    for (VecPos2D& point : Points) {
        point.X += Speed;
    }
    OriginalPosition.X += Speed;
}

void LDDrift::Actors::Shape::SetOriginalPosition(const LDDrift::VecPos2D& pos) {
    OriginalPosition = pos;
}

void LDDrift::Actors::Shape::Rotate(const Angle& angle) {
    const std::float32_t radians = angle.GetAngleRadians();

    const std::float32_t cosRadians = std::cos(radians);
    const std::float32_t sinRadians = std::sin(radians);

    std::pmr::vector<LDDrift::VecPos2D> globalPoints = this->GetGlobalPoints();
    for (LDDrift::VecPos2D& point : globalPoints) {
        const std::float32_t x = point.X - OriginalPosition.X;
        const std::float32_t y = point.Y - OriginalPosition.Y;

        const std::float32_t rotatedX = x * cosRadians - y * sinRadians;
        const std::float32_t rotatedY = x * sinRadians + y * cosRadians;

        point.X = rotatedX + OriginalPosition.X;
        point.Y = rotatedY + OriginalPosition.Y;
    }
    Points = globalPoints;
}

LDDrift::VecPos2D LDDrift::Actors::Shape::GetOriginalPositionToCenter_global() const {
    LDDrift::VecPos2D CenterPos;
    std::float32_t area = 0.0f;
    std::float32_t cx = 0.0f;
    std::float32_t cy = 0.0f;

    for (std::size_t i = 0; i < PointCount; ++i) {
        const VecPos2D& p0 = Points[i];
        const VecPos2D& p1 = Points[(i + 1) % PointCount];

        const std::float32_t cross =
            p0.X * p1.Y -
            p1.X * p0.Y;

        area += cross;
        cx += (p0.X + p1.X) * cross;
        cy += (p0.Y + p1.Y) * cross;
    }

    area *= 0.5f;

    if (std::abs(area) < std::numeric_limits<std::float32_t>::epsilon()) {
        CenterPos = {0.0f, 0.0f};
        return CenterPos;
    }

    cx /= 6.0f * area;
    cy /= 6.0f * area;

    CenterPos = {cx, cy};
    return CenterPos;
}

void LDDrift::Actors::Shape::SetOriginalPositionToCenter() {
    if (ShapeIsConvex()) {
        LDDrift::VecPos2D sum;
        for (const auto& point : Points) {
            sum += point;
        }
        sum /= static_cast<std::float32_t>(Points.size());
        OriginalPosition = sum;
        return;
    } else {
        std::float32_t area = 0.0f;
        std::float32_t cx = 0.0f;
        std::float32_t cy = 0.0f;

        for (std::size_t i = 0; i < PointCount; ++i) {
            const VecPos2D& p0 = Points[i];
            const VecPos2D& p1 = Points[(i + 1) % PointCount];

            const std::float32_t cross =
                p0.X * p1.Y -
                p1.X * p0.Y;

            area += cross;
            cx += (p0.X + p1.X) * cross;
            cy += (p0.Y + p1.Y) * cross;
        }

        area *= 0.5f;

        if (std::abs(area) < std::numeric_limits<std::float32_t>::epsilon()) {
            OriginalPosition = {0.0f, 0.0f};
            return;
        }

        cx /= 6.0f * area;
        cy /= 6.0f * area;

        OriginalPosition = {cx, cy};
        return;
    }
}

void LDDrift::Actors::Shape::SetPointCount(const std::size_t point_count) {
    GLB_assert(point_count >= 3)
    PointCount = point_count;
    Points.clear();
    for (std::size_t point = 0; point < point_count; ++point) {
        Points.emplace_back();
    }
}

std::size_t LDDrift::Actors::Shape::GetPointCount() const {
    return PointCount;
}

void LDDrift::Actors::Shape::SetSpeed(const std::float32_t spd) {
    Speed = spd;
    SpeedNDC_X = Speed / screenSize.X;
    SpeedNDC_Y = Speed / screenSize.Y;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Actors::Shape::GetNDC_Points() const {
    return LDDrift::Transformer::TransformToNDC_Position(Points);
}

void LDDrift::Actors::Shape::SetPoint(const std::size_t point_index, const LDDrift::VecPos2D& pos) {
    GLB_assert(point_index >= 0 && point_index < PointCount)
    Points[point_index] = pos;
}

const LDDrift::VecPos2D& LDDrift::Actors::Shape::GetGlobalPoint(const std::size_t point_index) const {
    OOR_assert(point_index, 0, Points.size() - 1);
    return Points[point_index];
}

LDDrift::VecPos2D LDDrift::Actors::Shape::GetNDC_Point(const std::size_t point_index) const {
    OOR_assert(point_index, 0, Points.size() - 1);
    return LDDrift::Transformer::TransformToNDC_Position(Points[point_index]);
}

void LDDrift::Actors::Shape::SetPointColor(const uint point_index, const LDDrift::VecCol& color) {
    OOR_assert(point_index, 0, Points.size() - 1);
    if (ColorOfPoints.empty()) {
        ColorOfPoints.reserve(PointCount);
        for (uint index = 0; index < PointCount; ++index) {
            ColorOfPoints.emplace_back();
        }
    }
    ColorOfPoints[point_index] = color;
}

const LDDrift::VecPos2D& LDDrift::Actors::Shape::GetOriginalPosition_global() const {
    return OriginalPosition;
}

const LDDrift::VecCol& LDDrift::Actors::Shape::GetPointColor(const std::size_t point_index) const {
    OOR_assert(point_index, 0, Points.size() - 1);
    return ColorOfPoints[point_index];
}

std::float32_t LDDrift::Actors::Shape::GetSpeed() const {
    return Speed;
}

std::float32_t LDDrift::Actors::Shape::GetSpeedNDC_X() const {
    return SpeedNDC_X;
}

std::float32_t LDDrift::Actors::Shape::GetSpeedNDC_Y() const {
    return SpeedNDC_Y;
}

void LDDrift::Actors::Shape::Move(const Dir direction) {
    if (direction == Dir::UP) {
        this->MoveUp();
        return;
    } else if (direction == Dir::DOWN) {
        this->MoveDown();
        return;
    } else if (direction == Dir::LEFT) {
        this->MoveLeft();
        return;
    } else if (direction == Dir::RIGHT) {
        this->MoveRight();
        return;
    }
}

const std::pmr::vector<LDDrift::VecPos2D>& LDDrift::Actors::Shape::GetGlobalPoints() const {
    return Points;
}

void LDDrift::Actors::Shape::ResetPointCount() {
    PointCount = 0;
}

void LDDrift::Actors::Shape::ResetPoints() {
    Points.clear();
}

void LDDrift::Actors::Shape::ResetColorOfPoints() {
    ColorOfPoints.clear();
}

void LDDrift::Actors::Shape::ResetOriginalPosition() {
    OriginalPosition.X = Points[0].X;
    OriginalPosition.Y = Points[0].Y;
}

void LDDrift::Actors::Shape::SetFillColor(const bool IsFillShape) {
    FillShape = IsFillShape;
}

void LDDrift::Actors::Shape::SetThickness(const std::float32_t thickness) {
    GLB_assert(thickness >= 0.0f)
    Thickness = thickness;
    HaveThickness = true;
}

bool LDDrift::Actors::Shape::IsFillShape() const {
    return FillShape;
}

std::float32_t LDDrift::Actors::Shape::GetThickness() const {
    return Thickness;
}

LDDrift::VecPos2D LDDrift::Actors::Shape::CalculateAveragePointPosition() const {
    LDDrift::VecPos2D averagePoint;
    for (const auto& point : Points) {
        averagePoint += point;
    }
    averagePoint /= static_cast<std::float32_t>(this->GetPointCount());
    return LDDrift::Transformer::TransformToGlobalPosition(averagePoint);
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::Actors::Shape::TransformPoints() const {
    const std::float32_t halfWidthScreen = screenSize.X / 2;
    const std::float32_t halfHeightScreen = screenSize.Y / 2;
    std::pmr::vector<LDDrift::VecPos2D> tPoints;
    tPoints.reserve(Points.size());
    std::size_t index = 0;
    for (const LDDrift::VecPos2D& point : Points) {
        tPoints.emplace_back();
        tPoints[index].X = (point.X - halfWidthScreen) / halfWidthScreen;
        tPoints[index].Y = (point.Y - halfHeightScreen) / halfHeightScreen;
        ++index;
    }
    return tPoints;
}

void LDDrift::Actors::Shape::SetScreenSize(const LDDrift::VecPos2D& size) {
    screenSize = size;
}

const LDDrift::VecPos2D& LDDrift::Actors::Shape::GetScreenSize() const {
    return screenSize;
}

const std::pmr::vector<LDDrift::VecCol>& LDDrift::Actors::Shape::GetColorOfPoints() const {
    return ColorOfPoints;
}

bool LDDrift::Actors::Shape::IsHaveThickness() const {
    return HaveThickness;
}

// پیاده سازی تابع بررسی convex بودن شکل
bool LDDrift::Actors::Shape::ShapeIsConvex() {
    return !ShapeIsConcave();
}

void LDDrift::Actors::Shape::SetAllPointsColor(const LDDrift::VecCol& targetColor) {
    ColorOfPoints.clear();
    ColorOfPoints.reserve(Points.size());
    const std::size_t pointCountShape = Points.size();
    for (std::size_t point = 0; point < pointCountShape; ++point) {
        ColorOfPoints.push_back(targetColor);
    }
}

LDDrift::VecPos2D LDDrift::Actors::Shape::GetOriginalPosition_NDC() const {
    return LDDrift::Transformer::TransformToNDC_Position(OriginalPosition);
}

bool LDDrift::Actors::Shape::ShapeIsConcave() {
    isConcave = false;
    if (PointCount < 3) {
        return false;
    }
    const auto Cross = [](const VecPos2D& a, const VecPos2D& b, const VecPos2D& c) -> const std::float32_t
    {
        return (b.X - a.X) * (c.Y - a.Y) - (b.Y - a.Y) * (c.X - a.X);
    };
    const auto TranslateCross = [](const std::float32_t crossValue) -> const int
    {
        if (crossValue == 0) {
            return 0;
        } else if (crossValue > 0) {
            return 1;
        } else {
            return -1;
        }
    };
    const std::float32_t crossOfBeginPoints = Cross(GetGlobalPoint(0), GetGlobalPoint(1), GetGlobalPoint(2));
    int prevDir = TranslateCross(crossOfBeginPoints);
    for (std::size_t curr = 1; curr < PointCount; ++curr) {
        const std::size_t prev = (curr + PointCount - 1) % PointCount;
        const std::size_t next = (curr + 1) % PointCount;

        const std::float32_t crossResult = Cross(GetGlobalPoint(prev), GetGlobalPoint(curr), GetGlobalPoint(next));

        if (crossResult == 0) {
            continue;
        }

        if (prev > 0) {
            const int currentCrossDir = TranslateCross(crossResult);
            if (std::abs(currentCrossDir - prevDir) == 2) { // start of -if-
                isConcave = true;
                break;
            } // end of -if-
            prevDir = currentCrossDir;
        } else {
            const int currentCrossDir = TranslateCross(crossResult);
            if (std::abs(currentCrossDir - prevDir) == 2) {
                isConcave = true;
                break;
            }
            prevDir = currentCrossDir;
        }
    }
    return isConcave;
}

void LDDrift::Actors::Shape::SetJoinLineAlgorithm(const LDDrift::JoinLineType _joinLineAlgorithm) {
    if (_joinLineAlgorithm == LDDrift::JoinLineType::Round || _joinLineAlgorithm == LDDrift::JoinLineType::Bevel ||
        _joinLineAlgorithm == LDDrift::JoinLineType::Miter) {
        joinLineAlgorithm = _joinLineAlgorithm;
    } else {
        joinLineAlgorithm = std::nullopt;
    }
}

std::optional<LDDrift::JoinLineType> LDDrift::Actors::Shape::GetJoinLineAlgorithm() const {
    return joinLineAlgorithm.has_value() ? joinLineAlgorithm : std::nullopt;
}

LDDrift::Actors::Shape::~Shape() = default;
