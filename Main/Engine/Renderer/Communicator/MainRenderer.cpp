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

#include "MainRenderer.h"
#include <System/Core/Core.h>

LDDrift::MainRenderer::MainRenderer() = default;

LDDrift::MainRenderer::~MainRenderer() = default;

glm::mat4 LDDrift::MainRenderer::UpdateViewMatrix() const {
    const LDDrift::VecPos2D viewPortSize = CORE_PTR->window.GetViewportSize();
    const glm::mat4 viewProjection =
        CORE_PTR->camera.GetProjectionMatrix(viewPortSize.X, viewPortSize.Y) * CORE_PTR->camera.GetViewMatrix();
    return viewProjection;
}

void LDDrift::MainRenderer::StaticDrawer(const std::pmr::vector<LDDrift::CMP_SRender*>& RenderComponents) {
    const char* const vertexShaderSource = R"(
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
    const char* const fragmentShaderSource = R"(
    #version 460 core
    in vec4 outColor;
    out vec4 fragColor;
    void main() {
        fragColor = outColor;
    }
)";
    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    const GLuint program = glCreateProgram();

    const GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glCompileShader(vertexShader);

    const GLuint fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(fragShader);

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragShader);
    glLinkProgram(program);
    glDeleteShader(vertexShader);
    glDeleteShader(fragShader);

    // init uniform mat4 uViewProjection in Vertex shader source
    const LDDrift::VecPos2D viewPortSize = CORE_PTR->window.GetViewportSize();
    glUseProgram(program);
    const GLint viewProjectionLocation = glGetUniformLocation(program, "uViewProjection");
    const glm::mat4 viewProjection = CORE_PTR->camera.GetProjectionMatrix(viewPortSize.X, viewPortSize.Y) *
        CORE_PTR->camera.GetViewMatrix();
    glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, value_ptr(viewProjection));

    std::pmr::vector<std::pair<std::size_t, std::size_t>> readDataFromGpu;
    std::pmr::vector<float> vertices;
    std::size_t StartFromIndex = 0;

    for (const CMP_SRender* RenderComponent : RenderComponents) {
        auto [Id, VERTICES] = RenderComponent->GetRenderData();
        const std::size_t vertexCount = VERTICES.size() / 7;
        vertices.insert(vertices.end(), VERTICES.begin(), VERTICES.end());
        readDataFromGpu.push_back({StartFromIndex, vertexCount});
        StartFromIndex += vertexCount;
    }


    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(float)), vertices.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    if (const std::size_t readDataSize = readDataFromGpu.size();
        readDataSize != 0) {
        glUseProgram(program);
        for (std::size_t vertex = 0; vertex < readDataSize; ++vertex) {
            glDrawArrays(GL_TRIANGLES, readDataFromGpu[vertex].first, readDataFromGpu[vertex].second);
        }
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(program);
}
