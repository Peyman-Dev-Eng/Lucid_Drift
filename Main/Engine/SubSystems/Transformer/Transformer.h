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

#ifndef LUCID_DRIFT_TRANSFORMER_H
#define LUCID_DRIFT_TRANSFORMER_H
#include <vector>
#include <VecPos2D.h>
#include <System/Window/Window.h>


namespace LDDrift
{
    namespace Actors
    {
        class Shape;
    }

    class Transformer
    {
    public:
        static int widthScreen;
        static int heightScreen;
        static int halfWidthScreen;
        static int halfHeightScreen;
        static std::pmr::vector<float> TransformToNDC_Position(const std::pmr::vector<float>&);
        static std::pmr::vector<float> TransformToGlobalPosition(const std::pmr::vector<float>&);
        static float TransformToNDC_Position(float pointPos, char posType);
        static float TransformToGlobalPosition(float pointPos, char posType);
        static LDDrift::VecPos2D TransformToNDC_Position(const LDDrift::VecPos2D&);
        static LDDrift::VecPos2D TransformToGlobalPosition(const LDDrift::VecPos2D&);
        static std::pmr::vector<LDDrift::VecPos2D> TransformToNDC_Position(const std::pmr::vector<LDDrift::VecPos2D>&);
        static std::pmr::vector<LDDrift::VecPos2D> TransformToGlobalPosition(const std::pmr::vector<LDDrift::VecPos2D>&);
    };
}

#endif
