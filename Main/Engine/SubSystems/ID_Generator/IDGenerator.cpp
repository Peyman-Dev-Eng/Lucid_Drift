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

#include "IDGenerator.h"
#include <algorithm>

LDDrift::IDGenerator::IDGenerator() = default;

LDDrift::IDGenerator::~IDGenerator() = default;

std::uint64_t LDDrift::IDGenerator::GetMaxID() const {
    std::uint64_t maxID = 0;
    for (const auto& [id, Generation] : ActivatedIDs) {
        maxID = std::max(maxID, id);
    }
    return maxID;
}

std::uint64_t LDDrift::IDGenerator::GenerateID() {
    if (DeactivatedIDs.empty()) {
        const std::uint32_t newID = GetMaxID() + 1;
        ActivatedIDs.push_back({.id = newID, .Generation = 0});
        return newID;
    } else {
        auto [id, Generation] = DeactivatedIDs.front();
        DeactivatedIDs.pop();
        ActivatedIDs.push_back({.id = id, .Generation = Generation + 1});
        return id;
    }
}

void LDDrift::IDGenerator::DeactivateID(const std::uint64_t id) {
    if (const auto it = std::ranges::find(ActivatedIDs, id, &ID::id); it != ActivatedIDs.end()) {
        DeactivatedIDs.push({.id = it->id, .Generation = it->Generation});
        ActivatedIDs.erase(it);
    }
}

std::uint64_t LDDrift::IDGenerator::GenerateID(const std::string& String) {
    std::uint64_t ID_ = 0;
    for (const unsigned char character : String) {
        ID_ ^= static_cast<std::uint64_t>(character);
        ID_ *= 1099511628211ULL; // ULL = unsigned_long_long_int
    }
    return ID_;
}
