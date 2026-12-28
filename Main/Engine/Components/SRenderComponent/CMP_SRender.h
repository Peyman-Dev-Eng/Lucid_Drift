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
#ifndef LUCID_DRIFT_CMP_RENDER_H
#define LUCID_DRIFT_CMP_RENDER_H
#include <vector>

#include "VecCol.h"
#include "VecPos2D.h"

namespace LDDrift
{
    struct RenderData
    {
        std::uint64_t Id;
        std::pmr::vector<std::float32_t> VERTICES;
    };

    class CMP_SRender final
    {
    private:
        bool Active = true;
        int use_U_VIEW_PROJECTION = 1;
        std::uint64_t ID_ACTOR;
        std::pmr::vector<std::float32_t> vertices;
        std::float32_t ColorMultiplierOnRenderColorActor = 1.0f;

    public:
        CMP_SRender();
        ~CMP_SRender();
        void SetID(const std::uint64_t& ActorID);
        void SetColorMultiplierOnRenderColorActor(std::float32_t ColorMultiplierOnRenderColorActor_ = 1.0f);
        // This function is called first.
        void SetPoints(const std::pmr::vector<LDDrift::VecPos2D>& points); // Second stage of this function
        void SetColors(const VecCol& color); // Step three of this is a function
        void ActivateRender();
        void DeactivateRender();
        void ActivateViewProjection();
        void DeactivateViewProjection();
        [[nodiscard]] int isViewProjectionActive() const noexcept;
        [[nodiscard]] bool GetActive() const noexcept;
        [[nodiscard]] RenderData GetRenderData() const noexcept;
    };
} // LDDrift

#endif //LUCID_DRIFT_CMP_RENDER_H
