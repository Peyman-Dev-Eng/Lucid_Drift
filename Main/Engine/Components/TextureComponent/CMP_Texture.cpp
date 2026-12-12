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

#include "CMP_Texture.h"

#include "Except.h"
#include "Logger.h"
#include <cctype>
#include <cstring>
#include <memory>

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

LDDrift::CMP_Texture::~CMP_Texture() = default;

void LDDrift::CMP_Texture::Load(const std::filesystem::path& ImagePath_) {
    if (CheckImageExtension(ImagePath_)) {
        Unload();
        ImagePath = ImagePath_;
        imageReader.LoadImage(ImagePath_);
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
