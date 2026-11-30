/*
* Copyright (C) 2026 Peyman
 *
 * This file is part of Lucid Drift.
 *
 * Lucid Drift is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published
 * by the Free Software Foundation, either version 3 of the License,
 * or (at your option) any later version.
 *
 * This software is distributed without any warranty.
 *
 * See the LICENSE file for the full license text.
 * See ADDITIONAL-TERMS.md for additional terms under GPL-3.0 Section 7.
 */

#ifndef LUCID_DRIFT_VECTOR_POSITION_H
#define LUCID_DRIFT_VECTOR_POSITION_H
#include <Assertions.h>
#include <cmath>
#include <initializer_list>
#include <cmath>
#include <algorithm>
#include <stdfloat>

namespace LDDrift
{
    /**
     * VecPos2D class represents a two-dimensional vector with positive x and y coordinates.
     *
     * @class VecPos2D
     * @brief A simple vector class for handling 2D positions with positive values.
     *
     * This class provides basic operations for working with 2D vectors, ensuring that
     * both x and y coordinates remain positive. It is designed for scenarios where
     * only vectors with positive coordinates are valid or meaningful.
     *
     * @note All operations on this class maintain the positive constraint on coordinates.
     * Attempting to set or update a coordinate to a non-positive value will result in
     * the value being clamped to zero.
     *
     * @warning The use of non-positive coordinates is not supported and will lead
     * to unexpected behavior.
     *
     * @see Vec2D, VecNeg2D
     */
    class VecPos2D
    {
    public:
        std::float32_t Y{};
        std::float32_t X{};
        explicit VecPos2D();
        VecPos2D(std::float32_t x, std::float32_t y);
        VecPos2D(std::initializer_list<std::float32_t> list);
        static VecPos2D Normalize(const VecPos2D& vec);
        static VecPos2D NormalLine(const VecPos2D& FirstVec, const VecPos2D& SecondVec, const char& dir);
        static VecPos2D NormalLine(const VecPos2D& FirstVec, const VecPos2D& SecondVec);
        static std::float32_t AngleBetween(const VecPos2D& origin, const VecPos2D& a, const VecPos2D& b);
        VecPos2D operator-(const VecPos2D& vec2) const;
        VecPos2D operator-(const std::float32_t& value) const;
        VecPos2D operator+(const VecPos2D& vec2) const;
        VecPos2D operator+(const std::float32_t& value) const;
        VecPos2D& operator-=(const VecPos2D& vec2);
        VecPos2D& operator-=(const std::float32_t& value);
        VecPos2D& operator+=(const VecPos2D& vec2);
        VecPos2D& operator+=(const std::float32_t& value);
        VecPos2D operator*(const VecPos2D& vec2) const;
        VecPos2D operator*(const std::float32_t& value) const;
        VecPos2D operator/(const VecPos2D& vec2) const;
        VecPos2D operator/(const std::float32_t& value) const;
        VecPos2D& operator*=(const VecPos2D& vec2);
        VecPos2D& operator*=(const std::float32_t& value);
        VecPos2D& operator/=(const VecPos2D& vec2);
        VecPos2D& operator/=(const std::float32_t& value);
        bool operator==(const VecPos2D& vec) const;
        bool operator!=(const VecPos2D&) const;
        VecPos2D& operator= (const VecPos2D& vec);
        VecPos2D& operator= (const std::float32_t& value);

        ~VecPos2D();
    };
} // namespace LDDrift

inline std::ostream& operator<<(std::ostream& stream, const LDDrift::VecPos2D& vec) {
    stream << "X: ";
    stream << vec.X;
    stream << " - Y: ";
    stream << vec.Y;
    return stream;
}

inline LDDrift::VecPos2D operator*(const std::float32_t& value, const LDDrift::VecPos2D& vec) {
    return vec * value;
}
#endif
