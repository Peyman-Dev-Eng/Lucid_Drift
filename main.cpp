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

#include <stdlib.h>
#include <System/Core/Core.h>

int main() {
    std::pmr::vector<LDDrift::VecPos2D> lineseg1 = {
        {0, 4},
        {0, 4}
    };

    std::pmr::vector<LDDrift::VecPos2D> lineseg2 = {
        {5, 4},
        {5, 4}
    };

    const bool result = LDDrift::CollisionDetection::HasCollide_LineSgementCollisionDetectionAlgorithm(lineseg1, lineseg2);
    if (result) std::cout << "collide" << std::endl;
    else std::cout << "not collide" << std::endl;
    LDDrift::Core core;
    core.Begin();
    core.EngineHandler();
    core.End();
    return EXIT_SUCCESS;
}
