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
