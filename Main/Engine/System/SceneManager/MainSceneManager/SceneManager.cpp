// Copyright (C) 2026 Peyman
//
// This file is part of Lucid Drift.
// Lucid Drift is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published
// by the Free Software Foundation, either version 3 of the License,
// or (at your option) any later version.
// This software is distributed without any warranty.
// See the LICENSE file for the full license text.
// See ADDITIONAL-TERMS.md for additional terms under GPL-3.0 Section 7.

#include "SceneManager.h"
#include "System/Core/Core.h"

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

            const float multiplierToShow = CORE_PTR->sceneAnimation.GetAnimationProcess();
            OOR_assert(multiplierToShow, 0, 1)
            const float multiplierToHide = 1 - CORE_PTR->sceneAnimation.GetAnimationProcess();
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
