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

#ifndef LUCID_DRIFT_ENGINE_API_H
#define LUCID_DRIFT_ENGINE_API_H
#if defined(_WIN32)
#if defined(LD_PLUGIN_BUILD)
#define LD_PLUGIN_API __declspec(dllexport)
#else
#define LD_PLUGIN_API
#endif
#else
#define LD_PLUGIN_API __attribute__((visibility("default")))
#endif
#ifdef __linux__
#include <dlfcn.h>
#elifdef _WIN32
#include <windows.h>
#endif
#include <functions.h>
namespace LDDrift
{
    class ProjectWatchTower;
    enum class ChangeSceneMode : unsigned int;
}
namespace LDDrift::EngineAPI
{
    inline LDDrift::ProjectWatchTower* project_watch_tower = nullptr;
    using BeginPlayFunction = void (*)();
    using TickFunction = void (*)(std::float32_t);
    using EndPlayFunction = void (*)();


    inline BeginPlayFunction beginPlay;
    inline TickFunction tick;
    inline EndPlayFunction endPlay;


#ifdef __linux__
    inline void* handle = nullptr;
#endif
#ifdef _WIN32
    inline HMODULE hModule;
#endif
    void AfterCompileProject();
    void SetProjectWatchTowerPTR(LDDrift::ProjectWatchTower* PWT_PTR);

    extern "C" {
    LD_PLUGIN_API void BeginPlay();
    LD_PLUGIN_API void Tick(std::float32_t deltaTime);
    LD_PLUGIN_API void EndPlay();
    }
    void DestroyEngineAPI();

    // user functions
    bool ChangeSceneFunction(const LDDrift::ChangeSceneMode& mode);
    bool AnimationIsPlayingFunction();

}

#endif
