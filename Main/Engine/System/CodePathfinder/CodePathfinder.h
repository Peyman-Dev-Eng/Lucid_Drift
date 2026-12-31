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

#ifndef LUCID_DRIFT_CODE_PATHFINDER_H
#define LUCID_DRIFT_CODE_PATHFINDER_H
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <set>
#include <ranges>
#include <type_traits>
#define NULL_STRING "NULL_VALUE"

namespace LDDrift
{
    /**
     * @class CodePathfinder
     * @brief Provides suggestions based on the input code line.
     *
     * The CodePathfinder class is designed to analyze the input code line and suggest
     * relevant keywords or snippets based on the content. It maintains a history of
     * the last input and suggestions to optimize the suggestion process.
     *
     * @note This class is final and cannot be inherited.
     */
    class CodePathfinder final
    {
    private:
        static const char* SystemName;
        std::string lastLineInput = NULL_STRING;
        std::pmr::vector<std::string> lastSuggestions;

        std::pmr::vector<std::string> LDDrift_keyWords;
        std::pmr::vector<std::string> std_keyWords;

    public:
        CodePathfinder();
        ~CodePathfinder();
        void initializeCodePathfinder();
        std::pmr::vector<std::string> GetSuggestions(const std::string& inputLineText);
        static std::string GetSystemName();
    };
} // LDDrift

#endif
