// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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
        std::pmr::vector<float> VERTICES;
    };

    class CMP_SRender final
    {
    private:
        bool Active = true;
        int use_U_VIEW_PROJECTION = 1;
        std::uint64_t ID_ACTOR;
        std::pmr::vector<float> vertices;
        float ColorMultiplierOnRenderColorActor = 1.0f;

    public:
        CMP_SRender();
        ~CMP_SRender();
        void SetID(const std::uint64_t& ActorID);
        void SetColorMultiplierOnRenderColorActor(float ColorMultiplierOnRenderColorActor_ = 1.0f);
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
