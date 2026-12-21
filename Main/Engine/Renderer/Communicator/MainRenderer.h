// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#ifndef LUCID_DRIFT_MAIN_RENDERER_H
#define LUCID_DRIFT_MAIN_RENDERER_H
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Components/SRenderComponent/CMP_SRender.h"

namespace LDDrift
{
    class Core;

    class MainRenderer
    {
    public :
        MainRenderer();
        ~MainRenderer();
        static void StaticDrawer(const std::pmr::vector<CMP_SRender*>& RenderComponents);
        [[nodiscard]] glm::mat4 UpdateViewMatrix() const;
    };
} // LDDrift

#endif
