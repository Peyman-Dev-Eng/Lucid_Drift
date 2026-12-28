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

#ifndef LUCID_DRIFT_VECTOR_COL_H
#define LUCID_DRIFT_VECTOR_COL_H
#include <algorithm>
#include <stdfloat>


namespace LDDrift
{
    /**
     * VecCol class represents a color in RGBA format.
     *
     * @class VecCol
     * @brief A simple color class for handling RGBA colors.
     *
     * This class provides basic operations for working with RGBA colors. It allows
     * setting and retrieving the red, green, blue, and alpha components of a color.
     * Additionally, it provides predefined methods for setting common colors such as red,
     * green, blue, yellow, orange, purple, white, and black.
     *
     * @note The alpha component determines the transparency of the color. A value of 1.0 is fully opaque,
     * while a value of 0.0 is fully transparent.
     *
     * @see VecPos2D, Angle, Shape
     */
    class VecCol final
    {
    public:
        std::float32_t R{};
        std::float32_t G{};
        std::float32_t B{};
        std::float32_t A{};
        VecCol();
        VecCol(std::float32_t red, std::float32_t green, std::float32_t blue, std::float32_t alpha);
        void Red();
        void Green();
        void Blue();
        void Yellow();
        void Orange();
        void Purple();
        void White();
        void Black();
        void SetColor(const std::float32_t& red, const std::float32_t& green, const std::float32_t& blue, const std::float32_t& alpha);
        VecCol& operator+=(const VecCol& vec);
        VecCol& operator-=(const VecCol& vec);
        VecCol& operator*=(const VecCol& vec);
        VecCol& operator/=(const VecCol& vec);
        VecCol operator-(const VecCol& vec) const;
        VecCol operator+(const VecCol& vec) const;
        VecCol operator*(const VecCol& vec) const;
        VecCol operator/(const VecCol& vec) const;
        VecCol& operator-=(const std::float32_t& color);
        VecCol& operator+=(const std::float32_t& color);
        VecCol& operator*=(const std::float32_t& color);
        VecCol& operator/=(const std::float32_t& color);
        VecCol operator-(const std::float32_t& color) const;
        VecCol operator*(const std::float32_t& color) const;
        VecCol operator/(const std::float32_t& color) const;
        VecCol operator+(const std::float32_t& color) const;
        bool operator==(const VecCol& vec) const;
        bool operator!=(const VecCol& vec) const;
        ~VecCol();
    };
}


#endif
