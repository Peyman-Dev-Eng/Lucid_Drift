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
#ifndef LUCID_DRIFT_CMP_RENDER_H
#define LUCID_DRIFT_CMP_RENDER_H
#include <vector>

#include "VecCol.h"
#include "VecPos2D.h"

namespace LDDrift
{
    class CMP_Render
    {
    private:
        std::pmr::vector<float> vertices;
        float ColorMultiplierOnRenderColorActor = 1.0f;

    public:
        CMP_Render();
        ~CMP_Render();
        void SetColorMultiplierOnRenderColorActor(float ColorMultiplierOnRenderColorActor_ = 1.0f); // This function is called first.
        void SetPoints(const std::pmr::vector<LDDrift::VecPos2D>& points); // Second stage of this function
        void SetColors(const std::pmr::vector<LDDrift::VecCol>& colors); // Step three of this is a function
        [[nodiscard]] std::pmr::vector<float> GetRenderData() const noexcept;
    };
} // LDDrift

#endif //LUCID_DRIFT_CMP_RENDER_H
