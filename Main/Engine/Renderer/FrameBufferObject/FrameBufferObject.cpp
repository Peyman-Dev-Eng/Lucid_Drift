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


#include "FrameBufferObject.h"

#include <fmt/base.h>

#include "Logger.h"

LDDrift::FrameBufferObject::FrameBufferObject() = default;

LDDrift::FrameBufferObject::~FrameBufferObject() = default;

void LDDrift::FrameBufferObject::BindFrameBuffer() const {
    glBindFramebuffer(GL_FRAMEBUFFER, MSAAFBO);
}


GLuint LDDrift::FrameBufferObject::GetFinalTexture() const {
    return Texture;
}


bool LDDrift::FrameBufferObject::Initialize(const GLsizei initWidth, const GLsizei initHeight) {
    if (Initialized) return true;

    if (initWidth <= 0 || initHeight <= 0) {
        LDDrift::Logger::ErrorLog(
            ENGINE_PROGRAM,
            FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
            Log("Invalid framebuffer dimensions",
                LogType::HasZeroValueVariable)
        );
        return false;
    }

    GLint maxSamples = 0;
    glGetIntegerv(GL_MAX_SAMPLES, &maxSamples);

    if (maxSamples < Samples) {
        LDDrift::Logger::ErrorLog(
            ENGINE_PROGRAM,
            FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
            Log("GPU does not support 4x MSAA",
                LogType::AntiAliasingDisabled)
        );
        return false;
    }

    FBOWidth = initWidth;
    FBOHeight = initHeight;

    GLuint stencilAttachment = 0;

    // ----------------------------------
    // 1. Create Multisample Framebuffer
    // ----------------------------------

    glGenFramebuffers(1, &MSAAFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, MSAAFBO);

    // Multisample Color Texture
    glGenTextures(1, &MSAATexture);

    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, MSAATexture);

    glTexImage2DMultisample(
        GL_TEXTURE_2D_MULTISAMPLE,
        Samples,
        GL_RGBA8,
        FBOWidth,
        FBOHeight,
        GL_TRUE
    );

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_COLOR_ATTACHMENT0,
        GL_TEXTURE_2D_MULTISAMPLE,
        MSAATexture,
        0
    );

    // Multisample Depth + Stencil
    // Multisample Depth + Stencil
    glGenRenderbuffers(1, &MSAADepthStencil);

    glBindRenderbuffer(GL_RENDERBUFFER, MSAADepthStencil);

    glRenderbufferStorageMultisample(
        GL_RENDERBUFFER,
        Samples,
        GL_DEPTH24_STENCIL8,
        FBOWidth,
        FBOHeight
    );

    glFramebufferRenderbuffer(
        GL_FRAMEBUFFER,
        GL_DEPTH_STENCIL_ATTACHMENT,
        GL_RENDERBUFFER,
        MSAADepthStencil
    );

    glDrawBuffer(GL_COLOR_ATTACHMENT0);

    const GLenum msaaStatus =
        glCheckFramebufferStatus(GL_FRAMEBUFFER);

    if (msaaStatus != GL_FRAMEBUFFER_COMPLETE) {
        LDDrift::Logger::ErrorLog(
            ENGINE_PROGRAM,
            FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
            Log("MSAA framebuffer is not complete",
                LogType::FrameBufferObjectNotCompleted)
        );
        LDDrift::Logger::ErrorLog(OPENGL_PROGRAM, FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
                                  Log("Cleaning up framebuffer resources after initialization failure",
                                      LogType::FrameBufferObjectInitializedFailed));
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        glDeleteRenderbuffers(1, &stencilAttachment);

        glDeleteTextures(1, &MSAATexture);
        glDeleteTextures(1, &Texture);

        glDeleteFramebuffers(1, &MSAAFBO);
        glDeleteFramebuffers(1, &FBO);

        stencilAttachment = 0;
        MSAATexture = 0;
        Texture = 0;
        MSAAFBO = 0;
        FBO = 0;

        return false;
    }

    // ----------------------------------
    // 2. Create Normal Framebuffer
    // ----------------------------------

    glGenFramebuffers(1, &FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);

    // Normal Color Texture
    glGenTextures(1, &Texture);

    glBindTexture(GL_TEXTURE_2D, Texture);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        FBOWidth,
        FBOHeight,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        nullptr
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_CLAMP_TO_EDGE
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_CLAMP_TO_EDGE
    );

    glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        GL_COLOR_ATTACHMENT0,
        GL_TEXTURE_2D,
        Texture,
        0
    );

    glDrawBuffer(GL_COLOR_ATTACHMENT0);

    const GLenum normalStatus =
        glCheckFramebufferStatus(GL_FRAMEBUFFER);

    if (normalStatus != GL_FRAMEBUFFER_COMPLETE) {
        LDDrift::Logger::ErrorLog(
            ENGINE_PROGRAM,
            FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
            Log("Normal framebuffer is not complete",
                LogType::FrameBufferObjectNotCompleted)
        );
        LDDrift::Logger::ErrorLog(OPENGL_PROGRAM, FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
                                  Log("Cleaning up framebuffer resources after initialization failure",
                                      LogType::FrameBufferObjectInitializedFailed));
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        glDeleteRenderbuffers(1, &stencilAttachment);

        glDeleteTextures(1, &MSAATexture);
        glDeleteTextures(1, &Texture);

        glDeleteFramebuffers(1, &MSAAFBO);
        glDeleteFramebuffers(1, &FBO);

        stencilAttachment = 0;
        MSAATexture = 0;
        Texture = 0;
        MSAAFBO = 0;
        FBO = 0;

        return false;
    }

    // ----------------------------------
    // 3. Enable Multisampling
    // ----------------------------------

    glEnable(GL_MULTISAMPLE);

    if (glIsEnabled(GL_MULTISAMPLE)) {
        LDDrift::Logger::DebugLog(
            OPENGL_PROGRAM,
            FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
            Log("Multisampling enabled (4x MSAA)",
                LogType::AntiAliasingEnabled)
        );
    }

    Initialized = true;

    // ----------------------------------
    // 4. Restore OpenGL bindings
    // ----------------------------------

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    return true;
}


void LDDrift::FrameBufferObject::Resize(const GLsizei width, const GLsizei height) {
    if (!Initialized || width <= 0 || height <= 0) {
        return;
    }

    if (width == FBOWidth && height == FBOHeight) {
        return;
    }
    // Preserve current OpenGL bindings
    GLint previousTexture2D = 0;
    GLint previousMultisampleTexture = 0;
    GLint previousRenderbuffer = 0;

    glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture2D);
    glGetIntegerv(GL_TEXTURE_BINDING_2D_MULTISAMPLE, &previousMultisampleTexture);
    glGetIntegerv(GL_RENDERBUFFER_BINDING, &previousRenderbuffer);

    // Resize MSAA color attachment
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, MSAATexture);

    glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, Samples,GL_RGBA8, width, height,GL_TRUE);

    // Resize MSAA depth + stencil attachment
    glBindRenderbuffer(GL_RENDERBUFFER, MSAADepthStencil);

    glRenderbufferStorageMultisample(GL_RENDERBUFFER, Samples,GL_DEPTH24_STENCIL8, width, height);

    // Resize normal color attachment
    glBindTexture(GL_TEXTURE_2D, Texture);

    glTexImage2D(GL_TEXTURE_2D, 0,GL_RGBA8, width, height, 0,GL_RGBA,GL_UNSIGNED_BYTE, nullptr);

    // Restore bindings
    glBindTexture(GL_TEXTURE_2D, previousTexture2D);

    glBindTexture(
        GL_TEXTURE_2D_MULTISAMPLE,
        previousMultisampleTexture
    );

    glBindRenderbuffer(GL_RENDERBUFFER, previousRenderbuffer);

    FBOWidth = width;
    FBOHeight = height;
}

void LDDrift::FrameBufferObject::Free() {
    if (FBO != 0) {
        glDeleteFramebuffers(1, &FBO);
    }

    if (MSAAFBO != 0) {
        glDeleteFramebuffers(1, &MSAAFBO);
    }

    if (Texture != 0) {
        glDeleteTextures(1, &Texture);
    }

    if (MSAATexture != 0) {
        glDeleteTextures(1, &MSAATexture);
    }

    if (MSAADepthStencil != 0) {
        glDeleteRenderbuffers(1, &MSAADepthStencil);
    }

    FBO = 0;
    MSAAFBO = 0;
    Texture = 0;
    MSAATexture = 0;
    MSAADepthStencil = 0;

    FBOWidth = 0;
    FBOHeight = 0;

    Initialized = false;
}

void LDDrift::FrameBufferObject::Resolve() const {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, MSAAFBO);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, FBO);

    glBlitFramebuffer(0, 0, FBOWidth, FBOHeight,
                      0, 0, FBOWidth, FBOHeight,
                      GL_COLOR_BUFFER_BIT,GL_NEAREST);
}
