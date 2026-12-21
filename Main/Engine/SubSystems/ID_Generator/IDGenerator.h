// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#ifndef LUCID_DRIFT_ID_GENERATOR_H
#define LUCID_DRIFT_ID_GENERATOR_H
#include <queue>
#include <unordered_set>
#include <cstdint>

namespace LDDrift
{
    struct ID
    {
        std::uint64_t id;
        std::uint32_t Generation;
    };

    class IDGenerator
    {
    private:
        [[nodiscard]] std::uint64_t GetMaxID() const;

    private:
        std::pmr::vector<ID> ActivatedIDs;
        std::queue<ID> DeactivatedIDs;

    public:
        IDGenerator();
        std::uint64_t GenerateID();
        static std::uint64_t GenerateID(const std::string& String);
        void DeactivateID(std::uint64_t id);
        ~IDGenerator();
    };
} // LDDrift

#endif
