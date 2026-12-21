// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#include "Angle.h"

LDDrift::Angle::Angle() = default;

LDDrift::Angle::Angle(const float ANGLE) {
    angle = static_cast<float>(static_cast<int>(ANGLE) % 360);
}

float LDDrift::Angle::GetAngleRadians() const {
    return static_cast<float>(angle * std::numbers::pi_v<float> / 180.0f);
}

float LDDrift::Angle::GetAngleRadians(const float ANGLE) {
    return static_cast<float>(static_cast<float>(static_cast<int>(ANGLE) % 360) * std::numbers::pi_v<float> / 180.0);
}

LDDrift::Angle& LDDrift::Angle::operator=(const float ANGLE) {
    this->angle = static_cast<float>(static_cast<int>(ANGLE) % 360);
    return *this;
}

LDDrift::Angle& LDDrift::Angle::operator=(const Angle& angle_) = default;

float LDDrift::Angle::GetAngle() const {
    return angle;
}

LDDrift::Angle::~Angle() = default;
