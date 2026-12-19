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

#ifndef LUCID_DRIFT_WORLD_FILTERING_H
#define LUCID_DRIFT_WORLD_FILTERING_H
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <System/Core/Core.h>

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
