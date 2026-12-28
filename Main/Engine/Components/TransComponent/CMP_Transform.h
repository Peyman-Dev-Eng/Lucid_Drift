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

#ifndef LUCID_DRIFT_CMP_TRANSFORMER_H
#define LUCID_DRIFT_CMP_TRANSFORMER_H
#include <Angle.h>
#include <vector>
#include <VecPos2D.h>
#include <stdfloat>


namespace LDDrift
{
    class EntityComponentSystem;

    class CMP_Transform
    {
    public:
        struct Scale
        {
            std::float32_t x = 1.0f;
            std::float32_t y = 1.0f;
        };

    private:
        // main data
        Scale scale{.x = 1.0f,.y = 1.0f};
        LDDrift::Angle rotation = 0;
        LDDrift::VecPos2D translation{0, 0};

    public:
        // constructor
        CMP_Transform();
        // setter
        void SetRotation(const LDDrift::Angle& Rotation_);
        void SetScale(const Scale& Scale_);
        void SetTranslation(const LDDrift::VecPos2D& Translation_);
        // getter
        [[nodiscard]] const Scale& GetScale() const noexcept;
        [[nodiscard]] const LDDrift::VecPos2D& GetTranslation() const noexcept;
        [[nodiscard]] const LDDrift::Angle& GetRotation() const noexcept;
        // another
        [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> Calculate(const std::pmr::vector<LDDrift::VecPos2D>& pointPositions) const;
        // destructor
        ~CMP_Transform();
    };
}


#endif
