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

#include "SceneManager.h"
#include "System/Core/Core.h"

const char* LDDrift::SceneManager::SystemName = "Scene Manager System";

LDDrift::SceneManager::SceneManager() = default;

LDDrift::SceneManager::~SceneManager() {
    for (auto& [name, scene] : scenes) {
        // The default scene is a member object, not heap allocated.
        if (scene != &defaultScene)
            delete scene;
        scene = nullptr;
    }
}

void LDDrift::SceneManager::Initialize() {
    indexOfScene = 0;
    CreateDefaultScene();
}

void LDDrift::SceneManager::CreateDefaultScene() {
    if (!scenes.empty())
        return;

    currentScene = &defaultScene;
    currentSceneName = "default";
    scenes.insert(scenes.begin(), SCENE_DATA{.name = currentSceneName, .scene = currentScene});
}

bool LDDrift::SceneManager::ChangeScene(const LDDrift::ChangeSceneMode& mode) {
    if (mode == LDDrift::ChangeSceneMode::Suddenly) {
        try {
            CORE_PTR->sceneAnimation.SuddenlyAnimation(
                scenes[indexOfScene].scene,
                scenes[(indexOfScene + 1) % scenes.size()].scene
            );
        } catch (const LDDrift::EndAnimation&) {
            updateIndexOfScene();
            currentScene = scenes[indexOfScene].scene;
            currentSceneName = scenes[indexOfScene].name;
            return true;
        } catch (const std::runtime_error& exception) {
            LDDrift::Logger::ErrorLog(
                "Engine", "Scene Manager",
                Log(std::string("scenes size: ") + std::to_string(scenes.size()) + "    ---    " + exception.what(),
                    LDDrift::LogType::ZeroDivideFailed)
            );
            return false;
        } catch (const std::exception& exception) {
            LDDrift::Logger::ErrorLog("Engine", "Scene Manager",
                                      Log(std::string("Error: ") + exception.what(), LDDrift::LogType::Null));
            return false;
        }
    } else if (mode == LDDrift::ChangeSceneMode::Smooth) {
        try {
            CORE_PTR->sceneAnimation.SmoothAnimation(
                scenes[indexOfScene].scene,
                scenes[(indexOfScene + 1) % scenes.size()].scene
            );

            const std::float32_t multiplierToShow = CORE_PTR->sceneAnimation.GetAnimationProcess();
            OOR_assert(multiplierToShow, 0, 1)
            const std::float32_t multiplierToHide = 1 - CORE_PTR->sceneAnimation.GetAnimationProcess();
            OOR_assert(multiplierToHide, 0, 1)
            scenes[indexOfScene].scene->UpdateEntitiesOfScene(multiplierToHide);
            scenes[(indexOfScene + 1) % scenes.size()].scene->UpdateEntitiesOfScene(multiplierToShow);

            LDDrift::MainRenderer::StaticDrawer(scenes[indexOfScene].scene->RenderComponents());
            LDDrift::MainRenderer::StaticDrawer(scenes[(indexOfScene + 1) % scenes.size()].scene->RenderComponents());
        } catch (const EndAnimation&) {
            updateIndexOfScene();
            currentScene = scenes[indexOfScene].scene;
            currentSceneName = scenes[indexOfScene].name;
            return true;
        } catch (const std::runtime_error& exception) {
            LDDrift::Logger::ErrorLog(
                "Engine", "Scene Manager",
                Log(std::string("scenes size: ") + std::to_string(scenes.size()) + "    ---    " + exception.what(),
                    LDDrift::LogType::ZeroDivideFailed)
            );
            return false;
        } catch (const std::exception& exception) {
            LDDrift::Logger::ErrorLog("Engine", "Scene Manager",
                                      Log(std::string("Error: ") + exception.what(), LDDrift::LogType::Null));
            return false;
        }
    }
    return false;
}

LDDrift::Scene* LDDrift::SceneManager::GetCurrentScene() const {
    return currentScene;
}

void LDDrift::SceneManager::CreateNewScene(const std::string& name) {
    if (name == "default") {
        LDDrift::Logger::WarningLog("Engine", "Scene Manager",
                                    LDDrift::Log("can not create scene with default name",
                                                 LDDrift::LogType::CreateNewSceneFailed));
        return;
    }
    if (FindScene(name)) {
        LDDrift::Logger::WarningLog("Engine", "Scene Manager",
                                    Log(std::string("scene already exists - > ( ") + name + " )",
                                        LDDrift::LogType::FoundSceneTargetSucceeded));
        return;
    }
    scenes.push_back({.name = name, .scene = new LDDrift::Scene()});
}

LDDrift::Scene* LDDrift::SceneManager::GetDefaultScene() {
    return &defaultScene;
}

std::size_t LDDrift::SceneManager::updateIndexOfScene() {
    try {
        if (scenes.empty())
            throw std::runtime_error("zero division error");
        indexOfScene = (indexOfScene + 1) % scenes.size();
    } catch (const std::runtime_error& exception) {
        LDDrift::Logger::WarningLog(
            "Engine", "Scene Manager",
            Log(std::string("scenes is empty | We were attempting to divide a number by 0. log: ") + exception.what(),
                LDDrift::LogType::ZeroDivideFailed)
        );
    } catch (const std::exception& exception) {
        LDDrift::Logger::ErrorLog("Engine", "Scene Manager",
                                  Log(std::string(exception.what()), LDDrift::LogType::Null));
    }
    return indexOfScene;
}

void LDDrift::SceneManager::DeleteScene(const std::string& name) {
    if (name == "default")
        return;

    std::size_t removeIndex = 0;
    for (const auto& [sceneName, scene] : scenes) {
        if (sceneName == name) {
            if (currentScene == scene) {
                delete scene;
                currentScene = &defaultScene;
                currentSceneName = "default";
                indexOfScene = 0;
            } else {
                delete scene;
                if (indexOfScene > removeIndex)
                    --indexOfScene;
            }
            scenes.erase(scenes.begin() + static_cast<std::ptrdiff_t>(removeIndex));
            break;
        }
        ++removeIndex;
    }
}

bool LDDrift::SceneManager::FindScene(const std::string& name) const {
    if (name.empty() || scenes.empty())
        return false;

    for (const auto& [sceneName, scene] : scenes) {
        if (sceneName == name)
            return true;
    }
    return false;
}

std::pmr::vector<std::string> LDDrift::SceneManager::GetSceneNames() const {
    std::pmr::vector<std::string> result;
    result.reserve(scenes.size());
    for (const SCENE_DATA& scene : scenes)
        result.push_back(scene.name);
    return result;
}

int LDDrift::SceneManager::GetSceneIndex(const std::string& name) const {
    int counter = 0;
    for (const auto& [sceneName, scene] : scenes) {
        if (sceneName == name)
            return counter;
        ++counter;
    }
    return -1;
}

void LDDrift::SceneManager::ChangeScene(const std::string& name) {
    std::size_t counter = 0;
    for (auto& [sceneName, scene] : scenes) {
        if (sceneName == name) {
            indexOfScene = counter;
            currentScene = scene;
            currentSceneName = name;
            break;
        }
        ++counter;
    }
}

std::string LDDrift::SceneManager::GetCurrentSceneName() const {
    if (currentScene == nullptr)
        return NULL_STRING;
    if (currentScene == &defaultScene)
        return "default";
    return currentSceneName;
}

bool LDDrift::SceneManager::HasPlayingAnimation() {
    return CORE_PTR->sceneAnimation.animation.nowPlaying;
}

void LDDrift::SceneManager::SendCurrentSceneDataToRendererSystem() const {
    const std::pmr::vector<std::string> actorNames = currentScene->GetActorNames();
    for (const auto& actorName : actorNames) {
        const auto actorInfo = currentScene->GetActor(actorName);
        if (actorInfo.sRenderConfig.has_value() && actorInfo.sRenderConfig.value()->GetActive())
            CORE_PTR->shape_render.AddActor(actorInfo.sRenderConfig.value());
    }
}

std::string LDDrift::SceneManager::GetSystemName() {
    return SystemName;
}
