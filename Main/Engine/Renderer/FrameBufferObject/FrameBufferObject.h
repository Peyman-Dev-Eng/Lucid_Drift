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

#ifndef LUCID_DRIFT_FRAME_BUFFER_OBJECT_H
#define LUCID_DRIFT_FRAME_BUFFER_OBJECT_H
#include <cstdint>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace LDDrift
{
    class FrameBufferObject final
    {
    private:

        static const char* SystemName;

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
        static std::string GetSystemName();
    };
}

#endif
