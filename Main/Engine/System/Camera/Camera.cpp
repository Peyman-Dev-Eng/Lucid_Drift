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

#include "Camera.h"
#include <System/Core/Core.h>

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
        -rotation,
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
        -halfWidth,
        halfWidth,
        -halfHeight,
        halfHeight,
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

void LDDrift::Camera::SetTargetShape(LDDrift::Actors::Shape* targetShape_ptr) {
    shapeFollowing.targetShape = targetShape_ptr;
}

void LDDrift::Camera::FallowTargetShape() {
    if (shapeFollowing.targetShape == nullptr) {
        shapeFollowing.isEqualCameraPositionAndShapePos = false;
        return;
    }

    const LDDrift::VecPos2D& targetPosition =
        shapeFollowing.targetShape->GetOriginalPosition_global();

    const std::float32_t _deltaTime = LDDrift::func::GetDeltaTime();
    const std::float32_t step = std::max(0.0f, speed * _deltaTime);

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
