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
        if (!data.empty()) data.clear();
        ImagePath = ImagePath_;
        imageReader.LoadImage(ImagePath_);
        imageReader.FreeImage();
    }
}

std::pmr::vector<LDDrift::TextureVertex> LDDrift::CMP_Texture::GetData() const {
    if (!isLoaded()) throw LDDrift::Except("Engine", "Texture Component",
                                           "Cannot retrieve texture data - no data available.");
    return data;
}

std::optional<std::filesystem::path> LDDrift::CMP_Texture::GetLoadedImagePath() const {
    if (ImagePath.has_value()) return ImagePath.value();
    return std::nullopt;
}

bool LDDrift::CMP_Texture::isLoaded() const noexcept {
    return ImagePath.has_value() && !(data.empty());
}

void LDDrift::CMP_Texture::BuildTexturePosition(const LDDrift::VecPos2D& ImageTopLeftPoint) {
    constexpr std::size_t Vertex1 = 0, Vertex2 = 1, Vertex3 = 2, Vertex4 = 3;
    const auto Image = imageReader.GetImage();
    const float WidthImage = static_cast<float>(Image.width);
    const float HeightImage = static_cast<float>(Image.height);
    // start : vertex 1
    data[Vertex1].x = ImageTopLeftPoint.X;
    data[Vertex1].y = ImageTopLeftPoint.Y;
    data[Vertex1].u = 0;
    data[Vertex1].v = 1;
    // end : vertex 1
    // start : vertex 2
    data[Vertex2].x = ImageTopLeftPoint.X + WidthImage;
    data[Vertex2].y = ImageTopLeftPoint.Y;
    data[Vertex2].u = 1;
    data[Vertex2].v = 1;
    // end : vertex 2
    // start : vertex 3
    data[Vertex3].x = ImageTopLeftPoint.X + WidthImage;
    data[Vertex3].y = ImageTopLeftPoint.Y - HeightImage;
    data[Vertex3].u = 1;
    data[Vertex3].v = 0;
    // end : vertex 3
    // start : vertex 4
    data[Vertex4].x = ImageTopLeftPoint.X;
    data[Vertex4].y = ImageTopLeftPoint.Y - HeightImage;
    data[Vertex4].u = 0;
    data[Vertex4].v = 0;
    // end : vertex 4
}

LDDrift::Image LDDrift::CMP_Texture::GetImageData() const {
    return imageReader.GetImage();
}
