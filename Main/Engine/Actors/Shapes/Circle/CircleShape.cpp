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

#include "CircleShape.h"

LDDrift::Actors::Circle::Circle() : radiusNDC_X(0), radiusNDC_Y(0), radius(0), CenterPos(0, 0) {}

LDDrift::Actors::Circle::Circle(const std::float32_t& R) : radiusNDC_X(0), radiusNDC_Y(0), radius(R),
                                                  CenterPos(0, 0) {
    this->SetPointCount(45);
    constexpr uint VectexAngle = 360.0f / 45.0f;
    uint PointIndex = 0;
    for (uint angle = 0; angle < 360; angle += VectexAngle, ++PointIndex) {
        const auto radians = static_cast<std::float32_t>(angle * std::numbers::pi_v<double> / 180.0f);
        this->SetPoint(PointIndex, LDDrift::VecPos2D{
                           CenterPos.X + radiusNDC_X * std::cos(radians), CenterPos.Y + radiusNDC_Y * std::sin(radians)
                       });
    }
}

void LDDrift::Actors::Circle::SetRadius(const std::float32_t& R) {
    radius = R;
    const LDDrift::VecPos2D& ScreenSize = this->GetScreenSize();
    CTM_assert(ScreenSize.X != 0 && ScreenSize.Y != 0, "Screen size is null");
    radiusNDC_X = radius / ScreenSize.X;
    radiusNDC_Y = radius / ScreenSize.Y;
}

std::float32_t LDDrift::Actors::Circle::GetRadius() const {
    return radius;
}

LDDrift::VecCol LDDrift::Actors::Circle::CalculateAverageVertexColor() {
    if (this->IsFillShape()) {
        return this->GetPointColor(0);
    } else {
        LDDrift::VecCol sumColor;
        const std::size_t pointNumber = this->GetPointCount();
        for (std::size_t point = 0; point < pointNumber; ++point) {
            sumColor += this->GetPointColor(point);
        }
        sumColor /= static_cast<std::float32_t>(pointNumber);
        return sumColor;
    }
}

void LDDrift::Actors::Circle::Rebuild() {
    const uint PointCount = this->GetPointCount();

    if (PointCount == 0)
        return;

    const LDDrift::VecPos2D& screenSize = this->GetScreenSize();

    radiusNDC_X = radius / screenSize.X;
    radiusNDC_Y = radius / screenSize.Y;

    for (uint PointIndex = 0; PointIndex < PointCount; ++PointIndex) {
        const auto radians =
            static_cast<std::float32_t>(
                PointIndex * 2.0 * std::numbers::pi_v<double> / PointCount
            );

        this->SetPoint(
            PointIndex,
            LDDrift::VecPos2D{
                CenterPos.X + radius * std::cos(radians),
                CenterPos.Y + radius * std::sin(radians)
            }
        );
    }
}

void LDDrift::Actors::Circle::SetCirclePosition(const LDDrift::VecPos2D& position) {
    CenterPos = position;
}

const LDDrift::VecPos2D& LDDrift::Actors::Circle::GetCirclePosition() const {
    return CenterPos;
}

void LDDrift::Actors::Circle::Rebuild(const int width, const int height) {
    this->SetScreenSize(LDDrift::VecPos2D{static_cast<std::float32_t>(width), static_cast<std::float32_t>(height)});
    this->SetRadius(this->radius);
    const uint VectexAngle = 360 / this->GetPointCount();
    uint PointIndex = 0;
    for (uint angle = 0; angle < 360; angle += VectexAngle, ++PointIndex) {
        const auto radians = static_cast<std::float32_t>(angle * std::numbers::pi_v<double> / 180.0f);
        this->SetPoint(PointIndex, LDDrift::VecPos2D{
                           CenterPos.X + radius * std::cos(radians), CenterPos.Y + radius * std::sin(radians)
                       });
    }
}

void LDDrift::Actors::Circle::Move(const Dir direction) {
    if (direction == Dir::UP) {
        this->MoveUp();
        CenterPos.Y += this->GetSpeed();
        return;
    } else if (direction == Dir::DOWN) {
        this->MoveDown();
        CenterPos.Y -= this->GetSpeed();
        return;
    } else if (direction == Dir::LEFT) {
        this->MoveLeft();
        CenterPos.X -= this->GetSpeed();
        return;
    } else if (direction == Dir::RIGHT) {
        this->MoveRight();
        CenterPos.X += this->GetSpeed();
        return;
    }
}

void LDDrift::Actors::Circle::Rotate(const Angle& angle) {}

LDDrift::Actors::Circle::~Circle() = default;
