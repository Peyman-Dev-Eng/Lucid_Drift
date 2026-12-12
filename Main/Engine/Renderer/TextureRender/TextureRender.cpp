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

#include "TextureRender.h"
#include <System/Core/Core.h>

#include "Transformer.h"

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

void LDDrift::TextureRender::SetVertexShaderSource() {
    VertexShaderSource =
        "#version 460 core\n"
        "layout (location = 0) in vec2 position;\n"
        "layout (location = 1) in vec2 texCoord;\n"
        "out vec2 outColor;\n"
        "uniform int use_VIEW_PROJECTION;\n" // 0 = false | 1 = true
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
}

void LDDrift::TextureRender::SetFragmentShaderSource() {
    FragmentShaderSource =
        "#version 460 core\n"
        "in vec2 outColor;\n"
        "uniform sampler2D texture_Sampler;\n"
        "out vec4 fragColor;\n"
        "uniform vec4 colorMultiplier;\n"
        "void main() {\n"
        "    vec4 texColor = texture(texture_Sampler, outColor);\n"
        "    fragColor = vec4(texColor.rgb * colorMultiplier.rgb, texColor.a);\n"
        "}";
}

void LDDrift::TextureRender::Initialize() {
    SetVertexShaderSource();
    SetFragmentShaderSource();

    BufferSize = 0;
    BufferCapacity = 10 * 1024 * 1024;

    try {
        VertexShader = Compile(GL_VERTEX_SHADER, VertexShaderSource);
    } catch (const LDDrift::Except& e) {
        LDDrift::Logger::ErrorLog(e.program, e.ErrorFromLocation,
                                  Log(e.message, LDDrift::LogType::CompileOpenGLShaderSourceFailed));
        char yesOrNo = '.';
        while (yesOrNo != 'y' && yesOrNo != 'Y' && yesOrNo != 'n' && yesOrNo != 'N') {
            std::cerr <<
                "Do you want to continue? (Under these conditions, the texture rendering system might not function correctly or as you intend.) (y/n): ";
            std::cin >> yesOrNo;
            if (yesOrNo == 'n' || yesOrNo == 'N') {
                std::cerr << "we are sorry!" << std::endl;
                exit(-1);
            }
        }
    }

    try {
        FragmentShader = Compile(GL_FRAGMENT_SHADER, FragmentShaderSource);
    } catch (const LDDrift::Except& e) {
        LDDrift::Logger::ErrorLog(e.program, e.ErrorFromLocation,
                                  Log(e.message, LDDrift::LogType::CompileOpenGLShaderSourceFailed));
        char yesOrNo = '.';
        while (yesOrNo != 'y' && yesOrNo != 'Y' && yesOrNo != 'n' && yesOrNo != 'N') {
            std::cerr <<
                "Do you want to continue? (Under these conditions, the texture rendering system might not function correctly or as you intend.) (y/n): ";
            std::cin >> yesOrNo;
            if (yesOrNo == 'n' || yesOrNo == 'N') {
                std::cerr << "we are sorry!" << std::endl;
                exit(-1);
            }
        }
    }
    program = glCreateProgram();
    glAttachShader(program, VertexShader);
    glAttachShader(program, FragmentShader);
    glLinkProgram(program);
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);

    GLint ProgramLinkStatus = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ProgramLinkStatus);

    if (ProgramLinkStatus == GL_FALSE) {
        GLint InfoLogLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &InfoLogLength);
        char InfoLog[InfoLogLength];
        glGetProgramInfoLog(program, InfoLogLength, &InfoLogLength, InfoLog);
        throw LDDrift::Except("OpenGL", "TextureRender", std::string(InfoLog));
    }


    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    const LDDrift::VecPos2D viewPortSize = core->window.GetViewportSize();
    glUseProgram(program);
    const GLint viewProjectionLocation = glGetUniformLocation(program, "U_VIEW_PROJECTION");
    const glm::mat4 viewProjection = core->camera.GetProjectionMatrix(viewPortSize.X, viewPortSize.Y) *
        core->camera.GetViewMatrix();
    glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, value_ptr(viewProjection));

    glBufferData(GL_ARRAY_BUFFER, BufferCapacity, nullptr, GL_DYNAMIC_DRAW);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), static_cast<void*>(nullptr));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void*>(2 * sizeof(float)));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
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
    HowToReadTextureDataFromGPUAndRender TextureData;
    const LDDrift::TextureRenderData RenderData = RenderComponent->GetRenderData();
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
    const GLsizeiptr DataSize_Bytes = static_cast<GLsizeiptr>(RenderData.OpenGLRenderData_.size() * sizeof(float));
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

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), static_cast<void*>(nullptr));
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void*>(2 * sizeof(float)));

        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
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
    TextureData.Offset = SaveDataInOffset;
    TextureData.Size = DataSize_Bytes;
    TextureData.start = static_cast<GLint>(SaveDataInOffset / BytesPerVertex);
    TextureData.count = static_cast<GLsizei>(vertCount);

    if (UpdateBufferSize) {
        BufferSize += DataSize_Bytes;
        indexOfFirstVertexInVertexArray += static_cast<GLint>(vertCount);
    }

    HowToReadTextureData.push_back(TextureData);
}

void LDDrift::TextureRender::Render() const {
    if (HowToReadTextureData.empty()) return;
    glUseProgram(program);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    const LDDrift::VecPos2D viewportSize = core->window.GetViewportSize();
    glUniform2fv(glGetUniformLocation(program, "viewportSize"), 1,
                 value_ptr(glm::vec2{viewportSize.X, viewportSize.Y}));
    for (const auto& TextureData : HowToReadTextureData) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, TextureData.OpenGL_ID);
        glUniform1i(glGetUniformLocation(program, "texture_Sampler"), 0);
        glUniform4fv(glGetUniformLocation(program, "colorMultiplier"), 1, value_ptr(glm::vec4{
                         TextureData.ColorMUL.R, TextureData.ColorMUL.G, TextureData.ColorMUL.B, TextureData.ColorMUL.A
                     }));
        glUniform1i(glGetUniformLocation(program, "use_VIEW_PROJECTION"), TextureData.UseUViewProjection);
        glDrawArrays(GL_TRIANGLE_FAN, TextureData.start, TextureData.count);
    }
}

void LDDrift::TextureRender::SetViewMatrix(const glm::mat4& view_matrix) const {
    glUseProgram(program);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glUniformMatrix4fv(glGetUniformLocation(program, "U_VIEW_PROJECTION"), 1, GL_FALSE, value_ptr(view_matrix));
}

void LDDrift::TextureRender::RemoveTexture(const std::uint64_t TextureID) {
    const auto FoundResult = FindTextureWithID(TextureID);
    if (!FoundResult.has_value()) {
        return;
    }
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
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
                                                  const std::pmr::vector<float>& NewData) const {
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
