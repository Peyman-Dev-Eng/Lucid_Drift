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

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

void LDDrift::ShapeRender::SetVertexShaderSource() {
    VertexShaderSource = R"(
    #version 460 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec4 aColor;
    uniform int useUViewProjection;
    uniform mat4 uViewProjection;
    uniform vec2 viewportSize;
    out vec4 outColor;

    void main() {
        if (useUViewProjection == 1) {
            gl_Position = uViewProjection * vec4(aPos, 1.0);
        } else {
            float HalfWidth = viewportSize.x / 2.0;
            float HalfHeight = viewportSize.y / 2.0;
            vec2 RPosition;
            RPosition.x = (aPos.x - HalfWidth) / HalfWidth;
            RPosition.y = (aPos.y - HalfHeight) / HalfHeight;
            gl_Position = vec4(RPosition, 0.0, 1.0);
        }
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
    if (shader == 0)
        throw std::runtime_error("OpenGL could not allocate a shader object.");

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint compileStatus = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compileStatus);
    if (compileStatus != GL_TRUE) {
        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<GLchar> log(static_cast<std::size_t>(std::max(logLength, 1)), '\0');
        glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        glDeleteShader(shader);
        throw std::runtime_error(
            std::string(type == GL_VERTEX_SHADER
                            ? "Vertex shader compilation failed: "
                            : "Fragment shader compilation failed: ") + log.data()
        );
    }

    return shader;
}

void LDDrift::ShapeRender::ConfigureVertexAttributes() const {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          7 * sizeof(float), nullptr);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE,
                          7 * sizeof(float),
                          reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
}

void LDDrift::ShapeRender::Initialize() {
    indexOfFirstVertexInVertexArray = 0;
    BufferSize = 0;
    BufferCapacity = 10 * 1024 * 1024;

    SetVertexShaderSource();
    SetFragmentShaderSource();
    VertexShader = Compile(GL_VERTEX_SHADER, VertexShaderSource);
    try {
        FragmentShader = Compile(GL_FRAGMENT_SHADER, FragmentShaderSource);
    } catch (...) {
        glDeleteShader(VertexShader);
        VertexShader = 0;
        throw;
    }

    program = glCreateProgram();
    if (program == 0) {
        glDeleteShader(VertexShader);
        glDeleteShader(FragmentShader);
        VertexShader = FragmentShader = 0;
        throw std::runtime_error("OpenGL could not allocate the shape-render program.");
    }

    glAttachShader(program, VertexShader);
    glAttachShader(program, FragmentShader);
    glLinkProgram(program);

    GLint linkStatus = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linkStatus);
    if (linkStatus != GL_TRUE) {
        GLint logLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        std::vector log(static_cast<std::size_t>(std::max(logLength, 1)), '\0');
        glGetProgramInfoLog(program, logLength, nullptr, log.data());
        glDeleteProgram(program);
        glDeleteShader(VertexShader);
        glDeleteShader(FragmentShader);
        program = VertexShader = FragmentShader = 0;
        throw std::runtime_error(std::string("Shape-render program linking failed: ") + log.data());
    }

    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
    VertexShader = FragmentShader = 0;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    const LDDrift::VecPos2D viewPortSize = CORE_PTR->window.GetViewportSize();
    glUseProgram(program);
    const GLint viewProjectionLocation = glGetUniformLocation(program, "uViewProjection");
    const glm::mat4 viewProjection = CORE_PTR->camera.GetProjectionMatrix(viewPortSize.X, viewPortSize.Y) *
        CORE_PTR->camera.GetViewMatrix();
    glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, value_ptr(viewProjection));

    glBufferData(GL_ARRAY_BUFFER, BufferCapacity, nullptr, GL_DYNAMIC_DRAW);
    ConfigureVertexAttributes();
}

void LDDrift::ShapeRender::render() const {
    if (howToReadShapeData.empty())
        return;

    glUseProgram(program);
    glBindVertexArray(VAO);

    const LDDrift::VecPos2D ViewportSize = CORE_PTR->window.GetViewportSize();
    glUniform2f(glGetUniformLocation(program, "viewportSize"), ViewportSize.X, ViewportSize.Y);
    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glClearStencil(0);

    for (const ReadShapeVertices& shape : howToReadShapeData) {
        if (shape.count <= 0)
            continue;
        glUniform1i(glGetUniformLocation(program, "useUViewProjection"), shape.useViewProjection);
        glClear(GL_STENCIL_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, shape.startIndex, shape.count);
    }
    glDisable(GL_STENCIL_TEST);
}

void LDDrift::ShapeRender::SetViewMatrix(const glm::mat4& view_projection) const {
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "uViewProjection"), 1, GL_FALSE,
                       value_ptr(view_projection));
}

bool LDDrift::ShapeRender::FullStorage_VRAM_GPU() const {
    return BufferCapacity <= BufferSize;
}

bool LDDrift::ShapeRender::HasInsufficientCapacity(const GLsizeiptr requiredSize) const {
    if (requiredSize < 0 || BufferSize < 0 || BufferCapacity < BufferSize)
        return true;
    return requiredSize > BufferCapacity - BufferSize;
}

void LDDrift::ShapeRender::AddActor(const CMP_SRender* const RenderComponent) {
    if (RenderComponent == nullptr)
        throw LDDrift::Except(ENGINE_PROGRAM, SHAPE_RENDER_SYSTEM,
                              "ShapeRender::AddActor received a null Render component.");

    const auto [id, vertices] = RenderComponent->GetRenderData();
    if (FindActorWithId(id) != -1)
        return;
    if (vertices.empty())
        return;
    if (vertices.size() % 7 != 0)
        throw std::invalid_argument("Render vertex data must contain seven floats per vertex.");

    constexpr std::size_t floatsPerVertex = 7;
    const std::size_t vertexCount = vertices.size() / floatsPerVertex;
    constexpr std::size_t maxGLSize = static_cast<std::size_t>(std::numeric_limits<GLsizeiptr>::max());
    if (vertices.size() > maxGLSize / sizeof(float))
        throw std::length_error("Render data exceeds the OpenGL buffer size range.");
    if (vertexCount > static_cast<std::size_t>(std::numeric_limits<GLsizei>::max()))
        throw std::length_error("Render data exceeds the OpenGL draw count range.");
    if (vertexCount > static_cast<std::size_t>(std::numeric_limits<GLint>::max() - indexOfFirstVertexInVertexArray))
        throw std::length_error("The combined vertex index exceeds the OpenGL index range.");

    const GLsizeiptr dataSize = static_cast<GLsizeiptr>(vertices.size() * sizeof(float));
    if (BufferSize < 0 || BufferSize > std::numeric_limits<GLsizeiptr>::max() - dataSize)
        throw std::length_error("The combined render buffer size exceeds the OpenGL size range.");

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    if (HasInsufficientCapacity(dataSize)) {
        const GLsizeiptr requiredCapacity = BufferSize + dataSize;
        const GLsizeiptr doubledCapacity = BufferCapacity > std::numeric_limits<GLsizeiptr>::max() / 2
                                               ? std::numeric_limits<GLsizeiptr>::max()
                                               : BufferCapacity * 2;
        const GLsizeiptr newCapacity = std::max(doubledCapacity, requiredCapacity);
        if (newCapacity < requiredCapacity)
            throw std::length_error("Unable to grow the OpenGL render buffer to the required size.");

        GLuint newVBO = 0;
        glGenBuffers(1, &newVBO);
        glBindBuffer(GL_COPY_READ_BUFFER, VBO);
        glBindBuffer(GL_COPY_WRITE_BUFFER, newVBO);
        glBufferData(GL_COPY_WRITE_BUFFER, newCapacity, nullptr, GL_DYNAMIC_DRAW);
        if (BufferSize > 0) {
            glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER,
                                0, 0, BufferSize);
        }

        const GLuint oldVBO = VBO;
        VBO = newVBO;
        BufferCapacity = newCapacity;
        glDeleteBuffers(1, &oldVBO);

        // The VAO remembers the buffer bound when glVertexAttribPointer was called.
        // Rebind its attributes after replacing the VBO.
        ConfigureVertexAttributes();
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, BufferSize, dataSize, vertices.data());

    const GLsizei glVertexCount = static_cast<GLsizei>(vertexCount);
    howToReadShapeData.push_back(ReadShapeVertices{
        .useViewProjection = RenderComponent->isViewProjectionActive(),
        .id = id,
        .Offset = BufferSize,
        .Size = dataSize,
        .startIndex = indexOfFirstVertexInVertexArray,
        .count = glVertexCount
    });

    BufferSize += dataSize;
    indexOfFirstVertexInVertexArray += static_cast<GLint>(glVertexCount);
}

void LDDrift::ShapeRender::DeleteBuffer() {
    if (VBO != 0)
        glDeleteBuffers(1, &VBO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, BufferCapacity, nullptr, GL_DYNAMIC_DRAW);
    ConfigureVertexAttributes();

    // Reset both GPU storage and the CPU-side draw/ID index. Keeping old records
    // here would make AddActor reject entities from the newly selected Scene.
    howToReadShapeData.clear();
    BufferSize = 0;
    indexOfFirstVertexInVertexArray = 0;
    LDDrift::Logger::DebugLog("Engine", "Shape Render System",
                              Log("Clear GPU Buffer Data", LogType::RemoveDataFromGPUBuffer));
}

void LDDrift::ShapeRender::RemoveActor(const std::uint64_t& actorID) {
    for (std::size_t removeIndex = 0; removeIndex < howToReadShapeData.size(); ++removeIndex) {
        const ReadShapeVertices removed = howToReadShapeData[removeIndex];
        if (removed.id != actorID)
            continue;

        GLB_assert(removed.Offset >= 0)
        GLB_assert(removed.Size >= 0)
        GLB_assert(removed.Offset + removed.Size <= BufferSize)

        const GLsizeiptr sourceOffset = removed.Offset + removed.Size;
        const GLsizeiptr trailingSize = BufferSize - sourceOffset;

        if (trailingSize > 0) {
            // Compaction ranges overlap in the original VBO. OpenGL forbids an
            // overlapping self-copy, so stage the trailing bytes in a temporary buffer.
            GLuint temporaryBuffer = 0;
            glGenBuffers(1, &temporaryBuffer);
            glBindBuffer(GL_COPY_WRITE_BUFFER, temporaryBuffer);
            glBufferData(GL_COPY_WRITE_BUFFER, trailingSize, nullptr, GL_DYNAMIC_COPY);

            glBindBuffer(GL_COPY_READ_BUFFER, VBO);
            glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER,
                                sourceOffset, 0, trailingSize);

            glBindBuffer(GL_COPY_READ_BUFFER, temporaryBuffer);
            glBindBuffer(GL_COPY_WRITE_BUFFER, VBO);
            glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER,
                                0, removed.Offset, trailingSize);
            glDeleteBuffers(1, &temporaryBuffer);
        }

        for (std::size_t index = removeIndex + 1; index < howToReadShapeData.size(); ++index) {
            ReadShapeVertices& following = howToReadShapeData[index];
            following.Offset -= removed.Size;
            following.startIndex -= static_cast<GLint>(removed.count);
        }

        BufferSize -= removed.Size;
        indexOfFirstVertexInVertexArray -= static_cast<GLint>(removed.count);
        howToReadShapeData.erase(howToReadShapeData.begin() + static_cast<std::ptrdiff_t>(removeIndex));
        return;
    }
}

int LDDrift::ShapeRender::FindActorWithId(const std::uint64_t& id) const {
    for (int pos = 0; pos < howToReadShapeData.size(); ++pos) {
        if (howToReadShapeData[pos].id == id) {
            return pos;
        }
    }
    return -1;
}

void LDDrift::ShapeRender::ValidateViewProjection(const std::uint64_t ActorID, const int status) {
    const int FoundResult = FindActorWithId(ActorID);
    if (FoundResult == -1) return;
    howToReadShapeData[FoundResult].useViewProjection = status;
}

LDDrift::ShapeRender::ShapeRender() = default;

LDDrift::ShapeRender::~ShapeRender() = default;
