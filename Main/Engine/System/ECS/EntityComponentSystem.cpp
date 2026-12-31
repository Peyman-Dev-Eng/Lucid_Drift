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

#include "EntityComponentSystem.h"
#include <System/Core/Core.h>

const char* LDDrift::EntityComponentSystem::SystemName = "ECS System";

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
        const std::optional<std::uint32_t> textureComponent = entities[result.value()].TextureRenderComponentIndex;
        const std::optional<std::uint32_t> textureRenderComponent = entities[result.value()].TextureRenderComponentIndex;
        const std::optional<std::uint32_t> shapeRenderComponent = entities[result.value()].ShapeRenderComponentIndex;

        if (colliderComponent.has_value()) {
            colliders.erase(colliders.begin() + colliderComponent.value());
        }
        if (transformComponent.has_value()) {
            transforms.erase(transforms.begin() + transformComponent.value());
        }
        if (geometryComponent.has_value()) {
            geometries.erase(geometries.begin() + geometryComponent.value());
        }
        if (textureComponent.has_value()) {
            textures.erase(textures.begin() + textureComponent.value());
        }
        if (textureRenderComponent.has_value()) {
            textureRenders.erase(textureRenders.begin() + textureRenderComponent.value());
        }
        if (shapeRenderComponent.has_value()) {
            shapeRenders.erase(shapeRenders.begin() + shapeRenderComponent.value());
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
            if (registry.TextureRenderComponentIndex.has_value() && textureComponent.has_value()) {
                if (registry.TextureRenderComponentIndex.value() > textureComponent.value()) {
                    registry.TextureRenderComponentIndex = registry.TextureRenderComponentIndex.value() - 1;
                }
            }
            if (registry.TextureComponentIndex.has_value() && textureComponent.has_value()) {
                if (registry.TextureComponentIndex.value() > textureComponent.value()) {
                    registry.TextureComponentIndex = registry.TextureComponentIndex.value() - 1;
                }
            }
            if (registry.ShapeRenderComponentIndex.has_value() && shapeRenderComponent.has_value()) {
                if (registry.ShapeRenderComponentIndex.value() > shapeRenderComponent.value()) {
                    registry.ShapeRenderComponentIndex = registry.ShapeRenderComponentIndex.value() - 1;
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

std::pmr::vector<LDDrift::CMP_SRender*> LDDrift::EntityComponentSystem::GetRenderComponents() noexcept {
    std::pmr::vector<CMP_SRender*> render_components;
    for (CMP_SRender& render_cmp : shapeRenders) {
        render_components.push_back(&render_cmp);
    }
    return render_components;
}

std::pmr::vector<LDDrift::CMP_Collider*> LDDrift::EntityComponentSystem::GetColliderComponents() noexcept {
    std::pmr::vector<CMP_Collider*> collider_components;
    for (CMP_Collider& collider_cmp : colliders) {
        collider_components.push_back(&collider_cmp);
    }
    return collider_components;
}

void LDDrift::EntityComponentSystem::BuildRenderComponents(const std::float32_t& ColorMultiplier_OnActorColors) noexcept {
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

std::pmr::vector<LDDrift::CMP_Geometry*> LDDrift::EntityComponentSystem::GetGeometryComponents() noexcept {
    std::pmr::vector<CMP_Geometry*> geometry_components;
    for (CMP_Geometry& geometry : geometries) {
        geometry_components.push_back(&geometry);
    }
    return geometry_components;
}

std::string LDDrift::EntityComponentSystem::GetSystemName() noexcept {
    return SystemName;
}
