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

#ifndef LUCID_DRIFT_GUI_H
#define LUCID_DRIFT_GUI_H

#include <memory>
#include <string>
#include <filesystem>

struct GLFWwindow;

namespace LDDrift
{
    class Core;
    class Compile;
    class ProjectWatchTower;

    /**
     * Owns the editor interface and its presentation state.
     *
     * The GUI talks to the engine through Core, Scene, SceneManager and the
     * public component APIs. It does not own entities, components, GPU buffers
     * or the central viewport.
     */
    class GUI final
    {
    private:
        static const char* SystemName;
        struct State;

        std::unique_ptr<State> state;
        Core* core = nullptr;
        Compile* compile = nullptr;
        ProjectWatchTower* projectWatchTower = nullptr;
        bool initialized = false;

        void DrawEditor();

    public:
        // Kept public because the engine's play loop reads this state.
        bool runGame = false;

        GUI();
        GUI(const GUI&) = delete;
        GUI& operator=(const GUI&) = delete;
        GUI(GUI&&) = delete;
        GUI& operator=(GUI&&) = delete;

        void SetCorePTR(Core* corePTR) noexcept;
        void SetCompilePTR(Compile* compilePTR) noexcept;
        void SetProjectWatchTower_PTR(ProjectWatchTower* projectWatchTowerPTR) noexcept;

        void Initialize(GLFWwindow* glfwWindow);
        static void BeginRenderGUI();
        void EndRenderGUI();
        void Shutdown() noexcept;
        static std::string GetSystemName();

        // Open a source file in the document workspace. Existing tabs are reused.
        bool OpenDocument(const std::filesystem::path& path) const;

        ~GUI();
    };
}

#endif // LUCID_DRIFT_GUI_H
