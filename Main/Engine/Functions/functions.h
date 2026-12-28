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

#ifndef LUCID_DRIFT_FUNCTIONS_H
#define LUCID_DRIFT_FUNCTIONS_H
#include <filesystem>
#include <stdfloat>
#include <string>
#include <vector>
#include "../../EngineLibraries/VecPosition2D/VecPos2D.h"
#include "Components/TextureComponent/CMP_Texture.h"
#ifdef _WIN32
#include <windows.h>
#endif
#include <type_traits>
#include "/home/Development/CLionProjects/Lucid_Drift/glad/include/glad/glad.h"
#include <GLFW/glfw3.h>
#include "../Components/GeometryComponent/CMP_Geometry.h"

inline double lastTime;
inline double currentTime;
inline std::float32_t deltaTime;

namespace LDDrift
{
    namespace func
    {
        std::string GetHostName();
        std::filesystem::path GetExecutablePath();
        std::filesystem::path GetDefaultDiskPath();
        void InitDeltaTime();
        void TickDeltaTime();
        std::float32_t GetDeltaTime();
        std::float32_t DotProduct(const LDDrift::VecPos2D& firstVector, const LDDrift::VecPos2D& secondVector);
        std::float32_t CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b);
        std::float32_t CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b, const LDDrift::VecPos2D& c);
        LDDrift::CMP_Geometry CreateLineGeometry(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2,
                                                 const std::float32_t thickness);
        bool HasConvexGeometry(const std::pmr::vector<LDDrift::VecPos2D>& geometry);
        LDDrift::VecPos2D GetMaxPoint(const std::pmr::vector<LDDrift::VecPos2D>& Data);
        [[nodiscard]] bool isEqualString(const std::string& str0, const std::string& str1);

        template <typename T> requires std::is_arithmetic_v<T>
        bool HaveSameSign(const T& _x, const T& _y) {
            return ((_x > 0 && _y > 0) || (_x < 0 && _y < 0));
        }
    }

    namespace PointMath
    {
        struct EquationOfaLine
        {
            std::float32_t a;
            std::float32_t b;
        };

        // This function calculates the slope of a line given two points that lie on the line as input.
        std::float32_t GetLineSlope(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2);
        // This function is like getting the slope, but with the difference that this function's output is the width of the line from the origin.
        std::float32_t GetVerticalIntercept(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2);
        EquationOfaLine GetLineData(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2);
        LDDrift::VecPos2D GetIntersectPointWithLines(const EquationOfaLine& line1, const EquationOfaLine& line2);
    }
}

#endif
