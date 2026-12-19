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

#include "WorldFiltering.h"
#include <cmath>
#include <cfenv>
#include <limits>
#include <memory_resource>

LDDrift::WorldFiltering::WorldFiltering() = default;

LDDrift::WorldFiltering::~WorldFiltering() = default;

void LDDrift::WorldFiltering::FreeWorldEntities() {
    WorldEntities.clear();
    WorldEntities_EntityIDs.clear();
}

void LDDrift::WorldFiltering::RebaseData() {
    FreeWorldEntities();
    const auto scene = CORE_PTR->sceneManager.GetCurrentScene();
    const auto colliderComponents = scene->ColliderComponents();
    for (const auto& collider : colliderComponents) {
        const std::pmr::vector<LDDrift::VecPos2D>& points = collider->GetBounds();

        constexpr float CellSize = 100.0f;
        const float minX = std::min({points[0].X, points[1].X, points[2].X, points[3].X});
        const float minY = std::min({points[0].Y, points[1].Y, points[2].Y, points[3].Y});
        const float maxX = std::max({points[0].X, points[1].X, points[2].X, points[3].X});
        const float maxY = std::max({points[0].Y, points[1].Y, points[2].Y, points[3].Y});

        const int startX = static_cast<int>(std::floor(minX / CellSize));
        const int startY = static_cast<int>(std::floor(minY / CellSize));

        const int endX = static_cast<int>(std::floor(maxX / CellSize));
        const int endY = static_cast<int>(std::floor(maxY / CellSize));

        for (int x = startX; x <= endX; ++x) {
            for (int y = startY; y <= endY; ++y) {
                const float cellX = static_cast<float>(x) * CellSize;
                const float cellY = static_cast<float>(y) * CellSize;

                const Base cell{
                    .MinXPosition = cellX, .MinYPosition = cellY,
                    .MaxXPosition = cellX + CellSize, .MaxYPosition = cellY + CellSize
                };

                WorldEntities[cell].push_back(collider->GetID());
            }
        }
        WorldEntities_EntityIDs.insert(collider->GetID());
    }
}

void LDDrift::WorldFiltering::AddEntity(const CMP_Collider* const TargetColliderComponent) {
    if (WorldEntities_EntityIDs.contains(TargetColliderComponent->GetID())) return;
    const std::pmr::vector<LDDrift::VecPos2D>& points = TargetColliderComponent->GetBounds();

    constexpr float CellSize = 100.0f;
    const float minX = std::min({points[0].X, points[1].X, points[2].X, points[3].X});
    const float minY = std::min({points[0].Y, points[1].Y, points[2].Y, points[3].Y});
    const float maxX = std::max({points[0].X, points[1].X, points[2].X, points[3].X});
    const float maxY = std::max({points[0].Y, points[1].Y, points[2].Y, points[3].Y});

    const int startX = static_cast<int>(std::floor(minX / CellSize));
    const int startY = static_cast<int>(std::floor(minY / CellSize));

    const int endX = static_cast<int>(std::floor(maxX / CellSize));
    const int endY = static_cast<int>(std::floor(maxY / CellSize));

    for (int x = startX; x <= endX; ++x) {
        for (int y = startY; y <= endY; ++y) {
            const float cellX = static_cast<float>(x) * CellSize;
            const float cellY = static_cast<float>(y) * CellSize;

            const Base cell{
                .MinXPosition = cellX, .MinYPosition = cellY,
                .MaxXPosition = cellX + CellSize, .MaxYPosition = cellY + CellSize
            };

            WorldEntities[cell].push_back(TargetColliderComponent->GetID());
        }
    }
    WorldEntities_EntityIDs.insert(TargetColliderComponent->GetID());
}

void LDDrift::WorldFiltering::RemoveEntity(const std::uint64_t id) {
    if (!WorldEntities_EntityIDs.contains(id)) return;
    for (auto& vector : WorldEntities | std::views::values) {
        for (std::size_t entity = 0; entity < vector.size(); ++entity) {
            if (vector[entity] == id) {
                vector.erase(vector.begin() + static_cast<DeferenceType>(entity));
            }
        }
    }
    WorldEntities_EntityIDs.erase(id);
}

std::pmr::vector<std::uint64_t> LDDrift::WorldFiltering::QueryEntity(const std::uint64_t id) {
    if (!WorldEntities_EntityIDs.contains(id)) return {};
    const auto scene = CORE_PTR->sceneManager.GetCurrentScene();
    const auto info = scene->GetActor(id);
    if (!info.colliderConfig.has_value()) return {};
    const CMP_Collider* colliderComponent = info.colliderConfig.value();
    const std::pmr::vector<LDDrift::VecPos2D>& points = colliderComponent->GetBounds();

    constexpr float CellSize = 100.0f;
    const float minX = std::min({points[0].X, points[1].X, points[2].X, points[3].X});
    const float minY = std::min({points[0].Y, points[1].Y, points[2].Y, points[3].Y});
    const float maxX = std::max({points[0].X, points[1].X, points[2].X, points[3].X});
    const float maxY = std::max({points[0].Y, points[1].Y, points[2].Y, points[3].Y});

    const int startX = static_cast<int>(std::floor(minX / CellSize));
    const int startY = static_cast<int>(std::floor(minY / CellSize));

    const int endX = static_cast<int>(std::floor(maxX / CellSize));
    const int endY = static_cast<int>(std::floor(maxY / CellSize));

    std::pmr::vector<Base> TargetHomes;

    for (int x = startX; x <= endX; ++x) {
        for (int y = startY; y <= endY; ++y) {
            const float cellX = static_cast<float>(x) * CellSize;
            const float cellY = static_cast<float>(y) * CellSize;

            const Base cell{
                .MinXPosition = cellX, .MinYPosition = cellY,
                .MaxXPosition = cellX + CellSize, .MaxYPosition = cellY + CellSize
            };

            TargetHomes.push_back(cell);
        }
    }
    std::pmr::vector<std::uint64_t> Query;
    for (const auto& home : TargetHomes) {
        if (!WorldEntities.contains(home)) continue;
        Query.insert(Query.end(), WorldEntities[home].begin(), WorldEntities[home].end());
    }
    return Query;
}
