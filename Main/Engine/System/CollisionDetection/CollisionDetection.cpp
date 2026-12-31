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
// This software is provided "AS IS", without warranty. The full license
// contains the complete warranty and liability disclaimer.
//
// This header is a guide, not the complete legal terms. Read LICENSE and
// ADDITIONAL-TERMS.md for the full conditions, especially before redistribution.

#include "CollisionDetection.h"
#include <System/Core/Core.h>
#include <string>
#include <ranges>

const char* LDDrift::CollisionDetection::SystemName = "Collision Detection System";

LDDrift::CollisionDetection::CollisionDetection() = default;

LDDrift::CollisionDetection::~CollisionDetection() = default;

void LDDrift::CollisionDetection::UseUpdateCollisionData(const bool status) {
    ChangeCollisionEntitiesStatus = status;
}

void LDDrift::CollisionDetection::FreeCollisionEntitiesData() {
    CollisionEntityStatus.clear();
}

bool LDDrift::CollisionDetection::UseMainCollisionDetection(const std::pmr::vector<LDDrift::VecPos2D>& box1,
                                                            const std::pmr::vector<LDDrift::VecPos2D>& box2) {
    std::float32_t box1_minx = 0, box1_miny = 0, box1_maxx = 0, box1_maxy = 0;
    std::float32_t box2_minx = 0, box2_miny = 0, box2_maxx = 0, box2_maxy = 0;

    // initialization
    for (const LDDrift::VecPos2D& point : box1) {
        box1_minx = std::ranges::min(box1_minx, point.X);
        box1_miny = std::ranges::min(box1_miny, point.Y);

        box1_maxx = std::ranges::max(box1_maxx, point.X);
        box1_maxy = std::ranges::max(box1_maxy, point.Y);
    }

    for (const LDDrift::VecPos2D& point : box2) {
        box2_minx = std::ranges::min(box2_minx, point.X);
        box2_miny = std::ranges::min(box2_miny, point.Y);

        box2_maxx = std::ranges::max(box2_maxx, point.X);
        box2_maxy = std::ranges::max(box2_maxy, point.Y);
    }

    if (((box1_minx <= box2_minx && box1_maxx >= box2_minx) || (box1_minx <= box2_maxx && box1_maxx >= box2_maxx)) ||
        ((box1_miny <= box2_miny && box1_maxy >= box2_miny) || (box1_miny <= box2_maxy && box1_maxy >= box2_maxy))) {
        return true;
    }
    return false;
}

std::pmr::vector<LDDrift::EntityCollisionData> LDDrift::CollisionDetection::GetTargetEntityForCheckCollision(
    const std::pmr::vector<std::string>& actorNames) {
    std::pmr::vector<EntityCollisionData> targetEntities;
    for (const std::string& actorName : actorNames) {
        Scene::ActorInfo actor_info = CORE_PTR->sceneManager.GetCurrentScene()->GetActor(actorName);
        if (actor_info.colliderConfig.has_value() && actor_info.geometryConfig.has_value()) {
            // use collider for this entity
            EntityCollisionData newCollideDataEntity;
            newCollideDataEntity.EntityID = actor_info.colliderConfig.value()->GetID();
            const CMP_Geometry* const geometry = actor_info.geometryConfig.value();
            std::pmr::vector<LDDrift::VecPos2D> points = geometry->GetPoints();
            if (actor_info.transformConfig.has_value()) {
                points = actor_info.transformConfig.value()->Calculate(points);
            }
            newCollideDataEntity.mainPoints = geometry->GetPoints();
            newCollideDataEntity.MainPointCount = newCollideDataEntity.mainPoints.size();
            if (geometry->IsEnableThickness() && geometry->IsEnableJoinLineAlgorithm()) {
                const auto joinLineAlgorithm = geometry->GetJoinLineAlgorithm();
                const float Thickness = geometry->GetThickness();
                if (joinLineAlgorithm == JoinLineType::Null) {
                    newCollideDataEntity.triangulatedPoints =
                        Triangulation_S::TriangulateForConvexOrConcaveShapes(points);
                    newCollideDataEntity.TriangulatedPointCount = newCollideDataEntity.triangulatedPoints.size();
                } else if (joinLineAlgorithm == JoinLineType::Bevel) {
                    newCollideDataEntity.triangulatedPoints = Triangulation_S::BevelTriangulation(
                        points, Thickness);
                    newCollideDataEntity.TriangulatedPointCount = newCollideDataEntity.triangulatedPoints.size();
                } else if (joinLineAlgorithm == JoinLineType::Miter) {
                    newCollideDataEntity.triangulatedPoints =
                        Triangulation_S::MiterTriangulation(points, Thickness);
                    newCollideDataEntity.TriangulatedPointCount = newCollideDataEntity.triangulatedPoints.size();
                } else if (joinLineAlgorithm == JoinLineType::Round) {
                    newCollideDataEntity.triangulatedPoints =
                        Triangulation_S::RoundTriangulation(points, Thickness);
                    newCollideDataEntity.TriangulatedPointCount = newCollideDataEntity.triangulatedPoints.size();
                }
            } else {
                newCollideDataEntity.triangulatedPoints =
                    Triangulation_S::TriangulateForConvexOrConcaveShapes(points);
                newCollideDataEntity.TriangulatedPointCount = newCollideDataEntity.triangulatedPoints.size();
            }
            targetEntities.push_back(newCollideDataEntity);
        }
    }
    return targetEntities;
}

LDDrift::collisionDetectionAlgorithmUse LDDrift::CollisionDetection::GetCollisionDetectionAlgorithmUse(
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2) {
    const bool target_entity_1_has_convex = func::HasConvexGeometry(TargetEntity_1);
    const bool target_entity_2_has_convex = func::HasConvexGeometry(TargetEntity_2);
    if (TargetEntity_1.size() >= 35 && TargetEntity_2.size() >= 35 &&
        target_entity_1_has_convex && target_entity_2_has_convex) {
        return collisionDetectionAlgorithmUse::CircleRadius;
    } else if (!target_entity_1_has_convex || !target_entity_2_has_convex) {
        return collisionDetectionAlgorithmUse::LineSegment;
    }
    return collisionDetectionAlgorithmUse::PointFinding;
}

bool LDDrift::CollisionDetection::HasCollideEntity(const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
                                                   const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2) {
    const collisionDetectionAlgorithmUse alg = GetCollisionDetectionAlgorithmUse(TargetEntity_1, TargetEntity_2);
    if (alg == collisionDetectionAlgorithmUse::CircleRadius) {
        return HasCollide_CircleRadiusCollisionDetectionAlgorithm(TargetEntity_1, TargetEntity_2);
    } else if (alg == collisionDetectionAlgorithmUse::LineSegment) {
        bool collide_state = HasCollide_LineSgementCollisionDetectionAlgorithm(TargetEntity_1, TargetEntity_2);
        if (collide_state) return true;
        else {
            collide_state = PointHitTesting::pointHitTesting(TargetEntity_1[0], TargetEntity_2);
            if (collide_state) return true;
            collide_state = PointHitTesting::pointHitTesting(TargetEntity_2[0], TargetEntity_1);
            if (collide_state) return true;
            return false;
        }
    } else {
        return HasCollide_PointInSideCollisionDetectionAlgorithm(TargetEntity_1, TargetEntity_2);
    }
}

bool LDDrift::CollisionDetection::HasCollide_PointInSideCollisionDetectionAlgorithm(
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2) {
    bool Collide = false;

    for (const auto& point : TargetEntity_1) {
        if (PointHitTesting::pointHitTesting(point, TargetEntity_2)) {
            Collide = true;
            break;
        }
    }

    if (!Collide) {
        for (const auto& point : TargetEntity_2) {
            if (PointHitTesting::pointHitTesting(point, TargetEntity_1)) {
                Collide = true;
                break;
            }
        }
    }
    return Collide;
}

float LDDrift::CollisionDetection::CalculateRadius(const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity) {
    float maxRadius = 0.0f;

    const LDDrift::VecPos2D cPoint = CalculateCenterPosition(TargetEntity); // center point

    for (const auto& point : TargetEntity) {
        const LDDrift::VecPos2D vec = point - cPoint;
        const float distance = vec.X * vec.X + vec.Y * vec.Y;
        maxRadius = std::max(maxRadius, distance);
    }

    return std::sqrt(maxRadius);

    /*                   *** Algorithm Explanation ***
    *** In this function, the farthest point and the closest point to the x-axis are calculated. ***
    *** Then this difference is divided into two parts and the value of the variable is obtained. ***
    */
}

LDDrift::VecPos2D LDDrift::CollisionDetection::CalculateCenterPosition(
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity) {
    LDDrift::VecPos2D centerPos{0, 0};
    for (const LDDrift::VecPos2D& point : TargetEntity) {
        centerPos += point;
    }
    centerPos /= static_cast<float>(TargetEntity.size());
    return centerPos;
}

bool LDDrift::CollisionDetection::HasCollide_CircleRadiusCollisionDetectionAlgorithm(
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2) {
    bool Collide = false;

    using Vector = LDDrift::VecPos2D;
    using PointPosition = LDDrift::VecPos2D;
    using distance_vector_t = float;

    const float TargetEntity_1_Radius = CalculateRadius(TargetEntity_1);
    const float TargetEntity_2_Radius = CalculateRadius(TargetEntity_2);

    const PointPosition TargetEntity_1_CenterPosition = CalculateCenterPosition(TargetEntity_1);
    const PointPosition TargetEntity_2_CenterPosition = CalculateCenterPosition(TargetEntity_2);

    const Vector Vector_from_c1_to_c2 = TargetEntity_2_CenterPosition - TargetEntity_1_CenterPosition;

    const distance_vector_t distance =
        Vector_from_c1_to_c2.X * Vector_from_c1_to_c2.X + Vector_from_c1_to_c2.Y * Vector_from_c1_to_c2.Y;

    const float radiusSum = TargetEntity_1_Radius + TargetEntity_2_Radius;
    const float squaredRadiusSum = radiusSum * radiusSum;

    if (distance <= squaredRadiusSum) {
        Collide = true;
    }
    return Collide;
}

bool LDDrift::CollisionDetection::IsSegmentNearSegment(const segment& seg1, const segment& seg2) {
    bool Inside = false;

    const LDDrift::VecPos2D &seg1_min_point = seg1[0], &seg1_max_point = seg1[1]; // renaming
    const LDDrift::VecPos2D &seg2_min_point = seg2[0], &seg2_max_point = seg2[1]; // renaming

    const float segment_1_slope = PointMath::GetLineSlope(seg1_min_point, seg1_max_point);
    const float segment_2_slope = PointMath::GetLineSlope(seg2_min_point, seg2_max_point);
    if (segment_1_slope != segment_2_slope) {
        Inside = true;
    }
    return Inside;
}

void LDDrift::CollisionDetection::AddCollidingActor(const std::uint64_t main_entity_id,
                                                    const std::uint64_t target_entity_id) {
    for (auto& entity : CollisionEntityStatus) {
        if (entity.targetEntityID == main_entity_id) {
            entity.CollidingEntities.push_back(target_entity_id);
            return;
        }
    }
    collisionResultsWithEntities newEntityTarget = {.targetEntityID = main_entity_id, .CollidingEntities = {}};
    newEntityTarget.CollidingEntities.push_back(target_entity_id);
    CollisionEntityStatus.push_back(newEntityTarget);
}

void LDDrift::CollisionDetection::UpdateCollisionStatus() {
    if (!ChangeCollisionEntitiesStatus) return;
    ChangeCollisionEntitiesStatus = false;
    worldFiltering.RebaseData();
    CollisionEntityStatus.clear();
    LDDrift::Scene* const currentScene = CORE_PTR->sceneManager.GetCurrentScene();
    const std::pmr::vector<std::string> actorNames = currentScene->GetActorNames();
    const std::pmr::vector<EntityCollisionData> targetEntities = GetTargetEntityForCheckCollision(actorNames);
    if (targetEntities.size() <= 1) {
        return;
    }
    for (const EntityCollisionData& actor : targetEntities) {
        const std::pmr::vector<std::uint64_t> insideEntitiesIDs = worldFiltering.QueryEntity(actor.EntityID);
        for (const std::uint64_t& insideEntityID : insideEntitiesIDs) {
            if (insideEntityID == actor.EntityID) continue;
            const Scene::ActorInfo actor_info = currentScene->GetActor(actor.EntityID);
            if (!actor_info.colliderConfig.has_value() || !actor_info.transformConfig.has_value() ||
                !actor_info.geometryConfig.has_value()) {
                continue;
            }
            std::pmr::vector<LDDrift::VecPos2D> targetEntityForCheckCollideGeom =
                actor_info.geometryConfig.value()->GetPoints();
            targetEntityForCheckCollideGeom =
                actor_info.transformConfig.value()->Calculate(targetEntityForCheckCollideGeom);
            const auto target_entity_actor_info = currentScene->GetActor(insideEntityID);
            if (!target_entity_actor_info.geometryConfig.has_value() ||
                !target_entity_actor_info.transformConfig.has_value()) {
                continue;
            }
            std::pmr::vector<LDDrift::VecPos2D> EntityInsideGeometry =
                target_entity_actor_info.geometryConfig.value()->GetPoints();
            EntityInsideGeometry =
                target_entity_actor_info.transformConfig.value()->Calculate(EntityInsideGeometry);
            if (!UseMainCollisionDetection(targetEntityForCheckCollideGeom, EntityInsideGeometry)) continue;
            if (HasCollideEntity(targetEntityForCheckCollideGeom, EntityInsideGeometry)) {
                AddCollidingActor(actor_info.ID, target_entity_actor_info.ID);
            }
        }
    }
}

const LDDrift::CollisionDetection::CollisionEntityStatusVector&
LDDrift::CollisionDetection::GetCollisionEntityStatus() const {
    return CollisionEntityStatus;
}

bool LDDrift::CollisionDetection::HasCollide_LineSgementCollisionDetectionAlgorithm(
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
    const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2) {
    const std::size_t TargetEntity_1_DataSize = TargetEntity_1.size();
    const std::size_t TargetEntity_2_DataSize = TargetEntity_2.size();

    for (std::size_t pointIndex_TargetEntity_1 = 0; pointIndex_TargetEntity_1 < TargetEntity_1_DataSize; ++
         pointIndex_TargetEntity_1) {
        const std::size_t currPointIndex_TargetEntity_1 = pointIndex_TargetEntity_1;
        const std::size_t nextPointIndex_TargetEntity_1 = (currPointIndex_TargetEntity_1 + 1) % TargetEntity_1_DataSize;
        for (std::size_t pointINdex_TargetEntity_2 = 0;
             pointINdex_TargetEntity_2 < TargetEntity_2_DataSize; ++pointINdex_TargetEntity_2) {
            const std::size_t currPointIndex_TargetEntity_2 = pointINdex_TargetEntity_2;
            const std::size_t nextPointIndex_TargetEntity_2 =
                (currPointIndex_TargetEntity_2 + 1) % TargetEntity_2_DataSize;

            // main collision detection section
            const segment seg1 = {
                TargetEntity_1[currPointIndex_TargetEntity_1], TargetEntity_1[nextPointIndex_TargetEntity_1]
            };
            const segment seg2 = {
                TargetEntity_2[currPointIndex_TargetEntity_2], TargetEntity_2[nextPointIndex_TargetEntity_2]
            };
            const bool need_to_check_collision = IsSegmentNearSegment(seg1, seg2);
            if (!need_to_check_collision) continue;

            const float point1_statment_from_segment1 = func::CrossProduct(seg1[0], seg1[1], seg2[0]);
            const float point2_statement_from_segment1 = func::CrossProduct(seg1[0], seg1[1], seg2[1]);

            if (!func::HaveSameSign(point1_statment_from_segment1, point2_statement_from_segment1)) {
                return true; // collision detected
            }

            const float point1_statement_from_segment2 = func::CrossProduct(seg2[0], seg2[1], seg1[0]);
            const float point2_statement_from_segment2 = func::CrossProduct(seg2[0], seg2[1], seg1[1]);

            if (!func::HaveSameSign(point1_statement_from_segment2, point2_statement_from_segment2)) {
                return true; // collision detected
            }
        }
    }
    return false; // not collide
}

std::string LDDrift::CollisionDetection::GetSystemName() {
    return SystemName;
}
