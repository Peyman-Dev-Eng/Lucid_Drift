// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#ifndef LUCID_DRIFT_POINTHITTESTING_H
#define LUCID_DRIFT_POINTHITTESTING_H
#include <VecPos2D.h>
#include <vector>

namespace LDDrift
{
    class PointHitTesting final
    {
    private:
        static bool PointInValidRange(const LDDrift::VecPos2D&, const std::pair<LDDrift::VecPos2D, LDDrift::VecPos2D>&);

    public:
        static bool pointHitTesting(const LDDrift::VecPos2D&, const std::pmr::vector<LDDrift::VecPos2D>&);
    };
}

#endif
