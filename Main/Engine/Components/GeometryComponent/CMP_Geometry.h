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
        void EnableThickness(const std::float32_t& InputThickness);
        void EnableJoinLineAlgorithm(const JoinLineType& InputJoinLineType);
        void DisableThickness() noexcept;
        void DisableJoinLineAlgorithm() noexcept;
        void SetID(const std::uint64_t id);
        [[nodiscard]] std::uint64_t GetID() const noexcept;
        [[nodiscard]] LDDrift::VecPos2D GetPoint(const std::size_t& index) const noexcept;
        [[nodiscard]] std::float32_t GetThickness() const noexcept;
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
