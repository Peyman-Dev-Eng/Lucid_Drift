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
#ifndef LUCID_DRIFT_SCENE_MANAGER_H
#define LUCID_DRIFT_SCENE_MANAGER_H
#include <System/SceneManager/SceneChangeAnimation/SceneAnimation.h>
#include <string>
#include <stdexcept>
#include <cstddef>
#include <vector>
#include <memory_resource>
#include <System/Scene/Scene.h>

namespace LDDrift
{
    class ShouldBeResetRenderGPUData final : public std::runtime_error
    {
    public:
        explicit ShouldBeResetRenderGPUData(const std::string& msg) : std::runtime_error(msg) {}
        ~ShouldBeResetRenderGPUData() override = default;
    };

    class ShouldBeUpdateRenderGPUData final : public std::runtime_error
    {
    public:
        explicit ShouldBeUpdateRenderGPUData(const std::string& msg) : std::runtime_error(msg) {}
        ~ShouldBeUpdateRenderGPUData() override = default;
    };

    class UserProjectSetting;
    class Scene;

    class SceneManager final
    {
    private:
        void CreateDefaultScene();
        std::size_t updateIndexOfScene();
        [[nodiscard]] int GetSceneIndex(const std::string& name) const;

    private:
        LDDrift::Scene defaultScene;
        LDDrift::Scene* currentScene{};
        std::string currentSceneName{};
        std::size_t indexOfScene{};

    public:
        struct SCENE_DATA
        {
            std::string name;
            LDDrift::Scene* scene;
        };

    private:
        std::pmr::vector<SCENE_DATA> scenes;

    public:
        SceneManager();
        ~SceneManager();
        void Initialize();
        [[nodiscard]] LDDrift::Scene* GetCurrentScene() const;
        [[nodiscard]] bool FindScene(const std::string& name) const;
        [[nodiscard]] std::pmr::vector<std::string> GetSceneNames() const;
        void CreateNewScene(const std::string& name);
        void DeleteScene(const std::string& name);
        void ChangeScene(const std::string& name);
        bool ChangeScene(const LDDrift::ChangeSceneMode& mode);
        [[nodiscard]] static bool HasPlayingAnimation();
        void SendCurrentSceneDataToRendererSystem() const;
        LDDrift::Scene* GetDefaultScene();
        [[nodiscard]] std::string GetCurrentSceneName() const;
    };
}

#endif
