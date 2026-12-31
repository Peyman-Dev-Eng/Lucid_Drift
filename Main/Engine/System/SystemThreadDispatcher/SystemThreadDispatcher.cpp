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

#include "SystemThreadDispatcher.h"

LDDrift::SystemThreadDispatcher::SystemThreadDispatcher() = default;

LDDrift::SystemThreadDispatcher::~SystemThreadDispatcher() = default;

void LDDrift::SystemThreadDispatcher::SetCorePointer(LDDrift::Core* const _core_) {
     core = _core_;
}

void LDDrift::SystemThreadDispatcher::InitIgnoringSystemList() {
    // Systems that cannot be instantiated multiple times should be uploaded as separate threads and used individually.
    // The only way to use them is in the main thread.
    // The names of systems that cannot be loaded with other threads are listed below.
    IgnoringSystem.emplace_back("Scene System");
    IgnoringSystem.emplace_back("ECS System");
}
