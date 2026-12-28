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

#define STB_IMAGE_IMPLEMENTATION
#include "ImageReader.h"

#include <iostream>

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
