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

#include "Camera.h"
#include <System/Core/Core.h>

const char* LDDrift::Camera::SystemName = "Camera System";

void LDDrift::Camera::MoveUp() {
    position.Y += (speed * LDDrift::func::GetDeltaTime());
    const auto viewProjection = core->mainRenderer.UpdateViewMatrix();
    core->shape_render.SetViewMatrix(viewProjection);
    core->textureRender.SetViewMatrix(viewProjection);
}

void LDDrift::Camera::MoveDown() {
    position.Y -= (speed * LDDrift::func::GetDeltaTime());
    const auto viewProjection = core->mainRenderer.UpdateViewMatrix();
    core->shape_render.SetViewMatrix(viewProjection);
    core->textureRender.SetViewMatrix(viewProjection);
}

void LDDrift::Camera::MoveLeft() {
    position.X -= (speed * LDDrift::func::GetDeltaTime());
    const auto viewProjection = core->mainRenderer.UpdateViewMatrix();
    core->shape_render.SetViewMatrix(viewProjection);
    core->textureRender.SetViewMatrix(viewProjection);
}

void LDDrift::Camera::MoveRight() {
    position.X += (speed * LDDrift::func::GetDeltaTime());
    const auto viewProjection = core->mainRenderer.UpdateViewMatrix();
    core->shape_render.SetViewMatrix(viewProjection);
    core->textureRender.SetViewMatrix(viewProjection);
}

LDDrift::Camera::Camera() = default;

LDDrift::Camera::~Camera() = default;

void LDDrift::Camera::InitializeCameraSystem(LDDrift::Core* corePTR) {
    core = corePTR;
    position = core->window.GetViewportSize() / 2.0f;
    rotation = 0;
    zoom = 1.0f;
    speed = 50;
}

glm::mat4 LDDrift::Camera::GetViewMatrix() const {
    glm::mat4 view(1.0f);

    view = rotate(
        view,
        static_cast<glm::float32>(-rotation),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    view = translate(
        view,
        glm::vec3(glm::vec2(-position.X, -position.Y), 0.0f)
    );

    return view;
}

glm::mat4 LDDrift::Camera::GetProjectionMatrix(const std::float32_t viewportWidth, const std::float32_t viewportHeight) const {
    const std::float32_t halfWidth =
        viewportWidth / (2.0f * zoom);

    const std::float32_t halfHeight =
        viewportHeight / (2.0f * zoom);

    return glm::ortho(
        static_cast<glm::float32_t>(-halfWidth),
        static_cast<glm::float32_t>(halfWidth),
        static_cast<glm::float32_t>(-halfHeight),
        static_cast<glm::float32_t>(halfHeight),
        -1.0f,
        1.0f
    );
}

void LDDrift::Camera::SetSpeedCamera(const std::float32_t speed_v) {
    speed = speed_v;
}

void LDDrift::Camera::AddSpeedCamera(const std::float32_t addSpeed_v) {
    speed += addSpeed_v;
}

void LDDrift::Camera::SubSpeedCamera(const std::float32_t subSpeed_v) {
    if ((speed - subSpeed_v) < 0) {
        speed = 0;
        return;
    }
    speed -= subSpeed_v;
}

void LDDrift::Camera::AddZoomCamera(const std::float32_t addZoom_v) {
    zoom += addZoom_v;
}

void LDDrift::Camera::SubZoomCamera(const std::float32_t subZoom_v) {
    if ((zoom - subZoom_v) < 0.1f) {
        zoom = 0.1f;
        return;
    }
    zoom -= subZoom_v;
}

std::float32_t LDDrift::Camera::GetSpeed() const {
    return speed;
}

std::float32_t LDDrift::Camera::GetZoom() const {
    return zoom;
}

void LDDrift::Camera::SetZoomCamera(const std::float32_t zoom_v) {
    zoom = zoom_v;
}

void LDDrift::Camera::SetTargetShape(const std::pmr::vector<LDDrift::VecPos2D>& PointPosition) {
    LDDrift::VecPos2D center = {0, 0};
    for (const auto& point : PointPosition) {
        center += position;
    }
    center /= PointPosition.size();
    shapeFollowing.TargetPoint = center;
}

void LDDrift::Camera::FallowTargetShape() {
    if (shapeFollowing.TargetPoint.has_value() == false) {
        shapeFollowing.isEqualCameraPositionAndShapePos = false;
        return;
    }

    const LDDrift::VecPos2D& targetPosition =
        shapeFollowing.TargetPoint.value();

    const std::float32_t _deltaTime = LDDrift::func::GetDeltaTime();
    const std::float32_t step = std::max(static_cast<std::float32_t>(0.0), speed * _deltaTime);

    const std::float32_t oldX = position.X;
    const std::float32_t oldY = position.Y;

    const auto moveToward = [step](std::float32_t& current, const std::float32_t target)
    {
        const std::float32_t delta = target - current;

        if (const std::float32_t distance = std::abs(delta); distance <= step) {
            current = target;
        } else if (step > 0.0f) {
            current += std::copysign(step, delta);
        }
    };

    moveToward(position.X, targetPosition.X);
    moveToward(position.Y, targetPosition.Y);

    shapeFollowing.isEqualCameraPositionAndShapePos =
        position.X == targetPosition.X &&
        position.Y == targetPosition.Y;

    if (position.X != oldX || position.Y != oldY) {
        const auto viewProjection = core->mainRenderer.UpdateViewMatrix();
        core->shape_render.SetViewMatrix(viewProjection);
        core->textureRender.SetViewMatrix(viewProjection);
    }
}

std::string LDDrift::Camera::GetSystemName() {
    return SystemName;
}
