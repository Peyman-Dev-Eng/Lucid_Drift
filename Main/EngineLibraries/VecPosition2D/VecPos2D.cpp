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

#include "VecPos2D.h"

LDDrift::VecPos2D::VecPos2D() = default;

LDDrift::VecPos2D::VecPos2D(const std::float32_t x, const std::float32_t y) {
    X = x;
    Y = y;
}

LDDrift::VecPos2D::VecPos2D(const std::initializer_list<float> list) {
    GLB_assert(list.size() == 2)
    int counter = 0;
    for (const auto& elem : list) {
        if (counter == 0) {
            X = elem;
        } else {
            Y = elem;
        }
        ++counter;
    }
}

LDDrift::VecPos2D LDDrift::VecPos2D::Normalize(const VecPos2D& vec) {
    VecPos2D NormalizedPoint = vec;
    const float length = std::sqrt(NormalizedPoint.X * NormalizedPoint.X + NormalizedPoint.Y * NormalizedPoint.Y);
    if (length == 0.0f) {
        return VecPos2D{0.0f, 0.0f};
    }
    NormalizedPoint.X /= length;
    NormalizedPoint.Y /= length;
    return NormalizedPoint;
}

LDDrift::VecPos2D LDDrift::VecPos2D::NormalLine(const LDDrift::VecPos2D& FirstVec, const LDDrift::VecPos2D& SecondVec,
                                                const char& dir) {
    const VecPos2D edge = LDDrift::VecPos2D::Normalize(FirstVec - SecondVec);
    if (dir == 'u' || dir == 'U') {
        return VecPos2D{-edge.Y, edge.X};
    } else if (dir == 'd' || dir == 'D') {
        return VecPos2D{edge.Y, -edge.X};
    }
    constexpr bool directionInputValueIsNotCorrect = false;
    CTM_assert(directionInputValueIsNotCorrect, "direction input for normalize line is invalid")
}

float LDDrift::VecPos2D::AngleBetween(
    const VecPos2D& origin,
    const VecPos2D& a,
    const VecPos2D& b) {
    const float ax = a.X - origin.X;
    const float ay = a.Y - origin.Y;

    const float bx = b.X - origin.X;
    const float by = b.Y - origin.Y;

    const float dot = ax * bx + ay * by;

    const float lenA = std::sqrt(ax * ax + ay * ay);
    const float lenB = std::sqrt(bx * bx + by * by);

    if (lenA == 0.0f || lenB == 0.0f)
        return 0.0f;

    const float cosine = std::clamp(
        static_cast<float>(dot / (lenA * lenB)),
        -1.0f,
        1.0f
    );

    return std::acos(cosine) * 180.0f / std::acos(-1.0f);
}

LDDrift::VecPos2D LDDrift::VecPos2D::NormalLine(const VecPos2D& FirstVec, const VecPos2D& SecondVec) {
    const VecPos2D edge = LDDrift::VecPos2D::Normalize(FirstVec - SecondVec);
    return VecPos2D{-edge.Y, edge.X};
}


LDDrift::VecPos2D LDDrift::VecPos2D::operator-(const LDDrift::VecPos2D& vec2) const {
    return VecPos2D{this->X - vec2.X, this->Y - vec2.Y};
}

LDDrift::VecPos2D LDDrift::VecPos2D::operator+(const VecPos2D& vec2) const {
    return VecPos2D{this->X + vec2.X, this->Y + vec2.Y};
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator-=(const VecPos2D& vec2) {
    this->X -= vec2.X;
    this->Y -= vec2.Y;
    return *this;
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator+=(const VecPos2D& vec2) {
    this->X += vec2.X;
    this->Y += vec2.Y;
    return *this;
}

LDDrift::VecPos2D LDDrift::VecPos2D::operator*(const VecPos2D& vec2) const {
    return VecPos2D{this->X * vec2.X, this->Y * vec2.Y};
}

LDDrift::VecPos2D LDDrift::VecPos2D::operator/(const VecPos2D& vec2) const {
    return VecPos2D{this->X / vec2.X, this->Y / vec2.Y};
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator*=(const VecPos2D& vec2) {
    this->X *= vec2.X;
    this->Y *= vec2.Y;
    return *this;
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator/=(const VecPos2D& vec2) {
    this->X /= vec2.X;
    this->Y /= vec2.Y;
    return *this;
}

LDDrift::VecPos2D LDDrift::VecPos2D::operator-(const std::float32_t& value) const {
    return VecPos2D{this->X - value, this->Y - value};
}

LDDrift::VecPos2D LDDrift::VecPos2D::operator+(const std::float32_t& value) const {
    return VecPos2D{this->X + value, this->Y + value};
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator-=(const std::float32_t& value) {
    this->X -= value;
    this->Y -= value;
    return *this;
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator+=(const std::float32_t& value) {
    this->X += value;
    this->Y += value;
    return *this;
}

LDDrift::VecPos2D LDDrift::VecPos2D::operator*(const std::float32_t& value) const {
    return VecPos2D{this->X * value, this->Y * value};
}

LDDrift::VecPos2D LDDrift::VecPos2D::operator/(const std::float32_t& value) const {
    return VecPos2D{this->X / value, this->Y / value};
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator*=(const std::float32_t& value) {
    this->X *= value;
    this->Y *= value;
    return *this;
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator/=(const std::float32_t& value) {
    this->X /= value;
    this->Y /= value;
    return *this;
}

bool LDDrift::VecPos2D::operator==(const VecPos2D& vec) const {
    return this->X == vec.X && this->Y == vec.Y;
}

bool LDDrift::VecPos2D::operator!=(const VecPos2D&) const {
    return this->X != this->X || this->Y != this->Y;
}

LDDrift::VecPos2D& LDDrift::VecPos2D::operator=(const VecPos2D& vec) = default;

LDDrift::VecPos2D& LDDrift::VecPos2D::operator=(const std::float32_t& value) {
    X = value;
    Y = value;
    return *this;
}

float LDDrift::VecPos2D::Length() const noexcept {
    return std::sqrt(X * X + Y * Y);
}

LDDrift::VecPos2D::~VecPos2D() = default;
