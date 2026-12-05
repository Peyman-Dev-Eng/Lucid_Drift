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
        delete scene;
        scene = nullptr;
    }
}

void LDDrift::SceneManager::Initialize() {
    indexOfScene = 0;
    CreateDefaultScene();
}

void LDDrift::SceneManager::CreateDefaultScene() {
    if (!scenes.empty()) {
        return;
    }
    currentScene = &defaultScene;
    currentSceneName = "default";
    scenes.insert(scenes.begin(), SCENE_DATA{.name = currentSceneName, .scene = currentScene});
}

bool LDDrift::SceneManager::ChangeScene(const LDDrift::ChangeSceneMode& mode) {
    if (mode == LDDrift::ChangeSceneMode::Suddenly) {
        try {
            CORE_PTR->sceneAnimation.SuddenlyAnimation(scenes[indexOfScene].scene,
                                                       scenes[(indexOfScene + 1) % scenes.size()].scene);
        } catch (const LDDrift::EndAnimation& e) {
            updateIndexOfScene();
            currentScene = scenes[indexOfScene].scene;
            currentSceneName = scenes[indexOfScene].name;
            return true;
        } catch (const std::runtime_error& e) {
            LDDrift::Logger::ErrorLog("Engine", "Scene Manager",
                                      Log(std::string("scenes size: ") + std::to_string(scenes.size()) + "    ---    " +
                                          e.what(), LDDrift::LogType::ZeroDivideFailed));
            return false;
        } catch (const std::exception& e) {
            LDDrift::Logger::ErrorLog("Engine", "Scene Manager",
                                      Log(std::string("Error: ") + e.what(), LDDrift::LogType::Null));
            return false;
        }
    } else if (mode == LDDrift::ChangeSceneMode::Smooth) {
        try {
            CORE_PTR->sceneAnimation.SmoothAnimation(scenes[indexOfScene].scene,
                                                     scenes[(indexOfScene + 1) % scenes.size()].scene);

            const float Multiplier_ToShow = CORE_PTR->sceneAnimation.GetAnimationProcess();
            OOR_assert(Multiplier_ToShow, 0, 1)
            const float Multiplier_ToHide = 1 - CORE_PTR->sceneAnimation.GetAnimationProcess();
            OOR_assert(Multiplier_ToHide, 0, 1)
            scenes[indexOfScene].scene->UpdateEntitiesOfScene(Multiplier_ToHide);
            scenes[(indexOfScene + 1) % scenes.size()].scene->UpdateEntitiesOfScene(Multiplier_ToShow);

            LDDrift::MainRenderer::StaticDrawer(scenes[indexOfScene].scene->RenderComponents());
            LDDrift::MainRenderer::StaticDrawer(scenes[(indexOfScene + 1) % scenes.size()].scene->RenderComponents());
        } catch (const EndAnimation& e) { // append actors to renderer systems
            updateIndexOfScene();
            currentScene = scenes[indexOfScene].scene;
            currentSceneName = scenes[indexOfScene].name;
            return true;
        } catch (const std::runtime_error& e) {
            LDDrift::Logger::ErrorLog("Engine", "Scene Manager",
                                      Log(std::string("scenes size: ") + std::to_string(scenes.size()) + "    ---    " +
                                          e.what(), LDDrift::LogType::ZeroDivideFailed));
            return false;
        } catch (const std::exception& e) {
            LDDrift::Logger::ErrorLog("Engine", "Scene Manager",
                                      Log(std::string("Error: ") + e.what(), LDDrift::LogType::Null));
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
        if (scenes.empty()) {
            throw std::runtime_error("zero division error");
        }
        indexOfScene = (indexOfScene + 1) % scenes.size();
    } catch (const std::runtime_error& e) {
        LDDrift::Logger::WarningLog("Engine", "Scene Manager",
                                    Log(std::string(
                                            "scenes is empty | We were attempting to divide a number by 0. log: ") +
                                        e.what()
                                        , LDDrift::LogType::ZeroDivideFailed));
    } catch (const std::exception& e) {
        LDDrift::Logger::ErrorLog("Engine", "Scene Manager", Log(std::string(e.what()), LDDrift::LogType::Null));
    }
    return indexOfScene;
}

void LDDrift::SceneManager::DeleteScene(const std::string& name) {
    if (name == "default") return;
    std::size_t RemoveIndex = 0;
    for (const auto& [sceneName, scene] : scenes) {
        if (sceneName == name) {
            if (currentScene == scene) {
                delete scene;
                currentScene = &defaultScene;
                currentSceneName = "default";
                indexOfScene = 0;
            } else {
                delete scene;
                if (indexOfScene > RemoveIndex) {
                    --indexOfScene;
                }
            }
            scenes.erase(scenes.begin() + RemoveIndex);
            break;
        }
        ++RemoveIndex;
    }
}

bool LDDrift::SceneManager::FindScene(const std::string& name) const {
    if (name == "" || scenes.empty()) {
        return false;
    }
    for (const auto& [sceneName, scene] : scenes) {
        if (sceneName == name) {
            return true;
        }
    }
    return false;
}

int LDDrift::SceneManager::GetSceneIndex(const std::string& name) const {
    int counter = 0;
    for (const auto& [sceneName, scene] : scenes) {
        if (sceneName == name) {
            return counter;
        }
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
    if (currentScene == nullptr) {
        return NULL_STRING;
    }
    if (currentScene == &defaultScene) {
        return "default";
    }
    return currentSceneName;
}

bool LDDrift::SceneManager::HasPlayingAnimation() {
    return CORE_PTR->sceneAnimation.animation.nowPlaying;
}

void LDDrift::SceneManager::SendCurrentSceneDataToRendererSystem() const {
    const std::pmr::vector<std::string> ActorNames = currentScene->GetActorNames();
    for (const auto& ActorName : ActorNames) {
        const auto ActorInfo = currentScene->GetActor(ActorName); // actor info has components of actor
        if (ActorInfo.renderConfig.has_value() && ActorInfo.renderConfig.value()->GetActive()) {
            CORE_PTR->shape_render.AddActor(ActorInfo.renderConfig.value());
        }
    }
}
