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

#include "GeomData.h"

LDDrift::GeomData::GeomData() = default;

LDDrift::GeomData::GeomData(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                            const std::pmr::vector<LDDrift::VecCol>& points_colors) {
    Vertices.resize(vertices.size());
    for (std::uint32_t index = 0; index < vertices.size(); ++index) {
        Vertices[index].x = vertices[index].X;
        Vertices[index].y = vertices[index].Y;
        Vertices[index].z = 0.0f;
        Vertices[index].R = points_colors[index].R;
        Vertices[index].G = points_colors[index].G;
        Vertices[index].B = points_colors[index].B;
        Vertices[index].A = points_colors[index].A;
    }
}

void LDDrift::GeomData::Set(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                            const std::pmr::vector<LDDrift::VecCol>& points_colors) {
    Vertices.resize(vertices.size());
    for (std::uint32_t index = 0; index < vertices.size(); ++index) {
        Vertices[index].x = vertices[index].X;
        Vertices[index].y = vertices[index].Y;
        Vertices[index].z = 0.0f;
        Vertices[index].R = points_colors[index].R;
        Vertices[index].G = points_colors[index].G;
        Vertices[index].B = points_colors[index].B;
        Vertices[index].A = points_colors[index].A;
    }
}

void LDDrift::GeomData::Reset() noexcept {
    Vertices.clear();
}

LDDrift::GeomData::~GeomData() = default;
