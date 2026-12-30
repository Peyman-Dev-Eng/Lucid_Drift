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
        static const char* SystemName;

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
        static std::string GetSystemName();
    };
}

#endif
