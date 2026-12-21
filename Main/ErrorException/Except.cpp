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

#include "Except.h"

LDDrift::Except::Except() = default;

LDDrift::Except::~Except() = default;

LDDrift::Except::Except(const Except& other) {
    this->program = other.program;
    this->message = other.message;
    this->ErrorFromLocation = other.ErrorFromLocation;
}

LDDrift::Except::Except(Except&& other) noexcept {
    *this = std::move(other);
}

LDDrift::Except::Except(const std::string& _program, const std::string& _message) {
    program = _program;
    message = _message;
    ErrorFromLocation = NULL_STRING;
}

LDDrift::Except::Except(const std::string& _program, const std::string& _throwErrorFromLocation,
                        const std::string& _message) {
    program = _program;
    message = _message;
    ErrorFromLocation = _throwErrorFromLocation;
}

LDDrift::Except& LDDrift::Except::operator=(Except&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    program = std::move(other.program);
    message = std::move(other.message);
    ErrorFromLocation = std::move(other.ErrorFromLocation);
    return *this;
}

LDDrift::Except& LDDrift::Except::operator=(const Except& other) = default;
