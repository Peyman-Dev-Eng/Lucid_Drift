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

#include "CMP_TRender.h"

LDDrift::CMP_TRender::CMP_TRender() = default;

LDDrift::CMP_TRender::~CMP_TRender() = default;

void LDDrift::CMP_TRender::ActivateRender() {
    Activated = true;
}

void LDDrift::CMP_TRender::DeactivateRender() {
    Activated = false;
}

bool LDDrift::CMP_TRender::GetActivateRenderStatus() const {
    return Activated;
}

void LDDrift::CMP_TRender::ActivateViewProjection() {
    UseUViewProjection = 1;
}

void LDDrift::CMP_TRender::DeactivateViewProjection() {
    UseUViewProjection = 0;
}

int LDDrift::CMP_TRender::GetViewProjectionUsageStatus() const {
    return UseUViewProjection;
}

void LDDrift::CMP_TRender::SetData(const std::pmr::vector<LDDrift::TextureVertex>& Data) {
    GLB_assert(Data.size() == 4)
    std::size_t index = 0;
    for (const auto& dt : Data) {
        TextureData[index * 4 + 0] = dt.x;
        TextureData[index * 4 + 1] = dt.y;
        TextureData[index * 4 + 2] = dt.u;
        TextureData[index * 4 + 3] = dt.v;
        ++index;
    }
}

void LDDrift::CMP_TRender::SetColorMultiplier(const LDDrift::VecCol& ColorMultiplier_) {
    ColorMultiplier = ColorMultiplier_;
}

LDDrift::TextureRenderData LDDrift::CMP_TRender::GetRenderData() const {
    return TextureRenderData{.ID = Texture_ID, .OpenGLRenderData = TextureData};
}

void LDDrift::CMP_TRender::SetID(const std::uint64_t& ActorID) {
    Texture_ID = ActorID;
}

const LDDrift::VecCol& LDDrift::CMP_TRender::GetColorMultiplier() const {
    return ColorMultiplier;
}
