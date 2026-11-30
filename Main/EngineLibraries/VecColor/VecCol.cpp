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
