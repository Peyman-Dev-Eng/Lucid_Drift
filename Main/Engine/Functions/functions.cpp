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

#include "functions.h"

#include <glm/fwd.hpp>
#include <glm/ext/quaternion_geometric.hpp>

#include "Except.h"

std::string LDDrift::func::GetHostName() {
    std::string homeSystemName;
#ifdef _WIN32
    homeSystemName = std::getenv("USERPROFILE");
#elifdef __linux__
    homeSystemName = std::getenv("HOME");
#else
    homeSystemName = "";
#endif
    return homeSystemName;
}

std::filesystem::path LDDrift::func::GetExecutablePath() {
    return std::filesystem::read_symlink("/proc/self/exe");
}

std::filesystem::path LDDrift::func::GetDefaultDiskPath() {
    std::filesystem::path defaultPath;
#ifdef _WIN32
    PWSTR path = nullptr;

    const HRESULT result = SHGetKnownFolderPath(
        FOLDERID_Desktop,
        0,
        nullptr,
        &path
    );

    if (FAILED(result)) {
        throw std::runtime_error("Failed to get Desktop path.");
    }

    std::filesystem::path desktopPath(path);

    CoTaskMemFree(path);

    return desktopPath;
#elifdef __linux__
    defaultPath = std::getenv("HOME");
#else
    defaultPath = "";
#endif
    return defaultPath;
}

void LDDrift::func::InitDeltaTime() {
    lastTime = glfwGetTime();
}

void LDDrift::func::TickDeltaTime() {
    currentTime = glfwGetTime();
    deltaTime = static_cast<float>(currentTime - lastTime);
    lastTime = currentTime;
}

float LDDrift::func::GetDeltaTime() {
    return deltaTime;
}

float LDDrift::func::CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b, const LDDrift::VecPos2D& c) {
    return (b.X - a.X) * (c.Y - a.Y) - (b.Y - a.Y) * (c.X - a.X);
}

float LDDrift::func::CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b) {
    return (a.X * b.Y) - (a.Y * b.X);
}

LDDrift::CMP_Geometry LDDrift::func::CreateLineGeometry(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2,
                                                        const float thickness) {
    CMP_Geometry result;
    result.SetPointCount(6);
    const float HalfThickness = thickness / 2.0f;
    LDDrift::VecPos2D normal = LDDrift::VecPos2D::NormalLine(v1, v2);
    normal *= HalfThickness;
    // triangle one
    result.SetPoint(0, v1 - normal);
    result.SetPoint(1, v1 + normal);
    result.SetPoint(2, v2 - normal);
    // triangle two
    result.SetPoint(3, v1 + normal);
    result.SetPoint(4, v2 + normal);
    result.SetPoint(5, v2 - normal);
    return result;
}

float LDDrift::PointMath::GetLineSlope(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2) {
    return (v2.Y - v1.Y) / (v2.X - v1.X);
}

float LDDrift::PointMath::GetVerticalIntercept(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2) {
    return ((v2.X * v1.Y) - (v1.X * v2.Y)) / (v2.X - v1.X);
}

LDDrift::VecPos2D LDDrift::PointMath::GetIntersectPointWithLines(const EquationOfaLine& line1,
                                                                 const EquationOfaLine& line2) {
    const std::float32_t deltaA = line1.a - line2.a;
    const std::float32_t deltaB = line2.b - line1.b;

    if (std::abs(deltaA) <= std::numeric_limits<float>::epsilon()) {
        if (std::abs(deltaB) <= std::numeric_limits<float>::epsilon()) {
            throw LDDrift::Except(
                "Engine",
                "The two input lines are coincident and have infinitely many points of intersection."
            );
        }

        throw LDDrift::Except(
            "Engine",
            "The two input lines are parallel and do not intersect."
        );
    }

    LDDrift::VecPos2D intersection;

    intersection.X = (line2.b - line1.b) / (line1.a - line2.a);
    intersection.Y = line1.a * intersection.X + line1.b;

    return intersection;
}

LDDrift::VecPos2D LDDrift::func::GetMaxPoint(const std::pmr::vector<LDDrift::VecPos2D>& Data) {
    LDDrift::VecPos2D ResultPoint = Data[0];
    float max = std::sqrt(Data[0].X * Data[0].X + Data[0].Y * Data[0].Y);
    for (std::size_t point = 0; point < Data.size(); ++point) {
        const float value = std::sqrt(Data[0].X * Data[0].X + Data[0].Y * Data[0].Y);
        if (value > max) {
            max = value;
            ResultPoint = Data[point];
        }
    }
    return ResultPoint;
}

bool LDDrift::func::isEqualString(const std::string& str0, const std::string& str1) {
    for (const char& ch : str0) {
        if (str1.find(ch) == std::string::npos) {
            return false;
        }
    }
    return true;
}

float LDDrift::func::DotProduct(const LDDrift::VecPos2D& firstVector, const LDDrift::VecPos2D& secondVector) {
    return firstVector.X * secondVector.X + firstVector.Y * secondVector.Y;
}

LDDrift::PointMath::EquationOfaLine LDDrift::PointMath::GetLineData(const LDDrift::VecPos2D& v1,
                                                                    const LDDrift::VecPos2D& v2) {
    LDDrift::PointMath::EquationOfaLine result;
    result.a = GetLineSlope(v1, v2);
    result.b = GetVerticalIntercept(v1, v2);
    return result;
}

bool LDDrift::func::HasConvexGeometry(const std::pmr::vector<LDDrift::VecPos2D>& geometry) {
    bool convex = true;

    bool hasPositive = false;
    bool hasNegative = false;

    const std::size_t geomSize = geometry.size();
    for (std::size_t pointNumber = 0; pointNumber < geomSize; ++pointNumber) {
        const std::size_t prevPointIndex = pointNumber;
        const std::size_t curPointIndex = (pointNumber + 1) % geomSize;
        const std::size_t nextPointIndex = (pointNumber + 2) % geomSize;

        const float crossProductThreePointResult = CrossProduct(geometry[prevPointIndex], geometry[curPointIndex],
                                                                geometry[nextPointIndex]);

        if (crossProductThreePointResult > 0) {
            hasPositive = true;
        } else if (crossProductThreePointResult < 0) {
            hasNegative = true;
        }

        if (hasNegative && hasPositive) {
            convex = false;
            break;
        }
    }

    return convex;
}

template <typename T> requires std::is_arithmetic_v<T>
bool LDDrift::func::HaveSameSign(const T& _x, const T& _y) {
    if (_x > 0 && _y > 0) {
        return false;
    } else if (_x < 0 && _y < 0) {
        return false;
    }
    return true;
}
