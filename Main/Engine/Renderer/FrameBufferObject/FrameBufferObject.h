// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

//
// Created by Develepment on 12/6/26.
//

#ifndef LUCID_DRIFT_FRAME_BUFFER_OBJECT_H
#define LUCID_DRIFT_FRAME_BUFFER_OBJECT_H
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace LDDrift
{
    class FrameBufferObject final
    {
    private:
        GLuint MSAADepthStencil = 0;
        const GLsizei Samples = 4;
        GLuint MSAAFBO;
        GLuint MSAATexture;
        GLuint FBO;
        GLuint Texture;

        GLsizei FBOWidth = 0;
        GLsizei FBOHeight = 0;

        bool Initialized = false;

    public:
        FrameBufferObject();
        ~FrameBufferObject();
        bool Initialize(const GLsizei initWidth, const GLsizei initHeight);
        void Resize(const GLsizei width, const GLsizei height);
        void BindFrameBuffer() const;
        void Resolve() const;
        [[nodiscard]] GLuint GetFinalTexture() const;
        void Free();
    };
}

#endif
