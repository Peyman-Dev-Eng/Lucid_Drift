// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#include "GeomData.h"

LDDrift::GeomData::GeomData() = default;

LDDrift::GeomData::GeomData(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                            const VecCol& color) {
    Vertices.resize(vertices.size());
    for (std::uint32_t index = 0; index < vertices.size(); ++index) {
        Vertices[index].x = vertices[index].X;
        Vertices[index].y = vertices[index].Y;
        Vertices[index].z = 0.0f;
        Color = color;
    }
}

void LDDrift::GeomData::Set(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                            const VecCol& color) {
    Vertices.resize(vertices.size());
    for (std::uint32_t index = 0; index < vertices.size(); ++index) {
        Vertices[index].x = vertices[index].X;
        Vertices[index].y = vertices[index].Y;
        Vertices[index].z = 0.0f;
        Color = color;
    }
}

void LDDrift::GeomData::Reset() noexcept {
    Vertices.clear();
}

LDDrift::GeomData::~GeomData() = default;
