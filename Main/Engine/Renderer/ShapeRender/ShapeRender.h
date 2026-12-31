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
#include <oneapi/tbb/detail/_template_helpers.h>
#include <System/Triangulation/Triangulation.h>
#include "Components/SRenderComponent/CMP_SRender.h"

#define LUCID_DRIFT_SHAPE_RENDER_AS_FILLED 1
#define LUCID_DRIFT_SHAPE_RENDER_AS_OUTLINE 2

namespace LDDrift
{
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
            std::optional<UniformType> Value;
        };

        struct ReadShapeVertices
        {
            std::size_t BatchLocation;
            std::uint64_t id;
            GLsizeiptr Offset;
            GLsizeiptr Size;
        };

        struct BatchRender
        {
            // batching count
            std::size_t BatchShapeCount = 0;
            // if (1) render entity on game world else render wntity on screen world
            GLint useViewProjection = 1;
            // render vertices
            GLint start;
            GLsizei count;
            // program utility
            GLuint progarm;
            GLuint VertexShader;
            GLuint FragmentShader;
            // sources
            std::string VertexShaderSource;
            std::string FragmentShaderSource;
            // program variables
            std::pmr::vector<UniformVariableDetails> uniformVariables;
        };

        static const char* SystemName;

    private: // OpenGL data
        std::pmr::vector<BatchRender> BatchRenderList;
        std::pmr::vector<ReadShapeVertices> ShapeData;
        GLsizeiptr BufferCapacity = 0;
        GLsizeiptr BufferSize = 0;
        GLuint VAO{0}, VBO{0};
        glm::mat4 viewProjection;

    private:
        GLint indexOfFirstVertexInVertexArray = 0;
        using ShapeData_Difference_t = std::pmr::vector<ReadShapeVertices>::difference_type;
        using BatchRender_Difference_t = std::pmr::vector<BatchRender>::difference_type;

    private: // functions
        [[nodiscard]] int FindActorWithId(const std::uint64_t& ID) const;
        [[nodiscard]] bool HasInsufficientCapacity(GLsizeiptr requiredSize) const;
        void ConfigureVertexAttributes() const;
        static GLuint Compile(GLenum type, const char* source);
        [[nodiscard]] std::string GetVertexShaderSource(const std::uint64_t id) const;
        [[nodiscard]] std::string GetFragmentShaderSource(const std::uint64_t id) const;
        static std::pmr::vector<std::pair<GLenum, std::string>> GetUniformVariableNames(const GLuint Program);
        [[nodiscard]] bool find_entity_render_with_VSS_and_FSS(const std::string& VSS, const std::string& FSS) const;
        void ReallocateVBOBuffer(const GLsizeiptr newSize);
        void AddToBuffer(const std::pmr::vector<std::float32_t>& data);
        void BindingBuffers() const;
        static void UnbindingBuffers();
        static void CheckProgramLinkStatus(const GLuint Program);
        void DeleteOpenGLPrograms(const std::size_t batch_list_location);
        void AddShape_Batch(const std::uint64_t id, const std::pmr::vector<std::float32_t>& data);
        void AddShape_Base(const std::uint64_t id, const std::pmr::vector<std::float32_t>& data,
                           const std::string& vertex_shader_source, const std::string& fragment_shader_sourc,
                           int view_projecttion_use_status);
        [[nodiscard]] std::optional<std::size_t> GetLastIndexOfShapeDataArray() const;
        [[nodiscard]] std::optional<std::size_t> GetLastIndexOfBatchrenderList() const;
        [[nodiscard]] bool IsMatchViewProjectionWithLastEntity(int usage_viewprojection_status) const;
        void RemoveShapeFromShapeDataList(const std::uint64_t id);


    public:
        ShapeRender();
        [[nodiscard]] bool FullStorage_VRAM_GPU() const;
        void Initialize();
        void ReloadShaders();
        void SetValueToShader(const std::uint64_t& id, const std::string& VarName, const UniformType& value);
        void UpdateEntityDataInVRAM(const std::uint64_t& id) const;
        void UpdateShaderSourceFromID(const std::uint64_t id);
        void AddActor(const CMP_SRender* const RenderComponent);
        void ValidateViewProjection(const std::uint64_t ActorID, const int status);
        void RemoveActor(const std::uint64_t& ActorID);
        void SetViewMatrix(const glm::mat4& view_projection);
        void render() const;
        void DeleteBuffer();
        static std::string GetSystemName();
        ~ShapeRender();
    };
}

#endif
