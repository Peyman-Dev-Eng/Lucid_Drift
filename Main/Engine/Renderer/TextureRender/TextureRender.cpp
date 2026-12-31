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

#include "TextureRender.h"

#include <imgui_internal.h>
#include <typeinfo>
#include <System/Core/Core.h>
#include "Transformer.h"

const char* LDDrift::TextureRender::SystemName = "Texture Render System";

LDDrift::TextureRender::TextureRender() = default;

LDDrift::TextureRender::~TextureRender() = default;

GLuint LDDrift::TextureRender::Compile(const GLenum type, const char* const shaderSource) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &shaderSource, nullptr);
    glCompileShader(shader);
    GLint ShaderCompileStatus = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ShaderCompileStatus);
    if (ShaderCompileStatus == GL_FALSE) {
        GLint InfoLogLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &InfoLogLength);
        char InfoLog[InfoLogLength];
        glGetShaderInfoLog(shader, InfoLogLength, &InfoLogLength, InfoLog);
        throw LDDrift::Except("OpenGL", "TextureRender", std::string(InfoLog));
    }
    return shader;
}

void LDDrift::TextureRender::Initialize() {
    BufferSize = 0;
    BufferCapacity = 10 * 1024 * 1024;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    BindingBuffers();

    glBufferData(GL_ARRAY_BUFFER, BufferCapacity, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(std::float32_t), static_cast<void*>(nullptr));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(std::float32_t), reinterpret_cast<void*>(2 * sizeof(std::float32_t)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void LDDrift::TextureRender::SetCorePTR(LDDrift::Core* core_ptr) {
    core = core_ptr;
}

bool LDDrift::TextureRender::HasAvailableSize(const GLsizeiptr size) const {
    if ((BufferSize + size) < BufferCapacity) {
        return true;
    }
    return false;
}

void LDDrift::TextureRender::LoadTextureOnGPU(GLuint* TEXTURE, const int CHANNELS,
                                              const int WIDTH, const int HEIGHT,
                                              const unsigned char* const PIXELS) {
    // generate texture on v_ram
    glGenTextures(1, TEXTURE);
    // bind texture 2d on v_ram
    glBindTexture(GL_TEXTURE_2D, *TEXTURE);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    if (CHANNELS == 1) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, WIDTH, HEIGHT,
                     0, GL_RED, GL_UNSIGNED_BYTE, PIXELS);
    } else if (CHANNELS == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, WIDTH, HEIGHT,
                     0, GL_RGB, GL_UNSIGNED_BYTE, PIXELS);
    } else if (CHANNELS == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, WIDTH, HEIGHT,
                     0, GL_RGBA, GL_UNSIGNED_BYTE, PIXELS);
    } else {
        throw std::runtime_error("Unsupported image channels");
    }

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
}

void LDDrift::TextureRender::AddTexture(const CMP_TRender* const RenderComponent) {
    if (RenderComponent == nullptr) return;
    const LDDrift::TextureRenderData RenderData = RenderComponent->GetRenderData();
    if (FindTextureWithID(RenderData.ID_).has_value()) return; // input texture to add has in texture render list
    BindingBuffers();
    HowToReadTextureData.push_back({.EngineID = RenderData.ID_});
    HowToReadTextureDataFromGPUAndRender& TextureData = HowToReadTextureData[HowToReadTextureData.size() - 1];
    TextureData.Program = glCreateProgram();
    if (TextureData.Program == 0) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, TEXTURE_RENDER_SYSTEM,
                                  Log("Failed to create a shader program for the newly added texture. Texture ID: " +
                                      std::to_string(RenderData.ID_), LogType::CreateOpenGLProgramFailed));
        return;
    }
    try {
        LoadTextureOnGPU(&TextureData.OpenGL_ID, RenderData.Channels_, RenderData.Width_, RenderData.Height_,
                         RenderData.TexturePixels_);
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, TEXTURE_RENDER_SYSTEM,
                                  Log("Can not load Texture: Unsupported image channels", LogType::LoadImageFailed));
    } catch (const std::exception& e) {
        LDDrift::Logger::ErrorLog(NULL_PROGRAM, NULL_SYSTEM, Log(e.what(), LogType::Null));
    }
    TextureData.ColorMUL = RenderComponent->GetColorMultiplier();
    TextureData.EngineID = RenderData.ID_;
    TextureData.UseUViewProjection = RenderComponent->GetViewProjectionUsageStatus();
    const GLsizeiptr DataSize_Bytes = static_cast<GLsizeiptr>(RenderData.OpenGLRenderData_.size() * sizeof(std::float32_t));
    if (!HasAvailableSize(DataSize_Bytes)) {
        GLuint NewVBO = 0;
        const GLsizeiptr NewCapacity = std::ranges::max(BufferCapacity * 2, BufferCapacity + DataSize_Bytes);
        glGenBuffers(1, &NewVBO);
        glBindBuffer(GL_COPY_READ_BUFFER, VBO);
        glBindBuffer(GL_COPY_WRITE_BUFFER, NewVBO);
        glBufferData(GL_COPY_WRITE_BUFFER, NewCapacity, nullptr, GL_DYNAMIC_DRAW);
        if (BufferSize > 0)
            glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER,
                                0, 0, BufferSize);
        const GLuint OLD_VBO = VBO;
        VBO = NewVBO;
        BufferCapacity = NewCapacity;
        glDeleteBuffers(1, &OLD_VBO);

        BindingBuffers();

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(std::float32_t), static_cast<void*>(nullptr));
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(std::float32_t), reinterpret_cast<void*>(2 * sizeof(std::float32_t)));

        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
    }
    BindingBuffers();
    GLsizeiptr SaveDataInOffset;
    bool UpdateBufferSize;
    const auto FoundBufferSize = FindBufferSize(DataSize_Bytes);
    if (FreeBufferRegions.empty() || !FoundBufferSize.has_value()) {
        glBufferSubData(GL_ARRAY_BUFFER, BufferSize, DataSize_Bytes, RenderData.OpenGLRenderData_.data());
        SaveDataInOffset = BufferSize;
        UpdateBufferSize = true;
    } else {
        glBufferSubData(GL_ARRAY_BUFFER, FreeBufferRegions[FoundBufferSize.value()].Offset, DataSize_Bytes,
                        RenderData.OpenGLRenderData_.data());
        SaveDataInOffset = FreeBufferRegions[FoundBufferSize.value()].Offset;
        UseFreeBuffer(FoundBufferSize.value());
        UpdateBufferSize = false;
    }
    constexpr int FloatPerVertex = 4;
    constexpr GLsizeiptr BytesPerVertex = FloatPerVertex * sizeof(float);
    const std::size_t vertCount = RenderData.OpenGLRenderData_.size() / FloatPerVertex;
    GLuint VertexShader;
    GLuint FragmentShader;
    try {
        VertexShader = Compile(GL_VERTEX_SHADER, GetVertexShaderSource(RenderData.ID_).c_str());
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM,SHAPE_RENDER_SYSTEM,
                                  Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        return;
    }
    try {
        FragmentShader = Compile(GL_FRAGMENT_SHADER, GetFragmentShaderSource(RenderData.ID_).c_str());
    } catch (const std::runtime_error& e) {
        if (VertexShader != 0)
            glDeleteShader(VertexShader);
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM,SHAPE_RENDER_SYSTEM,
                                  Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        return;
    }
    // attach shader to new program
    glAttachShader(TextureData.Program, VertexShader);
    glAttachShader(TextureData.Program, FragmentShader);
    glLinkProgram(TextureData.Program);

    TextureData.Offset = SaveDataInOffset;
    TextureData.Size = DataSize_Bytes;
    TextureData.start = static_cast<GLint>(SaveDataInOffset / BytesPerVertex);
    TextureData.count = static_cast<GLsizei>(vertCount);
    TextureData.VertexShader = VertexShader;
    TextureData.FragmentShader = FragmentShader;

    if (UpdateBufferSize) {
        BufferSize += DataSize_Bytes;
        indexOfFirstVertexInVertexArray += static_cast<GLint>(vertCount);
    }
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

std::pmr::vector<std::pair<GLenum, std::string>> LDDrift::TextureRender::GetUniformVariableNames(
    const GLuint program) {
    std::pmr::vector<std::pair<GLenum, std::string>> uniforms;
    GLint UniformCount;
    glGetProgramiv(program, GL_ACTIVE_UNIFORMS, &UniformCount);
    for (std::size_t UniformVar = 0; UniformVar < UniformCount; ++UniformVar) {
        std::pair<GLenum, std::string> UniformData;
        char VarName[32];
        GLenum Type;
        GLsizei Length = 0;
        GLint Size = 0;
        glGetActiveUniform(program, UniformVar, sizeof(VarName), &Length, &Size, &Type, VarName);
        UniformData.first = Type;
        UniformData.second = VarName;
        uniforms.push_back(UniformData);
    }
    return uniforms;
}

void LDDrift::TextureRender::Render() const {
    if (HowToReadTextureData.empty()) return;
    BindingBuffers();

    const LDDrift::VecPos2D ViewportSize = core->window.GetViewportSize();
    for (const auto& TextureData : HowToReadTextureData) {
        glUseProgram(TextureData.Program);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,TextureData.OpenGL_ID);
        for (const auto& UniformVars : TextureData.uniformVariables) {
            if (UniformVars.Value.has_value() && UniformVars.type == GL_FLOAT) {
                glUniform1f(UniformVars.Location, std::get<float>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_FLOAT_VEC2) {
                glUniform2fv(UniformVars.Location, 1, value_ptr(std::get<glm::vec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_FLOAT_VEC3) {
                glUniform3fv(UniformVars.Location, 1, value_ptr(std::get<glm::vec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_FLOAT_VEC4) {
                glUniform4fv(UniformVars.Location, 1, value_ptr(std::get<glm::vec4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_INT) {
                glUniform1i(UniformVars.Location, std::get<int>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_INT_VEC2) {
                glUniform2iv(UniformVars.Location, 1, value_ptr(std::get<glm::ivec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_INT_VEC3) {
                glUniform3iv(UniformVars.Location, 1, value_ptr(std::get<glm::ivec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_INT_VEC4) {
                glUniform4iv(UniformVars.Location, 1, value_ptr(std::get<glm::ivec4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_BOOL) {
                glUniform1i(UniformVars.Location, std::get<bool>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_BOOL_VEC2) {
                const auto& Value = std::get<glm::bvec2>(UniformVars.Value.value());
                const GLint Data[] = {Value.x, Value.y};
                glUniform2iv(UniformVars.Location, 1, Data);
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_BOOL_VEC3) {
                const auto& Value = std::get<glm::bvec3>(UniformVars.Value.value());
                const GLint Data[] = {Value.x, Value.y, Value.z};
                glUniform3iv(UniformVars.Location, 1, Data);
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_BOOL_VEC4) {
                const auto& Value = std::get<glm::bvec4>(UniformVars.Value.value());
                const GLint Data[] = {Value.x, Value.y, Value.z, Value.w};
                glUniform4iv(UniformVars.Location, 1, Data);
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_FLOAT_MAT2) {
                glUniformMatrix2fv(UniformVars.Location, 1, GL_FALSE,
                                   value_ptr(std::get<glm::mat2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_FLOAT_MAT3) {
                glUniformMatrix3fv(UniformVars.Location, 1, GL_FALSE,
                                   value_ptr(std::get<glm::mat3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_FLOAT_MAT4) {
                glUniformMatrix4fv(UniformVars.Location, 1, GL_FALSE,
                                   value_ptr(std::get<glm::mat4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_DOUBLE) {
                glUniform1d(UniformVars.Location, std::get<double>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_DOUBLE_VEC2) {
                glUniform2dv(UniformVars.Location, 1, value_ptr(std::get<glm::dvec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_DOUBLE_VEC3) {
                glUniform3dv(UniformVars.Location, 1, value_ptr(std::get<glm::dvec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_DOUBLE_VEC4) {
                glUniform4dv(UniformVars.Location, 1, value_ptr(std::get<glm::dvec4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_UNSIGNED_INT) {
                glUniform1ui(UniformVars.Location, std::get<unsigned int>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_UNSIGNED_INT_VEC2) {
                glUniform2uiv(UniformVars.Location, 1, value_ptr(std::get<glm::uvec2>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_UNSIGNED_INT_VEC3) {
                glUniform3uiv(UniformVars.Location, 1, value_ptr(std::get<glm::uvec3>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_UNSIGNED_INT_VEC4) {
                glUniform4uiv(UniformVars.Location, 1, value_ptr(std::get<glm::uvec4>(UniformVars.Value.value())));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_SAMPLER_2D) {
                glUniform1i(UniformVars.Location, std::get<int>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_UNSIGNED_INT_SAMPLER_2D) {
                glUniform1i(UniformVars.Location, std::get<unsigned int>(UniformVars.Value.value()));
            } else if (UniformVars.Value.has_value() && UniformVars.type == GL_INT_SAMPLER_2D) {
                glUniform1i(UniformVars.Location, std::get<int>(UniformVars.Value.value()));
            }
        }
        const GLint SamplerLocation = glGetUniformLocation(TextureData.Program, "texture_Sampler");

        if (SamplerLocation != -1) {
            glUniform1i(SamplerLocation, 0);
        }
        glUniform1i(glGetUniformLocation(TextureData.Program, "use_VIEW_PROJECTION"), TextureData.UseUViewProjection);
        glUniformMatrix4fv(glGetUniformLocation(TextureData.Program, "U_VIEW_PROJECTION"),
                           1, false, value_ptr(ViewMatrix));
        glUniform2fv(glGetUniformLocation(TextureData.Program, "viewportSize"), 1,
                     value_ptr(glm::vec2(ViewportSize.X, ViewportSize.Y)));
        glDrawArrays(GL_TRIANGLE_FAN, TextureData.start, TextureData.count);
    }
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void LDDrift::TextureRender::SetViewMatrix(const glm::mat4& view_matrix) {
    ViewMatrix = view_matrix;
}

void LDDrift::TextureRender::RemoveTexture(const std::uint64_t TextureID) {
    const auto FoundResult = FindTextureWithID(TextureID);
    if (!FoundResult.has_value()) {
        return;
    }
    BindingBuffers();
    const auto FoundResult_DifferenceVectorIteratorType =
        static_cast<std::pmr::vector<HowToReadTextureDataFromGPUAndRender>::difference_type>(FoundResult.value());
    glDeleteTextures(1, &HowToReadTextureData[FoundResult.value()].OpenGL_ID);
    core->idGenerator.DeactivateID(TextureID);
    const GLsizeiptr RemovedOffset = HowToReadTextureData[FoundResult.value()].Offset;
    const GLsizeiptr RemovedSize = HowToReadTextureData[FoundResult.value()].Size;
    HowToReadTextureData.erase(HowToReadTextureData.begin() + FoundResult_DifferenceVectorIteratorType);
    constexpr float ClearValue = 0.0f;
    glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32F, RemovedOffset, RemovedSize,
                         GL_RED,GL_FLOAT, &ClearValue);
    FreeBufferRegions.push_back(FreeBufferRegion{.Offset = RemovedOffset, .Size = RemovedSize});
}

std::optional<std::size_t> LDDrift::TextureRender::FindTextureWithID(const std::uint64_t TextureID) const {
    std::size_t index = 0;
    for (const auto& texture : HowToReadTextureData) {
        if (texture.EngineID == TextureID) {
            return index;
        }
        ++index;
    }
    return std::nullopt;
}

GLuint LDDrift::TextureRender::GetOpenGLTextureID(const std::uint64_t EngineTextureID) const {
    const auto FoundResult = FindTextureWithID(EngineTextureID);
    if (!FoundResult.has_value()) {
        return 0;
    }
    return HowToReadTextureData[FoundResult.value()].OpenGL_ID;
}

std::optional<std::size_t> LDDrift::TextureRender::FindBufferSize(const GLsizeiptr size) const {
    std::size_t index = 0;
    for (const auto& FreeBuffer : FreeBufferRegions) {
        if (FreeBuffer.Size >= size) {
            return index;
        }
        ++index;
    }
    return std::nullopt;
}

void LDDrift::TextureRender::UseFreeBuffer(const std::size_t index) {
    OOR_assert(index, 0, FreeBufferRegions.size() - 1)
    FreeBufferRegions.erase(
        FreeBufferRegions.begin() + static_cast<std::pmr::vector<FreeBufferRegion>::difference_type>(index));
}

void LDDrift::TextureRender::UploadNewTextureData(const std::uint64_t TextureID,
                                                  const std::pmr::vector<std::float32_t>& NewData) const {
    BindingBuffers();
    std::optional<std::size_t> TextureDataIndex = std::nullopt;
    for (std::size_t dataIndex = 0; dataIndex < HowToReadTextureData.size(); ++dataIndex) {
        if (HowToReadTextureData[dataIndex].EngineID == TextureID) {
            TextureDataIndex = dataIndex;
            break;
        }
    }
    if (TextureDataIndex.has_value()) {
        const std::size_t Index = TextureDataIndex.value();
        glBufferSubData(GL_ARRAY_BUFFER, HowToReadTextureData[Index].Offset,
                        HowToReadTextureData[Index].Size, NewData.data());
    }
}

std::string LDDrift::TextureRender::GetVertexShaderSource(const std::uint64_t id) const {
    constexpr const char* VertexShaderSource_Default =
        "#version 460 core\n"
        "layout (location = 0) in vec2 position;\n"
        "layout (location = 1) in vec2 texCoord;\n"
        "out vec2 outColor;\n"
        "uniform int use_VIEW_PROJECTION = 1;\n" // 0 = false | 1 = true
        "uniform mat4 U_VIEW_PROJECTION;\n"
        "uniform vec2 viewportSize;\n"
        "void main() {\n"
        "    if (use_VIEW_PROJECTION == 1) {\n"
        "        gl_Position = U_VIEW_PROJECTION * vec4(position, 0.0, 1.0);\n"
        "    } else {\n"
        "        float HalfWidth = viewportSize.x / 2.0;\n"
        "        float HalfHeight = viewportSize.y / 2.0;\n"
        "        vec2 RPosition;"
        "        RPosition.x = (position.x - HalfWidth) / HalfWidth;\n"
        "        RPosition.y = (position.y - HalfHeight) / HalfHeight;\n"
        "        gl_Position = vec4(RPosition, 0.0, 1.0);\n"
        "    }"
        "    outColor = texCoord;\n"
        "}";
    for (const auto& texture : HowToReadTextureData) {
        if (texture.EngineID == id) {
            const auto shader = core->entityShaderSourceManager.GetShaderSource(id, ShaderSourceType::VertexShader);
            if (shader.has_value()) {
                return shader.value();
            }
            return VertexShaderSource_Default;
        }
    }
    return VertexShaderSource_Default;
}

std::string LDDrift::TextureRender::GetFragmentShaderSource(const std::uint64_t id) const {
    constexpr const char* FragmentShaderSource_Default =
        "#version 460 core\n"
        "in vec2 outColor;\n"
        "uniform sampler2D texture_Sampler;\n"
        "out vec4 fragColor;\n"
        "uniform vec4 colorMultiplier = vec4(1.0, 1.0, 1.0, 1.0);\n"
        "void main() {\n"
        "    vec4 texColor = texture(texture_Sampler, outColor);\n"
        "    fragColor = vec4(texColor.rgb * colorMultiplier.rgb, texColor.a);\n"
        "}";
    for (const auto& texture : HowToReadTextureData) {
        if (texture.EngineID == id) {
            const auto shader = core->entityShaderSourceManager.GetShaderSource(id, ShaderSourceType::FragmentShader);
            if (shader.has_value()) {
                return shader.value();
            }
            return FragmentShaderSource_Default;
        }
    }
    return FragmentShaderSource_Default;
}

void LDDrift::TextureRender::UpdateShaderSourceFromID(const std::uint64_t id) {
    const auto FoundLocation = FindTextureWithID(id);
    if (!FoundLocation.has_value()) return;
    const std::string VertexShaderSource_New = GetVertexShaderSource(id);
    const std::string FragmentShaderSource_New = GetFragmentShaderSource(id);
    BindingBuffers();
    GLuint Program_New = glCreateProgram();
    if (Program_New == 0) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, TEXTURE_RENDER_SYSTEM,
                                  Log("can not create new program for to program of texture ( id: " + std::to_string(id)
                                      + " ) ", LogType::CreateOpenGLProgramFailed));
        return;
    }
    GLuint VertexShader_New;
    GLuint FragmentShader_New;
    try {
        VertexShader_New = Compile(GL_VERTEX_SHADER, VertexShaderSource_New.c_str());
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, TEXTURE_RENDER_SYSTEM,
                                  Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        return;
    }
    try {
        FragmentShader_New = Compile(GL_FRAGMENT_SHADER, FragmentShaderSource_New.c_str());
    } catch (const std::runtime_error& e) {
        if (VertexShader_New != 0)
            glDeleteShader(VertexShader_New);
            LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, TEXTURE_RENDER_SYSTEM,
                                      Log(e.what(), LogType::CompileOpenGLShaderSourceFailed));
        glDeleteProgram(Program_New);
        return;
    }
    glAttachShader(Program_New, VertexShader_New);
    glAttachShader(Program_New, FragmentShader_New);
    glLinkProgram(Program_New);
    GLint Success = GL_FALSE;
    glGetProgramiv(Program_New, GL_LINK_STATUS, &Success);
    if (Success == GL_FALSE) {
        GLint LogLength;
        glGetProgramiv(Program_New, GL_INFO_LOG_LENGTH, &LogLength);
        std::string ErrorMessage(LogLength, '\0');
        glGetProgramInfoLog(Program_New, LogLength, nullptr, ErrorMessage.data());
        LDDrift::Logger::ErrorLog(ENGINE_PROGRAM, SHAPE_RENDER_SYSTEM,
                                  Log(ErrorMessage, LogType::LinkOpenGLProgramFailed));
        glDeleteShader(VertexShader_New);
        glDeleteShader(FragmentShader_New);
        glDeleteProgram(Program_New);
    } else {
        HowToReadTextureDataFromGPUAndRender& target = HowToReadTextureData[FoundLocation.value()];
        glDeleteProgram(target.Program);
        target.Program = Program_New;
        target.VertexShader = VertexShader_New;
        target.FragmentShader = FragmentShader_New;
        target.uniformVariables.clear();
        const auto VariableNames = GetUniformVariableNames(target.Program);
        for (const auto& var : VariableNames) {
            GLSL_SHADER_PROGRAM_UNIFORM_VARIABLE GSPUV;
            GSPUV.name = var.second;
            GSPUV.type = var.first;
            GSPUV.Location = glGetUniformLocation(target.Program, var.second.c_str());
            if (!GSPUV.Value.has_value()) {
                GSPUV.Value = {};
            }
            target.uniformVariables.push_back(GSPUV);
        }
    }
}

void LDDrift::TextureRender::SetValueToShader(const std::uint64_t id, const std::string& VarName,
                                              const UniformType& value) {
    const auto& FoundLocation = FindTextureWithID(id);
    if (!FoundLocation.has_value()) return;
    auto& target = HowToReadTextureData[FoundLocation.value()];
    for (auto& var : target.uniformVariables) {
        if (var.name == VarName) {
            var.Value = value;
            return;
        }
    }
}


void LDDrift::TextureRender::ReloadShaders() {
    for (const auto& texture : HowToReadTextureData) {
        UpdateShaderSourceFromID(texture.EngineID);
    }
}

void LDDrift::TextureRender::ValidateViewProjection(const std::uint64_t id, const int status) {
    const auto FoundLocation = FindTextureWithID(id);
    if (!FoundLocation.has_value()) return;
    HowToReadTextureData[FoundLocation.value()].UseUViewProjection = status;
}

void LDDrift::TextureRender::BindingBuffers() const {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
}

void LDDrift::TextureRender::UnbindingBuffers() {
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

std::string LDDrift::TextureRender::GetSystemName() {
    return SystemName;
}
