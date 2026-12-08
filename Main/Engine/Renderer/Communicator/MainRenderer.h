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

#ifndef LUCID_DRIFT_MAIN_RENDERER_H
#define LUCID_DRIFT_MAIN_RENDERER_H
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Actors/Texture/Texture.h"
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
        static void StaticDrawer(const std::pmr::vector<LDDrift::Actors::Texture*>& textures);
        [[nodiscard]] glm::mat4 UpdateViewMatrix() const;
    };
} // LDDrift

#endif
