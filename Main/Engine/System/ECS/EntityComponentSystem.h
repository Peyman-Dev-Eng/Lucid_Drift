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

#include "Components/TextureComponent/CMP_Texture.h"
#include "Components/TRenderComponent/CMP_TRender.h"

namespace LDDrift
{
    class FoundEntityFailed final : public std::runtime_error
    {
    public:
        explicit FoundEntityFailed(const char* message) : std::runtime_error(message) {}
        ~FoundEntityFailed() override = default;
    };

    class EntityComponentSystem
    {
    private:
        static const char* SystemName;
        using Entity = std::uint64_t;

        struct ComponentRegistry
        {
            Entity entity;
            std::optional<std::uint32_t> ColliderComponentIndex;
            std::optional<std::uint32_t> TransformComponentIndex;
            std::optional<std::uint32_t> GeometryComponentIndex;
            std::optional<std::uint32_t> ShapeRenderComponentIndex;
            std::optional<std::uint32_t> TextureComponentIndex;
            std::optional<std::uint32_t> TextureRenderComponentIndex;
        };

    private:
        std::pmr::vector<ComponentRegistry> entities;

        // components
        std::pmr::vector<LDDrift::CMP_Collider> colliders;
        std::pmr::vector<LDDrift::CMP_Transform> transforms;
        std::pmr::vector<LDDrift::CMP_Geometry> geometries;
        std::pmr::vector<LDDrift::CMP_SRender> shapeRenders;
        std::pmr::vector<LDDrift::CMP_Texture> textures;
        std::pmr::vector<LDDrift::CMP_TRender> textureRenders;

    private:
        [[nodiscard]] std::optional<std::uint32_t> FindEntity(const Entity& entity_code) const noexcept;

    public:
        EntityComponentSystem();
        void AddEntity(const Entity& entity, const bool useCollider = false, const bool useTransform = false,
                       const bool useGeometry = false);
        bool RemoveEntity(const Entity& entity);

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
                    if (const auto renderComponent = entities[found.value()].ShapeRenderComponentIndex;
                        renderComponent.has_value()) {
                        component = &shapeRenders[renderComponent.value()];
                    }
                } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Texture>) {
                    if (const auto textureComponent = entities[found.value()].TextureComponentIndex;
                        textureComponent.has_value()) {
                        component = &textures[textureComponent.value()];
                    }
                } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_TRender>) {
                    if (const auto textureRenderComponent = entities[found.value()].TextureRenderComponentIndex;
                        textureRenderComponent.has_value()) {
                        component = &textureRenders[textureRenderComponent.value()];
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
                if (entities[found.value()].ShapeRenderComponentIndex.has_value()) {
                    return false;
                }
                const std::uint32_t CreateComponentInIndex = shapeRenders.size();
                shapeRenders.emplace_back();
                entities[found.value()].ShapeRenderComponentIndex = CreateComponentInIndex;
                shapeRenders[CreateComponentInIndex].SetID(entity);
                ComponentStringName = "Shape Render Component";
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Texture>) {
                if (entities[found.value()].TextureComponentIndex.has_value()) {
                    return false;
                }
                const std::uint32_t CreateComponentInIndex = textures.size();
                textures.emplace_back();
                entities[found.value()].TextureComponentIndex = CreateComponentInIndex;
                ComponentStringName = "Texture Component";
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_TRender>) {
                if (entities[found.value()].TextureRenderComponentIndex.has_value()) {
                    return false;
                }
                const std::uint32_t CreateComponentInIndex = textureRenders.size();
                textureRenders.emplace_back();
                entities[found.value()].TextureRenderComponentIndex = CreateComponentInIndex;
                ComponentStringName = "Texture Render Component";
            }
            Logger::DebugLog("Engine", "ECS",
                             LDDrift::Log(
                                 "succeeded add component to entity - target component: "
                                 + ComponentStringName + " - entity: " + std::to_string(entity),
                                 LDDrift::LogType::AddComponentSucceeded));
            return true;
        }

        template <typename ComponentType>
        bool RemoveComponent(const Entity& entity) {
            const auto FoundedLocation = FindEntity(entity);
            if (!FoundedLocation.has_value()) {
                return false;
            }
            if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Collider>) {
                const auto ColliderRemoveComponentIndex = entities[FoundedLocation.value()].ColliderComponentIndex;
                if (ColliderRemoveComponentIndex.has_value()) {
                    entities[FoundedLocation.value()].ColliderComponentIndex = std::nullopt;
                    colliders.erase(colliders.begin() + ColliderRemoveComponentIndex.value());
                    for (auto& cmpRegistry : entities) {
                        if (cmpRegistry.ColliderComponentIndex.has_value() &&
                            cmpRegistry.ColliderComponentIndex.value() > ColliderRemoveComponentIndex.value()) {
                            cmpRegistry.ColliderComponentIndex = cmpRegistry.ColliderComponentIndex.value() - 1;
                        }
                    }
                    return true;
                }
                return false;
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Transform>) {
                const auto TransformRemoveComponentIndex = entities[FoundedLocation.value()].TransformComponentIndex;
                if (TransformRemoveComponentIndex.has_value()) {
                    entities[FoundedLocation.value()].TransformComponentIndex = std::nullopt;
                    transforms.erase(transforms.begin() + TransformRemoveComponentIndex.value());
                    for (auto& cmpRegistry : entities) {
                        if (cmpRegistry.TransformComponentIndex.has_value() &&
                            cmpRegistry.TransformComponentIndex.value() > TransformRemoveComponentIndex.value()) {
                            cmpRegistry.TransformComponentIndex = cmpRegistry.TransformComponentIndex.value() - 1;
                        }
                    }
                    return true;
                }
                return false;
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_SRender>) {
                const auto ShapeRenderRemoveComponentIndex = entities[FoundedLocation.value()].
                    ShapeRenderComponentIndex;
                if (ShapeRenderRemoveComponentIndex.has_value()) {
                    entities[FoundedLocation.value()].ShapeRenderComponentIndex = std::nullopt;
                    shapeRenders.erase(shapeRenders.begin() + ShapeRenderRemoveComponentIndex.value());
                    for (auto& cmpRegistry : entities) {
                        if (cmpRegistry.ShapeRenderComponentIndex.has_value() &&
                            cmpRegistry.ShapeRenderComponentIndex.value() > ShapeRenderRemoveComponentIndex.value()) {
                            cmpRegistry.ShapeRenderComponentIndex = cmpRegistry.ShapeRenderComponentIndex.value() - 1;
                        }
                    }
                    return true;
                }
                return false;
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Texture>) {
                const auto TextureRemoveComponentIndex = entities[FoundedLocation.value()].TextureComponentIndex;
                if (TextureRemoveComponentIndex.has_value()) {
                    entities[FoundedLocation.value()].TextureComponentIndex = std::nullopt;
                    textures.erase(textures.begin() + TextureRemoveComponentIndex.value());
                    for (auto& cmpRegistry : entities) {
                        if (cmpRegistry.TextureComponentIndex.has_value() &&
                            cmpRegistry.TextureComponentIndex.value() > TextureRemoveComponentIndex.value()) {
                            cmpRegistry.TextureComponentIndex = cmpRegistry.TextureComponentIndex.value() - 1;
                        }
                    }
                    return true;
                }
                return false;
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_Geometry>) {
                const auto GeometryRemoveComponentIndex = entities[FoundedLocation.value()].GeometryComponentIndex;
                if (GeometryRemoveComponentIndex.has_value()) {
                    entities[FoundedLocation.value()].GeometryComponentIndex = std::nullopt;
                    geometries.erase(geometries.begin() + GeometryRemoveComponentIndex.value());
                    for (auto& cmpRegistry : entities) {
                        if (cmpRegistry.GeometryComponentIndex.has_value() &&
                            cmpRegistry.GeometryComponentIndex.value() > GeometryRemoveComponentIndex.value()) {
                            cmpRegistry.GeometryComponentIndex = cmpRegistry.GeometryComponentIndex.value() - 1;
                        }
                    }
                    return true;
                }
                return false;
            } else if constexpr (std::is_same_v<ComponentType, LDDrift::CMP_TRender>) {
                const auto TextureRenderRemoveComponentIndex = entities[FoundedLocation.value()].
                    TextureRenderComponentIndex;
                if (TextureRenderRemoveComponentIndex.has_value()) {
                    entities[FoundedLocation.value()].TextureRenderComponentIndex = std::nullopt;
                    textureRenders.erase(textureRenders.begin() + TextureRenderRemoveComponentIndex.value());
                    for (auto& cmpRegistry : entities) {
                        if (cmpRegistry.TextureRenderComponentIndex.has_value() &&
                            cmpRegistry.TextureRenderComponentIndex.value() > TextureRenderRemoveComponentIndex.
                            value()) {
                            cmpRegistry.TextureRenderComponentIndex = cmpRegistry.TextureRenderComponentIndex.value() - 1;
                        }
                    }
                    return true;
                }
                return false;
            }
        }

        void BuildRenderComponents(const std::float32_t& ColorMultiplier_OnActorColors) noexcept;
        [[nodiscard]] bool FoundEntity(const Entity& entity) const noexcept;
        std::pmr::vector<CMP_SRender*> GetRenderComponents() noexcept;
        std::pmr::vector<CMP_Collider*> GetColliderComponents() noexcept;
        std::pmr::vector<CMP_Geometry*> GetGeometryComponents() noexcept;
        static std::string GetSystemName() noexcept;
        ~EntityComponentSystem();
    };
}

#endif
