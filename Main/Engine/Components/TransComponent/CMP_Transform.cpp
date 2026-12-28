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

#include "CMP_Transform.h"

#include "System/ECS/EntityComponentSystem.h"

LDDrift::CMP_Transform::CMP_Transform() = default;

LDDrift::CMP_Transform::~CMP_Transform() = default;

void LDDrift::CMP_Transform::SetRotation(const LDDrift::Angle& Rotation_) {
    rotation = Rotation_;
}

void LDDrift::CMP_Transform::SetScale(const Scale& Scale_) {
    scale = Scale_;
}

void LDDrift::CMP_Transform::SetTranslation(const LDDrift::VecPos2D& Translation_) {
    translation = Translation_;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::CMP_Transform::Calculate(
    const std::pmr::vector<LDDrift::VecPos2D>& pointPositions) const {
    // calculate center point position for shape
    auto points = pointPositions;
    const std::size_t pointCount = points.size();
    LDDrift::VecPos2D center{0, 0};
    for (const auto& point : points) {
        center += point;
    }
    center /= static_cast<std::float32_t>(pointCount);
    // use scale
    for (LDDrift::VecPos2D& point : points) {
        point.X = center.X + (point.X - center.X) * scale.x;
        point.Y = center.Y + (point.Y - center.Y) * scale.y;
    }
    // use rotation
    const std::float32_t rad = rotation.GetAngleRadians();
    const std::float32_t sinRad = std::sin(rad);
    const std::float32_t cosRad = std::cos(rad);
    for (LDDrift::VecPos2D& point : points) {
        const std::float32_t Base_X_Value = point.X - center.X;
        const std::float32_t Base_Y_Value = point.Y - center.Y;
        point.X = Base_X_Value * cosRad - Base_Y_Value * sinRad;
        point.Y = Base_X_Value * sinRad + Base_Y_Value * cosRad;
        point.X += center.X;
        point.Y += center.Y;
    }
    // use translation
    if (const bool useTranslation = translation.X != 0 || translation.Y != 0; useTranslation) {
        for (LDDrift::VecPos2D& point : points) {
            point += translation;
        }
    }
    return points;
}

const LDDrift::CMP_Transform::Scale& LDDrift::CMP_Transform::GetScale() const noexcept {
    return scale;
}

const LDDrift::VecPos2D& LDDrift::CMP_Transform::GetTranslation() const noexcept {
    return translation;
}

const LDDrift::Angle& LDDrift::CMP_Transform::GetRotation() const noexcept {
    return rotation;
}

