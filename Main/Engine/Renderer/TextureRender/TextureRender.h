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

#ifndef LUCID_DRIFT_TEXTURE_RENDER_H
#define LUCID_DRIFT_TEXTURE_RENDER_H
#include <Components/TRenderComponent/CMP_TRender.h>
#include <glad/glad.h>
#include <set>
#include <algorithm>
#include <VecPos2D.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Except.h>
#include <stdfloat>

namespace LDDrift
{
    class Core;

    class TextureRender final
    {
    private: // functions
        [[nodiscard]] std::optional<std::size_t> FindTextureWithID(const std::uint64_t TextureID) const;
        static void LoadTextureOnGPU(GLuint* TEXTURE, const int CHANNELS, const int WIDTH, const int HEIGHT, const unsigned char* const PIXELS);
        void SetVertexShaderSource();
        void SetFragmentShaderSource();
        static GLuint Compile(GLenum type, const char* const shaderSource);
        [[nodiscard]] bool HasAvailableSize(const GLsizeiptr size) const;
        [[nodiscard]] std::optional<std::size_t> FindBufferSize(const GLsizeiptr size) const;
        void UseFreeBuffer(const std::size_t index);


    private: // to render

        struct FreeBufferRegion
        {
            GLsizeiptr Offset;
            GLsizeiptr Size;
        };

        struct HowToReadTextureDataFromGPUAndRender
        {
            LDDrift::VecCol ColorMUL{1.0f, 1.0f, 1.0f, 1.0f};
            int UseUViewProjection = 1;
            std::uint64_t EngineID;
            GLuint OpenGL_ID = 0;
            GLsizeiptr Offset;
            GLsizeiptr Size;
            GLint start;
            GLsizei count;
        };

        LDDrift::Core* core = nullptr;

    private: // OpenGL
        std::pmr::vector<FreeBufferRegion> FreeBufferRegions;
        std::pmr::vector<HowToReadTextureDataFromGPUAndRender> HowToReadTextureData;
        GLint indexOfFirstVertexInVertexArray = 0;
        GLsizeiptr BufferSize = 0;
        GLsizeiptr BufferCapacity = 0;
        const char* VertexShaderSource = "";
        const char* FragmentShaderSource = "";
        GLuint VAO = 0, VBO = 0;
        GLuint FragmentShader = 0;
        GLuint VertexShader = 0;
        GLuint program = 0;

    public:
        TextureRender();
        ~TextureRender();
        [[nodiscard]] GLuint GetOpenGLTextureID(std::uint64_t EngineTextureID) const;
        void SetCorePTR(LDDrift::Core* core_ptr);
        void Initialize();
        void SetViewMatrix(const glm::mat4& view_matrix) const;
        void AddTexture(const CMP_TRender* const RenderComponent);
        void RemoveTexture(const std::uint64_t TextureID);
        void UploadNewTextureData(const std::uint64_t TextureID, const std::pmr::vector<float>& NewData) const;
        void Render() const;
    };
}

#endif
