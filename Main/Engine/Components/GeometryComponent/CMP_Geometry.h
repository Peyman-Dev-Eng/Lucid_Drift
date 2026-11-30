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

#ifndef LUCID_DRIFT_CMP_GEOMETRY_H
#define LUCID_DRIFT_CMP_GEOMETRY_H
#include <stdfloat>
#include <vector>
#include <numeric>
#include "VecPos2D.h"

namespace LDDrift
{
    class EntityComponentSystem;

    class CMP_Geometry
    {
    private:
        EntityComponentSystem* ECS = nullptr;

    private:
        std::pmr::vector<LDDrift::VecPos2D> points;
        std::float32_t thickness = -1;

    private:
        [[nodiscard]] std::optional<std::int16_t> FindPoint(const LDDrift::VecPos2D& point) const noexcept;

    public:
        CMP_Geometry();
        explicit CMP_Geometry(EntityComponentSystem* const ECS_);
        CMP_Geometry(const CMP_Geometry& other);
        explicit CMP_Geometry(const std::pmr::vector<LDDrift::VecPos2D>& InputPoints);
        void SetPoint(const std::uint32_t& index, const LDDrift::VecPos2D& point);
        bool RemovePoint(const LDDrift::VecPos2D& point);
        void RemoveAllPoints();
        void EnableThickness(const std::float32_t& InputThickness);
        void DisableThickness() noexcept;
        void Reset();
        [[nodiscard]] bool IsEnableThickness() const noexcept;
        [[nodiscard]] bool IsConcaveGeometry() const;
        [[nodiscard]] bool IsConvexGeometry() const;
        [[nodiscard]] const std::pmr::vector<LDDrift::VecPos2D>& GetPoints() const noexcept;
        ~CMP_Geometry();
    };
}

#endif
