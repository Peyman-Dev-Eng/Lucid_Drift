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

#include "CMP_Render.h"

LDDrift::CMP_Render::CMP_Render() = default;

LDDrift::CMP_Render::~CMP_Render() = default;

void LDDrift::CMP_Render::SetColorMultiplierOnRenderColorActor(const float ColorMultiplierOnRenderColorActor_) {
    ColorMultiplierOnRenderColorActor = ColorMultiplierOnRenderColorActor_;
}

void LDDrift::CMP_Render::SetPoints(const std::pmr::vector<LDDrift::VecPos2D>& points) {
    vertices.clear();
    vertices.resize(points.size() * 7);
    std::ranges::fill(vertices.begin(), vertices.end(), 0.0f);
    for (std::size_t PointPosition = 0; PointPosition < points.size(); ++PointPosition) {
        vertices[PointPosition * 7 + 0] = points[PointPosition].X;
        vertices[PointPosition * 7 + 1] = points[PointPosition].Y;
        vertices[PointPosition * 7 + 2] = 0.0f;
    }
}

void LDDrift::CMP_Render::SetColors(const std::pmr::vector<LDDrift::VecCol>& colors) {
    for (std::size_t PointColor = 0; PointColor < colors.size(); ++PointColor) {
        vertices[PointColor * 7 + 3] = colors[PointColor].R * ColorMultiplierOnRenderColorActor;
        vertices[PointColor * 7 + 4] = colors[PointColor].G * ColorMultiplierOnRenderColorActor;
        vertices[PointColor * 7 + 5] = colors[PointColor].B * ColorMultiplierOnRenderColorActor;
        vertices[PointColor * 7 + 6] = colors[PointColor].A * ColorMultiplierOnRenderColorActor;
    }
}

std::pmr::vector<float> LDDrift::CMP_Render::GetRenderData() const noexcept {
    return vertices;
}
