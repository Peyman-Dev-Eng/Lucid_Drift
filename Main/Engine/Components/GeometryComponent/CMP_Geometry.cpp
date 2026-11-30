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

#include "CMP_Geometry.h"

#include "functions.h"

LDDrift::CMP_Geometry::CMP_Geometry() = default;

LDDrift::CMP_Geometry::CMP_Geometry(EntityComponentSystem* const ECS_) {
    ECS = ECS_;
}

LDDrift::CMP_Geometry::CMP_Geometry(const CMP_Geometry& other) {
    points = other.points;
    thickness = other.thickness;
}

LDDrift::CMP_Geometry::CMP_Geometry(const std::pmr::vector<LDDrift::VecPos2D>& InputPoints) {
    points = InputPoints;
}

LDDrift::CMP_Geometry::~CMP_Geometry() = default;

void LDDrift::CMP_Geometry::SetPoint(const std::uint32_t& index, const LDDrift::VecPos2D& point) {
    OOR_assert(index, 0, points.size() - 1)
    points[index] = point;
}

std::optional<std::int16_t> LDDrift::CMP_Geometry::FindPoint(const LDDrift::VecPos2D& point) const noexcept {
    std::int16_t index = 0;
    for (const LDDrift::VecPos2D& mainPoint : points) {
        if (mainPoint == point) {
            return index;
        }
        ++index;
    }
    return std::nullopt;
}

bool LDDrift::CMP_Geometry::RemovePoint(const LDDrift::VecPos2D& point) {
    if (const auto index = FindPoint(point); index.has_value()) {
        points.erase(points.begin() + index.value());
        return true;
    }
    return false;
}

void LDDrift::CMP_Geometry::RemoveAllPoints() {
    points.clear();
}

void LDDrift::CMP_Geometry::EnableThickness(const std::float32_t& InputThickness) {
    GLB_assert(InputThickness >= std::numeric_limits<std::float32_t>::epsilon())
    thickness = InputThickness;
}

void LDDrift::CMP_Geometry::DisableThickness() noexcept {
    thickness = -1;
}

bool LDDrift::CMP_Geometry::IsEnableThickness() const noexcept {
    return thickness != -1;
}

bool LDDrift::CMP_Geometry::IsConvexGeometry() const {
    if (points.size() < 3) {
        return false;
    }
    bool positive = false;
    bool negative = false;
    using eps = std::numeric_limits<std::float32_t>;
    const std::uint32_t PointCount = points.size();
    for (std::uint32_t currentPoint = 0; currentPoint < PointCount; ++currentPoint) {
        const std::uint32_t previousPoint = currentPoint == 0 ? PointCount - 1 : currentPoint - 1;
        const std::uint32_t nextPoint = (currentPoint + 1) % PointCount;

        const std::float32_t cross = LDDrift::func::CrossProduct(points[previousPoint], points[currentPoint],
                                                                 points[nextPoint]);
        if (cross > eps::epsilon()) {
            positive = true;
        }
        if (cross < -eps::epsilon()) {
            negative = true;
        }
        if (positive && negative) {
            return false;
        }
    }
    return negative || positive;
}

bool LDDrift::CMP_Geometry::IsConcaveGeometry() const {
    if (points.size() < 3) {
        return false;
    }
    bool positive = false;
    bool negative = false;
    const std::uint32_t PointCount = points.size();
    using eps = std::numeric_limits<std::float32_t>;
    for (std::uint32_t currentPoint = 0; currentPoint < PointCount; ++currentPoint) {
        const std::uint32_t previousPoint = currentPoint == 0 ? PointCount - 1 : currentPoint - 1;
        const std::uint32_t nextPoint = (currentPoint + 1) % PointCount;

        const std::float32_t cross = LDDrift::func::CrossProduct(points[previousPoint], points[currentPoint],
                                                                 points[nextPoint]);
        if (cross > eps::epsilon()) {
            positive = true;
        }
        if (cross < -eps::epsilon()) {
            negative = true;
        }
        if (positive && negative) {
            return true;
        }
    }
    return false;
}

const std::pmr::vector<LDDrift::VecPos2D>& LDDrift::CMP_Geometry::GetPoints() const noexcept {
    return points;
}
