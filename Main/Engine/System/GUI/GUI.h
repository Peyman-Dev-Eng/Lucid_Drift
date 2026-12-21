// Copyright (c) 2026 Peyman
//
// This file is part of Lucid Drift.
// SPDX-License-Identifier: MIT
//
// See LICENSE for the full MIT License text.
// See ADDITIONAL-TERMS.md for the project's additional terms.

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

        // Open a source file in the document workspace. Existing tabs are reused.
        bool OpenDocument(const std::filesystem::path& path) const;

        ~GUI();
    };
}

#endif // LUCID_DRIFT_GUI_H
