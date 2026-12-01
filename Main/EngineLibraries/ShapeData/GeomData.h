/*
* Copyright (C) 2026 Peyman
 *
 * This file is part of Lucid Drift.
 *
 * Lucid Drift is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published
 * by the Free Software Foundation, either version 3 of the License,
 * or (at your option) any later version.
 *
 * This software is distributed without any warranty.
 *
 * See the LICENSE file for the full license text.
 * See ADDITIONAL-TERMS.md for additional terms under GPL-3.0 Section 7.
 */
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
    private:
        struct Vertex
        {
            std::float32_t x, y, z;
            std::float64_t R, G, B, A;
        };

    public:
        std::pmr::vector<Vertex> Vertices;
        GeomData();
        GeomData(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                 const std::pmr::vector<LDDrift::VecCol>& points_colors);
        void Set(const std::pmr::vector<LDDrift::VecPos2D>& vertices,
                 const std::pmr::vector<LDDrift::VecCol>& points_colors);
        void Reset() noexcept;
        ~GeomData();
    };
}

#endif
