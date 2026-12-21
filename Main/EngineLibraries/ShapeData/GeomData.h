// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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
            float x, y, z;
        };

    public:
        std::pmr::vector<Vertex> Vertices;
        LDDrift::VecCol Color;
        float Thickness = -1; // thickness of holes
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
