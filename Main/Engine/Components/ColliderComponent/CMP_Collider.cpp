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

#include "CMP_Collider.h"

LDDrift::CMP_Collider::CMP_Collider() : ID(0) {
    BoundingBox.reserve(4);
    normals.reserve(3);
}

LDDrift::CMP_Collider::~CMP_Collider() = default;

void LDDrift::CMP_Collider::Load(const std::pmr::vector<LDDrift::VecPos2D>& vertices) {
    CTM_assert(vertices.size() != 0, "vertices is empty")
    if (Loaded)
        unLoad();
    // set normals
    const std::size_t pointCount = vertices.size();
    std::float32_t min_X_position = vertices[0].X, min_Y_position = vertices[0].Y;
    std::float32_t max_X_position = vertices[pointCount - 1].X, max_Y_position = vertices[pointCount - 1].Y;
    normals.reserve(pointCount);
    for (std::size_t c_point_index = 0; c_point_index < pointCount; ++c_point_index) {
        const std::size_t p_point_index = c_point_index == 0 ? pointCount - 1 : c_point_index - 1;
        normals.push_back(LDDrift::VecPos2D::NormalLine(vertices[c_point_index], vertices[p_point_index]));
    }

    for (std::size_t c = 1; c < pointCount; ++c) {
        min_X_position = std::min(min_X_position, vertices[c].X);
        max_X_position = std::max(max_X_position, vertices[c].X);

        min_Y_position = std::min(min_Y_position, vertices[c].Y);
        max_Y_position = std::max(max_Y_position, vertices[c].Y);
    }

    BoundingBox.reserve(4);

    BoundingBox.push_back(LDDrift::VecPos2D{min_X_position - 20, max_Y_position + 20});
    BoundingBox.push_back(LDDrift::VecPos2D{max_X_position + 20, max_Y_position + 20});
    BoundingBox.push_back(LDDrift::VecPos2D{max_X_position + 20, min_Y_position - 20});
    BoundingBox.push_back(LDDrift::VecPos2D{min_X_position - 20, min_Y_position - 20});
    Loaded = true;
}

void LDDrift::CMP_Collider::unLoad() {
    BoundingBox.clear();
    normals.clear();
    Loaded = false;
}

void LDDrift::CMP_Collider::SetActive(const bool active_) {
    Active = active_;
}

const std::pmr::vector<LDDrift::VecPos2D>& LDDrift::CMP_Collider::GetBounds() const noexcept {
    return BoundingBox;
}

const std::pmr::vector<LDDrift::VecPos2D>& LDDrift::CMP_Collider::GetNormals() const noexcept {
    return normals;
}

void LDDrift::CMP_Collider::SetID(const std::uint64_t id) {
    ID = id;
}

std::uint64_t LDDrift::CMP_Collider::GetID() const noexcept {
    return ID;
}
