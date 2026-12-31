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

#ifndef LUCID_DRIFT_CAMERA_H
#define LUCID_DRIFT_CAMERA_H
#include <VecPos2D.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <stdfloat>

namespace LDDrift
{
    class Core;

    class Camera
    {
    private:
        struct ShapeFollowing
        {
            std::optional<LDDrift::VecPos2D> TargetPoint;
            bool isEqualCameraPositionAndShapePos = false;
        };

        static const char* SystemName;

        ShapeFollowing shapeFollowing;

        LDDrift::Core* core = nullptr;
        LDDrift::VecPos2D position;
        std::float32_t rotation = 0.0f; // In radians
        std::float32_t zoom = 1;
        std::float32_t speed = 10;

    public:
        Camera();
        ~Camera();
        void FallowTargetShape();
        void SetTargetShape(const std::pmr::vector<LDDrift::VecPos2D>& PointPosition);
        void SetSpeedCamera(std::float32_t speed_v);
        void SetZoomCamera(std::float32_t zoom_v);
        void AddZoomCamera(std::float32_t addZoom_v);
        void SubZoomCamera(std::float32_t subZoom_v);
        void AddSpeedCamera(std::float32_t addSpeed_v);
        void SubSpeedCamera(std::float32_t subSpeed_v);
        void InitializeCameraSystem(LDDrift::Core* corePTR);
        [[nodiscard]] glm::mat4 GetViewMatrix() const;
        [[nodiscard]] glm::mat4 GetProjectionMatrix(std::float32_t viewportWidth, std::float32_t viewportHeight) const;
        [[nodiscard]] std::float32_t GetZoom() const;
        [[nodiscard]] std::float32_t GetSpeed() const;
        void MoveUp();
        void MoveDown();
        void MoveLeft();
        void MoveRight();
        static std::string GetSystemName();
    };
} // LDDrift

#endif
