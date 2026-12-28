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

#ifndef LUCID_DRIFT_GEOM_DATA_H
#define LUCID_DRIFT_GEOM_DATA_H
#include <vector>
#include <VecCol.h>
#include <VecPos2D.h>

namespace LDDrift
{
    enum class JoinLineType : long long int
    {
        Miter = 2147483647,
        Round = 4294967291,
        Bevel = 9999999967,
        Null = -1
    };

    class GeomData
    {
    public:
        struct Vertex
        {
            std::float32_t x, y, z;
        };

    public:
        std::pmr::vector<Vertex> Vertices;
        LDDrift::VecCol Color;
        std::float32_t Thickness = -1; // thickness of holes
        std::optional<LDDrift::JoinLineType> JoinLineAlgorithm = std::nullopt;
        GeomData();
        GeomData(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                 const LDDrift::VecCol& color);
        void Set(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                 const LDDrift::VecCol& color);
        void Reset() noexcept;
        ~GeomData();
    };
}

#endif
