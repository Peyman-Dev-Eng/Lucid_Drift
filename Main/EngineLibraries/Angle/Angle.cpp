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

#include "Angle.h"

LDDrift::Angle::Angle() = default;

LDDrift::Angle::Angle(const std::float32_t ANGLE) {
    angle = static_cast<std::float32_t>(static_cast<int>(ANGLE) % 360);
}

std::float32_t LDDrift::Angle::GetAngleRadians() const {
    return static_cast<std::float32_t>(angle * std::numbers::pi_v<std::float32_t> / 180.0f);
}

std::float32_t LDDrift::Angle::GetAngleRadians(const std::float32_t ANGLE) {
    return static_cast<std::float32_t>(static_cast<float>(static_cast<int>(ANGLE) % 360) * std::numbers::pi_v<float> / 180.0);
}

LDDrift::Angle& LDDrift::Angle::operator=(const std::float32_t ANGLE) {
    this->angle = static_cast<float>(static_cast<int>(ANGLE) % 360);
    return *this;
}

LDDrift::Angle& LDDrift::Angle::operator=(const Angle& angle_) = default;

std::float32_t LDDrift::Angle::GetAngle() const {
    return angle;
}

LDDrift::Angle::~Angle() = default;
