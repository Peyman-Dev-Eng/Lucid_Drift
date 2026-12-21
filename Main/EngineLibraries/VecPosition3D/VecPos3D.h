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

#ifndef LUCID_DRIFT_VECTOR_POSITION_3D_H
#define LUCID_DRIFT_VECTOR_POSITION_3D_H

#include <Assertions.h>
#include <cmath>
#include <initializer_list>
#include <algorithm>
#include <ostream>
#include <stdfloat>

namespace LDDrift
{

    class VecPos3D
    {
    public:
        float Y{};
        float X{};
        float Z{};

        explicit VecPos3D();
        VecPos3D(float x, float y, float z);
        VecPos3D(std::initializer_list<float> list);

        static VecPos3D Normalize(const VecPos3D& vec);

        // Vector operations
        static float Dot(const VecPos3D& a, const VecPos3D& b);
        static VecPos3D Cross(const VecPos3D& a, const VecPos3D& b);

        static float AngleBetween(
            const VecPos3D& origin,
            const VecPos3D& a,
            const VecPos3D& b
        );

        // Arithmetic operators
        VecPos3D operator-(const VecPos3D& vec) const;
        VecPos3D operator-(const float& value) const;

        VecPos3D operator+(const VecPos3D& vec) const;
        VecPos3D operator+(const float& value) const;

        VecPos3D& operator-=(const VecPos3D& vec);
        VecPos3D& operator-=(const float& value);

        VecPos3D& operator+=(const VecPos3D& vec);
        VecPos3D& operator+=(const float& value);

        VecPos3D operator*(const VecPos3D& vec) const;
        VecPos3D operator*(const float& value) const;

        VecPos3D operator/(const VecPos3D& vec) const;
        VecPos3D operator/(const float& value) const;

        VecPos3D& operator*=(const VecPos3D& vec);
        VecPos3D& operator*=(const float& value);

        VecPos3D& operator/=(const VecPos3D& vec);
        VecPos3D& operator/=(const float& value);

        // Comparison operators
        bool operator==(const VecPos3D& vec) const;
        bool operator!=(const VecPos3D& vec) const;

        ~VecPos3D();
    };
}

// Stream operator
inline std::ostream& operator<<(
    std::ostream& stream,
    const LDDrift::VecPos3D& vec)
{
    stream << "X: " << vec.X
           << " - Y: " << vec.Y
           << " - Z: " << vec.Z;

    return stream;
}

// Scalar multiplication
inline LDDrift::VecPos3D operator*(
    const float& value,
    const LDDrift::VecPos3D& vec)
{
    return vec * value;
}

#endif
