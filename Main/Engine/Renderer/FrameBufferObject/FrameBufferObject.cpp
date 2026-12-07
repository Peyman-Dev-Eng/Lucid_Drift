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
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);
}


GLuint LDDrift::FrameBufferObject::GetFinalTexture() const {
    return Texture;
}

bool LDDrift::FrameBufferObject::Initialize(const GLsizei initWidth, const GLsizei initHeight) {
    if (Initialized) return true;
    if (initWidth <= 0 || initHeight <= 0) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
                                  Log(
                                      "initWidth or initHeight input for generate texture output in frame biffer object system is not available",
                                      LogType::HasZeroValueVariable));
        return false;
    }

    FBOWidth = initWidth;
    FBOHeight = initHeight;

    // generate frame buffer
    glGenFramebuffers(1, &FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);

    GLuint stencilAttachment = 0;

    glGenRenderbuffers(1, &stencilAttachment);
    glBindRenderbuffer(GL_RENDERBUFFER, stencilAttachment);

    glRenderbufferStorage(
        GL_RENDERBUFFER,
        GL_DEPTH24_STENCIL8,
        FBOWidth,
        FBOHeight
    );

    glFramebufferRenderbuffer(
        GL_FRAMEBUFFER,
        GL_DEPTH_STENCIL_ATTACHMENT,
        GL_RENDERBUFFER,
        stencilAttachment
    );

    // generate texture
    glGenTextures(1, &Texture);
    glBindTexture(GL_TEXTURE_2D, Texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, FBOWidth, FBOHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    // send texture to frame buffer
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, Texture, 0);

    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
                                  Log("frame buffer status is not completed", LogType::FrameBufferObjectNotCompleted));
        return false;
    }
    Initialized = true;
    return Initialized;
}

void LDDrift::FrameBufferObject::Resize(const GLsizei width, const GLsizei height) {
    if (width <= 0 || height <= 0) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, FRAME_BUFFER_OBJECT_RENDERER_SYSTEM,
                                  Log(
                                      "initWidth or initHeight input for generate texture output in frame biffer object system is not available",
                                      LogType::HasZeroValueVariable));
        return;
    }

    if (width == FBOWidth && height == FBOHeight) {
        return;
    }

    FBOWidth = width;
    FBOHeight = height;

    glBindFramebuffer(GL_FRAMEBUFFER, FBO);
    glBindTexture(GL_TEXTURE_2D, Texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, FBOWidth, FBOHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
}

void LDDrift::FrameBufferObject::Free() {
    if (FBO != 0) {
        glDeleteFramebuffers(1, &FBO);
    }
    if (Texture != 0) {
        glDeleteTextures(1, &Texture);
    }
    Initialized = false;
    FBOWidth = 0;
    FBOHeight = 0;
    FBO = 0;
}
