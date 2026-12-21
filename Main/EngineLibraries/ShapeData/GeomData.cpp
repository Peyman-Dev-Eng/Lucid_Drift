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
