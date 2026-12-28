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

#include "CMP_Texture.h"
#include "Except.h"
#include "Logger.h"
#include <cctype>
#include <cstring>
#include <functional>
#include <memory>

#include "System/Core/Core.h"

namespace
{
    std::string ToLower(const std::string& str) {
        std::string LowerChars;
        for (const char& c : str) {
            if (c >= 'A' && c <= 'Z') {
                LowerChars += static_cast<char>(std::tolower(c));
            } else {
                LowerChars += c;
            }
        }
        return LowerChars;
    }

    bool CheckImageExtension(const std::filesystem::path& path) {
        if (!is_regular_file(path)) {
            return false;
        }
        const std::filesystem::path extension(ToLower(path.extension().string()));
        if (extension == ".png" || extension == ".jpg") {
            return true;
        }
        return false;
    }
}

LDDrift::CMP_Texture::CMP_Texture() = default;

LDDrift::CMP_Texture::~CMP_Texture() {
    Unload();
}

void LDDrift::CMP_Texture::Load(const std::filesystem::path& ImagePath_) {
    if (CheckImageExtension(ImagePath_)) {
        Unload();
        ImagePath = ImagePath_;
            imageReader.LoadImage(ImagePath.value());
            const auto& image = imageReader.GetImage();
            const std::size_t ImageSize = static_cast<std::size_t>(image.height) * image.width * image.channels;
            PixelsData.assign(image.pixels, image.pixels + ImageSize);
            imageReader.FreeImage();
        loaded = true;
    }
}

std::optional<std::filesystem::path> LDDrift::CMP_Texture::GetLoadedImagePath() const {
    if (ImagePath.has_value()) return ImagePath.value();
    return std::nullopt;
}

bool LDDrift::CMP_Texture::isLoaded() const noexcept {
    return loaded;
}

int LDDrift::CMP_Texture::GetImageChannels() const {
    if (!loaded) return -1;
    return imageReader.GetImage().channels;
}

int LDDrift::CMP_Texture::GetImageHeight() const {
    if (!loaded) return -1;
    return imageReader.GetImage().height;
}

int LDDrift::CMP_Texture::GetImageWidth() const {
    if (!loaded) return -1;
    return imageReader.GetImage().width;
}

const unsigned char* LDDrift::CMP_Texture::GetImagePixels() const {
    if (!loaded) return nullptr;
    return PixelsData.data();
}

void LDDrift::CMP_Texture::Unload() {
    loaded = false;
    PixelsData.clear();
    ImagePath = DEFAULT_TEXTURE_PATH;
}
