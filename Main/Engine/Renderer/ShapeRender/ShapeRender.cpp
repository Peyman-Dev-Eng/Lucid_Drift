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

#include "ShapeRender.h"
#include "System/Core/Core.h"
#include "SubSystems/Transformer/Transformer.h"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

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
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, BufferCapacity, nullptr, GL_DYNAMIC_DRAW);
    ConfigureVertexAttributes();
}

std::pmr::vector<std::pair<GLenum, std::string>> LDDrift::ShapeRender::GetUniformVariableNames(const GLuint Program) {
    GLint UniformCount;
    glGetProgramiv(Program, GL_ACTIVE_UNIFORMS, &UniformCount);
    std::pmr::vector<std::pair<GLenum, std::string>> uniformVariableNames;
    for (std::size_t UniformVar = 0; UniformVar < UniformCount; ++UniformVar) {
        char Name[128];
        GLenum Type;
        GLsizei length;
        GLint size;
        glGetActiveUniform(Program, UniformVar, sizeof(Name), &length, &size, &Type, Name);
        uniformVariableNames.emplace_back(Type, Name);
    }
    return uniformVariableNames;
}

void LDDrift::ShapeRender::render() const {
    if (howToReadShapeData.empty())
        return;

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glClearStencil(0);

    const LDDrift::VecPos2D ViewportSize = CORE_PTR->window.GetViewportSize();

    for (const ReadShapeVertices& shape : howToReadShapeData) {
        if (shape.count <= 0)
            continue;
        glUseProgram(shape.Program);
        for (const auto& UniformVars : shape.uniformVariables) {
            if (UniformVars.Value.has_value() && UniformVars.Type == GL_FLOAT) {
                glUniform1f(UniformVars.Location, std::get<float>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_FLOAT_VEC2) {
                glUniform2fv(UniformVars.Location, 1, value_ptr(std::get<glm::vec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_FLOAT_VEC3) {
                glUniform3fv(UniformVars.Location, 1, value_ptr(std::get<glm::vec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_FLOAT_VEC4) {
                glUniform4fv(UniformVars.Location, 1, value_ptr(std::get<glm::vec4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_INT) {
                glUniform1i(UniformVars.Location, std::get<int>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_INT_VEC2) {
                glUniform2iv(UniformVars.Location, 1, value_ptr(std::get<glm::ivec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_INT_VEC3) {
                glUniform3iv(UniformVars.Location, 1, value_ptr(std::get<glm::ivec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_INT_VEC4) {
                glUniform4iv(UniformVars.Location, 1, value_ptr(std::get<glm::ivec4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_BOOL) {
                glUniform1i(UniformVars.Location, std::get<bool>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_BOOL_VEC2) {
                const auto& Value = std::get<glm::bvec2>(UniformVars.Value.value());
                const GLint Data[] = {Value.x, Value.y};
                glUniform2iv(UniformVars.Location, 1, Data);
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_BOOL_VEC3) {
                const auto& Value = std::get<glm::bvec3>(UniformVars.Value.value());
                const GLint Data[] = {Value.x, Value.y, Value.z};
                glUniform3iv(UniformVars.Location, 1, Data);
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_BOOL_VEC4) {
                const auto& Value = std::get<glm::bvec4>(UniformVars.Value.value());
                const GLint Data[] = {Value.x, Value.y, Value.z, Value.w};
                glUniform4iv(UniformVars.Location, 1, Data);
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_FLOAT_MAT2) {
                glUniformMatrix2fv(UniformVars.Location, 1, GL_FALSE,
                                   value_ptr(std::get<glm::mat2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_FLOAT_MAT3) {
                glUniformMatrix3fv(UniformVars.Location, 1, GL_FALSE,
                                   value_ptr(std::get<glm::mat3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_FLOAT_MAT4) {
                glUniformMatrix4fv(UniformVars.Location, 1, GL_FALSE,
                                   value_ptr(std::get<glm::mat4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_DOUBLE) {
                glUniform1d(UniformVars.Location, std::get<double>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_DOUBLE_VEC2) {
                glUniform2dv(UniformVars.Location, 1, value_ptr(std::get<glm::dvec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_DOUBLE_VEC3) {
                glUniform3dv(UniformVars.Location, 1, value_ptr(std::get<glm::dvec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_DOUBLE_VEC4) {
                glUniform4dv(UniformVars.Location, 1, value_ptr(std::get<glm::dvec4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_UNSIGNED_INT) {
                glUniform1ui(UniformVars.Location, std::get<unsigned int>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_UNSIGNED_INT_VEC2) {
                glUniform2uiv(UniformVars.Location, 1, value_ptr(std::get<glm::uvec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_UNSIGNED_INT_VEC3) {
                glUniform3uiv(UniformVars.Location, 1, value_ptr(std::get<glm::uvec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.Type == GL_UNSIGNED_INT_VEC4) {
                glUniform4uiv(UniformVars.Location, 1, value_ptr(std::get<glm::uvec4>(UniformVars.Value.value())));
            }
        }
        glUniform1i(glGetUniformLocation(shape.Program, "useUViewProjection"), shape.useViewProjection);
        glUniformMatrix4fv(glGetUniformLocation(shape.Program, "uViewProjection"), 1, GL_FALSE,
                           value_ptr(viewProjection));
        glUniform2fv(glGetUniformLocation(shape.Program, "viewportSize"), 1,
                     value_ptr(glm::vec2{ViewportSize.X, ViewportSize.Y}));
        glClear(GL_STENCIL_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, shape.startIndex, shape.count);
    }
    glDisable(GL_STENCIL_TEST);
}

void LDDrift::ShapeRender::SetViewMatrix(const glm::mat4& view_projection) {
    viewProjection = view_projection;
}

bool LDDrift::ShapeRender::FullStorage_VRAM_GPU() const {
    return BufferCapacity <= BufferSize;
}

std::string LDDrift::ShapeRender::GetVertexShaderSource(const std::uint64_t id) const {
    constexpr const char* DefaultVertexShader = R"(
            #version 460 core
            layout (location = 0) in vec3 aPos;
            layout (location = 1) in vec4 aColor;
            uniform int useUViewProjection = 1;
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
    for (const auto& shape : howToReadShapeData) {
        if (shape.id == id) {
            const auto shader = CORE_PTR->entityShaderSourceManager.GetShaderSource(id, ShaderSourceType::VertexShader);
            if (shader.has_value()) {
                return shader.value();
            }
            return DefaultVertexShader;
        }
    }
    return DefaultVertexShader;
}


std::string LDDrift::ShapeRender::GetFragmentShaderSource(const std::uint64_t id) const {
    constexpr const char* DefaultFragmentShader = R"(
            #version 460 core
            in vec4 outColor;
            out vec4 fragColor;
            void main() {
                fragColor = outColor;
            }
        )";
    for (const auto& shape : howToReadShapeData) {
        if (shape.id == id) {
            const auto shader = CORE_PTR->entityShaderSourceManager.GetShaderSource(
                id, ShaderSourceType::FragmentShader);
            if (shader.has_value()) {
                return shader.value();
            }
            return DefaultFragmentShader;
        }
    }
    return DefaultFragmentShader;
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

    howToReadShapeData.push_back({.id = id});
    ReadShapeVertices& newReadShapeVertices = howToReadShapeData[howToReadShapeData.size() - 1];
    newReadShapeVertices.Program = glCreateProgram();

    GLuint VertexShader_;
    try {
        VertexShader_ = Compile(GL_VERTEX_SHADER, GetVertexShaderSource(id).c_str());
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::ErrorLog(OPENGL_PROGRAM, SHAPE_RENDER_SYSTEM,
                                  Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteProgram(newReadShapeVertices.Program);
        return;
    }
    GLuint FragmentShader;
    try {
        FragmentShader = Compile(GL_FRAGMENT_SHADER, GetFragmentShaderSource(id).c_str());
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::ErrorLog(OPENGL_PROGRAM, SHAPE_RENDER_SYSTEM,
                                  Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteShader(VertexShader_);
        glDeleteProgram(newReadShapeVertices.Program);
        return;
    }
    glAttachShader(newReadShapeVertices.Program, VertexShader_);
    glAttachShader(newReadShapeVertices.Program, FragmentShader);
    glLinkProgram(newReadShapeVertices.Program);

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

    newReadShapeVertices.useViewProjection = RenderComponent->isViewProjectionActive();
    newReadShapeVertices.id = id;
    newReadShapeVertices.Offset = BufferSize;
    newReadShapeVertices.Size = dataSize;
    newReadShapeVertices.startIndex = indexOfFirstVertexInVertexArray;
    newReadShapeVertices.count = glVertexCount;
    newReadShapeVertices.VertexShader = VertexShader_;
    newReadShapeVertices.FragmentShader = FragmentShader;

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

void LDDrift::ShapeRender::ReloadShaders() {
    for (const auto& shape : howToReadShapeData) {
        UpdateShaderSourceFromID(shape.id);
    }
}

void LDDrift::ShapeRender::UpdateShaderSourceFromID(const std::uint64_t id) {
    const int FoundResult = FindActorWithId(id);
    if (FoundResult == -1) return;
    const GLuint NewProgram = glCreateProgram();
    ReadShapeVertices& Target = howToReadShapeData[FoundResult];
    GLuint NewVertexShader;
    GLuint NewFragmentShader;

    // compile vertex shader
    try {
        NewVertexShader = Compile(GL_VERTEX_SHADER, GetVertexShaderSource(id).c_str());
    } catch (const std::runtime_error& Error) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM,SHAPE_RENDER_SYSTEM,
                                  Log(Error.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteProgram(NewProgram);
        CORE_PTR->entityShaderSourceManager.RemoveShaderSource(id, ShaderSourceType::VertexShader);
        return;
    }
    // compile fragment shader
    try {
        NewFragmentShader = Compile(GL_FRAGMENT_SHADER, GetFragmentShaderSource(id).c_str());
    } catch (const std::runtime_error& Error) {
        if (NewVertexShader != 0)
            glDeleteShader(NewFragmentShader);
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, SHAPE_RENDER_SYSTEM,
                                  Log(Error.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteProgram(NewProgram);
        CORE_PTR->entityShaderSourceManager.RemoveShaderSource(id, ShaderSourceType::FragmentShader);
        return;
    }

    // attach shader to new program
    glAttachShader(NewProgram, NewVertexShader);
    glAttachShader(NewProgram, NewFragmentShader);
    glLinkProgram(NewProgram);
    GLint Success;
    glGetProgramiv(NewProgram, GL_LINK_STATUS, &Success);

    if (!Success) { // link shaders to program failed
        GLint LogLength;
        glGetProgramiv(NewProgram, GL_INFO_LOG_LENGTH, &LogLength);
        std::string ErrorLog(LogLength, '\0');
        glGetProgramInfoLog(NewProgram, LogLength, nullptr, ErrorLog.data());
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, SHAPE_RENDER_SYSTEM, Log(ErrorLog, LogType::LinkOpenGLProgramFailed));
        CORE_PTR->entityShaderSourceManager.RemoveShaderSource(id);
        glDeleteShader(NewVertexShader);
        glDeleteShader(NewFragmentShader);
        glDeleteProgram(NewProgram);
    } else { // link shaders to program succeeded
        glDeleteProgram(Target.Program);
        Target.Program = NewProgram;
        Target.VertexShader = NewVertexShader;
        Target.FragmentShader = NewFragmentShader;
        //
        Target.uniformVariables.clear();
        const std::pmr::vector<std::pair<GLenum, std::string>> varDetails = GetUniformVariableNames(Target.Program);
        for (const auto& var : varDetails) {
            UniformVariableDetails UVD;
            UVD.Name = var.second;
            UVD.Type = var.first;
            UVD.Location = glGetUniformLocation(Target.Program, var.second.c_str());
            if (!UVD.Value.has_value()) {
                UVD.Value = {};
            }
            Target.uniformVariables.push_back(UVD);
        }
    }
}

void LDDrift::ShapeRender::SetValueToShader(const std::uint64_t& id, const std::string& VarName,
                                            const UniformType& value) {
    const int Location = FindActorWithId(id);
    if (Location == -1) return;
    for (auto& var : howToReadShapeData[Location].uniformVariables) {
        if (var.Name == VarName) {
            var.Value = value;
            return;
        }
    }
}

void LDDrift::ShapeRender::UpdateEntityDataInVRAM(const std::uint64_t& id) const {
    const auto loc = FindActorWithId(id);
    if (loc == -1) return;
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    const auto scene = CORE_PTR->sceneManager.GetCurrentScene();
    const auto& actor = scene->GetActor(id);
    if (!actor.sRenderConfig.has_value()) return;
    const std::pmr::vector<float> newData = actor.sRenderConfig.value()->GetRenderData().VERTICES;
    const std::size_t newDataSize = newData.size() * sizeof(float);
    if (newDataSize == howToReadShapeData[loc].Size)
        glBufferSubData(GL_ARRAY_BUFFER, howToReadShapeData[loc].Offset, howToReadShapeData[loc].Size, newData.data());
}

LDDrift::ShapeRender::ShapeRender() = default;

LDDrift::ShapeRender::~ShapeRender() = default;
