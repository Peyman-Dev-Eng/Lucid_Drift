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
        VecPos2D(std::initializer_list<float> list);
        static VecPos2D Normalize(const VecPos2D& vec);
        static VecPos2D NormalLine(const VecPos2D& FirstVec, const VecPos2D& SecondVec, const char& dir);
        static VecPos2D NormalLine(const VecPos2D& FirstVec, const VecPos2D& SecondVec);
        static float AngleBetween(const VecPos2D& origin, const VecPos2D& a, const VecPos2D& b);
        [[nodiscard]] float Length() const noexcept;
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

inline LDDrift::VecPos2D operator*(const float& value, const LDDrift::VecPos2D& vec) {
    return vec * value;
}
#endif
