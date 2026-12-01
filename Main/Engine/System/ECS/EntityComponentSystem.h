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

#ifndef LUCID_DRIFT_ENTITY_COMPONENT_SYSTEM_H
#define LUCID_DRIFT_ENTITY_COMPONENT_SYSTEM_H
#include <optional>
#include "Components/GeometryComponent/CMP_Geometry.h"
#include <Components/ColliderComponent/CMP_Collider.h>
#include <Components/TransComponent/CMP_Transform.h>
#include <System/Core/Core.h>
#include <utility>
#include <cstdint>
#include <exception>

namespace LDDrift
{
    class FoundComponentFailed final : std::runtime_error
    {
    public:
        explicit FoundComponentFailed(const char* message) : std::runtime_error(message) {}
        ~FoundComponentFailed() override = default;
    };

    class EntityComponentSystem
    {
    private:
        using Entity = std::uint64_t;

        struct ComponentRegistry
        {
            Entity entity;
            std::optional<std::uint32_t> ColliderComponentIndex;
            std::optional<std::uint32_t> TransformComponentIndex;
            std::optional<std::uint32_t> GeometryComponentIndex;
        };

    private:
        friend class CMP_Collider;
        friend class CMP_Transform;
        friend class CMP_Geometry;

        std::pmr::vector<ComponentRegistry> entities;

        // components
        std::pmr::vector<LDDrift::CMP_Collider> colliders;
        std::pmr::vector<LDDrift::CMP_Transform> transforms;
        std::pmr::vector<LDDrift::CMP_Geometry> geometries;

    private:
        [[nodiscard]] std::optional<std::uint32_t> FindEntity(const Entity& entity_code) const noexcept;

    public:
        EntityComponentSystem();
        void AddEntity(const Entity& entity, const bool useCollider = false, const bool useTransform = false, const bool useGeometry = false);
        bool RemoveEntity(const Entity& entity);
        template <typename ComponentType>
        ComponentType* GetComponent(const Entity& entity) const noexcept;
        template <typename ComponentType>
        bool AddComponent(const Entity& entity) noexcept;
        ~EntityComponentSystem();
    };
}

#endif
