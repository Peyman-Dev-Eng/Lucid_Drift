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

#include <algorithm>
#include <cstddef>
#include <limits>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

#include "SubSystems/Transformer/Transformer.h"
#include "System/Core/Core.h"

#define FLOAT_PERVERTEX (7)
#define FLOAT_BYTE_SIZE sizeof(std::float32_t)
#define MULTIPLE_FLOATPERVERTEX_FLOATSIZE (FLOAT_PERVERTEX * FLOAT_BYTE_SIZE)
#define INIT_BATCH_WITH_ENTITY_COUNT (1)

const char* LDDrift::ShapeRender::SystemName = "Shape Render System";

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
    BindingBuffers();

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          7 * sizeof(std::float32_t), nullptr);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE,
                          7 * sizeof(std::float32_t),
                          reinterpret_cast<void*>(3 * sizeof(std::float32_t)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    UnbindingBuffers();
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
    UnbindingBuffers();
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
    if (ShapeData.empty())
        return;

    BindingBuffers();

    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glClearStencil(0);

    const LDDrift::VecPos2D ViewportSize = CORE_PTR->window.GetViewportSize();

    for (const BatchRender& render_entity : BatchRenderList) {
        if (render_entity.count <= 0)
            continue;
        glUseProgram(render_entity.progarm);
        for (const auto& UniformVars : render_entity.uniformVariables) {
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
        glUniform1i(glGetUniformLocation(render_entity.progarm, "useUViewProjection"), render_entity.useViewProjection);
        glUniformMatrix4fv(glGetUniformLocation(render_entity.progarm, "uViewProjection"), 1, GL_FALSE,
                           value_ptr(viewProjection));
        glUniform2fv(glGetUniformLocation(render_entity.progarm, "viewportSize"), 1,
                     value_ptr(glm::vec2{ViewportSize.X, ViewportSize.Y}));
        glClear(GL_STENCIL_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, render_entity.start, render_entity.count);
    }
    glDisable(GL_STENCIL_TEST);
    UnbindingBuffers();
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
    for (const auto& shape : ShapeData) {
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
    for (const auto& shape : ShapeData) {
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

    BindingBuffers();

    const std::string vss = GetVertexShaderSource(id);
    const std::string fss = GetFragmentShaderSource(id);

    const bool has_batch = find_entity_render_with_VSS_and_FSS(vss, fss) &&
        IsMatchViewProjectionWithLastEntity(RenderComponent->isViewProjectionActive());
    if (has_batch) {
        AddShape_Batch(id, vertices);
    } else {
        AddShape_Base(id, vertices, vss, fss, RenderComponent->isViewProjectionActive());
    }
    UnbindingBuffers();
}

void LDDrift::ShapeRender::DeleteBuffer() {
    BindingBuffers();

    if (VBO != 0)
        glDeleteBuffers(1, &VBO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, BufferCapacity, nullptr, GL_DYNAMIC_DRAW);
    ConfigureVertexAttributes();

    // Reset both GPU storage and the CPU-side draw/ID index. Keeping old records
    // here would make AddActor reject entities from the newly selected Scene.
    ShapeData.clear();
    BatchRenderList.clear();
    BufferSize = 0;
    indexOfFirstVertexInVertexArray = 0;
    LDDrift::Logger::DebugLog("Engine", "Shape Render System",
                              Log("Clear GPU Buffer Data", LogType::RemoveDataFromGPUBuffer));
    UnbindingBuffers();
}

void LDDrift::ShapeRender::RemoveActor(const std::uint64_t& actorID) {
    for (std::size_t removeIndex = 0; removeIndex < ShapeData.size(); ++removeIndex) {
        const ReadShapeVertices removed = ShapeData[removeIndex];
        if (removed.id != actorID)
            continue;

        BindingBuffers();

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
        BindingBuffers();

        if (removed.Size > std::numeric_limits<GLsizei>::max()) {
            throw LDDrift::Except(ENGINE_PROGRAM, SHAPE_RENDER_SYSTEM,
                                  "overflow error: remove target entity size data has biggest with GLsizei type variable");
        }

        const GLsizei removed_vertex_count = static_cast<GLsizei>(removed.Size) / (MULTIPLE_FLOATPERVERTEX_FLOATSIZE);
        std::pmr::unordered_set<std::size_t> UpdatedBatchEntityIndex;
        for (std::size_t index = removeIndex + 1; index < ShapeData.size(); ++index) {
            ReadShapeVertices& following = ShapeData[index];
            following.Offset -= removed.Size;
            const std::size_t batch_entity_loc = following.BatchLocation;
            // for no remove from removed batch                         for no remove from main batch of removed entity
            if (!UpdatedBatchEntityIndex.contains(batch_entity_loc) && removed.BatchLocation != batch_entity_loc) {
                BatchRenderList[batch_entity_loc].start -= removed_vertex_count;
                UpdatedBatchEntityIndex.insert(batch_entity_loc);
            }
        }

        BufferSize -= removed.Size;
        indexOfFirstVertexInVertexArray -= static_cast<GLint>(removed_vertex_count);
        // remove actor from lists
        // - remove from batch list
        const std::size_t batch_index = removed.BatchLocation;
        BatchRenderList[batch_index].BatchShapeCount--;
        BatchRenderList[batch_index].count -= removed_vertex_count;
        if (BatchRenderList[batch_index].BatchShapeCount == 0) {
            const auto position = BatchRenderList.begin() +
                static_cast<BatchRender_Difference_t>(batch_index);
            DeleteOpenGLPrograms(batch_index);
            BatchRenderList.erase(position);
            for (auto& shape : ShapeData) {
                if (shape.BatchLocation > batch_index) {
                    shape.BatchLocation--;
                }
            }
        }

        // - remove from shape list

        const std::size_t shape_data_index = removeIndex;
        const auto position = ShapeData.begin() + static_cast<ShapeData_Difference_t>(shape_data_index);
        ShapeData.erase(position);

        return;
    }
    UnbindingBuffers();
}

int LDDrift::ShapeRender::FindActorWithId(const std::uint64_t& id) const {
    for (int pos = 0; pos < ShapeData.size(); ++pos) {
        if (ShapeData[pos].id == id) {
            return pos;
        }
    }
    return -1;
}

void LDDrift::ShapeRender::ValidateViewProjection(const std::uint64_t ActorID, const int status) {
    const int FoundResult = FindActorWithId(ActorID);
    if (FoundResult == -1) return;
    BindingBuffers();
    const std::size_t loc = ShapeData[FoundResult].BatchLocation;
    if (BatchRenderList[loc].BatchShapeCount == 1 || BatchRenderList[loc].useViewProjection == status) {
        BatchRenderList[loc].useViewProjection = status;
    } else {
        RemoveActor(ActorID);

        const std::string vss = GetVertexShaderSource(ActorID);
        const std::string fss = GetFragmentShaderSource(ActorID);

        const auto last_batch_index = GetLastIndexOfShapeDataArray();

        constexpr const char* batch_algorithm_name = "batch";
        constexpr const char* base_algorithm_name = "base";
        std::string add_shape_with_algorithm = base_algorithm_name;

        if (last_batch_index.has_value() && BatchRenderList[last_batch_index.value()].useViewProjection == status) {
            add_shape_with_algorithm = batch_algorithm_name;
        }

        const bool has_batch = find_entity_render_with_VSS_and_FSS(vss, fss) &&
            IsMatchViewProjectionWithLastEntity(status);

        const auto actor_info = CORE_PTR->sceneManager.GetCurrentScene()->GetActor(ActorID);

        const std::pmr::vector<std::float32_t> vertices = actor_info.sRenderConfig.value()->GetRenderData().VERTICES;

        if (has_batch) {
            AddShape_Batch(ActorID, vertices);
        } else if (!vertices.empty()) {
            AddShape_Base(ActorID, vertices, vss, fss, status);
        }
    }
    UnbindingBuffers();
}

void LDDrift::ShapeRender::ReloadShaders() {
    for (const auto& shape : ShapeData) {
        UpdateShaderSourceFromID(shape.id);
    }
}

void LDDrift::ShapeRender::UpdateShaderSourceFromID(const std::uint64_t id) {
    const int FoundResult = FindActorWithId(id);
    if (FoundResult == -1) return;
    BindingBuffers();
    const GLuint NewProgram = glCreateProgram();
    ReadShapeVertices& Target = ShapeData[FoundResult];
    GLuint NewVertexShader;
    GLuint NewFragmentShader;

    const std::string NewVertexShaderSource = GetVertexShaderSource(id);
    const std::string NewFragmentShaderSource = GetFragmentShaderSource(id);

    // compile vertex shader
    try {
        NewVertexShader = Compile(GL_VERTEX_SHADER, NewVertexShaderSource.c_str());
    } catch (const std::runtime_error& Error) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM,SHAPE_RENDER_SYSTEM,
                                  Log(Error.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteProgram(NewProgram);
        CORE_PTR->entityShaderSourceManager.RemoveShaderSource(id, ShaderSourceType::VertexShader);
        return;
    }
    // compile fragment shader
    try {
        NewFragmentShader = Compile(GL_FRAGMENT_SHADER, NewFragmentShaderSource.c_str());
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
        const std::size_t batch_loc = Target.BatchLocation;
        BatchRender& batch_entity = BatchRenderList[batch_loc];
        glDeleteProgram(batch_entity.progarm);
        batch_entity.progarm = NewProgram;
        batch_entity.FragmentShaderSource = NewFragmentShaderSource;
        batch_entity.VertexShaderSource = NewVertexShaderSource;
        batch_entity.FragmentShader = NewFragmentShader;
        batch_entity.VertexShader = NewVertexShader;
        batch_entity.uniformVariables.clear();
        const std::pmr::vector<std::pair<GLenum, std::string>> varDetails = GetUniformVariableNames(NewProgram);
        for (const auto& var : varDetails) {
            UniformVariableDetails UVD;
            UVD.Name = var.second;
            UVD.Type = var.first;
            UVD.Location = glGetUniformLocation(NewProgram, var.second.c_str());
            if (!UVD.Value.has_value()) {
                UVD.Value = {};
            }
            batch_entity.uniformVariables.push_back(UVD);
        }
    }
    UnbindingBuffers();
}

void LDDrift::ShapeRender::SetValueToShader(const std::uint64_t& id, const std::string& VarName,
                                            const UniformType& value) {
    const int Location = FindActorWithId(id);
    if (Location == -1) return;
    const std::size_t batch_render_location = ShapeData[Location].BatchLocation;
    for (auto& var : BatchRenderList[batch_render_location].uniformVariables) {
        if (var.Name == VarName) {
            var.Value = value;
            return;
        }
    }
}

void LDDrift::ShapeRender::UpdateEntityDataInVRAM(const std::uint64_t& id) const {
    const auto loc = FindActorWithId(id);
    if (loc == -1) return;
    BindingBuffers();
    const auto scene = CORE_PTR->sceneManager.GetCurrentScene();
    const auto& actor = scene->GetActor(id);
    if (!actor.sRenderConfig.has_value()) return;
    const std::pmr::vector<std::float32_t> newData = actor.sRenderConfig.value()->GetRenderData().VERTICES;
    const std::size_t newDataSize = newData.size() * sizeof(std::float32_t);
    if (newDataSize == ShapeData[loc].Size)
        glBufferSubData(GL_ARRAY_BUFFER, ShapeData[loc].Offset, ShapeData[loc].Size, newData.data());
    UnbindingBuffers();
}

bool LDDrift::ShapeRender::find_entity_render_with_VSS_and_FSS(const std::string& VSS, const std::string& FSS) const {
    if (BatchRenderList.empty()) return false;
    const std::size_t last_index = BatchRenderList.size() - 1;
    return BatchRenderList[last_index].VertexShaderSource == VSS &&
        BatchRenderList[last_index].FragmentShaderSource == FSS;
}

std::optional<std::size_t> LDDrift::ShapeRender::GetLastIndexOfShapeDataArray() const {
    if (ShapeData.empty()) {
        return std::nullopt;
    }
    return ShapeData.size() - 1;
}

void LDDrift::ShapeRender::ReallocateVBOBuffer(const GLsizeiptr newSize) {
    GLuint newVBO = 0;
    glGenBuffers(1, &newVBO);
    glBindBuffer(GL_COPY_READ_BUFFER, VBO);
    glBindBuffer(GL_COPY_WRITE_BUFFER, newVBO);
    glBufferData(GL_COPY_WRITE_BUFFER, newSize, nullptr, GL_DYNAMIC_DRAW);
    if (BufferSize > 0) {
        glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, BufferSize);
    }
    const GLuint oldVBO = VBO;
    VBO = newVBO;
    glDeleteBuffers(1, &oldVBO);
    BufferCapacity = newSize;
    ConfigureVertexAttributes();
    UnbindingBuffers();
}

void LDDrift::ShapeRender::AddToBuffer(const std::pmr::vector<std::float32_t>& data) {
    if (data.size() > std::numeric_limits<GLsizeiptr>::max()) {
        throw std::overflow_error("Vertex data size exceeds GLsizeiptr maximum");
    }
    BindingBuffers();

    if (data.size() > std::numeric_limits<GLsizeiptr>::max()) {
        throw LDDrift::Except(ENGINE_PROGRAM, SHAPE_RENDER_SYSTEM,
                              std::string(OVERFLOW_ERROR_TITLE) +
                              ": data size on entity target has biggest with GLsizeiptr type variable");
    }

    const GLsizeiptr DataSize = static_cast<GLsizeiptr>(data.size()) * sizeof(float);
    glBufferSubData(GL_ARRAY_BUFFER, BufferSize, DataSize, data.data());
    BufferSize += DataSize;
    UnbindingBuffers();
}

void LDDrift::ShapeRender::BindingBuffers() const {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
}

void LDDrift::ShapeRender::CheckProgramLinkStatus(const GLuint Program) {
    GLint status;
    glGetProgramiv(Program, GL_LINK_STATUS, &status);
    if (status == GL_FALSE) {
        GLint LogLength;
        glGetProgramiv(Program, GL_INFO_LOG_LENGTH, &LogLength);
        std::string ErrorMessage(LogLength, '\0');
        glGetProgramInfoLog(Program, LogLength, nullptr, ErrorMessage.data());
        throw LDDrift::Except(OPENGL_PROGRAM, SHAPE_RENDER_SYSTEM, ErrorMessage);
    }
}

void LDDrift::ShapeRender::DeleteOpenGLPrograms(const std::size_t batch_list_location) {
    BatchRender& target_batch = BatchRenderList[batch_list_location];

    glDeleteShader(target_batch.VertexShader);
    glDeleteShader(target_batch.FragmentShader);
    glDeleteProgram(target_batch.progarm);
    target_batch.progarm = 0;
    target_batch.VertexShader = 0;
    target_batch.FragmentShader = 0;
}

void LDDrift::ShapeRender::AddShape_Base(const std::uint64_t id, const std::pmr::vector<std::float32_t>& data,
                                         const std::string& vertex_shader_source,
                                         const std::string& fragment_shader_sourc,
                                         const int view_projecttion_use_status) {
    ShapeData.push_back({.id = id});
    ReadShapeVertices& newEntity = ShapeData[ShapeData.size() - 1];
    BindingBuffers();
    const GLuint program = glCreateProgram();
    GLuint vertex_shader;
    try {
        vertex_shader = Compile(GL_VERTEX_SHADER, vertex_shader_source.c_str());
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::ErrorLog(OPENGL_PROGRAM, SHAPE_RENDER_SYSTEM,
                                  Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteProgram(program);
        RemoveShapeFromShapeDataList(id);
        return;
    }
    GLuint fragment_shader;
    try {
        fragment_shader = Compile(GL_FRAGMENT_SHADER, fragment_shader_sourc.c_str());
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::ErrorLog(OPENGL_PROGRAM, SHAPE_RENDER_SYSTEM,
                                  Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteShader(vertex_shader);
        glDeleteProgram(program);
        RemoveShapeFromShapeDataList(id);
        return;
    }

    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);

    try {
        CheckProgramLinkStatus(program);
    } catch (const LDDrift::Except& e) {
        LDDrift::Logger::ErrorLog(e.program, e.ErrorFromLocation, Log(e.message, LogType::LinkOpenGLProgramFailed));
        glDeleteShader(vertex_shader);
        glDeleteShader(fragment_shader);
        glDeleteProgram(program);
        RemoveShapeFromShapeDataList(id);
        return;
    }

    if (data.size() > std::numeric_limits<GLsizeiptr>::max()) {
        RemoveShapeFromShapeDataList(id);
        throw std::overflow_error("Vertex data size exceeds GLsizeiptr maximum");
    }

    const GLsizeiptr EntityDataSize = static_cast<GLsizeiptr>(data.size()) * sizeof(float);
    const GLsizeiptr requiredSize = BufferSize + EntityDataSize;
    const GLsizeiptr doubledSize = BufferCapacity * 2;
    const GLsizeiptr newBufferCapacity = std::ranges::max(requiredSize, doubledSize);
    if (HasInsufficientCapacity(EntityDataSize)) {
        ReallocateVBOBuffer(newBufferCapacity);
    }
    BindingBuffers();

    newEntity.Offset = BufferSize;
    newEntity.Size = EntityDataSize;
    const GLsizei entity_vertex_count = static_cast<GLsizei>(data.size()) / 7;
    BatchRender BR;
    BR.BatchShapeCount = 1;
    BR.progarm = program;
    BR.VertexShaderSource = vertex_shader_source;
    BR.FragmentShaderSource = fragment_shader_sourc;
    BR.VertexShader = vertex_shader;
    BR.FragmentShader = fragment_shader;
    BR.start = indexOfFirstVertexInVertexArray;
    BR.count = entity_vertex_count;
    BR.useViewProjection = view_projecttion_use_status;
    BatchRenderList.push_back(BR);
    newEntity.BatchLocation = BatchRenderList.size() - 1;
    AddToBuffer(data);
    indexOfFirstVertexInVertexArray += entity_vertex_count;
    UnbindingBuffers();
}

void LDDrift::ShapeRender::AddShape_Batch(const std::uint64_t id, const std::pmr::vector<std::float32_t>& data) {
    ShapeData.push_back({.id = id});
    ReadShapeVertices& newEntity = ShapeData[ShapeData.size() - 1];
    BindingBuffers();
    if (data.size() > std::numeric_limits<GLsizeiptr>::max()) {
        RemoveShapeFromShapeDataList(id);
        throw LDDrift::Except(ENGINE_PROGRAM, SHAPE_RENDER_SYSTEM,
                              std::string(OVERFLOW_ERROR_TITLE) + ": Vertex data size exceeds GLsizeiptr maximum");
    }
    const GLsizeiptr EntityDataSize = static_cast<GLsizeiptr>(data.size()) * sizeof(float);
    const GLsizeiptr requiredSize = BufferSize + EntityDataSize;
    const GLsizeiptr doubledSize = BufferCapacity * 2;
    const GLsizeiptr newBufferCapacity = std::ranges::max(requiredSize, doubledSize);
    if (HasInsufficientCapacity(EntityDataSize)) {
        ReallocateVBOBuffer(newBufferCapacity);
    }
    BindingBuffers();
    newEntity.Offset = BufferSize;
    newEntity.Size = EntityDataSize;
    const GLsizei entity_vertex_count = static_cast<GLsizei>(data.size()) / 7;
    const std::size_t entity_batch_render_list_location = BatchRenderList.size() - 1;
    newEntity.BatchLocation = entity_batch_render_list_location;
    BatchRenderList[entity_batch_render_list_location].count += entity_vertex_count;
    BatchRenderList[entity_batch_render_list_location].BatchShapeCount++;
    AddToBuffer(data);
    indexOfFirstVertexInVertexArray += entity_vertex_count;
    UnbindingBuffers();
}

std::optional<std::size_t> LDDrift::ShapeRender::GetLastIndexOfBatchrenderList() const {
    if (BatchRenderList.empty()) {
        return std::nullopt;
    }
    return BatchRenderList.size() - 1;
}

bool LDDrift::ShapeRender::IsMatchViewProjectionWithLastEntity(const int usage_viewprojection_status) const {
    const auto last_batch_index = GetLastIndexOfBatchrenderList();
    if (!last_batch_index.has_value()) {
        return false;
    }
    return BatchRenderList[last_batch_index.value()].useViewProjection == usage_viewprojection_status;
}

void LDDrift::ShapeRender::UnbindingBuffers() {
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void LDDrift::ShapeRender::RemoveShapeFromShapeDataList(const std::uint64_t id) {
    const int find_location = FindActorWithId(id);
    if (find_location == -1) return;

    const auto remove_position_iterator = ShapeData.begin() + find_location;
    ShapeData.erase(remove_position_iterator);
}

std::string LDDrift::ShapeRender::GetSystemName() {
    return SystemName;
}

LDDrift::ShapeRender::ShapeRender() = default;

LDDrift::ShapeRender::~ShapeRender() = default;
