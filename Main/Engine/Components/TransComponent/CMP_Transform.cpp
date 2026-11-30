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

#include "CMP_Transform.h"

#include "System/ECS/EntityComponentSystem.h"

LDDrift::CMP_Transform::CMP_Transform() = default;

LDDrift::CMP_Transform::CMP_Transform(EntityComponentSystem* const ECS_) {
    ECS = ECS_;
}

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

void LDDrift::CMP_Transform::Calculate() const {
    NPV_assert(ECS)
    const auto index = IndexThisComponentInECS();
    if (!index.has_value()) {
        return;
    }
    if (!ECS->entities[index.value()].GeometryComponentIndex.has_value()) {
        return;
    }
    CMP_Geometry* const geometryComponent = ECS->GetComponent<LDDrift::CMP_Geometry>(
        ECS->entities[index.value()].entity);
    // calculate center point position for shape
    auto points = geometryComponent->GetPoints();
    LDDrift::VecPos2D center{0, 0};
    for (const auto& point : points) {
        center += point;
    }
    center /= static_cast<std::float32_t>(points.size());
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
    const bool useTranslation = translation.X != 0 || translation.Y != 0;
    const std::uint32_t pointCount = points.size();
    // use translation
    if (useTranslation) {
        for (LDDrift::VecPos2D& point : points) {
            point += translation;
        }
    }
    for (std::uint32_t pointIndex = 0; pointIndex < pointCount; ++pointIndex) {
        geometryComponent->SetPoint(pointIndex, points[pointIndex]);
    }
}

constexpr const LDDrift::CMP_Transform::Scale& LDDrift::CMP_Transform::GetScale() const noexcept {
    return scale;
}

constexpr const LDDrift::VecPos2D& LDDrift::CMP_Transform::GetTranslation() const noexcept {
    return translation;
}

constexpr const LDDrift::Angle& LDDrift::CMP_Transform::GetRotation() const noexcept {
    return rotation;
}

std::optional<std::uint32_t> LDDrift::CMP_Transform::IndexThisComponentInECS() const noexcept {
    std::uint32_t index = 0;
    for (const auto& trm : ECS->entities) {
        if (trm.TransformComponentIndex.has_value()) {
            if (this == &ECS->transforms[trm.TransformComponentIndex.value()]) {
                return index;
            }
        }
        ++index;
    }
    return std::nullopt;
}
