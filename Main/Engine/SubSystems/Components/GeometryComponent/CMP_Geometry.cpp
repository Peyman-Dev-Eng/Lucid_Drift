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

LDDrift::CMP_Geometry::CMP_Geometry() = default;

LDDrift::CMP_Geometry::CMP_Geometry(const CMP_Geometry& other) {
    points = other.points;
    thickness = other.thickness;
}

LDDrift::CMP_Geometry::CMP_Geometry(const std::pmr::vector<LDDrift::VecPos2D>& InputPoints) {
    points = InputPoints;
}

LDDrift::CMP_Geometry::~CMP_Geometry() = default;

void LDDrift::CMP_Geometry::SetPoint(const LDDrift::VecPos2D& point) {
    points.push_back(point);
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

void LDDrift::CMP_Geometry::EnableThickness(const std::float16_t& InputThickness) {
    GLB_assert(InputThickness >= std::numeric_limits<std::float16_t>::epsilon())
    thickness = InputThickness;
}

void LDDrift::CMP_Geometry::DisableThickness() noexcept {
    thickness = -1;
}

bool LDDrift::CMP_Geometry::IsEnableThickness() const noexcept {
    return thickness != -1;
}
