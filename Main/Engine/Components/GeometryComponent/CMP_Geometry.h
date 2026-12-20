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
        std::uint64_t ID;
        GeomData geom;

    private:
        [[nodiscard]] std::optional<std::int16_t> FindPoint(const LDDrift::VecPos2D& point) const noexcept;
        [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> MakeVectorOnlyWithPositionData() const noexcept;


    public:
        CMP_Geometry();
        explicit CMP_Geometry(const std::pmr::vector<LDDrift::VecPos2D>& InputPoints);
        void SetPointCount(const std::size_t& pointCount_) noexcept;
        void SetPoint(const std::uint32_t& index, const LDDrift::VecPos2D& point);
        void SetFillColor(const LDDrift::VecCol& FillColor);
        bool RemovePoint(const LDDrift::VecPos2D& point);
        void RemoveAllPoints();
        void EnableThickness(const float& InputThickness);
        void EnableJoinLineAlgorithm(const JoinLineType& InputJoinLineType);
        void DisableThickness() noexcept;
        void DisableJoinLineAlgorithm() noexcept;
        void SetID(const std::uint64_t id);
        [[nodiscard]] std::uint64_t GetID() const noexcept;
        [[nodiscard]] LDDrift::VecPos2D GetPoint(const std::size_t& index) const noexcept;
        [[nodiscard]] float GetThickness() const noexcept;
        [[nodiscard]] JoinLineType GetJoinLineAlgorithm() const;
        [[nodiscard]] bool IsEnableThickness() const noexcept;
        [[nodiscard]] bool IsEnableJoinLineAlgorithm() const noexcept;
        [[nodiscard]] bool IsConcaveGeometry() const;
        [[nodiscard]] bool IsConvexGeometry() const;
        [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> GetPoints() const noexcept;
        [[nodiscard]] LDDrift::VecCol GetColors() const noexcept;
        ~CMP_Geometry();
    };
}

#endif
