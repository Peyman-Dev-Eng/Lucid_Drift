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
    std::pmr::vector<std::float32_t> vertices;
    std::size_t StartFromIndex = 0;

    for (const CMP_SRender* RenderComponent : RenderComponents) {
        auto [Id, VERTICES] = RenderComponent->GetRenderData();
        const std::size_t vertexCount = VERTICES.size() / 7;
        vertices.insert(vertices.end(), VERTICES.begin(), VERTICES.end());
        readDataFromGpu.push_back({StartFromIndex, vertexCount});
        StartFromIndex += vertexCount;
    }


    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(std::float32_t)), vertices.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(std::float32_t), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(std::float32_t), reinterpret_cast<void*>(3 * sizeof(std::float32_t)));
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
