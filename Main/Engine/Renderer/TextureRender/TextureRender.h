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
#include <variant>

namespace LDDrift
{
    class Core;

    class TextureRender final
    {
    private:
        using UniformType = std::variant<
            // Scalar
            bool,
            signed int,
            unsigned long int,
            signed long long int,
            signed long int,
            unsigned int,
            float,
            double,

            // Boolean vectors
            glm::bvec2,
            glm::bvec3,
            glm::bvec4,

            // Integer vectors
            glm::ivec2,
            glm::ivec3,
            glm::ivec4,

            // Unsigned integer vectors
            glm::uvec2,
            glm::uvec3,
            glm::uvec4,

            // Float vectors
            glm::vec2,
            glm::vec3,
            glm::vec4,

            // Double vectors
            glm::dvec2,
            glm::dvec3,
            glm::dvec4,

            // Float matrices
            glm::mat2,
            glm::mat3,
            glm::mat4,
            glm::mat2x3,
            glm::mat2x4,
            glm::mat3x2,
            glm::mat3x4,
            glm::mat4x2,
            glm::mat4x3,

            // Double matrices
            glm::dmat2,
            glm::dmat3,
            glm::dmat4,
            glm::dmat2x3,
            glm::dmat2x4,
            glm::dmat3x2,
            glm::dmat3x4,
            glm::dmat4x2,
            glm::dmat4x3
        >;

    private: // functions
        [[nodiscard]] std::optional<std::size_t> FindTextureWithID(const std::uint64_t TextureID) const;
        static void LoadTextureOnGPU(GLuint* TEXTURE, const int CHANNELS, const int WIDTH, const int HEIGHT,
                                     const unsigned char* const PIXELS);
        static GLuint Compile(GLenum type, const char* const shaderSource);
        [[nodiscard]] bool HasAvailableSize(const GLsizeiptr size) const;
        [[nodiscard]] std::optional<std::size_t> FindBufferSize(const GLsizeiptr size) const;
        void UseFreeBuffer(const std::size_t index);
        [[nodiscard]] std::string GetVertexShaderSource(const std::uint64_t id) const;
        [[nodiscard]] std::string GetFragmentShaderSource(const std::uint64_t id) const;
        static std::pmr::vector<std::pair<GLenum, std::string>> GetUniformVariableNames(const GLuint program);
        void BindingBuffers() const;
        static void UnbindingBuffers();

    private: // to render

        struct FreeBufferRegion
        {
            GLsizeiptr Offset;
            GLsizeiptr Size;
        };

        struct GLSL_SHADER_PROGRAM_UNIFORM_VARIABLE
        {
            GLint Location = -1;
            std::string name;
            GLenum type;
            std::optional<UniformType> Value;
        };

        struct HowToReadTextureDataFromGPUAndRender
        {
            std::pmr::vector<GLSL_SHADER_PROGRAM_UNIFORM_VARIABLE> uniformVariables;
            LDDrift::VecCol ColorMUL{1.0f, 1.0f, 1.0f, 1.0f};
            int UseUViewProjection = 1;
            std::uint64_t EngineID;
            GLuint OpenGL_ID = 0;
            GLsizeiptr Offset;
            GLsizeiptr Size;
            GLint start;
            GLsizei count;
            GLuint Program;
            GLuint VertexShader;
            GLuint FragmentShader;
        };

        LDDrift::Core* core = nullptr;

        static const char* SystemName;

    private: // OpenGL
        std::pmr::vector<FreeBufferRegion> FreeBufferRegions;
        std::pmr::vector<HowToReadTextureDataFromGPUAndRender> HowToReadTextureData;
        GLint indexOfFirstVertexInVertexArray = 0;
        GLsizeiptr BufferSize = 0;
        GLsizeiptr BufferCapacity = 0;
        GLuint VAO = 0, VBO = 0;
        glm::mat4 ViewMatrix;

    public:
        TextureRender();
        ~TextureRender();
        [[nodiscard]] GLuint GetOpenGLTextureID(std::uint64_t EngineTextureID) const;
        void UpdateShaderSourceFromID(const std::uint64_t id);
        void ReloadShaders();
        void SetValueToShader(const std::uint64_t id, const std::string& VarName, const UniformType& value);
        void SetCorePTR(LDDrift::Core* core_ptr);
        void Initialize();
        void SetViewMatrix(const glm::mat4& view_matrix);
        void AddTexture(const CMP_TRender* const RenderComponent);
        void RemoveTexture(const std::uint64_t TextureID);
        void UploadNewTextureData(const std::uint64_t TextureID, const std::pmr::vector<std::float32_t>& NewData) const;
        void ValidateViewProjection(const std::uint64_t id, const int status);
        void Render() const;
        static std::string GetSystemName();
    };
}

#endif
