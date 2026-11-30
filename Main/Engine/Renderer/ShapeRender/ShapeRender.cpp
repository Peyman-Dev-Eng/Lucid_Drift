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
#include "Actors/Shapes/MainShape/Shape.h"
#include "Actors/Line/Line.h"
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

LDDrift::ShapeRender::ShapeRender(const int& widthScreen, const int& heightScreen) :
    core(nullptr), WidthScreen(widthScreen), HeightScreen(heightScreen), indexOfFirstVertexInVertexArray(0) {}

GLuint LDDrift::ShapeRender::GetProgram() const {
    return program;
}

void LDDrift::ShapeRender::SetWidthScreen(const int WS) {
    WidthScreen = WS;
}

void LDDrift::ShapeRender::SetHeightScreen(const int HS) {
    HeightScreen = HS;
}

void LDDrift::ShapeRender::Initialize() {
    this->SetVertexShaderSource();
    this->SetFragmentShaderSource();
    VertexShader = Compile(GL_VERTEX_SHADER, VertexShaderSource);
    FragmentShader = Compile(GL_FRAGMENT_SHADER, FragmentShaderSource);
    program = glCreateProgram();
    glAttachShader(program, VertexShader);
    glAttachShader(program, FragmentShader);
    glLinkProgram(program);

    // create vbo buffer
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // create vertex array
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // init uniform mat4 uViewProjection in Vertex shader source
    const LDDrift::VecPos2D viewPortSize = core->window.GetViewportSize();
    glUseProgram(program);
    const GLint viewProjectionLocation = glGetUniformLocation(program, "uViewProjection");
    const glm::mat4 viewProjection = core->camera.GetProjectionMatrix(viewPortSize.X, viewPortSize.Y) *
        core->camera.GetViewMatrix();
    glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, value_ptr(viewProjection));
}

void LDDrift::ShapeRender::AddShapeToRender(LDDrift::Actors::Shape* shape) {
    if (shapePTRs.contains(shape)) {
        return;
    }
    shapePTRs.insert(shape);
    const std::pmr::vector<LDDrift::VecCol>& vertexColor = shape->GetColorOfPoints();
    std::pmr::vector<std::float32_t> VTC = {};

    if (const bool isOutline = !shape->IsFillShape() || shape->IsHaveThickness(); isOutline == true) {
        const auto& points = shape->GetGlobalPoints();

        VTC.reserve(points.size() * 3);

        for (const LDDrift::VecPos2D& point : points) {
            VTC.push_back(point.X);
            VTC.push_back(point.Y);
            VTC.push_back(0.0f);
        }
    } else {
        if (shape->ShapeIsConvex()) {
            const LDDrift::Triangulation_S<LDDrift::ActorType::convex> triangulation(shape);
            VTC = triangulation.CreateTriangles();
        } else {
            const LDDrift::Triangulation_S<LDDrift::ActorType::concave> triangulation(shape);
            VTC = triangulation.CreateTriangles();
        }
    }
    const std::size_t vertexCount = VTC.size() / 3;
    for (std::size_t vertex = 0; vertex < vertexCount; ++vertex) {
        vertices.push_back(VTC[vertex * 3]);
        vertices.push_back(VTC[vertex * 3 + 1]);
        vertices.push_back(VTC[vertex * 3 + 2]);

        vertices.push_back(vertexColor[vertex % vertexColor.size()].R);
        vertices.push_back(vertexColor[vertex % vertexColor.size()].G);
        vertices.push_back(vertexColor[vertex % vertexColor.size()].B);
        vertices.push_back(vertexColor[vertex % vertexColor.size()].A);
    }
    howToReadShapeData.push_back({
        .drawType = shape->IsHaveThickness() || !shape->IsFillShape()
                        ? LUCID_DRIFT_SHAPE_RENDER_AS_OUTLINE
                        : LUCID_DRIFT_SHAPE_RENDER_AS_FILLED,
        .startIndex = indexOfFirstVertexInVertexArray, .count = vertexCount
    });
    indexOfFirstVertexInVertexArray += vertexCount;
}

void LDDrift::ShapeRender::SendDataToGPU() const {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(std::float32_t)), vertices.data(),
                 GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_std::float32_t, GL_FALSE, 7 * sizeof(std::float32_t), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_std::float32_t, GL_FALSE, 7 * sizeof(std::float32_t), reinterpret_cast<void*>(3 * sizeof(std::float32_t)));
    glEnableVertexAttribArray(1);
}

void LDDrift::ShapeRender::UpdateShapeData() {
    vertices.clear();
    howToReadShapeData.clear();
    indexOfFirstVertexInVertexArray = 0;
    for (LDDrift::Actors::Shape* shape : shapePTRs) {
        const std::pmr::vector<LDDrift::VecCol>& vertexColor = shape->GetColorOfPoints();
        std::pmr::vector<std::float32_t> VTC = {};
        if (shape->ShapeIsConvex()) {
            const LDDrift::Triangulation_S<LDDrift::ActorType::convex> triangulation(shape);
            VTC = triangulation.CreateTriangles();
        } else {
            const LDDrift::Triangulation_S<LDDrift::ActorType::concave> triangulation(shape);
            VTC = triangulation.CreateTriangles();
        }
        const std::size_t vertexCount = VTC.size() / 3;
        for (std::size_t vertex = 0; vertex < vertexCount; ++vertex) {
            vertices.push_back(VTC[vertex * 3]);
            vertices.push_back(VTC[vertex * 3 + 1]);
            vertices.push_back(VTC[vertex * 3 + 2]);

            vertices.push_back(vertexColor[vertex % vertexColor.size()].R);
            vertices.push_back(vertexColor[vertex % vertexColor.size()].G);
            vertices.push_back(vertexColor[vertex % vertexColor.size()].B);
            vertices.push_back(vertexColor[vertex % vertexColor.size()].A);
        }
        howToReadShapeData.push_back({
            .drawType = shape->IsHaveThickness()
                            ? LUCID_DRIFT_SHAPE_RENDER_AS_OUTLINE
                            : LUCID_DRIFT_SHAPE_RENDER_AS_FILLED,
            .startIndex = indexOfFirstVertexInVertexArray, .count = vertexCount
        });
        indexOfFirstVertexInVertexArray += vertexCount;
    }
    for (const auto& line : linePTRs) {
        const LDDrift::VecCol& lineColor = line->GetColor();
        const std::pmr::vector<LDDrift::Actors::Line::PNT>& points =
            line->GetPoints();

        constexpr int vertexCount = 6;

        vertices.push_back(points[0].Point_1.X);
        vertices.push_back(points[0].Point_1.Y);
        vertices.push_back(0.0f);
        vertices.push_back(lineColor.R);
        vertices.push_back(lineColor.G);
        vertices.push_back(lineColor.B);
        vertices.push_back(lineColor.A);

        vertices.push_back(points[0].Point_2.X);
        vertices.push_back(points[0].Point_2.Y);
        vertices.push_back(0.0f);
        vertices.push_back(lineColor.R);
        vertices.push_back(lineColor.G);
        vertices.push_back(lineColor.B);
        vertices.push_back(lineColor.A);

        vertices.push_back(points[0].Point_3.X);
        vertices.push_back(points[0].Point_3.Y);
        vertices.push_back(0.0f);
        vertices.push_back(lineColor.R);
        vertices.push_back(lineColor.G);
        vertices.push_back(lineColor.B);
        vertices.push_back(lineColor.A);

        vertices.push_back(points[1].Point_1.X);
        vertices.push_back(points[1].Point_1.Y);
        vertices.push_back(0.0f);
        vertices.push_back(lineColor.R);
        vertices.push_back(lineColor.G);
        vertices.push_back(lineColor.B);
        vertices.push_back(lineColor.A);

        vertices.push_back(points[1].Point_2.X);
        vertices.push_back(points[1].Point_2.Y);
        vertices.push_back(0.0f);
        vertices.push_back(lineColor.R);
        vertices.push_back(lineColor.G);
        vertices.push_back(lineColor.B);
        vertices.push_back(lineColor.A);

        vertices.push_back(points[1].Point_3.X);
        vertices.push_back(points[1].Point_3.Y);
        vertices.push_back(0.0f);
        vertices.push_back(lineColor.R);
        vertices.push_back(lineColor.G);
        vertices.push_back(lineColor.B);
        vertices.push_back(lineColor.A);

        howToReadShapeData.push_back({
            .drawType = LUCID_DRIFT_SHAPE_RENDER_AS_FILLED, .startIndex = indexOfFirstVertexInVertexArray,
            .count = vertexCount
        });

        indexOfFirstVertexInVertexArray += vertexCount;
    }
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

void LDDrift::ShapeRender::AddLineToRender(LDDrift::Actors::Line* line) {
    linePTRs.insert(line);
    const LDDrift::VecCol& lineColor = line->GetColor();
    const std::pmr::vector<LDDrift::Actors::Line::PNT>& points =
        line->GetPoints();

    constexpr int vertexCount = 6;

    vertices.push_back(points[0].Point_1.X);
    vertices.push_back(points[0].Point_1.Y);
    vertices.push_back(0.0f);
    vertices.push_back(lineColor.R);
    vertices.push_back(lineColor.G);
    vertices.push_back(lineColor.B);
    vertices.push_back(lineColor.A);

    vertices.push_back(points[0].Point_2.X);
    vertices.push_back(points[0].Point_2.Y);
    vertices.push_back(0.0f);
    vertices.push_back(lineColor.R);
    vertices.push_back(lineColor.G);
    vertices.push_back(lineColor.B);
    vertices.push_back(lineColor.A);

    vertices.push_back(points[0].Point_3.X);
    vertices.push_back(points[0].Point_3.Y);
    vertices.push_back(0.0f);
    vertices.push_back(lineColor.R);
    vertices.push_back(lineColor.G);
    vertices.push_back(lineColor.B);
    vertices.push_back(lineColor.A);

    vertices.push_back(points[1].Point_1.X);
    vertices.push_back(points[1].Point_1.Y);
    vertices.push_back(0.0f);
    vertices.push_back(lineColor.R);
    vertices.push_back(lineColor.G);
    vertices.push_back(lineColor.B);
    vertices.push_back(lineColor.A);

    vertices.push_back(points[1].Point_2.X);
    vertices.push_back(points[1].Point_2.Y);
    vertices.push_back(0.0f);
    vertices.push_back(lineColor.R);
    vertices.push_back(lineColor.G);
    vertices.push_back(lineColor.B);
    vertices.push_back(lineColor.A);

    vertices.push_back(points[1].Point_3.X);
    vertices.push_back(points[1].Point_3.Y);
    vertices.push_back(0.0f);
    vertices.push_back(lineColor.R);
    vertices.push_back(lineColor.G);
    vertices.push_back(lineColor.B);
    vertices.push_back(lineColor.A);

    howToReadShapeData.push_back({
        .drawType = LUCID_DRIFT_SHAPE_RENDER_AS_FILLED, .startIndex = indexOfFirstVertexInVertexArray,
        .count = vertexCount
    });

    indexOfFirstVertexInVertexArray += vertexCount;
}

void LDDrift::ShapeRender::RebuildShapes() {
    for (LDDrift::Actors::Shape* shape : shapePTRs) {
        shape->Rebuild(WidthScreen, HeightScreen);
    }
    this->UpdateShapeData();
    this->SendDataToGPU();
}

void LDDrift::ShapeRender::RemoveLineFromRender(LDDrift::Actors::Line* line) {
    linePTRs.erase(line);
}

void LDDrift::ShapeRender::RemoveShapeFromRender(LDDrift::Actors::Shape* shape) {
    shapePTRs.erase(shape);
}

void LDDrift::ShapeRender::SetCorePTR(LDDrift::Core* corePTR) {
    core = corePTR;
}

void LDDrift::ShapeRender::SetViewMatrix(const glm::mat4& view_projection) const {
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "uViewProjection"), 1, GL_FALSE, value_ptr(view_projection));
}

void LDDrift::ShapeRender::DeleteActors() {
    shapePTRs.clear();
    linePTRs.clear();
    UpdateShapeData();
    SendDataToGPU();
}

void LDDrift::ShapeRender::Add(const std::pmr::vector<LDDrift::Actors::Shape*>& shapes, const std::pmr::vector<LDDrift::Actors::Line*>& lines) {
    for (LDDrift::Actors::Line* line : lines) {
        AddLineToRender(line);
    }
    for (LDDrift::Actors::Shape* shape : shapes) {
        AddShapeToRender(shape);
    }
    UpdateShapeData();
    SendDataToGPU();
}

LDDrift::ShapeRender::~ShapeRender() = default;