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

#include "CMP_Geometry.h"

#include "Except.h"
#include "functions.h"
#include "Logger.h"

LDDrift::CMP_Geometry::CMP_Geometry() = default;

LDDrift::CMP_Geometry::CMP_Geometry(const std::pmr::vector<LDDrift::VecPos2D>& InputPoints) : ID(0) {
    geom.Vertices.resize(InputPoints.size());
    std::size_t index = 0;
    for (const auto& point : InputPoints) {
        geom.Vertices[index].x = point.X;
        geom.Vertices[index].y = point.Y;
        geom.Vertices[index].z = 0.0f;
        ++index;
    }
    geom.Color = {0, 0, 0, 1};
}

LDDrift::CMP_Geometry::~CMP_Geometry() = default;

void LDDrift::CMP_Geometry::SetPointCount(const std::size_t& pointCount_) noexcept {
    GLB_assert(pointCount_ >= 3)
    const std::pmr::vector<GeomData::Vertex> copy = geom.Vertices;
    if (copy.empty()) {
        geom.Vertices.resize(pointCount_);
        return;
    }
    geom.Reset();
    geom.Vertices.resize(pointCount_);
    if (const bool pointCountOuOfRangeCopyVectorVariable = pointCount_ > copy.size();
        pointCountOuOfRangeCopyVectorVariable) {
        const std::size_t copySize = copy.size();
        std::size_t VT = 0;
        for (; VT < copySize; ++VT) {
            geom.Vertices[VT] = copy[VT];
        }
        for (std::size_t VT2 = VT; VT2 < pointCount_; ++VT2) {
            geom.Vertices[VT2] = {.x = 0, .y = 0, .z = 0};
        }
    } else {
        for (std::size_t VT = 0; VT < pointCount_; ++VT) {
            geom.Vertices[VT] = copy[VT];
        }
    }
}

void LDDrift::CMP_Geometry::SetPoint(const std::uint32_t& index, const LDDrift::VecPos2D& point) {
    OOR_assert(index, 0, geom.Vertices.size() - 1)
    geom.Vertices[index].x = point.X;
    geom.Vertices[index].y = point.Y;
    geom.Vertices[index].z = 0.0f;
}

std::optional<std::int16_t> LDDrift::CMP_Geometry::FindPoint(const LDDrift::VecPos2D& point) const noexcept {
    std::int16_t index = 0;
    for (const auto& mainPoint : geom.Vertices) {
        if (LDDrift::VecPos2D{mainPoint.x, mainPoint.y} == point) {
            return index;
        }
        ++index;
    }
    return std::nullopt;
}

bool LDDrift::CMP_Geometry::RemovePoint(const LDDrift::VecPos2D& point) {
    if (const auto index = FindPoint(point); index.has_value()) {
        geom.Vertices.erase(geom.Vertices.begin() + index.value());
        LDDrift::Logger::DebugLog("Engine", "Entity Component System",
                                  LDDrift::Log("remove point on index: " + std::to_string(index.value()),
                                               LDDrift::LogType::RemoveMemberDataFromClassSucceeded));
        return true;
    }
    return false;
}

void LDDrift::CMP_Geometry::RemoveAllPoints() {
    geom.Reset();
}

void LDDrift::CMP_Geometry::EnableThickness(const std::float32_t& InputThickness) {
    if (InputThickness <= 0.0f) {
        geom.Thickness = -1.0f; // Default to disabled state
        return;
    }
    geom.Thickness = InputThickness;
}

void LDDrift::CMP_Geometry::DisableThickness() noexcept {
    geom.Thickness = -1;
}

bool LDDrift::CMP_Geometry::IsEnableThickness() const noexcept {
    return geom.Thickness != -1;
}

bool LDDrift::CMP_Geometry::IsConvexGeometry() const {
    if (geom.Vertices.size() < 3) {
        return false;
    }
    bool positive = false;
    bool negative = false;
    using eps = std::numeric_limits<std::float32_t>;
    const auto PointCount = geom.Vertices.size(); // size_t -> type of variable
    for (std::uint32_t currentPoint = 0; currentPoint < PointCount; ++currentPoint) {
        const std::uint32_t previousPoint = currentPoint == 0 ? PointCount - 1 : currentPoint - 1;
        const std::uint32_t nextPoint = (currentPoint + 1) % PointCount;

        const std::float32_t cross = LDDrift::func::CrossProduct(
            LDDrift::VecPos2D{geom.Vertices[previousPoint].x, geom.Vertices[previousPoint].y},
            LDDrift::VecPos2D{geom.Vertices[currentPoint].x, geom.Vertices[currentPoint].y},
            LDDrift::VecPos2D{geom.Vertices[nextPoint].x, geom.Vertices[nextPoint].y});
        if (cross > eps::epsilon()) {
            positive = true;
        }
        if (cross < -eps::epsilon()) {
            negative = true;
        }
        if (positive && negative) {
            return false;
        }
    }
    return negative || positive;
}

bool LDDrift::CMP_Geometry::IsConcaveGeometry() const {
    if (geom.Vertices.size() < 3) {
        return false;
    }
    bool positive = false;
    bool negative = false;
    const auto PointCount = geom.Vertices.size(); // size_t -> type of variable
    using eps = std::numeric_limits<std::float32_t>;
    for (std::uint32_t currentPoint = 0; currentPoint < PointCount; ++currentPoint) {
        const std::uint32_t previousPoint = currentPoint == 0 ? PointCount - 1 : currentPoint - 1;
        const std::uint32_t nextPoint = (currentPoint + 1) % PointCount;

        const std::float32_t cross = LDDrift::func::CrossProduct(
            LDDrift::VecPos2D{geom.Vertices[previousPoint].x, geom.Vertices[previousPoint].y},
            LDDrift::VecPos2D{geom.Vertices[currentPoint].x, geom.Vertices[currentPoint].y},
            LDDrift::VecPos2D{geom.Vertices[nextPoint].x, geom.Vertices[nextPoint].y});
        if (cross > eps::epsilon()) {
            positive = true;
        }
        if (cross < -eps::epsilon()) {
            negative = true;
        }
        if (positive && negative) {
            return true;
        }
    }
    return false;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::CMP_Geometry::GetPoints() const noexcept {
    return MakeVectorOnlyWithPositionData();
}

void LDDrift::CMP_Geometry::SetFillColor(const LDDrift::VecCol& FillColor) {
    geom.Color = FillColor;
}

std::pmr::vector<LDDrift::VecPos2D> LDDrift::CMP_Geometry::MakeVectorOnlyWithPositionData() const noexcept {
    std::pmr::vector<VecPos2D> result;
    for (const auto& vtx : geom.Vertices) {
        result.push_back(LDDrift::VecPos2D{vtx.x, vtx.y});
    }
    return result;
}

std::float32_t LDDrift::CMP_Geometry::GetThickness() const noexcept {
    return geom.Thickness;
}

LDDrift::VecPos2D LDDrift::CMP_Geometry::GetPoint(const std::size_t& index) const noexcept {
    OOR_assert(index, 0, geom.Vertices.size() - 1)
    return LDDrift::VecPos2D{geom.Vertices[index].x, geom.Vertices[index].y};
}

void LDDrift::CMP_Geometry::EnableJoinLineAlgorithm(const JoinLineType& InputJoinLineType) {
    geom.JoinLineAlgorithm = InputJoinLineType;
}

void LDDrift::CMP_Geometry::DisableJoinLineAlgorithm() noexcept {
    geom.JoinLineAlgorithm = std::nullopt;
}

bool LDDrift::CMP_Geometry::IsEnableJoinLineAlgorithm() const noexcept {
    return geom.JoinLineAlgorithm != std::nullopt;
}

LDDrift::JoinLineType LDDrift::CMP_Geometry::GetJoinLineAlgorithm() const {
    if (IsEnableJoinLineAlgorithm() == false) {
        return LDDrift::JoinLineType::Null;
    }
    return geom.JoinLineAlgorithm.value();
}

LDDrift::VecCol LDDrift::CMP_Geometry::GetColors() const noexcept {
    return geom.Color;
}

void LDDrift::CMP_Geometry::SetID(const std::uint64_t id) {
    ID = id;
}

std::uint64_t LDDrift::CMP_Geometry::GetID() const noexcept {
    return ID;
}
