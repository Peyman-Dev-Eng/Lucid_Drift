// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#include <stdlib.h>
#include <System/Core/Core.h>

int main() {
    LDDrift::Core core;
    core.Begin();
    core.EngineHandler();
    core.End();
    return EXIT_SUCCESS;
}
