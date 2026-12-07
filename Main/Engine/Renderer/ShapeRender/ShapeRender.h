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
#include <System/Triangulation/Triangulation.h>
#include "Components/RenderComponent/CMP_Render.h"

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
        struct ReadShapeVertices
        {
            int useViewProjection = 1;
            std::uint64_t id;
            GLsizeiptr Offset;
            GLsizeiptr Size;
            GLint startIndex;
            GLsizei count;
        };

    private: // OpenGL data
        std::pmr::vector<ReadShapeVertices> howToReadShapeData;
        GLsizeiptr BufferCapacity = 0;
        GLsizeiptr BufferSize = 0;
        const char* VertexShaderSource{nullptr};
        const char* FragmentShaderSource{nullptr};
        GLuint VertexShader{}, FragmentShader{};
        GLuint VAO{0}, VBO{0};
        GLuint program{};

    private:
        int WidthScreen{}, HeightScreen{};
        GLint indexOfFirstVertexInVertexArray = 0;

    private: // functions
        [[nodiscard]] int FindActorWithId(const std::uint64_t& ID) const;
        [[nodiscard]] bool HasInsufficientCapacity(GLsizeiptr requiredSize) const;
        void ConfigureVertexAttributes() const;
        void SetFragmentShaderSource();
        void SetVertexShaderSource();
        static GLuint Compile(GLenum type, const char* source);

    public:
        ShapeRender();
        [[nodiscard]] bool FullStorage_VRAM_GPU() const;
        void Initialize();
        void AddActor(const CMP_Render* const RenderComponent);
        void ValidateViewProjection(const std::uint64_t ActorID, const int status);
        void RemoveActor(const std::uint64_t& ActorID);
        void SetViewMatrix(const glm::mat4& view_projection) const;
        void render() const;
        void DeleteBuffer();
        ~ShapeRender();
    };
}

#endif
