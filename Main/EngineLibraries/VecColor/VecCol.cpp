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

#include "VecCol.h"

#include <ranges>

LDDrift::VecCol::VecCol() = default;

LDDrift::VecCol::VecCol(const std::float32_t red, const std::float32_t green, const std::float32_t blue, const std::float32_t alpha) {
    SetColor(red, green, blue, alpha);
}

void LDDrift::VecCol::Red() {
    R = 1.0f;
    B = 0.0f;
    G = 0.0f;
    A = 1.0f;
}

void LDDrift::VecCol::Green() {
    G = 1.0f;
    B = 0.0f;
    R = 0.0f;
    A = 1.0f;
}

void LDDrift::VecCol::Blue() {
    B = 1.0f;
    G = 0.0f;
    R = 0.0f;
    A = 0.0f;
}

void LDDrift::VecCol::White() {
    R = 1.0f;
    G = 1.0f;
    B = 1.0f;
    A = 1.0f;
}

void LDDrift::VecCol::Black() {
    R = 0.0f;
    G = 0.0f;
    B = 0.0f;
    A = 1.0f;
}

void LDDrift::VecCol::Yellow() {
    R = 1.0f;
    G = 1.0f;
    B = 0.0f;
    A = 1.0f;
}

void LDDrift::VecCol::Orange() {
    R = 1.0f;
    G = 0.5f;
    B = 0.0f;
    A = 1.0f;
}

void LDDrift::VecCol::Purple() {
    R = 0.5f;
    B = 0.0f;
    G = 0.5f;
    A = 1.0f;
}

void LDDrift::VecCol::SetColor(const std::float32_t& red, const std::float32_t& green, const std::float32_t& blue, const std::float32_t& alpha) {
    R = std::clamp(static_cast<float>(red), 0.0f, 1.0f);
    G = std::clamp(static_cast<float>(green), 0.0f, 1.0f);
    B = std::clamp(static_cast<float>(blue), 0.0f, 1.0f);
    A = std::clamp(static_cast<float>(alpha), 0.0f, 1.0f);
}

LDDrift::VecCol LDDrift::VecCol::operator-(const std::float32_t& color) const {
    return VecCol{
        std::clamp(static_cast<float>(R - color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(G - color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(B - color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(A - color), 0.0f, 1.0f)
    };
}

LDDrift::VecCol LDDrift::VecCol::operator+(const std::float32_t& color) const {
    return VecCol{
        std::clamp(static_cast<float>(R + color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(G + color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(B + color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(A + color), 0.0f, 1.0f)
    };
}

LDDrift::VecCol LDDrift::VecCol::operator*(const std::float32_t& color) const {
    return VecCol{
        std::clamp(static_cast<float>(R * color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(G * color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(B * color), 0.0f, 1.0f),
        std::clamp(static_cast<float>(A * color), 0.0f, 1.0f)
    };
}

LDDrift::VecCol LDDrift::VecCol::operator/(const std::float32_t& color) const {
    return VecCol{R / color, G / color, B / color, A / color};
}

LDDrift::VecCol& LDDrift::VecCol::operator-=(const std::float32_t& color) {
    this->R = std::clamp(static_cast<float>(R - color), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G - color), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B - color), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A - color), 0.0f, 1.0f);
    return *this;
}

LDDrift::VecCol& LDDrift::VecCol::operator+=(const std::float32_t& color) {
    this->R = std::clamp(static_cast<float>(R + color), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G + color), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B + color), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A + color), 0.0f, 1.0f);
    return *this;
}

LDDrift::VecCol& LDDrift::VecCol::operator*=(const std::float32_t& color) {
    this->R = std::clamp(static_cast<float>(R * color), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G * color), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B * color), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A * color), 0.0f, 1.0f);
    return *this;
}

LDDrift::VecCol& LDDrift::VecCol::operator/=(const std::float32_t& color) {
    this->R = std::clamp(static_cast<float>(R / color), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G / color), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B / color), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A / color), 0.0f, 1.0f);
    return *this;
}

LDDrift::VecCol LDDrift::VecCol::operator-(const VecCol& vec) const {
    return VecCol{
        std::clamp(static_cast<float>(R - vec.R), 0.0f, 1.0f),
        std::clamp(static_cast<float>(G - vec.G), 0.0f, 1.0f),
        std::clamp(static_cast<float>(B - vec.B), 0.0f, 1.0f),
        std::clamp(static_cast<float>(A - vec.A), 0.0f, 1.0f)
    };
}

LDDrift::VecCol LDDrift::VecCol::operator+(const VecCol& vec) const {
    return VecCol{
        std::clamp(static_cast<float>(R + vec.R), 0.0f, 1.0f),
        std::clamp(static_cast<float>(G + vec.G), 0.0f, 1.0f),
        std::clamp(static_cast<float>(B + vec.B), 0.0f, 1.0f),
        std::clamp(static_cast<float>(A + vec.A), 0.0f, 1.0f)
    };
}

LDDrift::VecCol LDDrift::VecCol::operator*(const VecCol& vec) const {
    return VecCol{
        std::clamp(static_cast<float>(R * vec.R), 0.0f, 1.0f),
        std::clamp(static_cast<float>(G * vec.G), 0.0f, 1.0f),
        std::clamp(static_cast<float>(B * vec.B), 0.0f, 1.0f),
        std::clamp(static_cast<float>(A * vec.A), 0.0f, 1.0f)
    };
}

LDDrift::VecCol LDDrift::VecCol::operator/(const VecCol& vec) const {
    return VecCol{
        std::clamp(static_cast<float>(R / vec.R), 0.0f, 1.0f),
        std::clamp(static_cast<float>(G / vec.G), 0.0f, 1.0f),
        std::clamp(static_cast<float>(B / vec.B), 0.0f, 1.0f),
        std::clamp(static_cast<float>(A / vec.A), 0.0f, 1.0f)
    };
}

LDDrift::VecCol& LDDrift::VecCol::operator-=(const VecCol& vec) {
    this->R = std::clamp(static_cast<float>(R + vec.R), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G + vec.G), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B + vec.B), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A + vec.A), 0.0f, 1.0f);
    return *this;
}

LDDrift::VecCol& LDDrift::VecCol::operator+=(const VecCol& vec) {
    this->R = std::clamp(static_cast<float>(R + vec.R), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G + vec.G), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B + vec.B), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A + vec.B), 0.0f, 1.0f);
    return *this;
}

LDDrift::VecCol& LDDrift::VecCol::operator*=(const VecCol& vec) {
    this->R = std::clamp(static_cast<float>(R + vec.R), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G + vec.G), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B + vec.B), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A + vec.A), 0.0f, 1.0f);
    return *this;
}

LDDrift::VecCol& LDDrift::VecCol::operator/=(const VecCol& vec) {
    this->R = std::clamp(static_cast<float>(R + vec.R), 0.0f, 1.0f);
    this->G = std::clamp(static_cast<float>(G + vec.G), 0.0f, 1.0f);
    this->B = std::clamp(static_cast<float>(B + vec.B), 0.0f, 1.0f);
    this->A = std::clamp(static_cast<float>(A + vec.A), 0.0f, 1.0f);
    return *this;
}

bool LDDrift::VecCol::operator==(const VecCol& vec) const {
    return R == vec.R && G == vec.G && B == vec.B && A == vec.A;
}

bool LDDrift::VecCol::operator!=(const VecCol& vec) const {
    return !(*this == vec);
}

LDDrift::VecCol::~VecCol() = default;
