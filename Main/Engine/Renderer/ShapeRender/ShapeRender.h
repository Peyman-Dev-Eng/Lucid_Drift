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

#ifndef LUCID_DRIFT_SHAPE_RENDERER_H
#define LUCID_DRIFT_SHAPE_RENDERER_H

#include "glad/glad.h"
#include <cstddef>
#include <cstdint>
#include <memory_resource>
#include <vector>
#include <GeomData.h>
#include <glm/gtc/type_ptr.hpp>
#include <set>
#include <variant>
#include <System/Triangulation/Triangulation.h>
#include "Components/SRenderComponent/CMP_SRender.h"

#define LUCID_DRIFT_SHAPE_RENDER_AS_FILLED 1
#define LUCID_DRIFT_SHAPE_RENDER_AS_OUTLINE 2

namespace LDDrift
{
    namespace Actors
    {
        class Shape;
        class Line;
    }

    class Transformer;
    class Core;

    class ShapeRender final
    {
    private:
        using UniformType = std::variant<
            // Scalar
            bool,
            int,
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

        struct UniformVariableDetails
        {
            GLint Location = -1;
            std::string Name;
            GLenum Type;
            UniformType Value;
        };

        struct ReadShapeVertices
        {
            int useViewProjection = 1;
            std::uint64_t id;
            GLsizeiptr Offset;
            GLsizeiptr Size;
            GLint startIndex;
            GLsizei count;
            GLuint VertexShader;
            GLuint FragmentShader;
            std::pmr::vector<UniformVariableDetails> uniformVariables;
            GLuint Program;
        };

    private: // OpenGL data
        std::pmr::vector<ReadShapeVertices> howToReadShapeData;
        GLsizeiptr BufferCapacity = 0;
        GLsizeiptr BufferSize = 0;
        GLuint VAO{0}, VBO{0};
        glm::mat4 viewProjection;

    private:
        GLint indexOfFirstVertexInVertexArray = 0;

    private: // functions
        [[nodiscard]] int FindActorWithId(const std::uint64_t& ID) const;
        [[nodiscard]] bool HasInsufficientCapacity(GLsizeiptr requiredSize) const;
        void ConfigureVertexAttributes() const;
        static GLuint Compile(GLenum type, const char* source);
        [[nodiscard]] std::string GetVertexShaderSource(const std::uint64_t id) const;
        [[nodiscard]] std::string GetFragmentShaderSource(const std::uint64_t id) const;
        static std::pmr::vector<std::pair<GLenum, std::string>> GetUniformVariableNames(const GLuint Program);

    public:
        ShapeRender();
        [[nodiscard]] bool FullStorage_VRAM_GPU() const;
        void Initialize();
        void ReloadShaders();
        void SetValueToShader(const std::uint64_t& id, const std::string& VarName, const UniformType& value);
        void UpdateShaderSourceFromID(const std::uint64_t id);
        void AddActor(const CMP_SRender* const RenderComponent);
        void ValidateViewProjection(const std::uint64_t ActorID, const int status);
        void RemoveActor(const std::uint64_t& ActorID);
        void SetViewMatrix(const glm::mat4& view_projection);
        void render() const;
        void DeleteBuffer();
        ~ShapeRender();
    };
}

#endif
