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

#ifndef LUCID_DRIFT_CMP_TEXTURE_H
#define LUCID_DRIFT_CMP_TEXTURE_H
#include <vector>
#include <SubSystems/image_reader/ImageReader.h>
#include "VecPos2D.h"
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
