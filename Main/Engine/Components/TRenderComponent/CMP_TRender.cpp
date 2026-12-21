// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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
    const auto& UV_S = LDDrift::AutomaticUVTextureDetection::Detect(Data, DetectionUV);
    const std::size_t MaxLoopCount = UV_S.size();
    for (std::size_t LoopIndex = 0; LoopIndex < MaxLoopCount; ++LoopIndex) {
        TextureVERTEX vertexData;
        vertexData.x = Data[LoopIndex].X;
        vertexData.y = Data[LoopIndex].Y;
        vertexData.u = UV_S[LoopIndex].u;
        vertexData.v = UV_S[LoopIndex].v;
        TextureData.push_back(vertexData);
    }
}

void LDDrift::CMP_TRender::SetColorMultiplier(const LDDrift::VecCol& ColorMultiplier_) {
    ColorMultiplier = ColorMultiplier_;
}

LDDrift::ArrayTextureData LDDrift::CMP_TRender::Transform(const std::pmr::vector<TextureVERTEX>& MainData) {
    ArrayTextureData result;
    for (const auto& data : MainData) {
        result.push_back(data.x);
        result.push_back(data.y);
        result.push_back(data.u);
        result.push_back(data.v);
    }
    return result;
}

LDDrift::TextureRenderData LDDrift::CMP_TRender::GetRenderData() const {
    return TextureRenderData{
        .ID_ = Texture_ID, .OpenGLRenderData_ = Transform(TextureData),
        .TexturePixels_ = TexturePixels, .Width_ = Width, .Height_ = Height, .Channels_ = Channels
    };
}

void LDDrift::CMP_TRender::SetID(const std::uint64_t& ActorID) {
    Texture_ID = ActorID;
}

const LDDrift::VecCol& LDDrift::CMP_TRender::GetColorMultiplier() const {
    return ColorMultiplier;
}

void LDDrift::CMP_TRender::SetSubData(const int ImageWidth, const int ImageHeight, const int ImageChannels,
                                      const unsigned char* const ImagePixels) {
    Width = ImageWidth;
    Height = ImageHeight;
    TexturePixels = const_cast<unsigned char*>(ImagePixels);
    Channels = ImageChannels;
}

void LDDrift::CMP_TRender::SetMainDataWithoutUVDetector(const std::pmr::vector<LDDrift::VecPos2D>& Data) {
    for (std::size_t LoopIndex = 0; LoopIndex < TextureData.size(); ++LoopIndex) {
        TextureData[LoopIndex].x = Data[LoopIndex].X;
        TextureData[LoopIndex].y = Data[LoopIndex].Y;
    }
}
