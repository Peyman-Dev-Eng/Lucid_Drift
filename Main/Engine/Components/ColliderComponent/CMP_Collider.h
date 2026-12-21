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

#ifndef LUCID_DRIFT_CMP_COLLIDER_H
#define LUCID_DRIFT_CMP_COLLIDER_H
#include <thread>
#include <vector>
#include <VecPos2D.h>
#include <type_traits>
#include <stdfloat>

namespace LDDrift
{
    class EntityComponentSystem;

    class CMP_Collider
    {
    private:
        std::pmr::vector<LDDrift::VecPos2D> normals;
        std::pmr::vector<LDDrift::VecPos2D> BoundingBox; // vertices of rectangle

    private:
        bool Active = true;
        bool Loaded = false;
        std::uint64_t ID;

    public:
        CMP_Collider();
        void Load(const std::pmr::vector<LDDrift::VecPos2D>& vertices);
        void unLoad();
        [[nodiscard]] const std::pmr::vector<LDDrift::VecPos2D>& GetNormals() const noexcept;
        [[nodiscard]] const std::pmr::vector<LDDrift::VecPos2D>& GetBounds() const noexcept;
        void SetID(const std::uint64_t id);
        void SetActive(bool active_);
        [[nodiscard]] std::uint64_t GetID() const noexcept;
        ~CMP_Collider();
    };
} // LDDrift

#endif
