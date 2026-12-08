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
#include <System/Core/Core.h>

LDDrift::EntityComponentSystem::EntityComponentSystem() = default;

LDDrift::EntityComponentSystem::~EntityComponentSystem() = default;

void LDDrift::EntityComponentSystem::AddEntity(const Entity& entity, const bool useCollider,
                                               const bool useTransform, const bool useGeometry) {
    if (FoundEntity(entity)) {
        LDDrift::Logger::WarningLog(ENGINE_PROGRAM, ENTITY_COMPONENT_SYSTEM,
                                    Log("can not create entity because founded entity - ID: " + std::to_string(entity),
                                        LogType::CreateNewActorFailed));
        return;
    }
    ComponentRegistry newComponentRegistry{
        .entity = entity, .ColliderComponentIndex = std::nullopt, .TransformComponentIndex = std::nullopt
    };
    if (useCollider) {
        colliders.emplace_back();
        newComponentRegistry.ColliderComponentIndex = colliders.size() - 1;
    }
    if (useTransform) {
        transforms.emplace_back();
        newComponentRegistry.TransformComponentIndex = transforms.size() - 1;
    }
    if (useGeometry) {
        geometries.emplace_back();
        newComponentRegistry.GeometryComponentIndex = geometries.size() - 1;
    }
    LDDrift::Logger::DebugLog(ENGINE_PROGRAM, ENTITY_COMPONENT_SYSTEM,
                              Log("succeeded create entity into ECS", LogType::CreateNewActorSucceeded));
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
        LDDrift::Logger::DebugLog(ENGINE_PROGRAM, ENTITY_COMPONENT_SYSTEM,
                                  Log("Remove entity: " + std::to_string(entity), LogType::RemoveEntitySucceeded));
        return true;
    }
    return false;
}

LDDrift::ViewEntityComponents LDDrift::EntityComponentSystem::View() {
    std::pmr::vector<CMP_SRender*> RENDER_COMPONENTS;
    RENDER_COMPONENTS.reserve(shapeRenders.size());
    for (auto& render_cmp : shapeRenders) {
        RENDER_COMPONENTS.push_back(&render_cmp);
    }
    std::pmr::vector<CMP_Geometry*> GEOMETRY_COMPONENTS;
    GEOMETRY_COMPONENTS.reserve(geometries.size());
    for (auto& geometry_cmp : geometries) {
        GEOMETRY_COMPONENTS.push_back(&geometry_cmp);
    }
    std::pmr::vector<CMP_Transform*> TRANSFORM_COMPONENTS;
    TRANSFORM_COMPONENTS.reserve(transforms.size());
    for (auto& transform_cmp : transforms) {
        TRANSFORM_COMPONENTS.push_back(&transform_cmp);
    }
    std::pmr::vector<CMP_Collider*> COLLIDER_COMPONENTS;
    COLLIDER_COMPONENTS.reserve(colliders.size());
    for (auto& collider_cmp : colliders) {
        COLLIDER_COMPONENTS.push_back(&collider_cmp);
    }
    ViewEntityComponents view{
        .Colliders = std::move(COLLIDER_COMPONENTS), .Transforms = std::move(TRANSFORM_COMPONENTS),
        .Renders = std::move(RENDER_COMPONENTS), .Geometries = std::move(GEOMETRY_COMPONENTS)
    };
    return view;
}

std::pmr::vector<LDDrift::CMP_SRender*> LDDrift::EntityComponentSystem::GetRenderComponents() noexcept {
    std::pmr::vector<CMP_SRender*> render_components;
    for (CMP_SRender& render_cmp : shapeRenders) {
        render_components.push_back(&render_cmp);
    }
    return render_components;
}

void LDDrift::EntityComponentSystem::BuildRenderComponents(const float& ColorMultiplier_OnActorColors) noexcept {
    for (const auto& entity : entities) {
        if (entity.GeometryComponentIndex.has_value() == false) {
            continue;
        }
        if (entity.ShapeRenderComponentIndex.has_value() == false) {
            continue;
        }

        const std::uint32_t GeometryComponentIndex = entity.GeometryComponentIndex.value();
        const std::uint32_t RenderComponentIndex = entity.ShapeRenderComponentIndex.value();

        auto points = geometries[GeometryComponentIndex].GetPoints();
        if (entity.TransformComponentIndex.has_value()) {
            points = transforms[entity.TransformComponentIndex.value()].Calculate(points);
        }
        if (geometries[GeometryComponentIndex].IsEnableThickness() &&
            geometries[GeometryComponentIndex].IsEnableJoinLineAlgorithm()) {
            if (const auto alg = geometries[GeometryComponentIndex].GetJoinLineAlgorithm();
                alg == LDDrift::JoinLineType::Bevel) {
                points = LDDrift::Triangulation_S::BevelTriangulation(geometries[GeometryComponentIndex].GetPoints(),
                                                                      geometries[GeometryComponentIndex].
                                                                      GetThickness());
            } else if (alg == LDDrift::JoinLineType::Miter) {
                points = LDDrift::Triangulation_S::MiterTriangulation(geometries[GeometryComponentIndex].GetPoints(),
                                                                      geometries[GeometryComponentIndex].
                                                                      GetThickness());
            } else if (alg == LDDrift::JoinLineType::Round) {
                points = LDDrift::Triangulation_S::RoundTriangulation(geometries[GeometryComponentIndex].GetPoints(),
                                                                      geometries[GeometryComponentIndex].
                                                                      GetThickness());
            }
        } else {
            points = LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(points);
        }
        shapeRenders[RenderComponentIndex].SetID(entity.entity);
        shapeRenders[RenderComponentIndex].SetColorMultiplierOnRenderColorActor(ColorMultiplier_OnActorColors);
        shapeRenders[RenderComponentIndex].SetPoints(points);
        shapeRenders[RenderComponentIndex].SetColors(geometries[GeometryComponentIndex].GetColors());
    }
}

bool LDDrift::EntityComponentSystem::FoundEntity(const Entity& entity) const noexcept {
    for (const auto& Entity_ : entities) {
        if (Entity_.entity == entity) {
            return true;
        }
    }
    return false;
}
