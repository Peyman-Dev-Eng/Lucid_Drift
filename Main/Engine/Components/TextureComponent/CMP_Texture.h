// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#ifndef LUCID_DRIFT_CMP_TEXTURE_H
#define LUCID_DRIFT_CMP_TEXTURE_H
#include <vector>
#include <SubSystems/image_reader/ImageReader.h>
#include "VecPos2D.h"
#define DEFAULT_TEXTURE_PATH "docs/DefaultTexture/DefaultTexture.png"

namespace LDDrift
{
    class CMP_Texture
    {
    private:
        std::optional<std::filesystem::path> ImagePath = std::nullopt;
        ImageReader imageReader;
        std::pmr::vector<unsigned char> PixelsData;
        bool loaded = false;

    public:
        CMP_Texture();
        ~CMP_Texture();
        void Load(const std::filesystem::path& ImagePath_);
        void Unload();
        [[nodiscard]] int GetImageWidth() const;
        [[nodiscard]] int GetImageHeight() const;
        [[nodiscard]] int GetImageChannels() const;
        [[nodiscard]] const unsigned char* GetImagePixels() const;
        [[nodiscard]] std::optional<std::filesystem::path> GetLoadedImagePath() const;
        [[nodiscard]] bool isLoaded() const noexcept;
    };
}

#endif
