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
#include <GeomData.h>

namespace LDDrift
{
    class EntityComponentSystem;

    struct Vertex {};

    class CMP_Geometry
    {
    private:
        EntityComponentSystem* ECS = nullptr;

    private:
        GeomData geom;
        std::float32_t thickness = -1;
        std::size_t pointCount;

    private:
        [[nodiscard]] std::optional<std::int16_t> FindPoint(const LDDrift::VecPos2D& point) const noexcept;
        [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> MakeVectorOnlyWithPositionData() const noexcept;

    public:
        CMP_Geometry();
        explicit CMP_Geometry(EntityComponentSystem* const ECS_);
        CMP_Geometry(const CMP_Geometry& other);
        explicit CMP_Geometry(EntityComponentSystem* const ECS_,
                              const std::pmr::vector<LDDrift::VecPos2D>& InputPoints);
        explicit CMP_Geometry(const std::pmr::vector<LDDrift::VecPos2D>& InputPoints);
        void SetPointCount(const std::size_t& pointCount_) noexcept;
        void SetPoint(const std::uint32_t& index, const LDDrift::VecPos2D& point);
        void SetFillColor(const LDDrift::VecCol& FillColor);
        void SetColor(const std::size_t index, const LDDrift::VecCol& Color);
        bool RemovePoint(const LDDrift::VecPos2D& point);
        void RemoveAllPoints();
        void EnableThickness(const std::float32_t& InputThickness);
        void DisableThickness() noexcept;
        [[nodiscard]] bool IsEnableThickness() const noexcept;
        [[nodiscard]] bool IsConcaveGeometry() const;
        [[nodiscard]] bool IsConvexGeometry() const;
        [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> GetPoints() const noexcept;
        ~CMP_Geometry();
    };
}

#endif
