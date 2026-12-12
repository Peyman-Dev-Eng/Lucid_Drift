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
#include <cmath>
#include <functions.h>

#include "System/Triangulation/Triangulation.h"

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

void LDDrift::CMP_TRender::SetMainData(const std::pmr::vector<LDDrift::VecPos2D>& Data,
                                      const AutomaticUVTextureDetectionAlgorithm& DetectionUV) {
    TextureData.clear();
    const auto triangulated = LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(Data);
    const auto& UV_S = LDDrift::AutomaticUVTextureDetection::Detect(Data, DetectionUV);
    const std::size_t MaxLoopCount = UV_S.size();
    for (std::size_t LoopIndex = 0; LoopIndex < MaxLoopCount; ++LoopIndex) {
        TextureData.push_back(triangulated[LoopIndex].X);
        TextureData.push_back(triangulated[LoopIndex].Y);
        TextureData.push_back(UV_S[LoopIndex].u);
        TextureData.push_back(UV_S[LoopIndex].v);
    }
}

void LDDrift::CMP_TRender::SetColorMultiplier(const LDDrift::VecCol& ColorMultiplier_) {
    ColorMultiplier = ColorMultiplier_;
}

LDDrift::TextureRenderData LDDrift::CMP_TRender::GetRenderData() const {
    return TextureRenderData{
        .ID_ = Texture_ID, .OpenGLRenderData_ = TextureData,
        .TexturePixels_ = TexturePixels, .Width_ = Width, .Height_ = Height, .Channels_ = Channels
    };
}

void LDDrift::CMP_TRender::SetID(const std::uint64_t& ActorID) {
    Texture_ID = ActorID;
}

const LDDrift::VecCol& LDDrift::CMP_TRender::GetColorMultiplier() const {
    return ColorMultiplier;
}

void LDDrift::CMP_TRender::SetSubData(const int ImageWidth, const int ImageHeight, const int ImageChannels, const unsigned char* const ImagePixels) {
    Width = ImageWidth;
    Height = ImageHeight;
    TexturePixels = const_cast<unsigned char*>(ImagePixels);
    Channels = ImageChannels;
}
