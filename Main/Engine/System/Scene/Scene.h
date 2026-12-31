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

#ifndef LUCID_DRIFT_SCENE_SYSTEM_H
#define LUCID_DRIFT_SCENE_SYSTEM_H
#include <vector>
#include <Renderer/ShapeRender/ShapeRender.h>
#include <thread>
#include "Renderer/TextureRender/TextureRender.h"
#include <functional>
#include <System/SceneManager/SceneChangeAnimation/SceneAnimation.h>
#include <System/ECS/EntityComponentSystem.h>
#include <numeric>

namespace
{
    bool IsFound(const int r) {
        return r != -1;
    }
}

#define CheckFindStatus IsFound

namespace LDDrift
{
    class Core;

    struct ActorInfo
    {
        std::optional<CMP_Transform*> transformConfig = std::nullopt;
        std::optional<CMP_Geometry*> geometryConfig = std::nullopt;
        std::optional<CMP_Collider*> colliderConfig = std::nullopt;
        std::optional<CMP_SRender*> renderConfig = std::nullopt;
    };

    class Scene
    {
    public:
        using AnimationProgressFunction = std::function<double()>;

        struct TransformConfig
        {
            LDDrift::Angle rot; // rotation
            LDDrift::CMP_Transform::Scale scl; // scale
            LDDrift::VecPos2D trs; // translation
        };

        struct ColliderConfig
        {
            std::pmr::vector<LDDrift::VecPos2D> points;
        };

        struct GeometryConfig
        {
            LDDrift::VecCol colors;
            std::pmr::vector<LDDrift::VecPos2D> positions;
            std::float32_t thickness;
            LDDrift::JoinLineType joinLineType = LDDrift::JoinLineType::Null;
        };

        struct SRenderConfig
        {
            LDDrift::VecCol colors;
            std::pmr::vector<LDDrift::VecPos2D> positions;
            std::float32_t ColorMultiplierOnRenderColorActor_;
        };

        struct TextureConfig
        {
            std::filesystem::path TexturePath = DEFAULT_TEXTURE_PATH;
            LDDrift::VecPos2D TopLeftPointOfImage;
        };

        struct TRenderConfig
        {
            bool activeRenderComponent = true;
            bool activeViewProjection = true;
            LDDrift::VecCol ColorMul = {1.0f, 1.0f, 1.0f, 1.0f};
            std::pmr::vector<LDDrift::VecPos2D> textureVertices;
        };

        struct AddActorInfo // Data structure for storing data that needs to be sent to required functions
        {
            std::string EntityName;
            std::optional<TransformConfig> transformConfig;
            std::optional<GeometryConfig> geometryConfig;
            std::optional<ColliderConfig> colliderConfig;
            std::optional<SRenderConfig> sRenderConfig;
            std::optional<TRenderConfig> tRenderConfig;
            std::optional<TextureConfig> textureConfig;
        };

        struct ActorInfo
        {
            std::uint64_t ID;
            std::string NAME;
            std::optional<CMP_Transform*> transformConfig = std::nullopt;
            std::optional<CMP_Geometry*> geometryConfig = std::nullopt;
            std::optional<CMP_Collider*> colliderConfig = std::nullopt;
            std::optional<CMP_SRender*> sRenderConfig = std::nullopt;
            std::optional<CMP_TRender*> tRenderConfig = std::nullopt;
            std::optional<CMP_Texture*> textureConfig = std::nullopt;
        };

        struct ActorRecord
        {
            std::string name;
            std::uint64_t ID;
        };

    private:
        static const char* SystemName;
        // defaults
        bool hasData = false;
        EntityComponentSystem entity_component_system;
        std::pmr::vector<ActorRecord> ActorRegistry;

    public: // Create Shape functions
        void ConfigActor_Type_T(const std::uint64_t& id, const LDDrift::Angle& ROTATION,
                                const LDDrift::CMP_Transform::Scale& SCALE, const LDDrift::VecPos2D& TRANSLATION);
        void ConfigActor_Type_C(const std::uint64_t& id, const std::pmr::vector<LDDrift::VecPos2D>& pointsOfEntity);
        void ConfigActor_Type_G(const std::uint64_t& id, const std::float32_t& thick, const LDDrift::JoinLineType& joinLineType,
                                const std::pmr::vector<LDDrift::VecPos2D>& pointsPositons,
                                const LDDrift::VecCol& colors);
        void ConfigActor_Type_SHP_R(const std::uint64_t& id, const std::pmr::vector<LDDrift::VecPos2D>& pointsPositons,
                                    const LDDrift::VecCol& colors);
        void ConfigActor_Type_TEX(const std::uint64_t& id, const std::filesystem::path& ImagePath);
        void ConfigActor_Type_TEX_R(const std::uint64_t& id,
                                    const std::pmr::vector<LDDrift::VecPos2D>& TextureVertices,
                                    const LDDrift::VecCol& Color);

    public:
        Scene();
        // Actor Settings
        template <typename _cmpt>
        bool IsUseComponentForActor(const std::uint64_t& id) {
            for (const auto& [name, ID] : ActorRegistry) {
                if (id == ID) {
                    return entity_component_system.GetComponent<_cmpt>(id) != nullptr;
                }
            }
            return false;
        }

        template <typename _cmpt>
        bool IsUseComponentForActor(const std::string& nameActor) {
            for (const auto& [name, ID] : ActorRegistry) {
                if (name == nameActor) {
                    return entity_component_system.GetComponent<_cmpt>(ID) != nullptr;
                }
            }
            return false;
        }

        template <typename _cmpt>
        void RemoveComponentFromActor(const std::string& nameActor) {
            if (!FoundedActor(nameActor) || !IsUseComponentForActor<_cmpt>(nameActor)) {
                return;
            }
            const auto foundedID = FindActorID(nameActor);
            if (foundedID.has_value()) {
                if (!entity_component_system.RemoveComponent<_cmpt>(foundedID.value())) {
                    LDDrift::Logger::WarningLog(ENGINE_PROGRAM, ENTITY_COMPONENT_SYSTEM,
                                                Log("Can not remove component from entity (entity:" + std::to_string(
                                                    foundedID.value()) + ", name: " + nameActor + " )", LogType::RemoveComponentFailed));
                }
            }
        }

        void CreateActor(const AddActorInfo& add_actor_info);
        void RemoveActor(const std::string& nameActor);
        ActorInfo GetActor(const std::uint64_t id);
        ActorInfo GetActor(const std::string& nameActor);
        [[nodiscard]] bool FoundActor(const std::uint64_t& id) const;
        std::optional<std::uint64_t> FindActorID(const std::string& InputNameActor);
        [[nodiscard]] bool FoundedActor(const std::string& nameActor) const noexcept;
        void UpdateEntitiesOfScene(const std::float32_t& MultiplierValue);
        void UpdateEntityOfScene(const std::string& ActorName);
        std::pmr::vector<CMP_SRender*> RenderComponents() noexcept;
        std::pmr::vector<CMP_Collider*> ColliderComponents() noexcept;
        std::pmr::vector<CMP_Geometry*> GeometryComponents() noexcept;
        [[nodiscard]] std::pmr::vector<std::string> GetActorNames() const;
        // scene background
        void SetSceneBackground(const std::filesystem::path& path);
        static std::string GetSystemName();
        ~Scene();

    private:
        AnimationProgressFunction func = nullptr;
    };
}

#endif
