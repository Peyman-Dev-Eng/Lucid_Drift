// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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
