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

#include "CMP_SRender.h"

LDDrift::CMP_SRender::CMP_SRender() = default;

LDDrift::CMP_SRender::~CMP_SRender() = default;

void LDDrift::CMP_SRender::SetColorMultiplierOnRenderColorActor(const std::float32_t ColorMultiplierOnRenderColorActor_) {
    ColorMultiplierOnRenderColorActor = ColorMultiplierOnRenderColorActor_;
}

void LDDrift::CMP_SRender::SetPoints(const std::pmr::vector<LDDrift::VecPos2D>& points) {
    vertices.clear();
    vertices.resize(points.size() * 7);
    std::ranges::fill(vertices.begin(), vertices.end(), 0.0f);
    for (std::size_t PointPosition = 0; PointPosition < points.size(); ++PointPosition) {
        vertices[PointPosition * 7 + 0] = points[PointPosition].X;
        vertices[PointPosition * 7 + 1] = points[PointPosition].Y;
        vertices[PointPosition * 7 + 2] = 0.0f;
    }
}

void LDDrift::CMP_SRender::SetColors(const LDDrift::VecCol& color) {
    const std::size_t size = vertices.size() / 7;
    for (std::size_t PointColor = 0; PointColor < size; ++PointColor) {
        vertices[PointColor * 7 + 3] = color.R * ColorMultiplierOnRenderColorActor;
        vertices[PointColor * 7 + 4] = color.G * ColorMultiplierOnRenderColorActor;
        vertices[PointColor * 7 + 5] = color.B * ColorMultiplierOnRenderColorActor;
        vertices[PointColor * 7 + 6] = color.A * ColorMultiplierOnRenderColorActor;
    }
}

LDDrift::RenderData LDDrift::CMP_SRender::GetRenderData() const noexcept {
    return RenderData{.Id = ID_ACTOR, .VERTICES = vertices};
}

void LDDrift::CMP_SRender::SetID(const std::uint64_t& ActorID) {
    ID_ACTOR = ActorID;
}

void LDDrift::CMP_SRender::ActivateRender() {
    Active = true;
}

void LDDrift::CMP_SRender::DeactivateRender() {
    Active = false;
}

bool LDDrift::CMP_SRender::GetActive() const noexcept {
    return Active;
}

void LDDrift::CMP_SRender::ActivateViewProjection() {
    use_U_VIEW_PROJECTION = 1;
}

void LDDrift::CMP_SRender::DeactivateViewProjection() {
    use_U_VIEW_PROJECTION = 0;
}

int LDDrift::CMP_SRender::isViewProjectionActive() const noexcept {
    return use_U_VIEW_PROJECTION;
}
