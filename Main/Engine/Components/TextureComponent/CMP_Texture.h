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

#ifndef LUCID_DRIFT_CMP_TEXTURE_H
#define LUCID_DRIFT_CMP_TEXTURE_H
#include <vector>
#include <SubSystems/image_reader/ImageReader.h>
#include "VecPos2D.h"
#include "Actors/Texture/Texture.h"
#define DEFAULT_TEXTURE_PATH "/home/Development/CLionProjects/Lucid_Drift/docs/DefaultTexture/DefaultTexture.png"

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
