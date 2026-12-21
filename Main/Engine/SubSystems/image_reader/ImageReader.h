// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#ifndef LUCID_DRIFT_IMAGE_READER_H
#define LUCID_DRIFT_IMAGE_READER_H
#include <stb_image.h>
#include <filesystem>
#include <vector>

namespace LDDrift
{
    struct Image
    {
        unsigned char* pixels = nullptr;
        int width = 0, height = 0;
        int channels = 0;
    };

    class ImageReader final
    {
    private:
        Image image;
        bool CanFree = false;

    public:
        ImageReader();
        explicit ImageReader(const std::filesystem::path& imagePath);
        void LoadImage(const std::filesystem::path& imagePath);
        [[nodiscard]] const Image& GetImage() const;
        void FreeImage();
        ~ImageReader();
    };
}

#endif
