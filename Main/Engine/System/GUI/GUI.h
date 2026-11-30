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

#ifndef LUCID_DRIFT_GUI_H
#define LUCID_DRIFT_GUI_H
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "imgui_stdlib.h"
#include <Assertions.h>
#include <string>
#include <vector>
#include <ProjectWatchTower.h>
#include <optional>
#include <VecPos2D.h>
#include <imgui_internal.h>
#include <Compile.h>
#include <cstdio>
#include <iterator>
#include <GraphicalUserInterfaceWindowHandler.h>
#include "TextEditor.h"
#include <VecCol.h>
#include "WR_SettingSystem.h"
#define PROJECT_WATCH_TOWER_WINDOW_NAME "Project Watch Tower"
#define PROJECT_MANAGER_WINDOW_NAME "Project Manager"
#define CONSOLE_WINDOW_NAME "Console"
#define MAIN_WINDOW_NAME "Main Window"
#define CIRCLE_CONFIGURE_WINDOW_NAME "Circle Configure Window"
#define POLYGON_CONFIGURE_WINDOW_NAME "Polygon Configure Window"
#define LINE_CONFIGURE_WINDOW_NAME "Line Configure Window"
#define SET_KEY_TARGET_WINDOW_NAME "Set Key Target"
#define EXIT_WARNING_WINDOW_NAME "Exit Warning Window"
#define CREATE_NEW_CIRCLE_ACTOR_WINDOW_NAME "Create New Circle Actor"
#define GAME_SETTING_WINDOW_NAME "Game Setting"
#define SEE_OBJECTS_WINDOW_NAME "See Objects"
#define SEE_KEY_TARGETS_WINDOW_NAME "See Key Targets"
#define TEXTURE_MANAGER_WINDOW_NAME "Texture Manager"
#define Initializestd::float32_tVector LDDrift::init_std_vector
#define SCENE_MANAGEMENT_WINDOW_NAME "scene manager"

namespace LDDrift
{
    class Core;

    inline void init_std_vector(std::pmr::vector<std::float32_t>& vector, const std::size_t size) {
        if (size * 4 == vector.size()) return;
        vector.clear();
        vector.assign(size * 4, 0);
        vector[2] = 0;
        vector[3] = 0;
        vector[6] = 1;
        vector[7] = 0;
        vector[10] = 1;
        vector[11] = 1;
        vector[14] = 0;
        vector[15] = 1;
    }
}

namespace LDDrift
{
    /**
     * @class GUI
     * @brief A class for creating and managing graphical user interfaces using ImGui.
     *
     * This class provides methods to create windows and an editor, set text in windows,
     * and manage the rendering of the GUI.
     *
     * @note This class uses ImGui for rendering the GUI. Ensure that ImGui is properly
     * initialized before creating an instance of this class.
     */
    class GUI final
    {
    private: // window title bar
        struct WindowTitleBar_STRUCT
        {
            std::string title;
        };

    private:
        std::pmr::vector<std::string> options; // options for save key targets
    public:
        std::thread reloadCmakeFileThread;

    private: // editor window handing functions
        bool DrawCodeSuggestionPopup(bool& shouldOpen, const std::pmr::vector<std::string>& suggestions,
                                     std::string& selectedSuggestion, ImVec2 position = ImVec2(-1.0f, -1.0f)
        );

        struct PopupCompletionState
        {
            bool ShowPopup = false;
            bool WasOpen = false;

            bool IsOpenInBeforeFrame = false;

            int SelectedIndex = 0;

            ImVec2 Position = ImVec2(0.0f, 0.0f);

            std::string selectedSuggestion;
        };

        PopupCompletionState popupCompletionState;

        static void TransformString(std::string& text);
        static bool ValidChar(char c);
        void PopupCompletionLogic();

    private:
        Core* core = nullptr;

    public:
        static std::pmr::vector<std::string> ExtractTextFromString(const std::string& text);

    public:
        struct EditorWindowsData
        {
            char buffer[256];
            std::string name = NULL_STRING;
            TextEditor editorWindow;
            bool Show = false;
        };

    public:
        LDDrift::Console_GraphicalWindow consoleWindow;
        LDDrift::ProjectWatchTower_GraphicalWindow projectWatchTowerWindow;
        LDDrift::Main_GraphicalWindow mainWindow;
        EditorWindowsData ImGuiEditorWindow;
        std::pmr::vector<DefaultWindowsData> defaultWindows;
        LDDrift::ProjectWatchTower* ProjectWatchTower_PTR = nullptr;
        LDDrift::Compile* CompilePTR = nullptr;
        bool runGame = false;

    public:
        explicit GUI();
        void UpdateWindow(const std::string& windowName);
        void Initialize(GLFWwindow* glfwWindow);
        void SetProjectWatchTower_PTR(LDDrift::ProjectWatchTower* projectWatchTower);
        void SetCompilePTR(LDDrift::Compile* compilePTR);
        void CreateNewWindow(const std::string& name, bool canMoveWindow, bool canResizeWindow,
                             const std::string& textPrintInWindow,
                             const VecPos2D& position, const VecPos2D& size,
                             bool SHOW);
        void CreateNewEditor(const std::string& name, bool canShowWindow);
        [[nodiscard]] std::string GetCodeBuffer() const;
        void SetTextForWindow(const std::string& windowName, const std::string& text,
                              bool deletePreviousMessages = false);
        void RenameEditorWindow(const std::string& newWindowName);
        void SetCorePTR(LDDrift::Core* corePTR);
        void OpenWindow(const std::string& name);
        void SetShowEditorWindow(bool show);
        [[nodiscard]] DefaultWindowsData GetWindow(const std::string& nameWindow) const;
        DefaultWindowsData* GetWindowPTR(const std::string& nameWindow);
        static void BeginRenderGUI();
        void EndRenderGUI();
        static int CodeEditorCallback(ImGuiInputTextCallbackData* data);
        ~GUI();

    private:
        void SceneManagementWindowHandler(DefaultWindowsData* window) const;
        void TextureManagerWindowHandler(DefaultWindowsData* window) const;
        void SeeKeyTargetsOfKeyboardWindowHandler(DefaultWindowsData* window) const;
        void SeeObjectsWindowHandler(const DefaultWindowsData* window) const;
        void GameSettingWindowHandler(DefaultWindowsData* window);
        void CircleConfigureWindowHandler(DefaultWindowsData* window);
        void PolygonConfigureWindowHandler(DefaultWindowsData* window) const;
        void LineConfigureWindowHandler(DefaultWindowsData* window) const;
        void SetKeyTargetWindowHandler(DefaultWindowsData* window);
        static bool SearchableCombo(char* buffer, const std::pmr::vector<std::string>& options);
    };
}
#endif
