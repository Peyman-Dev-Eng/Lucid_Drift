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

#ifndef LUCID_DRIFT_COLLISION_DETECTION_H
#define LUCID_DRIFT_COLLISION_DETECTION_H
#include <SubSystems/WorldFiltering/WorldFiltering.h>
#include <vector>
#include <array>

namespace LDDrift
{
    struct collisionResultsWithEntities
    {
        using EntityID = std::uint64_t;
        EntityID targetEntityID;
        std::pmr::vector<EntityID> CollidingEntities;

        [[nodiscard]] bool IsCollide() const {
            return !CollidingEntities.empty();
        }
    };

    struct EntityCollisionData
    {
        // std::uint64_t: This variable type is used to store the ID generated for the desired entity by the ID Generator subsystem.
        std::uint64_t EntityID;
        std::pmr::vector<LDDrift::VecPos2D> triangulatedPoints;
        std::pmr::vector<LDDrift::VecPos2D> mainPoints;
        std::size_t MainPointCount;
        std::size_t TriangulatedPointCount;
    };

    enum class collisionDetectionAlgorithmUse : std::uint8_t { CircleRadius, PointFinding, LineSegment };

    class CollisionDetection final
    {
    private:
        static const char* SystemName;
        using segment = std::array<LDDrift::VecPos2D, 2>;
        using CollisionEntityStatusVector = std::pmr::vector<collisionResultsWithEntities>;
        WorldFiltering worldFiltering;
        CollisionEntityStatusVector CollisionEntityStatus;
        bool ChangeCollisionEntitiesStatus = false;

    public:
        CollisionDetection();
        ~CollisionDetection();

        void AddCollidingActor(const std::uint64_t main_entity_id, const std::uint64_t target_entity_id);

        static collisionDetectionAlgorithmUse GetCollisionDetectionAlgorithmUse(
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2);

        // Calculate the center of the shape by summing the coordinates of the points and then dividing by the number of points
        static LDDrift::VecPos2D CalculateCenterPosition(const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity);

        // Calculate radius using the maximum and minimum value of x
        static float CalculateRadius(const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity);

        // Check for collision using the algorithm to determine if a point exists in another shape.
        static bool HasCollide_PointInSideCollisionDetectionAlgorithm(
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2);

        static bool IsSegmentNearSegment(const segment& seg1, const segment& seg2);

        static bool HasCollide_LineSgementCollisionDetectionAlgorithm(
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2);

        static bool HasCollide_CircleRadiusCollisionDetectionAlgorithm(
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
            const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2);

        static bool HasCollideEntity(const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_1,
                                     const std::pmr::vector<LDDrift::VecPos2D>& TargetEntity_2);

        static bool UseMainCollisionDetection(const std::pmr::vector<LDDrift::VecPos2D>& box1,
                                              const std::pmr::vector<LDDrift::VecPos2D>& box2);

        static std::pmr::vector<EntityCollisionData> GetTargetEntityForCheckCollision(
            const std::pmr::vector<std::string>& actorNames);

        void UseUpdateCollisionData(bool status);

        void UpdateCollisionStatus();

        [[nodiscard]] const CollisionEntityStatusVector& GetCollisionEntityStatus() const;

        static std::string GetSystemName();

        void FreeCollisionEntitiesData();
    };
} // LDDrift

#endif //LUCID_DRIFT_COLLISION_DETECTION_H
