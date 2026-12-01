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

#include "EntityComponentSystem.h"

LDDrift::EntityComponentSystem::EntityComponentSystem() = default;

LDDrift::EntityComponentSystem::~EntityComponentSystem() = default;

void LDDrift::EntityComponentSystem::AddEntity(const Entity& entity, const bool useCollider,
                                               const bool useTransform, const bool useGeometry) {
    ComponentRegistry newComponentRegistry{
        .entity = entity, .ColliderComponentIndex = std::nullopt, .TransformComponentIndex = std::nullopt
    };
    if (useCollider) {
        colliders.emplace_back(this);
        newComponentRegistry.ColliderComponentIndex = colliders.size() - 1;
    }
    if (useTransform) {
        transforms.emplace_back(this);
        newComponentRegistry.TransformComponentIndex = transforms.size() - 1;
    }
    if (useGeometry) {
        geometries.emplace_back(this);
        newComponentRegistry.GeometryComponentIndex = geometries.size() - 1;
    }
    entities.push_back(newComponentRegistry);
}

std::optional<std::uint32_t> LDDrift::EntityComponentSystem::FindEntity(const Entity& entity_code) const noexcept {
    std::uint32_t counter = 0;
    for (const auto& entity : entities) {
        if (entity.entity == entity_code) {
            return counter;
        }
        ++counter;
    }
    return std::nullopt;
}

bool LDDrift::EntityComponentSystem::RemoveEntity(const Entity& entity) {
    if (const std::optional<std::uint32_t>& result = FindEntity(entity); result.has_value()) {
        // remove components
        const std::optional<std::uint32_t> colliderComponent = entities[result.value()].ColliderComponentIndex;
        const std::optional<std::uint32_t> transformComponent = entities[result.value()].TransformComponentIndex;
        const std::optional<std::uint32_t> geometryComponent = entities[result.value()].GeometryComponentIndex;

        if (colliderComponent.has_value()) {
            colliders.erase(colliders.begin() + colliderComponent.value());
        }
        if (transformComponent.has_value()) {
            transforms.erase(transforms.begin() + transformComponent.value());
        }
        if (geometryComponent.has_value()) {
            geometries.erase(geometries.begin() + geometryComponent.value());
        }
        for (ComponentRegistry& registry : entities) {
            if (registry.ColliderComponentIndex.has_value() && colliderComponent.has_value()) {
                if (registry.ColliderComponentIndex.value() > colliderComponent.value()) {
                    registry.ColliderComponentIndex = registry.ColliderComponentIndex.value() - 1;
                }
            }
            if (registry.TransformComponentIndex.has_value() && transformComponent.has_value()) {
                if (registry.TransformComponentIndex.value() > transformComponent.value()) {
                    registry.TransformComponentIndex = registry.TransformComponentIndex.value() - 1;
                }
            }
            if (registry.GeometryComponentIndex.has_value() && geometryComponent.has_value()) {
                if (registry.GeometryComponentIndex.value() > geometryComponent.value()) {
                    registry.GeometryComponentIndex = registry.GeometryComponentIndex.value() - 1;
                }
            }
        }
        // main remove : remove from entities data structure
        entities.erase(entities.begin() + result.value());
        // deactivate id and use for next actor
        CORE_PTR->idGenerator.DeactivateID(entity);
        return true;
    }
    return false;
}

template <typename ComponentType>
ComponentType* LDDrift::EntityComponentSystem::GetComponent(const Entity& entity) const noexcept {
    if (const auto found = FindEntity(entity); found.has_value()) {
        ComponentType* component = nullptr;
        if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Collider>) {
            if (const auto colliderComponent = entities[found.value()].ColliderComponentIndex;
                colliderComponent.has_value()) {
                component = colliders[colliderComponent.value()];
            }
        } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Transform>) {
            if (const auto transformComponent = entities[found.value()].TransformComponentIndex;
                transformComponent.has_value()) {
                component = transforms[transformComponent.value()];
            }
        } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Geometry>) {
            if (const auto geometryComponent = entities[found.value()].GeometryComponentIndex;
                geometryComponent.has_value()) {
                component = geometries[geometryComponent.value()];
            }
        }
        return component;
    }
    throw FoundComponentFailed((std::string("entity not found with this id: ") + std::to_string(entity)).c_str());
}

template <typename ComponentType>
bool LDDrift::EntityComponentSystem::AddComponent(const Entity& entity) noexcept {
    const auto found = FindEntity(entity);

    if (!found.has_value()) { // check not found entity
        return false;
    }
    if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Collider>) {
        if (entities[found.value()].ColliderComponentIndex.has_value()) {
            return false;
        }
        const std::uint32_t CreateComponentInIndex = colliders.size();
        entities[found.value()].ColliderComponentIndex = CreateComponentInIndex;
        colliders.emplace_back(this);
    } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Transform>) {
        if (entities[found.value()].TransformComponentIndex.has_value()) {
            return false;
        }
        const std::uint32_t CreateComponentInIndex = transforms.size();
        entities[found.value()].TransformComponentIndex = CreateComponentInIndex;
        transforms.emplace_back(this);
    } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Geometry>) {
        if (entities[found.value()].GeometryComponentIndex.has_value()) {
            return false;
        }
        const std::uint32_t CreateComponentInIndex = geometries.size();
        entities[found.value()].GeometryComponentIndex = CreateComponentInIndex;
        geometries.emplace_back(this);
    }
    Logger::DebugLog("Engine", "ECS", LDDrift::Log("succeeded entity created: " + std::to_string(entity),
                                                   LDDrift::LogType::AddComponentSucceeded));
    return true;
}
