// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#define STB_IMAGE_IMPLEMENTATION
#include "ImageReader.h"

LDDrift::ImageReader::ImageReader() = default;

LDDrift::ImageReader::ImageReader(const std::filesystem::path& imagePath) {
    image.pixels = stbi_load(imagePath.c_str(), &image.width, &image.height,
                             &image.channels, 0);
    if (!image.pixels) {
        throw std::runtime_error(stbi_failure_reason());
    }
    CanFree = true;
}

void LDDrift::ImageReader::LoadImage(const std::filesystem::path& imagePath) {
    stbi_set_flip_vertically_on_load(1);
    image.pixels = stbi_load(imagePath.c_str(), &image.width, &image.height,
                             &image.channels, 0);
    if (!image.pixels) {
        throw std::runtime_error(stbi_failure_reason());
    }
    CanFree = true;
}

const LDDrift::Image& LDDrift::ImageReader::GetImage() const { return image; }

void LDDrift::ImageReader::FreeImage() {
    if (CanFree) {
        stbi_image_free(image.pixels);
        CanFree = false;
    }
}

LDDrift::ImageReader::~ImageReader() {
    if (CanFree) {
        stbi_image_free(image.pixels);
        CanFree = false;
    }
}
