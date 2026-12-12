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

// T = transform  C = collider  G = geometry

#define LUCID_DRIFT_ACTOR_COMPONENT_USE_T 0b0100U // only transform
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_C 0b0010U // only collider
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_G 0b0001U // only geometry
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_TC 0b0110U // transform & collider
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_TG 0b0101U // transform & geometry
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_TCG 0b0111U // transform & collider & geometry
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_CG 0b1000U // collider & geometry
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_R 0b1001U
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_TR 0b1011U
#define LUCID_DRIFt_ACTOR_COMPONENT_USE_CR 0b1111U
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_GR 0b1110U
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_TCR 01001U
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_TGR 0b0011U
#define LUCID_DRIFT_ACTOR_COMPONENT_USE_TCGR 0b1010U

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
            float thickness;
            LDDrift::JoinLineType joinLineType = LDDrift::JoinLineType::Null;
        };

        struct SRenderConfig
        {
            LDDrift::VecCol colors;
            std::pmr::vector<LDDrift::VecPos2D> positions;
            float ColorMultiplierOnRenderColorActor_;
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
        // defaults
        bool hasData = false;
        EntityComponentSystem entity_component_system;
        LDDrift::Actors::Texture backgroundTexture;
        std::pmr::vector<ActorRecord> ActorRegistry;

    public: // Create Shape functions
        void ConfigActor_Type_T(const std::uint64_t& id, const LDDrift::Angle& ROTATION,
                                const LDDrift::CMP_Transform::Scale& SCALE, const LDDrift::VecPos2D& TRANSLATION);
        void ConfigActor_Type_C(const std::uint64_t& id, const std::pmr::vector<LDDrift::VecPos2D>& pointsOfEntity);
        void ConfigActor_Type_G(const std::uint64_t& id, const float& thick, const LDDrift::JoinLineType& joinLineType,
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
        ActorInfo GetActor(const std::string& nameActor);
        [[nodiscard]] bool FoundActor(const std::uint64_t& id) const;
        std::optional<std::uint64_t> FindActorID(const std::string& InputNameActor);
        [[nodiscard]] bool FoundedActor(const std::string& nameActor) const noexcept;
        void UpdateEntitiesOfScene(const float& MultiplierValue);
        void UpdateEntityOfScene(const std::string& ActorName);
        std::pmr::vector<CMP_SRender*> RenderComponents() noexcept;
        [[nodiscard]] std::pmr::vector<std::string> GetActorNames() const;
        // scene background
        void SetSceneBackground(const std::filesystem::path& path);
        ~Scene();

    private:
        AnimationProgressFunction func = nullptr;
    };
}

#endif
