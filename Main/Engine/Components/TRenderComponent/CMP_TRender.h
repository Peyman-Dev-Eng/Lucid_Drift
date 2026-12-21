// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#ifndef LUCID_DRIFT_CMP_H
#define LUCID_DRIFT_CMP_H
#include "VecCol.h"
#include <array>
#include <vector>

#include "VecPos2D.h"
#include "Components/TextureComponent/CMP_Texture.h"
#include "SubSystems/Auto_UV_TextureDetection/AutomaticUVTextureDetection.h"

namespace LDDrift
{
    using ArrayTextureData = std::pmr::vector<float>;

    struct TextureVERTEX
    {
        float x;
        float y;
        float u;
        float v;
    };

    struct TextureRenderData
    {
        std::uint64_t ID_;
        ArrayTextureData OpenGLRenderData_;
        unsigned char* TexturePixels_;
        int Width_, Height_;
        int Channels_;
    };

    class CMP_TRender
    {
    private:
        bool Activated = true;
        int Width, Height;
        int Channels;
        unsigned char* TexturePixels;
        int UseUViewProjection = 1;
        std::uint64_t Texture_ID;
        LDDrift::VecCol ColorMultiplier{1.0f, 1.0f, 1.0f, 1.0f};
        std::pmr::vector<TextureVERTEX> TextureData; // texture position and texture coordinates

        static ArrayTextureData Transform(const std::pmr::vector<TextureVERTEX>& MainData);

    public:
        CMP_TRender();
        ~CMP_TRender();
        void SetID(const std::uint64_t& ActorID);
        void ActivateRender();
        void DeactivateRender();
        [[nodiscard]] bool GetActivateRenderStatus() const;
        void ActivateViewProjection();
        void DeactivateViewProjection();
        [[nodiscard]] int GetViewProjectionUsageStatus() const;
        void SetMainDataWithoutUVDetector(const std::pmr::vector<LDDrift::VecPos2D>& Data);
        void SetMainData(const std::pmr::vector<LDDrift::VecPos2D>& LocalData,
                         const AutomaticUVTextureDetectionAlgorithm& DetectionUV =
                             AutomaticUVTextureDetectionAlgorithm::BoundingBox);
        void SetSubData(const int ImageWidth, const int ImageHeight, const int ImageChannels,
                        const unsigned char* const ImagePixels);
        void SetColorMultiplier(const LDDrift::VecCol& ColorMultiplier_);
        [[nodiscard]] const LDDrift::VecCol& GetColorMultiplier() const;
        [[nodiscard]] TextureRenderData GetRenderData() const;
    };
}

#endif
