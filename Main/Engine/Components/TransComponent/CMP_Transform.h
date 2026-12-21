// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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
            float x = 1.0f;
            float y = 1.0f;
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
