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

#include "ShapeRender.h"
#include "System/Core/Core.h"
#include "SubSystems/Transformer/Transformer.h"

void LDDrift::ShapeRender::SetVertexShaderSource() {
    VertexShaderSource = R"(
    #version 460 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec4 aColor;

    uniform mat4 uViewProjection;

    out vec4 outColor;

    void main() {
        gl_Position = uViewProjection * vec4(aPos, 1.0);
        outColor = aColor;
    }
)";
}

void LDDrift::ShapeRender::SetFragmentShaderSource() {
    FragmentShaderSource = R"(
    #version 460 core
    in vec4 outColor;
    out vec4 fragColor;
    void main() {
        fragColor = outColor;
    }
)";
}

GLuint LDDrift::ShapeRender::Compile(const GLenum type, const char* source) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    return shader;
}

void LDDrift::ShapeRender::Initialize() {
    indexOfFirstVertexInVertexArray = 0;
    BufferSize = 0;
    BufferCapacity = 10485760; // 10 Megabyte
    this->SetVertexShaderSource();
    this->SetFragmentShaderSource();
    VertexShader = Compile(GL_VERTEX_SHADER, VertexShaderSource);
    FragmentShader = Compile(GL_FRAGMENT_SHADER, FragmentShaderSource);
    program = glCreateProgram();
    glAttachShader(program, VertexShader);
    glAttachShader(program, FragmentShader);
    glLinkProgram(program);
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);


    // create vertex array
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // create vbo buffer
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);


    // init uniform mat4 uViewProjection in Vertex shader source
    const LDDrift::VecPos2D viewPortSize = CORE_PTR->window.GetViewportSize();
    glUseProgram(program);
    const GLint viewProjectionLocation = glGetUniformLocation(program, "uViewProjection");
    const glm::mat4 viewProjection = CORE_PTR->camera.GetProjectionMatrix(viewPortSize.X, viewPortSize.Y) *
        CORE_PTR->camera.GetViewMatrix();
    glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, value_ptr(viewProjection));

    glBufferData(GL_ARRAY_BUFFER, BufferCapacity, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          7 * sizeof(float), nullptr);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE,
                          7 * sizeof(float),
                          reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
}


void LDDrift::ShapeRender::render() const {
    const std::size_t howToReadShapeData_SIZE = howToReadShapeData.size();
    if (howToReadShapeData_SIZE == 0) {
        return;
    }
    glUseProgram(program);
    glBindVertexArray(VAO);
    for (std::size_t shape = 0; shape < howToReadShapeData_SIZE; ++shape) {
        glDrawArrays(GL_TRIANGLES,
                     static_cast<int>(howToReadShapeData[shape].startIndex),
                     static_cast<int>(howToReadShapeData[shape].count));
    }
}

void LDDrift::ShapeRender::SetViewMatrix(const glm::mat4& view_projection) const {
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "uViewProjection"), 1, GL_FALSE, value_ptr(view_projection));
}

void LDDrift::ShapeRender::AddActor(const CMP_Render* const RenderComponent) {
    const auto [Id, VERTICES] = RenderComponent->GetRenderData();
    if (FindActorWithId(Id)) return;
    const std::size_t RenderData__Size = VERTICES.size();
    const GLsizeiptr SIZE_DATA_ON_VRAM_GPU = static_cast<GLsizeiptr>(RenderData__Size) * sizeof(float);
    const GLsizei VertexCount = static_cast<GLsizei>(RenderData__Size / 7);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    if (FullStorage_VRAM_GPU()) {
        GLuint NewVBO = 0;
        const GLsizeiptr NewVBOCapacity =
            std::max((BufferCapacity * 2), static_cast<GLsizeiptr>(BufferSize + SIZE_DATA_ON_VRAM_GPU));
        glGenBuffers(1, &NewVBO);
        glBindBuffer(GL_COPY_READ_BUFFER, VBO);
        glBindBuffer(GL_COPY_WRITE_BUFFER, NewVBO);
        glBufferData(GL_COPY_WRITE_BUFFER, NewVBOCapacity, nullptr,GL_DYNAMIC_DRAW);
        glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, BufferSize);
        glDeleteBuffers(1, &VBO);
        BufferCapacity = NewVBOCapacity;
        VBO = NewVBO;
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, BufferSize, SIZE_DATA_ON_VRAM_GPU, VERTICES.data());
    howToReadShapeData.push_back({
        .id = Id,
        .Offset = BufferSize,
        .Size = SIZE_DATA_ON_VRAM_GPU,
        .startIndex = indexOfFirstVertexInVertexArray,
        .count = VertexCount
    });
    BufferSize += SIZE_DATA_ON_VRAM_GPU;
    indexOfFirstVertexInVertexArray += VertexCount;
}

bool LDDrift::ShapeRender::FullStorage_VRAM_GPU() const {
    return BufferSize == BufferCapacity;
}

void LDDrift::ShapeRender::DeleteBuffer() {
    glDeleteBuffers(1, &VBO);

    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        BufferCapacity,
        nullptr,
        GL_DYNAMIC_DRAW
    );

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        7 * sizeof(float), nullptr
    );

    glVertexAttribPointer(
        1, 4, GL_FLOAT, GL_FALSE,
        7 * sizeof(float),
        reinterpret_cast<void*>(3 * sizeof(float))
    );

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    BufferSize = 0;
    indexOfFirstVertexInVertexArray = 0;
}

void LDDrift::ShapeRender::RemoveActor(const std::uint64_t& ActorID) {
    std::size_t RemoveIndex = 0;
    for (const auto& data : howToReadShapeData) {
        if (data.id == ActorID) {
            GLB_assert(data.Offset >= 0)
            GLB_assert(data.Size >= 0)
            GLB_assert(data.Offset + data.Size <= BufferSize)

            glBindBuffer(GL_COPY_READ_BUFFER, VBO);
            glBindBuffer(GL_COPY_WRITE_BUFFER, VBO);

            glCopyBufferSubData(
                GL_COPY_READ_BUFFER,
                GL_COPY_WRITE_BUFFER,
                data.Offset + data.Size,
                data.Offset,
                BufferSize - (data.Offset + data.Size)
            );
            std::size_t index = 0;
            for (auto& data2 : howToReadShapeData) {
                if (index == RemoveIndex) continue;
                if (data2.Offset > data.Offset) {
                    data2.Offset -= data.Size;
                    data2.startIndex -= static_cast<GLint>(data.Size / (7 * sizeof(float)));
                }
                ++index;
            }
            BufferSize -= data.Size;
            howToReadShapeData.erase(howToReadShapeData.begin() + RemoveIndex);
            break;
        }
        ++RemoveIndex;
    }
}

bool LDDrift::ShapeRender::FindActorWithId(const std::uint64_t& ID) const {
    for (const auto& data : howToReadShapeData) {
        if (data.id == ID) {
            return true;
        }
    }
    return false;
}

LDDrift::ShapeRender::ShapeRender() = default;

LDDrift::ShapeRender::~ShapeRender() = default;
