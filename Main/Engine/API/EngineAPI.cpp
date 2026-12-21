// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

#include "EngineAPI.h"
#include <System/Core/Core.h>
#include "Compile.h"

namespace {
    LDDrift::Core* core;
}

void LDDrift::EngineAPI::AfterCompileProject() {
    std::string extension;
#ifdef __linux__
    extension = ".so";
#elifdef _WIN32
    extension = ".dll";
#endif

#ifdef __linux__
    if (handle != nullptr) {
        dlclose(handle);
    }
    handle = dlopen((project_watch_tower->GetBuildFolderPath() / std::filesystem::path(
                        std::string("lib") + project_watch_tower->GetProjectName() + extension)).c_str(), RTLD_NOW);
    CTM_assert(handle != nullptr, dlerror())

    beginPlay = reinterpret_cast<BeginPlayFunction>(dlsym(handle, "BeginPlay"));
    tick = reinterpret_cast<TickFunction>(dlsym(handle, "Tick"));
    endPlay = reinterpret_cast<EndPlayFunction>(dlsym(handle, "EndPlay"));


#elifdef _WIN32
#endif
}


void LDDrift::EngineAPI::SetProjectWatchTowerPTR(LDDrift::ProjectWatchTower* PWT_PTR) {
    project_watch_tower = PWT_PTR;
}

void LDDrift::EngineAPI::DestroyEngineAPI() {
#ifdef __linux__
    if (handle != nullptr)
        dlclose(handle);
#elifdef _WIN32
    FreeLibrary(hModule);
#endif
}

bool LDDrift::EngineAPI::ChangeSceneFunction(const LDDrift::ChangeSceneMode& mode) {
    return CORE_PTR->sceneManager.ChangeScene(mode);
}

bool LDDrift::EngineAPI::AnimationIsPlayingFunction() {
    return CORE_PTR->sceneManager.HasPlayingAnimation();
}
