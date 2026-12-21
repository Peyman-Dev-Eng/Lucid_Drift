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

#ifndef LUCID_DRIFT_AGNLE_H
#define LUCID_DRIFT_AGNLE_H
#include <cmath>
#include <numbers>
#include <stdfloat>

namespace LDDrift
{
    /**
     * @class Angle
     * @brief Represents an angle in degrees and provides methods to convert it to radians.
     *
     * The Angle class is used to store an angle value in degrees. It provides methods to retrieve the angle
     * in radians and to create an Angle object from a degree value.
     *
     * @note This class is primarily used for angle-related calculations, where angles are often needed
     * in radians for trigonometric functions.
     *
     * @see Shape, VecPos2D
     */
    class Angle
    {
    public:
        float angle{};
        Angle();
        Angle(float ANGLE);
        [[nodiscard]] float GetAngleRadians() const;
        static float GetAngleRadians(float ANGLE);
        Angle& operator= (float ANGLE);
        Angle& operator= (const Angle& angle);
        [[nodiscard]] float GetAngle() const;
        ~Angle();
    };
}

#endif
