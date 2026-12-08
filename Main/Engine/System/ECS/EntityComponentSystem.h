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
#include <utility>
#include <cstdint>
#include <exception>
#include "Components/SRenderComponent/CMP_SRender.h"
#include <Logger.h>

namespace LDDrift
{
    class FoundEntityFailed final : public std::runtime_error
    {
    public:
        explicit FoundEntityFailed(const char* message) : std::runtime_error(message) {}
        ~FoundEntityFailed() override = default;
    };

    struct ViewEntityComponents
    {
        std::optional<std::pmr::vector<LDDrift::CMP_Collider*>> Colliders = std::nullopt;
        std::optional<std::pmr::vector<LDDrift::CMP_Transform*>> Transforms = std::nullopt;
        std::optional<std::pmr::vector<LDDrift::CMP_SRender*>> Renders = std::nullopt;
        std::optional<std::pmr::vector<LDDrift::CMP_Geometry*>> Geometries = std::nullopt;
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
            std::optional<std::uint32_t> RenderComponentIndex;
        };

    private:
        friend class CMP_Collider;
        friend class CMP_Transform;
        friend class CMP_Geometry;
        friend class CMP_SRender;

        std::pmr::vector<ComponentRegistry> entities;

        // components
        std::pmr::vector<LDDrift::CMP_Collider> colliders;
        std::pmr::vector<LDDrift::CMP_Transform> transforms;
        std::pmr::vector<LDDrift::CMP_Geometry> geometries;
        std::pmr::vector<LDDrift::CMP_SRender> renders;

    private:
        [[nodiscard]] std::optional<std::uint32_t> FindEntity(const Entity& entity_code) const noexcept;

    public:
        EntityComponentSystem();
        void AddEntity(const Entity& entity, const bool useCollider = false, const bool useTransform = false,
                       const bool useGeometry = false);
        bool RemoveEntity(const Entity& entity);
        ViewEntityComponents View();

        template <typename ComponentType>
        ComponentType* GetComponent(const Entity& entity) {
            if (const auto found = FindEntity(entity); found.has_value()) {
                ComponentType* component = nullptr;
                if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Collider>) {
                    if (const auto colliderComponent = entities[found.value()].ColliderComponentIndex;
                        colliderComponent.has_value()) {
                        component = &colliders[colliderComponent.value()];
                    }
                } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Transform>) {
                    if (const auto transformComponent = entities[found.value()].TransformComponentIndex;
                        transformComponent.has_value()) {
                        component = &transforms[transformComponent.value()];
                    }
                } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Geometry>) {
                    if (const auto geometryComponent = entities[found.value()].GeometryComponentIndex;
                        geometryComponent.has_value()) {
                        component = &geometries[geometryComponent.value()];
                    }
                } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_SRender>) {
                    if (const auto renderComponent = entities[found.value()].RenderComponentIndex; renderComponent.
                        has_value()) {
                        component = &renders[renderComponent.value()];
                    }
                }
                return component;
            }
            throw FoundEntityFailed(
                (std::string("entity not found with this id: ") + std::to_string(entity)).c_str());
        }

        template <typename ComponentType>
        bool AddComponent(const Entity& entity) {
            const auto found = FindEntity(entity);

            if (!found.has_value()) { // check not found entity
                return false;
            }
            std::string ComponentStringName;
            if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Collider>) {
                if (entities[found.value()].ColliderComponentIndex.has_value()) {
                    return false;
                }
                const std::uint32_t CreateComponentInIndex = colliders.size();
                colliders.emplace_back();
                entities[found.value()].ColliderComponentIndex = CreateComponentInIndex;
                ComponentStringName = "Collider Component";
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Transform>) {
                if (entities[found.value()].TransformComponentIndex.has_value()) {
                    return false;
                }
                const std::uint32_t CreateComponentInIndex = transforms.size();
                transforms.emplace_back();
                entities[found.value()].TransformComponentIndex = CreateComponentInIndex;
                ComponentStringName = "Transform Component";
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Geometry>) {
                if (entities[found.value()].GeometryComponentIndex.has_value()) {
                    return false;
                }
                const std::uint32_t CreateComponentInIndex = geometries.size();
                geometries.emplace_back();
                entities[found.value()].GeometryComponentIndex = CreateComponentInIndex;
                ComponentStringName = "Geometry Component";
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_SRender>) {
                if (entities[found.value()].RenderComponentIndex.has_value()) {
                    return false;
                }
                const std::uint32_t CreateComponentInIndex = renders.size();
                renders.emplace_back();
                entities[found.value()].RenderComponentIndex = CreateComponentInIndex;
                renders[CreateComponentInIndex].SetID(entity);
                ComponentStringName = "Render Component";
            }
            Logger::DebugLog("Engine", "ECS",
                             LDDrift::Log(
                                 "succeeded add component to entity - target component: "
                                 + ComponentStringName + " - entity: " + std::to_string(entity),
                                 LDDrift::LogType::AddComponentSucceeded));
            return true;
        }

        void BuildRenderComponents(const float& ColorMultiplier_OnActorColors) noexcept;
        [[nodiscard]] bool FoundEntity(const Entity& entity) const noexcept;
        std::pmr::vector<CMP_SRender*> GetRenderComponents() noexcept;
        ~EntityComponentSystem();
    };
}

#endif
