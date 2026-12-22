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

#ifndef LUCID_DRIFT_WORLD_FILTERING_H
#define LUCID_DRIFT_WORLD_FILTERING_H
#include <vector>
#include <cstdint>
#include <unordered_set>
#include <Components/ColliderComponent/CMP_Collider.h>
#include <map>


namespace LDDrift
{
    class WorldFiltering final
    {
    private:
        struct Base
        {
            float MinXPosition, MinYPosition;
            float MaxXPosition, MaxYPosition;
        };

        struct BaseComparator
        {
            bool operator()(const Base& A, const Base& B) const noexcept {
                if (A.MinXPosition != B.MinXPosition)
                    return A.MinXPosition < B.MinXPosition;

                if (A.MinYPosition != B.MinYPosition)
                    return A.MinYPosition < B.MinYPosition;

                if (A.MaxXPosition != B.MaxXPosition)
                    return A.MaxXPosition < B.MaxXPosition;

                return A.MaxYPosition < B.MaxYPosition;
            }
        };

        std::pmr::map<Base, std::pmr::vector<std::uint64_t>, BaseComparator> WorldEntities;
        std::pmr::unordered_set<std::uint64_t> WorldEntities_EntityIDs;

        using DeferenceType = std::pmr::vector<std::uint64_t>::difference_type;

    public:
        WorldFiltering();
        ~WorldFiltering();
        void FreeWorldEntities();
        void AddEntity(const CMP_Collider* const TargetColliderComponent);
        void RemoveEntity(const std::uint64_t id);
        std::pmr::vector<std::uint64_t> QueryEntity(const std::uint64_t id);
        void RebaseData();
    };
} // LDDrift

#endif //LUCID_DRIFT_WORLD_FILTERING_H
