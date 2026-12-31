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

#include "Scene.h"
#include <typeinfo>
#include "System/Core/Core.h"

const char* LDDrift::Scene::SystemName = "Scene System";

LDDrift::Scene::Scene() = default;

LDDrift::Scene::~Scene() = default;


// This function is for creating actors that are of type t or, in other words, only use the Transform component.
void LDDrift::Scene::ConfigActor_Type_T(const std::uint64_t& id, const LDDrift::Angle& ROTATION,
                                        const LDDrift::CMP_Transform::Scale& SCALE,
                                        const LDDrift::VecPos2D& TRANSLATION) {
    entity_component_system.AddComponent<LDDrift::CMP_Transform>(id);
    CMP_Transform* const trmComponent = entity_component_system.GetComponent<CMP_Transform>(id);
    trmComponent->SetRotation(ROTATION);
    trmComponent->SetScale(SCALE);
    trmComponent->SetTranslation(TRANSLATION);
}

// This function is for creating actors that are of type c or, in other words, only use the collider component.
void LDDrift::Scene::ConfigActor_Type_C(const std::uint64_t& id,
                                        const std::pmr::vector<LDDrift::VecPos2D>& pointsOfEntity) {
    entity_component_system.AddComponent<LDDrift::CMP_Collider>(id);
    LDDrift::CMP_Collider* const cldComponent = entity_component_system.GetComponent<LDDrift::CMP_Collider>(id);
    cldComponent->SetActive(true);
    cldComponent->SetID(id);
    cldComponent->Load(pointsOfEntity);
}

// This function is for creating actors that are of type g or, in other words, only use the geometry component.
void LDDrift::Scene::ConfigActor_Type_G(const std::uint64_t& id,
                                        const std::float32_t& thick, const LDDrift::JoinLineType& joinLineType,
                                        // If the thickness is inactive, the value of this variable will be -1.
                                        const std::pmr::vector<LDDrift::VecPos2D>& pointsPositons,
                                        const LDDrift::VecCol& colors) {
    entity_component_system.AddComponent<LDDrift::CMP_Geometry>(id);
    LDDrift::CMP_Geometry* const geoComponent = entity_component_system.GetComponent<LDDrift::CMP_Geometry>(id);
    if (joinLineType != LDDrift::JoinLineType::Null) geoComponent->EnableJoinLineAlgorithm(joinLineType);
    geoComponent->EnableThickness(thick);
    const std::size_t pointCount = pointsPositons.size();
    geoComponent->SetPointCount(pointCount);
    for (std::size_t point = 0; point < pointCount; ++point) {
        geoComponent->SetPoint(point, pointsPositons[point]);
        geoComponent->SetFillColor(colors);
    }
}

void LDDrift::Scene::ConfigActor_Type_SHP_R(const std::uint64_t& id,
                                            const std::pmr::vector<LDDrift::VecPos2D>& pointsPositons,
                                            const LDDrift::VecCol& colors) {
    entity_component_system.AddComponent<LDDrift::CMP_SRender>(id);
    LDDrift::CMP_SRender* const rndComponent = entity_component_system.GetComponent<LDDrift::CMP_SRender>(id);
    rndComponent->SetColorMultiplierOnRenderColorActor();
    rndComponent->SetPoints(pointsPositons);
    rndComponent->SetColors(colors);
}

void LDDrift::Scene::ConfigActor_Type_TEX(const std::uint64_t& id, const std::filesystem::path& ImagePath) {
    entity_component_system.AddComponent<CMP_Texture>(id);
}

void LDDrift::Scene::ConfigActor_Type_TEX_R(const std::uint64_t& id,
                                            const std::pmr::vector<LDDrift::VecPos2D>& TextureVertices,
                                            const LDDrift::VecCol& Color) {
    entity_component_system.AddComponent<CMP_TRender>(id);
    LDDrift::CMP_TRender* const tRndComponent = entity_component_system.GetComponent<CMP_TRender>(id);
    tRndComponent->ActivateRender();
    tRndComponent->ActivateViewProjection();
    tRndComponent->SetID(id);
    tRndComponent->SetColorMultiplier(Color);
}

// Main function to create actors
void LDDrift::Scene::CreateActor(const AddActorInfo& add_actor_info) {
    if (FoundedActor(add_actor_info.EntityName)) return;
    const auto& trmComponent = add_actor_info.transformConfig;
    const auto& cldComponent = add_actor_info.colliderConfig;
    const auto& geoComponent = add_actor_info.geometryConfig;
    const auto& sRndComponent = add_actor_info.sRenderConfig;
    const auto& tRndComponent = add_actor_info.tRenderConfig;
    const auto& texComponent = add_actor_info.textureConfig;

    const std::uint64_t id = CORE_PTR->idGenerator.GenerateID();

    entity_component_system.AddEntity(id);

    if (geoComponent.has_value()) { // The geometry component has been enabled for this entity.
        ConfigActor_Type_G(id, geoComponent.value().thickness, geoComponent.value().joinLineType,
                           geoComponent.value().positions, geoComponent.value().colors);
    }
    if (cldComponent.has_value()) {
        ConfigActor_Type_C(id, cldComponent.value().points);
    }
    if (trmComponent.has_value()) {
        ConfigActor_Type_T(id, trmComponent.value().rot, trmComponent.value().scl, trmComponent.value().trs);
    }
    if (texComponent.has_value()) {
        ConfigActor_Type_TEX(id, texComponent.value().TexturePath);
    }
    if (sRndComponent.has_value() || tRndComponent.has_value()) {
        if (sRndComponent.has_value()) {
            std::pmr::vector<LDDrift::VecPos2D> points = geoComponent.value().positions;
            const auto mainGeometryComponentPtr = entity_component_system.GetComponent<CMP_Geometry>(id);
            if (trmComponent.has_value()) {
                const auto mainTransformComponentPtr = entity_component_system.GetComponent<CMP_Transform>(id);
                points = mainTransformComponentPtr->Calculate(points);
            }
            if (geoComponent.value().joinLineType != LDDrift::JoinLineType::Null) {
                if (const LDDrift::JoinLineType jlt = geoComponent.value().joinLineType;
                    jlt == LDDrift::JoinLineType::Bevel) {
                    points = LDDrift::Triangulation_S::BevelTriangulation(
                        points, mainGeometryComponentPtr->GetThickness());
                } else if (jlt == LDDrift::JoinLineType::Miter) {
                    points = LDDrift::Triangulation_S::MiterTriangulation(
                        points, mainGeometryComponentPtr->GetThickness());
                } else if (jlt == LDDrift::JoinLineType::Round) {
                    points = LDDrift::Triangulation_S::RoundTriangulation(
                        points, mainGeometryComponentPtr->GetThickness());
                }
            } else {
                points = LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(points);
            }
            ConfigActor_Type_SHP_R(id, points, geoComponent.value().colors);
        }
        if (tRndComponent.has_value()) {
            std::pmr::vector<LDDrift::VecPos2D> points = geoComponent.value().positions;
            if (trmComponent.has_value()) {
                const auto mainTransformComponentPtr = entity_component_system.GetComponent<CMP_Transform>(id);
                points = mainTransformComponentPtr->Calculate(points);
            }
            ConfigActor_Type_TEX_R(id, points, tRndComponent.value().ColorMul);
        }
    }
    ActorRegistry.push_back(ActorRecord{.name = add_actor_info.EntityName, .ID = id});
}

void LDDrift::Scene::SetSceneBackground(const std::filesystem::path& path) {
    // Should be implemented...
}

LDDrift::Scene::ActorInfo LDDrift::Scene::GetActor(const std::string& nameActor) {
    const auto id = FindActorID(nameActor);
    ActorInfo info{};
    if (id.has_value() == false) return info;
    try {
        CMP_Collider* cmpCollider = entity_component_system.GetComponent<CMP_Collider>(id.value());
        if (cmpCollider != nullptr) info.colliderConfig = cmpCollider;
    } catch (const LDDrift::FoundEntityFailed& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene",
                                  LDDrift::Log("can not find actor with name -> " + nameActor,
                                               LDDrift::LogType::FindActorFailed));
    }
    try {
        CMP_Geometry* cmpGeometry = entity_component_system.GetComponent<CMP_Geometry>(id.value());
        if (cmpGeometry != nullptr) info.geometryConfig = cmpGeometry;
    } catch (const LDDrift::FoundEntityFailed& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene",
                                  LDDrift::Log("can not find actor with name -> " + nameActor,
                                               LDDrift::LogType::FindActorFailed));
    }
    try {
        CMP_Transform* cmpTransform = entity_component_system.GetComponent<CMP_Transform>(id.value());
        if (cmpTransform != nullptr) info.transformConfig = cmpTransform;
    } catch (const LDDrift::FoundEntityFailed& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene",
                                  LDDrift::Log("can not find actor with name -> " + nameActor,
                                               LDDrift::LogType::FindActorFailed));
    }
    try {
        CMP_SRender* rndComponent = entity_component_system.GetComponent<CMP_SRender>(id.value());
        if (rndComponent != nullptr) info.sRenderConfig = rndComponent;
    } catch (const LDDrift::FoundEntityFailed& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene",
                                  LDDrift::Log("can not find actor with name -> " + nameActor,
                                               LDDrift::LogType::FindActorFailed));
    }
    try {
        CMP_Texture* texComponent = entity_component_system.GetComponent<CMP_Texture>(id.value());
        if (texComponent != nullptr) info.textureConfig = texComponent;
    } catch (const LDDrift::FoundEntityFailed& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene",
                                  LDDrift::Log("can not find actor with name -> " + nameActor,
                                               LDDrift::LogType::FindActorFailed));
    }
    try {
        CMP_TRender* tRndComponent = entity_component_system.GetComponent<CMP_TRender>(id.value());
        if (tRndComponent != nullptr) info.tRenderConfig = tRndComponent;
    } catch (const LDDrift::FoundEntityFailed& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene",
                                  LDDrift::Log("can not find actor with name -> " + nameActor,
                                               LDDrift::LogType::FindActorFailed));
    }

    info.ID = id.value();
    info.NAME = nameActor;

    return info;
}

void LDDrift::Scene::UpdateEntitiesOfScene(const std::float32_t& MultiplierValue) {
    entity_component_system.BuildRenderComponents(MultiplierValue);
}

std::pmr::vector<LDDrift::CMP_SRender*> LDDrift::Scene::RenderComponents() noexcept {
    return entity_component_system.GetRenderComponents();
}

bool LDDrift::Scene::FoundedActor(const std::string& nameActor) const noexcept {
    for (const auto& [name, ID] : ActorRegistry) {
        if (name == nameActor) return true;
    }
    return false;
}

std::pmr::vector<std::string> LDDrift::Scene::GetActorNames() const {
    std::pmr::vector<std::string> names;
    for (const auto& [name, ID] : ActorRegistry) {
        names.push_back(name);
    }
    return names;
}

std::optional<std::uint64_t> LDDrift::Scene::FindActorID(const std::string& InputNameActor) {
    for (const auto& [name, ID] : ActorRegistry) {
        if (name == InputNameActor) return ID;
    }
    return std::nullopt;
}

void LDDrift::Scene::RemoveActor(const std::string& nameActor) {
    const auto id = FindActorID(nameActor);
    if (id.has_value() == false) return;
    int RemoveActorIndexFromActorRegistry_Vector = 0;
    for (const auto& [ActorName, ActorID] : ActorRegistry) {
        if (ActorID == id.value()) {
            ActorRegistry.erase(ActorRegistry.begin() + RemoveActorIndexFromActorRegistry_Vector);
            entity_component_system.RemoveEntity(ActorID);
            return;
        }
        ++RemoveActorIndexFromActorRegistry_Vector;
    }
}

void LDDrift::Scene::UpdateEntityOfScene(const std::string& ActorName) {
    const auto id = FindActorID(ActorName);
    if (FoundedActor(ActorName) == false || id.has_value() == false) return;
    try {
        const LDDrift::CMP_Geometry* const geoComp = entity_component_system.GetComponent<CMP_Geometry>(id.value());
        const LDDrift::CMP_Transform* const trmComp = entity_component_system.GetComponent<CMP_Transform>(id.value());
        LDDrift::CMP_SRender* const rndComp = entity_component_system.GetComponent<CMP_SRender>(id.value());
        if (geoComp == nullptr || rndComp == nullptr) return;

        std::pmr::vector<LDDrift::VecPos2D> points = geoComp->GetPoints();
        points = trmComp->Calculate(points);
        if (geoComp->IsEnableJoinLineAlgorithm()) {
            if (geoComp->GetJoinLineAlgorithm() == LDDrift::JoinLineType::Bevel) {
                points = LDDrift::Triangulation_S::BevelTriangulation(points, geoComp->GetThickness());
            } else if (geoComp->GetJoinLineAlgorithm() == LDDrift::JoinLineType::Miter) {
                points = LDDrift::Triangulation_S::MiterTriangulation(points, geoComp->GetThickness());
            } else if (geoComp->GetJoinLineAlgorithm() == LDDrift::JoinLineType::Round) {
                points = LDDrift::Triangulation_S::RoundTriangulation(points, geoComp->GetThickness());
            }
        } else {
            points = LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(points);
        }
        rndComp->SetID(id.value());
        rndComp->SetPoints(points);
        rndComp->SetColors(geoComp->GetColors());
    } catch (const LDDrift::FoundEntityFailed& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene", LDDrift::Log(e.what(), LDDrift::LogType::FoundEntityFailed));
    }
}

bool LDDrift::Scene::FoundActor(const std::uint64_t& id) const {
    for (const auto& [name, ID] : ActorRegistry) {
        if (id == ID) return true;
    }
    return false;
}

std::pmr::vector<LDDrift::CMP_Collider*> LDDrift::Scene::ColliderComponents() noexcept {
    return entity_component_system.GetColliderComponents();
}

LDDrift::Scene::ActorInfo LDDrift::Scene::GetActor(const std::uint64_t id) {
    for (const auto& [name, ID] : ActorRegistry) {
        if (ID == id) {
            return GetActor(name);
        }
    }
    return {};
}

std::pmr::vector<LDDrift::CMP_Geometry*> LDDrift::Scene::GeometryComponents() noexcept {
    return entity_component_system.GetGeometryComponents();
}

std::string LDDrift::Scene::GetSystemName() {
    return SystemName;
}
