// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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
