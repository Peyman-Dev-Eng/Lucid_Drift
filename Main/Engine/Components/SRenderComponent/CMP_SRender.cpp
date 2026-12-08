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

#include "CMP_SRender.h"

LDDrift::CMP_SRender::CMP_SRender() = default;

LDDrift::CMP_SRender::~CMP_SRender() = default;

void LDDrift::CMP_SRender::SetColorMultiplierOnRenderColorActor(const float ColorMultiplierOnRenderColorActor_) {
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
