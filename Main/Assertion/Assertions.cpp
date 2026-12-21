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

#include "Assertions.h"


void LDDrift::Assertions::PrintLog(const char* condition, const char* file, const int line, const char* function,
                                   const char* message) {
    // print detail
    std::cerr << RED << "Assertion failed: " << condition << "   |   " << "in file: " << file << "   |   "
        << "in line: " << line << "   |   " << "target function: " << function << RESET << std::endl;

    // print message
    message != nullptr ? std::cerr << RED << "Message: " << message << RESET << std::endl : std::cerr << "";
    std::abort();
}
