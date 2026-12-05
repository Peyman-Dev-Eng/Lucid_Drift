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

#include "GUI.h"
#include "System/Core/Core.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

#include "Compile.h"


namespace
{
    struct EditorShellState
    {
        bool showProject = true;
        bool showEngine = true;
        bool showConsole = true;
        bool showInspector = true;
        bool showAbout = false;
        bool confirmExit = false;
        bool resetLayout = false;
        ImGuiID centralDockNode = 0;
        std::filesystem::path selectedProjectFile;
        char projectSearch[128]{};
        char newFileName[128]{};
        std::string projectPanelMessage;
    };

    EditorShellState& GetEditorShellState()
    {
        static EditorShellState state;
        return state;
    }

    void ApplyLucidDriftEditorTheme()
    {
        ImGui::StyleColorsDark();

        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowPadding = ImVec2(9.0f, 9.0f);
        style.FramePadding = ImVec2(8.0f, 5.0f);
        style.CellPadding = ImVec2(7.0f, 5.0f);
        style.ItemSpacing = ImVec2(8.0f, 7.0f);
        style.ItemInnerSpacing = ImVec2(6.0f, 5.0f);
        style.IndentSpacing = 18.0f;
        style.ScrollbarSize = 13.0f;
        style.GrabMinSize = 10.0f;

        style.WindowRounding = 7.0f;
        style.ChildRounding = 5.0f;
        style.FrameRounding = 4.0f;
        style.PopupRounding = 6.0f;
        style.ScrollbarRounding = 8.0f;
        style.GrabRounding = 4.0f;
        style.TabRounding = 5.0f;

        style.WindowBorderSize = 1.0f;
        style.ChildBorderSize = 1.0f;
        style.FrameBorderSize = 0.0f;
        style.PopupBorderSize = 1.0f;
        style.TabBorderSize = 0.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_Text]                  = ImVec4(0.88f, 0.90f, 0.94f, 1.00f);
        colors[ImGuiCol_TextDisabled]          = ImVec4(0.48f, 0.53f, 0.61f, 1.00f);
        colors[ImGuiCol_WindowBg]              = ImVec4(0.075f, 0.085f, 0.105f, 1.00f);
        colors[ImGuiCol_ChildBg]               = ImVec4(0.085f, 0.098f, 0.120f, 1.00f);
        colors[ImGuiCol_PopupBg]               = ImVec4(0.090f, 0.105f, 0.130f, 0.98f);
        colors[ImGuiCol_Border]                = ImVec4(0.20f, 0.23f, 0.28f, 0.75f);
        colors[ImGuiCol_BorderShadow]          = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
        colors[ImGuiCol_FrameBg]               = ImVec4(0.13f, 0.15f, 0.19f, 1.00f);
        colors[ImGuiCol_FrameBgHovered]        = ImVec4(0.17f, 0.21f, 0.27f, 1.00f);
        colors[ImGuiCol_FrameBgActive]         = ImVec4(0.19f, 0.24f, 0.31f, 1.00f);
        colors[ImGuiCol_TitleBg]               = ImVec4(0.065f, 0.075f, 0.095f, 1.00f);
        colors[ImGuiCol_TitleBgActive]         = ImVec4(0.10f, 0.12f, 0.15f, 1.00f);
        colors[ImGuiCol_TitleBgCollapsed]      = ImVec4(0.065f, 0.075f, 0.095f, 0.75f);
        colors[ImGuiCol_MenuBarBg]             = ImVec4(0.085f, 0.098f, 0.120f, 1.00f);
        colors[ImGuiCol_ScrollbarBg]           = ImVec4(0.055f, 0.065f, 0.080f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab]         = ImVec4(0.23f, 0.27f, 0.33f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabHovered]  = ImVec4(0.30f, 0.36f, 0.43f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabActive]   = ImVec4(0.36f, 0.44f, 0.53f, 1.00f);
        colors[ImGuiCol_CheckMark]             = ImVec4(0.36f, 0.72f, 0.78f, 1.00f);
        colors[ImGuiCol_SliderGrab]            = ImVec4(0.30f, 0.65f, 0.72f, 1.00f);
        colors[ImGuiCol_SliderGrabActive]      = ImVec4(0.38f, 0.77f, 0.82f, 1.00f);
        colors[ImGuiCol_Button]                = ImVec4(0.15f, 0.23f, 0.29f, 1.00f);
        colors[ImGuiCol_ButtonHovered]         = ImVec4(0.20f, 0.34f, 0.40f, 1.00f);
        colors[ImGuiCol_ButtonActive]          = ImVec4(0.24f, 0.42f, 0.48f, 1.00f);
        colors[ImGuiCol_Header]                = ImVec4(0.15f, 0.23f, 0.29f, 1.00f);
        colors[ImGuiCol_HeaderHovered]         = ImVec4(0.20f, 0.34f, 0.40f, 1.00f);
        colors[ImGuiCol_HeaderActive]          = ImVec4(0.23f, 0.41f, 0.47f, 1.00f);
        colors[ImGuiCol_Separator]             = ImVec4(0.20f, 0.24f, 0.29f, 1.00f);
        colors[ImGuiCol_SeparatorHovered]      = ImVec4(0.30f, 0.58f, 0.64f, 1.00f);
        colors[ImGuiCol_SeparatorActive]       = ImVec4(0.36f, 0.70f, 0.76f, 1.00f);
        colors[ImGuiCol_ResizeGrip]            = ImVec4(0.25f, 0.48f, 0.54f, 0.25f);
        colors[ImGuiCol_ResizeGripHovered]     = ImVec4(0.30f, 0.62f, 0.68f, 0.70f);
        colors[ImGuiCol_ResizeGripActive]      = ImVec4(0.36f, 0.72f, 0.78f, 0.90f);
        colors[ImGuiCol_Tab]                   = ImVec4(0.105f, 0.125f, 0.155f, 1.00f);
        colors[ImGuiCol_TabHovered]            = ImVec4(0.22f, 0.38f, 0.44f, 1.00f);
        colors[ImGuiCol_TabSelected]           = ImVec4(0.15f, 0.25f, 0.30f, 1.00f);
        colors[ImGuiCol_TabSelectedOverline]   = ImVec4(0.36f, 0.72f, 0.78f, 1.00f);
        colors[ImGuiCol_TabDimmed]             = ImVec4(0.085f, 0.100f, 0.125f, 1.00f);
        colors[ImGuiCol_TabDimmedSelected]     = ImVec4(0.12f, 0.16f, 0.19f, 1.00f);
        colors[ImGuiCol_DockingPreview]        = ImVec4(0.30f, 0.66f, 0.72f, 0.55f);
        colors[ImGuiCol_DockingEmptyBg]        = ImVec4(0.065f, 0.075f, 0.095f, 1.00f);
        colors[ImGuiCol_PlotLines]             = ImVec4(0.45f, 0.70f, 0.74f, 1.00f);
        colors[ImGuiCol_PlotHistogram]         = ImVec4(0.40f, 0.66f, 0.72f, 1.00f);
        colors[ImGuiCol_TextSelectedBg]        = ImVec4(0.22f, 0.43f, 0.49f, 0.45f);
        colors[ImGuiCol_NavHighlight]          = ImVec4(0.36f, 0.72f, 0.78f, 1.00f);
    }

    void BuildDefaultEditorLayout(const ImGuiID dockspaceId, const ImVec2& size)
    {
        ImGui::DockBuilderRemoveNode(dockspaceId);
        ImGui::DockBuilderAddNode(dockspaceId, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(dockspaceId, size);

        ImGuiID left = 0;
        ImGuiID remaining = 0;
        ImGui::DockBuilderSplitNode(dockspaceId, ImGuiDir_Left, 0.22f, &left, &remaining);

        ImGuiID right = 0;
        ImGuiID centerAndBottom = 0;
        ImGui::DockBuilderSplitNode(remaining, ImGuiDir_Right, 0.24f, &right, &centerAndBottom);

        ImGuiID bottom = 0;
        ImGuiID center = 0;
        ImGui::DockBuilderSplitNode(centerAndBottom, ImGuiDir_Down, 0.25f, &bottom, &center);

        ImGuiID leftBottom = 0;
        ImGuiID leftTop = 0;
        ImGui::DockBuilderSplitNode(left, ImGuiDir_Down, 0.30f, &leftBottom, &leftTop);

        ImGui::DockBuilderDockWindow(PROJECT_WATCH_TOWER_WINDOW_NAME, leftTop);
        ImGui::DockBuilderDockWindow(MAIN_WINDOW_NAME, leftBottom);
        ImGui::DockBuilderDockWindow("Inspector", right);
        ImGui::DockBuilderDockWindow(CONSOLE_WINDOW_NAME, bottom);
        ImGui::DockBuilderFinish(dockspaceId);
    }

    void SaveCurrentEditorDocument(LDDrift::GUI& gui)
    {
        if (gui.ImGuiEditorWindow.name.empty() || !gui.ImGuiEditorWindow.Show)
            return;

        const std::string sourceCode = gui.ImGuiEditorWindow.editorWindow.GetText();
        LDDrift::CORE_PTR->projectWatchTower.WriteCodeToFile(
            gui.ImGuiEditorWindow.name,
            sourceCode.c_str()
        );
    }

    void DrawEditorMenuBar(LDDrift::GUI& gui, EditorShellState& state)
    {
        if (!ImGui::BeginMenuBar())
            return;

        if (ImGui::BeginMenu("File")) {
            const bool hasDocument = gui.ImGuiEditorWindow.Show && !gui.ImGuiEditorWindow.name.empty();

            if (ImGui::MenuItem("Save", "Ctrl+S", false, hasDocument))
                SaveCurrentEditorDocument(gui);

            if (ImGui::MenuItem("Close Document", nullptr, false, hasDocument))
                gui.ImGuiEditorWindow.Show = false;

            ImGui::Separator();

            if (ImGui::MenuItem("Exit")) {
                if (gui.runGame)
                    state.confirmExit = true;
                else
                    LDDrift::CORE_PTR->engineRun = false;
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Game Settings"))
                gui.OpenWindow(GAME_SETTING_WINDOW_NAME);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Project", nullptr, &state.showProject);
            ImGui::MenuItem("Engine", nullptr, &state.showEngine);
            ImGui::MenuItem("Inspector", nullptr, &state.showInspector);
            ImGui::MenuItem("Console", nullptr, &state.showConsole);
            ImGui::Separator();
            ImGui::MenuItem("Code Editor", nullptr, &gui.ImGuiEditorWindow.Show);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Tools")) {
            if (ImGui::MenuItem("Game Settings"))
                gui.OpenWindow(GAME_SETTING_WINDOW_NAME);
            if (ImGui::MenuItem("Texture Manager"))
                gui.OpenWindow(TEXTURE_MANAGER_WINDOW_NAME);
            if (ImGui::MenuItem("Scene Manager"))
                gui.OpenWindow(SCENE_MANAGEMENT_WINDOW_NAME);
#ifdef __linux__
            if (ImGui::MenuItem("Keyboard Targets"))
                gui.OpenWindow(SEE_KEY_TARGETS_WINDOW_NAME);
#endif
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Window")) {
            if (ImGui::MenuItem("Reset Default Layout"))
                state.resetLayout = true;
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About Lucid Drift"))
                state.showAbout = true;
            ImGui::EndMenu();
        }

        ImGui::EndMenuBar();
    }

    void DrawEditorToolbar(LDDrift::GUI& gui)
    {
        ImGui::BeginChild(
            "##LD_EditorToolbar",
            ImVec2(0.0f, 42.0f),
            false,
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse
        );

        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5.0f);
        ImGui::TextColored(ImVec4(0.40f, 0.74f, 0.79f, 1.0f), "LUCID DRIFT");
        ImGui::SameLine();
        ImGui::TextDisabled("EDITOR");
        ImGui::SameLine(0.0f, 18.0f);

        const LDDrift::CompileBuildStatus buildStatus = LDDrift::CORE_PTR->compile->GetStatus();
        const bool isBuilding = buildStatus == LDDrift::CompileBuildStatus::Building;

        if (isBuilding)
            ImGui::BeginDisabled();

        if (ImGui::Button("Build", ImVec2(72.0f, 28.0f))) {
            LDDrift::CORE_PTR->projectWatchTower.RemoveBuildFile();
            LDDrift::CORE_PTR->compile.BuildProject();
        }

        if (isBuilding)
            ImGui::EndDisabled();

        ImGui::SameLine(0.0f, 7.0f);

        const bool canRun = buildStatus == LDDrift::CompileBuildStatus::Succeeded;
        const bool disableRunButton = !gui.runGame && !canRun;
        if (disableRunButton)
            ImGui::BeginDisabled();

        if (gui.runGame) {
            if (ImGui::Button("Pause", ImVec2(72.0f, 28.0f)))
                gui.runGame = false;
        } else {
            if (ImGui::Button("Run", ImVec2(72.0f, 28.0f))) {
                gui.runGame = true;
                LDDrift::EngineAPI::AfterCompileProject();
            }
        }

        if (disableRunButton)
            ImGui::EndDisabled();

        ImGui::SameLine(0.0f, 12.0f);
        ImGui::TextDisabled("|");
        ImGui::SameLine(0.0f, 12.0f);

        if (ImGui::Button("Settings", ImVec2(82.0f, 28.0f)))
            gui.OpenWindow(GAME_SETTING_WINDOW_NAME);

        ImGui::SameLine(0.0f, 16.0f);
        ImVec4 statusColor(0.55f, 0.59f, 0.65f, 1.0f);
        const char* statusText = "Idle";

        switch (buildStatus) {
        case LDDrift::CompileBuildStatus::Building:
            statusColor = ImVec4(0.92f, 0.72f, 0.36f, 1.0f);
            statusText = "Building";
            break;
        case LDDrift::CompileBuildStatus::Succeeded:
            statusColor = ImVec4(0.42f, 0.78f, 0.59f, 1.0f);
            statusText = "Build succeeded";
            break;
        case LDDrift::CompileBuildStatus::Failed:
            statusColor = ImVec4(0.91f, 0.43f, 0.43f, 1.0f);
            statusText = "Build failed";
            break;
        case LDDrift::CompileBuildStatus::Idle:
            break;
        }

        ImGui::TextColored(statusColor, "%s", statusText);
        ImGui::EndChild();
    }

    void DrawEditorStatusBar(const LDDrift::GUI& gui)
    {
        ImGui::BeginChild(
            "##LD_EditorStatusBar",
            ImVec2(0.0f, 23.0f),
            false,
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse
        );

        const ImVec4 modeColor = gui.runGame
            ? ImVec4(0.42f, 0.78f, 0.59f, 1.0f)
            : ImVec4(0.40f, 0.74f, 0.79f, 1.0f);

        ImGui::TextColored(modeColor, "%s", gui.runGame ? "PLAY MODE" : "EDIT MODE");

        const std::string& projectName = LDDrift::CORE_PTR->projectWatchTower.GetProjectName();
        if (!projectName.empty()) {
            ImGui::SameLine(0.0f, 16.0f);
            ImGui::TextDisabled("Project: %s", projectName.c_str());
        }

        const ImGuiIO& io = ImGui::GetIO();
        ImGui::SameLine();
        const float rightSideWidth = 150.0f;
        ImGui::SetCursorPosX(ImGui::GetWindowWidth() - rightSideWidth);
        ImGui::TextDisabled("%.0f FPS  |  %.2f ms", io.Framerate, io.Framerate > 0.0f ? 1000.0f / io.Framerate : 0.0f);

        ImGui::EndChild();
    }

    bool IsIgnoredProjectDirectory(const std::filesystem::path& path)
    {
        const std::string name = path.filename().string();
        return name == ".git" ||
               name == ".idea" ||
               name == "BUILD" ||
               name == "cmake-build-debug";
    }

    void OpenProjectDocument(LDDrift::GUI& gui, const std::filesystem::path& path,
                             EditorShellState& state)
    {
        std::ifstream inputFile(path, std::ios::binary);
        if (!inputFile.is_open()) {
            state.projectPanelMessage = "Unable to open: " + path.filename().string();
            return;
        }

        const std::string sourceCode(
            std::istreambuf_iterator<char>{inputFile},
            std::istreambuf_iterator<char>{}
        );

        gui.ImGuiEditorWindow.editorWindow.SetText(sourceCode);
        gui.ImGuiEditorWindow.name = path.string();
        gui.ImGuiEditorWindow.Show = true;
        state.projectPanelMessage = "Opened " + path.filename().string();
    }

    void DrawProjectDirectory(LDDrift::GUI& gui, const std::filesystem::path& directory,
                              EditorShellState& state)
    {
        std::vector<std::filesystem::directory_entry> entries;
        std::error_code error;

        std::filesystem::directory_iterator iterator(
            directory,
            std::filesystem::directory_options::skip_permission_denied,
            error
        );

        const std::filesystem::directory_iterator end;
        while (iterator != end) {
            const std::filesystem::directory_entry entry = *iterator;
            std::error_code typeError;

            if (!entry.is_directory(typeError) || typeError ||
                !IsIgnoredProjectDirectory(entry.path())) {
                entries.push_back(entry);
            }

            iterator.increment(error);
            if (error)
                break;
        }

        std::sort(
            entries.begin(),
            entries.end(),
            [](const auto& left, const auto& right)
            {
                std::error_code leftError;
                std::error_code rightError;
                const bool leftDirectory = left.is_directory(leftError) && !leftError;
                const bool rightDirectory = right.is_directory(rightError) && !rightError;

                if (leftDirectory != rightDirectory)
                    return leftDirectory;

                return left.path().filename().string() < right.path().filename().string();
            }
        );

        const std::string filter = state.projectSearch;
        for (const std::filesystem::directory_entry& entry : entries) {
            const std::filesystem::path path = entry.path();
            const std::string name = path.filename().string();
            std::error_code typeError;
            const bool isDirectory = entry.is_directory(typeError) && !typeError;

            if (isDirectory && IsIgnoredProjectDirectory(path))
                continue;

            if (!isDirectory && !filter.empty() && name.find(filter) == std::string::npos)
                continue;

            const std::string id = path.string();
            ImGui::PushID(id.c_str());

            if (isDirectory) {
                const bool open = ImGui::TreeNodeEx(
                    name.c_str(),
                    ImGuiTreeNodeFlags_SpanAvailWidth |
                    ImGuiTreeNodeFlags_OpenOnArrow |
                    ImGuiTreeNodeFlags_OpenOnDoubleClick
                );

                if (open) {
                    DrawProjectDirectory(gui, path, state);
                    ImGui::TreePop();
                }
            } else {
                const bool selected = state.selectedProjectFile == path;
                const std::string label = "[F]  " + name;

                if (ImGui::Selectable(
                    label.c_str(),
                    selected,
                    ImGuiSelectableFlags_SpanAvailWidth
                )) {
                    state.selectedProjectFile = path;
                }

                if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    OpenProjectDocument(gui, path, state);
            }

            ImGui::PopID();
        }
    }

    void DrawProjectExplorerPanel(LDDrift::GUI& gui, EditorShellState& state)
    {
        if (ImGui::Begin(PROJECT_WATCH_TOWER_WINDOW_NAME, &state.showProject)) {
            const std::string& projectName = LDDrift::CORE_PTR->projectWatchTower.GetProjectName();
            ImGui::TextColored(
                ImVec4(0.40f, 0.74f, 0.79f, 1.0f),
                "%s",
                projectName.empty() ? "PROJECT" : projectName.c_str()
            );

            ImGui::SameLine();
            ImGui::TextDisabled("ASSETS");

            ImGui::SetNextItemWidth(-1.0f);
            ImGui::InputTextWithHint(
                "##LD_ProjectSearch",
                "Search project files...",
                state.projectSearch,
                sizeof(state.projectSearch)
            );

            ImGui::Spacing();

            ImGui::SetNextItemWidth(-ImGui::GetFrameHeightWithSpacing() - 6.0f);
            ImGui::InputTextWithHint(
                "##LD_NewProjectFile",
                "New file name",
                state.newFileName,
                sizeof(state.newFileName)
            );
            ImGui::SameLine();

            if (ImGui::Button("+", ImVec2(ImGui::GetFrameHeight(), 0.0f))) {
                const std::string fileName = state.newFileName;
                const std::filesystem::path relativePath(fileName);

                const bool invalidName =
                    fileName.empty() ||
                    relativePath.is_absolute() ||
                    relativePath.has_parent_path() ||
                    fileName == "." ||
                    fileName == "..";

                if (invalidName) {
                    state.projectPanelMessage = "Enter a valid file name without a directory path.";
                } else if (LDDrift::CORE_PTR->projectWatchTower.FindFile(fileName)) {
                    state.projectPanelMessage = "A file with this name already exists.";
                } else {
                    LDDrift::CORE_PTR->projectWatchTower.CreateNewFile(relativePath);
                    LDDrift::CORE_PTR->projectWatchTower.SetPaths();
                    state.projectPanelMessage = "Created " + fileName;
                    state.newFileName[0] = '\0';
                }
            }

            ImGui::Separator();

            const std::filesystem::path projectPath = LDDrift::CORE_PTR->projectWatchTower.GetProjectPath();
            std::error_code pathError;

            if (std::filesystem::is_directory(projectPath, pathError) && !pathError) {
                ImGui::BeginChild(
                    "##LD_ProjectFiles",
                    ImVec2(0.0f, -ImGui::GetFrameHeightWithSpacing() * 2.0f),
                    false
                );

                DrawProjectDirectory(gui, projectPath, state);
                ImGui::EndChild();
            } else {
                ImGui::TextDisabled("No project directory is available.");
            }

            ImGui::Separator();

            if (state.selectedProjectFile.empty()) {
                ImGui::TextDisabled("No file selected");
            } else {
                ImGui::Text(
                    "%s",
                    state.selectedProjectFile.filename().string().c_str()
                );

                if (ImGui::Button("Open", ImVec2(72.0f, 0.0f)))
                    OpenProjectDocument(gui, state.selectedProjectFile, state);

                ImGui::SameLine();

                if (ImGui::Button("Delete", ImVec2(72.0f, 0.0f))) {
                    ImGui::OpenPopup("Delete project file?");
                }
            }

            if (!state.projectPanelMessage.empty()) {
                ImGui::Spacing();
                ImGui::TextDisabled("%s", state.projectPanelMessage.c_str());
            }

            if (ImGui::BeginPopupModal(
                "Delete project file?",
                nullptr,
                ImGuiWindowFlags_AlwaysAutoResize
            )) {
                ImGui::TextWrapped(
                    "Delete '%s' from the project?",
                    state.selectedProjectFile.filename().string().c_str()
                );
                ImGui::Separator();

                if (ImGui::Button("Delete", ImVec2(90.0f, 0.0f))) {
                    std::error_code removeError;
                    const bool removed = std::filesystem::remove(
                        state.selectedProjectFile,
                        removeError
                    );

                    if (removed && !removeError) {
                        state.projectPanelMessage =
                            "Deleted " + state.selectedProjectFile.filename().string();
                        state.selectedProjectFile.clear();
                        LDDrift::CORE_PTR->projectWatchTower.SetPaths();
                    } else {
                        state.projectPanelMessage = "Unable to delete the selected file.";
                    }

                    ImGui::CloseCurrentPopup();
                }

                ImGui::SameLine();

                if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f)))
                    ImGui::CloseCurrentPopup();

                ImGui::EndPopup();
            }

        }
        ImGui::End();
    }

    void DrawInspectorPanel(bool& showInspector, const EditorShellState& state)
    {
        if (!showInspector)
            return;

        if (ImGui::Begin("Inspector", &showInspector)) {
            if (state.selectedProjectFile.empty()) {
                ImGui::TextDisabled("Nothing selected");
                ImGui::Separator();
                ImGui::TextWrapped("Select a project file to inspect its location and metadata.");
            } else {
                const std::filesystem::path& path = state.selectedProjectFile;
                std::error_code error;
                const auto size = std::filesystem::file_size(path, error);

                ImGui::TextColored(
                    ImVec4(0.40f, 0.74f, 0.79f, 1.0f),
                    "%s",
                    path.filename().string().c_str()
                );
                ImGui::Separator();
                ImGui::TextDisabled("File");
                ImGui::TextWrapped("%s", path.string().c_str());
                ImGui::Spacing();
                ImGui::TextDisabled("Extension");
                ImGui::TextUnformatted(path.extension().empty() ? "None" : path.extension().string().c_str());
                ImGui::Spacing();
                ImGui::TextDisabled("Size");
                if (!error)
                    ImGui::Text("%.2f KB", static_cast<double>(size) / 1024.0);
                else
                    ImGui::TextDisabled("Unavailable");
            }
        }
        ImGui::End();
    }

    void DrawEditorPopups(EditorShellState& state)
    {
        if (state.confirmExit)
            ImGui::OpenPopup("Exit Lucid Drift?");

        if (ImGui::BeginPopupModal(
            "Exit Lucid Drift?",
            &state.confirmExit,
            ImGuiWindowFlags_AlwaysAutoResize
        )) {
            ImGui::TextUnformatted("The game is currently running.");
            ImGui::TextUnformatted("Stop the game and close the editor?");
            ImGui::Separator();

            if (ImGui::Button("Exit", ImVec2(100.0f, 0.0f))) {
                LDDrift::CORE_PTR->gui.runGame = false;
                LDDrift::CORE_PTR->engineRun = false;
                state.confirmExit = false;
                ImGui::CloseCurrentPopup();
            }

            ImGui::SameLine();

            if (ImGui::Button("Cancel", ImVec2(100.0f, 0.0f))) {
                state.confirmExit = false;
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }

        if (state.showAbout)
            ImGui::OpenPopup("About Lucid Drift");

        if (ImGui::BeginPopupModal(
            "About Lucid Drift",
            &state.showAbout,
            ImGuiWindowFlags_AlwaysAutoResize
        )) {
            ImGui::TextColored(ImVec4(0.40f, 0.74f, 0.79f, 1.0f), "LUCID DRIFT");
            ImGui::TextUnformatted("A 2D game engine and editor.");
            ImGui::Separator();
            ImGui::TextDisabled("Built with C++, OpenGL and Dear ImGui.");

            if (ImGui::Button("Close", ImVec2(100.0f, 0.0f))) {
                state.showAbout = false;
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }
    }

    void DrawEditorRoot(LDDrift::GUI& gui, EditorShellState& state)
    {
        const ImGuiIO& input = ImGui::GetIO();
        if (input.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_S) &&
            gui.ImGuiEditorWindow.Show && !gui.ImGuiEditorWindow.name.empty() &&
            !input.WantTextInput) {
            SaveCurrentEditorDocument(gui);
        }

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);
        ImGui::SetNextWindowViewport(viewport->ID);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

        constexpr ImGuiWindowFlags rootFlags =
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoNavFocus |
            ImGuiWindowFlags_NoDocking |
            ImGuiWindowFlags_MenuBar;

        ImGui::Begin("##LD_EditorRoot", nullptr, rootFlags);
        ImGui::PopStyleVar(3);

        DrawEditorMenuBar(gui, state);
        DrawEditorToolbar(gui);

        ImGui::BeginChild(
            "##LD_EditorDockingArea",
            ImVec2(0.0f, -25.0f),
            false,
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse
        );

        const ImGuiID dockspaceId = ImGui::GetID("LucidDrift_DockSpace");
        const ImVec2 dockspaceSize = ImGui::GetContentRegionAvail();

        if (state.resetLayout || ImGui::DockBuilderGetNode(dockspaceId) == nullptr) {
            BuildDefaultEditorLayout(dockspaceId, dockspaceSize);
            state.resetLayout = false;
        }

        if (ImGuiDockNode* centralNode = ImGui::DockBuilderGetCentralNode(dockspaceId))
            state.centralDockNode = centralNode->ID;

        ImGui::DockSpace(
            dockspaceId,
            ImVec2(0.0f, 0.0f),
            ImGuiDockNodeFlags_PassthruCentralNode
        );

        ImGui::EndChild();
        DrawEditorStatusBar(gui);
        DrawEditorPopups(state);
        ImGui::End();
    }
}


static bool RemoveTextFromCurrentLine(
    TextEditor& editor,
    const std::string& target) {
    if (target.empty() || editor.IsReadOnly())
        return false;

    // Get the text of the current line.
    const std::string line = editor.GetCurrentLineText();

    // Find the first occurrence of the target.
    const std::size_t pos = line.find(target);

    if (pos == std::string::npos)
        return false;

    const auto cursor = editor.GetCursorPosition();

    // Convert a UTF-8 byte offset to a TextEditor column.
    const auto ToEditorColumn = [&](const std::size_t bytePos)
    {
        int column = 0;
        const int tabSize = editor.GetTabSize();

        for (std::size_t i = 0; i < bytePos;) {
            const auto ch =
                static_cast<unsigned char>(line[i]);

            if (ch == '\t') {
                if (tabSize > 0)
                    column += tabSize - column % tabSize;
                else
                    ++column;

                ++i;
            } else if ((ch & 0xC0) == 0x80) {
                ++i;
            } else {
                ++column;
                ++i;
            }
        }

        return column;
    };

    // Select the target text inside the editor.
    const TextEditor::Coordinates start(
        cursor.mLine,
        ToEditorColumn(pos));

    const TextEditor::Coordinates end(
        cursor.mLine,
        ToEditorColumn(pos + target.size()));

    editor.SetSelection(start, end);

    // Delete the selected text from the actual editor.
    editor.Delete();

    return true;
}

bool LDDrift::GUI::DrawCodeSuggestionPopup(
    bool& shouldOpen,
    const std::pmr::vector<std::string>& suggestions,
    std::string& selectedSuggestion,
    const ImVec2 position
) {
    auto& state = popupCompletionState;
    auto& editor = ImGuiEditorWindow.editorWindow;

    state.IsOpenInBeforeFrame = shouldOpen || state.WasOpen;

    if (!shouldOpen) {
        state.WasOpen = false;
        editor.SetCodeSuggestionPopupOpen(false);
        return false;
    }

    // Let TextEditor filter only the keys handled by the popup.
    editor.SetCodeSuggestionPopupOpen(true);

    if (!state.WasOpen) {
        state.WasOpen = true;
        state.SelectedIndex = 0;
    }
    if (position.x >= 0.0f && position.y >= 0.0f) {
        state.Position = position;
    }

    const int suggestionCount =
        static_cast<int>(suggestions.size());

    if (suggestionCount == 0) {
        state.SelectedIndex = 0;
    } else {
        state.SelectedIndex = std::clamp(
            state.SelectedIndex,
            0,
            suggestionCount - 1
        );
    }

    // ---------------------------------------------------------
    // Appearance
    // ---------------------------------------------------------

    ImGui::PushStyleColor(
        ImGuiCol_WindowBg,
        ImVec4(0.075f, 0.085f, 0.115f, 0.98f));

    ImGui::PushStyleColor(
        ImGuiCol_Border,
        ImVec4(0.25f, 0.30f, 0.42f, 1.0f));

    ImGui::PushStyleColor(
        ImGuiCol_Header,
        ImVec4(0.16f, 0.25f, 0.39f, 1.0f));

    ImGui::PushStyleColor(
        ImGuiCol_HeaderHovered,
        ImVec4(0.20f, 0.35f, 0.55f, 1.0f));

    ImGui::PushStyleColor(
        ImGuiCol_HeaderActive,
        ImVec4(0.24f, 0.42f, 0.67f, 1.0f));

    ImGui::PushStyleVar(
        ImGuiStyleVar_WindowRounding, 10.0f);

    ImGui::PushStyleVar(
        ImGuiStyleVar_WindowBorderSize, 1.0f);

    ImGui::PushStyleVar(
        ImGuiStyleVar_WindowPadding, ImVec2(12.0f, 12.0f));

    ImGui::PushStyleVar(
        ImGuiStyleVar_FrameRounding, 5.0f);

    ImGui::PushStyleVar(
        ImGuiStyleVar_ItemSpacing, ImVec2(6.0f, 7.0f));

    ImGui::SetNextWindowPos(
        state.Position, ImGuiCond_Always);

    ImGui::SetNextWindowSize(
        ImVec2(440.0f, 300.0f), ImGuiCond_Always);

    constexpr ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoFocusOnAppearing |
        ImGuiWindowFlags_NoNavFocus;

    bool accepted = false;

    if (ImGui::Begin(
        "##LD_CodeSuggestionPopup",
        nullptr,
        flags)) {
        // -----------------------------------------------------
        // Header
        // -----------------------------------------------------

        ImGui::TextColored(
            ImVec4(0.40f, 0.72f, 1.0f, 1.0f),
            "Code Pathfinder");

        ImGui::SameLine();

        ImGui::TextDisabled(
            "%zu suggestions",
            suggestions.size());

        ImGui::Separator();
        ImGui::Spacing();

        // -----------------------------------------------------
        // Keyboard navigation
        // No popup focus is required.
        // TextEditor filters these keys while the popup is open.
        // -----------------------------------------------------

        if (suggestionCount > 0) {
            if (ImGui::IsKeyPressed(ImGuiKey_UpArrow)) {
                state.SelectedIndex =
                    (state.SelectedIndex + suggestionCount - 1)
                    % suggestionCount;
            }

            if (ImGui::IsKeyPressed(ImGuiKey_DownArrow)) {
                state.SelectedIndex =
                    (state.SelectedIndex + 1)
                    % suggestionCount;
            }
        }

        // -----------------------------------------------------
        // Enter: accept the suggestion
        // -----------------------------------------------------

        const bool enterPressed =
            ImGui::IsKeyPressed(ImGuiKey_Enter) ||
            ImGui::IsKeyPressed(ImGuiKey_KeypadEnter);

        if (enterPressed) {
            if (suggestionCount > 0) {
                selectedSuggestion =
                    suggestions[state.SelectedIndex];

                state.selectedSuggestion = selectedSuggestion;
                accepted = true;
            }

            shouldOpen = false;
            state.WasOpen = false;
        }

        // -----------------------------------------------------
        // Escape: close without accepting
        // -----------------------------------------------------

        if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
            shouldOpen = false;
            state.WasOpen = false;
        }

        // -----------------------------------------------------
        // Suggestion list
        // -----------------------------------------------------

        ImGui::BeginChild(
            "##LD_CodeSuggestionList",
            ImVec2(0.0f, 190.0f),
            false,
            ImGuiWindowFlags_None);

        if (suggestions.empty()) {
            ImGui::TextDisabled(
                "No suggestions available.");        } else {
            for (int i = 0; i < suggestionCount; ++i) {
                ImGui::PushID(i);

                const bool isSelected =
                    state.SelectedIndex == i;

                if (ImGui::Selectable(
                    suggestions[i].c_str(),
                    isSelected,
                    ImGuiSelectableFlags_None,
                    ImVec2(0.0f, 27.0f))) {
                    state.SelectedIndex = i;

                    selectedSuggestion = suggestions[i];
                    state.selectedSuggestion = selectedSuggestion;

                    accepted = true;
                    shouldOpen = false;
                    state.WasOpen = false;
                }

                if (ImGui::IsItemHovered())
                    state.SelectedIndex = i;

                if (isSelected)
                    ImGui::SetScrollHereY(0.5f);

                ImGui::PopID();
            }
        }

        ImGui::EndChild();

        // -----------------------------------------------------
        // Footer
        // -----------------------------------------------------

        ImGui::Separator();

        ImGui::TextDisabled(
            "UP / DOWN  Navigate    ENTER  Select    ESC  Close");
    }

    ImGui::End();

    // Synchronize TextEditor with the final popup state.
    editor.SetCodeSuggestionPopupOpen(shouldOpen || state.IsOpenInBeforeFrame);

    ImGui::PopStyleVar(5);
    ImGui::PopStyleColor(5);

    return accepted;
}


LDDrift::GUI::GUI() = default;

void LDDrift::GUI::Initialize(GLFWwindow* glfwWindow) {
    GLB_assert(glfwWindow != nullptr)
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    ImGui_ImplGlfw_InitForOpenGL(glfwWindow, true);
    ImGui_ImplOpenGL3_Init();
    this->CreateNewWindow(CIRCLE_CONFIGURE_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(POLYGON_CONFIGURE_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(LINE_CONFIGURE_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(SET_KEY_TARGET_WINDOW_NAME, true, false,
                          "", {10, 10}, {100, 40}, false);
    this->CreateNewWindow(EXIT_WARNING_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(GAME_SETTING_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(SEE_OBJECTS_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(SEE_KEY_TARGETS_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(TEXTURE_MANAGER_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    this->CreateNewWindow(SCENE_MANAGEMENT_WINDOW_NAME, true, true,
                          "", {10, 10}, {100, 100}, false);
    ApplyLucidDriftEditorTheme();

    projectWatchTowerWindow.Initialize();
    mainWindow.Initialize();
    consoleWindow.Initialize();
}

std::pmr::vector<std::string> LDDrift::GUI::ExtractTextFromString(const std::string& text) {
    std::pmr::vector<std::string> result;
    const std::size_t textSize = text.size();
    std::size_t startTextLine = 0;
    std::size_t endTextLine = 0;
    while (endTextLine < textSize) {
        while (endTextLine < textSize && text[endTextLine] != '\n') {
            ++endTextLine;
        }
        result.push_back(text.substr(startTextLine, (endTextLine - startTextLine)));
        if (endTextLine < textSize) {
            ++endTextLine;
        }
        startTextLine = endTextLine;
    }
    return result;
}

void LDDrift::GUI::CreateNewWindow(const std::string& name,
                                   const bool canMoveWindow,
                                   const bool canResizeWindow,
                                   const std::string& textPrintInWindow,
                                   const VecPos2D& position,
                                   const VecPos2D& size,
                                   const bool SHOW) {
    defaultWindows.push_back({
        .name = name, .canMoveWindow = canMoveWindow, .canResizeWindow = canResizeWindow,
        .textPrintInWindow = LDDrift::GUI::ExtractTextFromString(textPrintInWindow),
        .position = position, .size = size, .Show = SHOW,
    });
}

void LDDrift::GUI::BeginRenderGUI() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

LDDrift::DefaultWindowsData LDDrift::GUI::GetWindow(const std::string& nameWindow) const {
    for (const auto& window : defaultWindows) {
        if (window.name == nameWindow) {
            return window;
        }
    }
    return {
        .name = NULL_STRING, .canMoveWindow = false, .canResizeWindow = false, .textPrintInWindow = {},
        .position = {0, 0}, .size = {0, 0}
    };
}

LDDrift::DefaultWindowsData* LDDrift::GUI::GetWindowPTR(const std::string& nameWindow) {
    const std::size_t windowNumber = defaultWindows.size();
    for (std::size_t windowIndex = 0; windowIndex < windowNumber; ++windowIndex) {
        if (defaultWindows[windowIndex].name == nameWindow) {
            return &defaultWindows[windowIndex];
        }
    }
    return nullptr;
}

namespace
{
    LDDrift::Scene* GetCurrentEditorScene()
    {
        if (LDDrift::CORE_PTR == nullptr)
            return nullptr;
        return LDDrift::CORE_PTR->sceneManager.GetCurrentScene();
    }

    bool GetActorGeometryAndTransform(
        LDDrift::Scene& scene,
        const std::string& actorName,
        LDDrift::CMP_Geometry*& geometry,
        LDDrift::CMP_Transform*& transform)
    {
        geometry = nullptr;
        transform = nullptr;
        const LDDrift::Scene::ActorInfo actor = scene.GetActor(actorName);

        if (actor.geometryConfig.has_value())
            geometry = actor.geometryConfig.value();
        if (actor.transformConfig.has_value())
            transform = actor.transformConfig.value();

        return geometry != nullptr && transform != nullptr;
    }

    void RefreshActorInShapeRenderer(LDDrift::Scene& scene, const std::string& actorName)
    {
        const std::optional<std::uint64_t> actorID = scene.FindActorID(actorName);
        if (!actorID.has_value())
            return;

        scene.UpdateEntityOfScene(actorName);
        const LDDrift::Scene::ActorInfo actor = scene.GetActor(actorName);
        if (!actor.renderConfig.has_value() || actor.renderConfig.value() == nullptr)
            return;

        LDDrift::CORE_PTR->shape_render.RemoveActor(actorID.value());
        LDDrift::CORE_PTR->shape_render.AddActor(actor.renderConfig.value());
    }

    bool RemoveSceneActorAndRendererData(LDDrift::Scene& scene, const std::string& actorName)
    {
        const std::optional<std::uint64_t> actorID = scene.FindActorID(actorName);
        if (!actorID.has_value())
            return false;

        LDDrift::CORE_PTR->shape_render.RemoveActor(actorID.value());
        scene.RemoveActor(actorName);
        return !scene.FindActorID(actorName).has_value();
    }

    bool CreateGeometryActor(
        LDDrift::Scene& scene,
        const std::string& actorName,
        const std::pmr::vector<LDDrift::VecPos2D>& positions,
        const LDDrift::VecCol& color,
        const float thickness = -1.0f,
        const LDDrift::JoinLineType joinLineType = LDDrift::JoinLineType::Null)
    {
        if (actorName.empty() || positions.size() < 3 || scene.FindActorID(actorName).has_value())
            return false;

        LDDrift::Scene::AddActorInfo actorInfo{};
        actorInfo.EntityName = actorName;
        actorInfo.transformConfig = LDDrift::Scene::TransformConfig{
            .rot = LDDrift::Angle{0.0f},
            .scl = LDDrift::CMP_Transform::Scale{.x = 1.0f, .y = 1.0f},
            .trs = LDDrift::VecPos2D{0.0f, 0.0f}
        };
        actorInfo.geometryConfig = LDDrift::Scene::GeometryConfig{
            .colors = color,
            .positions = positions,
            .thickness = thickness,
            .joinLineType = joinLineType
        };
        actorInfo.renderConfig = LDDrift::Scene::RenderConfig{
            .colors = color,
            .positions = positions,
            .ColorMultiplierOnRenderColorActor_ = 1.0f
        };

        scene.CreateActor(actorInfo);
        if (!scene.FindActorID(actorName).has_value())
            return false;

        RefreshActorInShapeRenderer(scene, actorName);
        return true;
    }

    std::pmr::vector<LDDrift::VecPos2D> BuildCirclePoints(
        const float centerX,
        const float centerY,
        const float radius,
        const int pointCount)
    {
        std::pmr::vector<LDDrift::VecPos2D> points;
        if (radius <= 0.0f || pointCount < 3)
            return points;

        points.reserve(static_cast<std::size_t>(pointCount));
        constexpr float TwoPi = 2.0f * std::numbers::pi_v<float>;

        for (int pointIndex = 0; pointIndex < pointCount; ++pointIndex) {
            const float angle = TwoPi * static_cast<float>(pointIndex) /
                                static_cast<float>(pointCount);
            points.emplace_back(
                centerX + radius * std::cos(angle),
                centerY + radius * std::sin(angle)
            );
        }
        return points;
    }

    bool BuildLineQuad(
        const LDDrift::VecPos2D& start,
        const LDDrift::VecPos2D& end,
        const float thickness,
        std::pmr::vector<LDDrift::VecPos2D>& points)
    {
        const LDDrift::VecPos2D direction = end - start;
        const float length = direction.Length();
        if (length <= std::numeric_limits<float>::epsilon() || thickness <= 0.0f)
            return false;

        LDDrift::VecPos2D normal{-direction.Y / length, direction.X / length};
        normal *= thickness * 0.5f;

        points.clear();
        points.reserve(4);
        points.push_back(start - normal);
        points.push_back(end - normal);
        points.push_back(end + normal);
        points.push_back(start + normal);
        return true;
    }

    void ApplyGeometryColorAndOutline(
        LDDrift::CMP_Geometry& geometry,
        const LDDrift::VecCol& color,
        const bool useOutline,
        const float outlineThickness,
        const LDDrift::JoinLineType joinLineType)
    {
        geometry.SetFillColor(color);
        if (useOutline) {
            geometry.EnableThickness(outlineThickness);
            geometry.EnableJoinLineAlgorithm(joinLineType);
        } else {
            geometry.DisableThickness();
            geometry.DisableJoinLineAlgorithm();
        }
    }

    bool LoadActorColorAndPoints(
        LDDrift::Scene& scene,
        const std::string& actorName,
        LDDrift::CMP_Geometry*& geometry,
        LDDrift::CMP_Transform*& transform,
        std::pmr::vector<LDDrift::VecPos2D>& positions,
        float color[4])
    {
        if (!GetActorGeometryAndTransform(scene, actorName, geometry, transform))
            return false;

        positions = geometry->GetPoints();
        if (positions.size() < 3)
            return false;

        const LDDrift::VecCol actorColor = geometry->GetColors();
        color[0] = actorColor.R;
        color[1] = actorColor.G;
        color[2] = actorColor.B;
        color[3] = actorColor.A;
        return true;
    }

    void DrawShapeColorEditor(const char* label, float color[4])
    {
        ImGui::ColorEdit4(label, color, ImGuiColorEditFlags_NoInputs);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(190.0f);
        ImGui::InputFloat4("##RGBA", color, "%.2f");
        for (int component = 0; component < 4; ++component)
            color[component] = std::clamp(color[component], 0.0f, 1.0f);
    }

    LDDrift::JoinLineType GetJoinLineTypeFromIndex(const int index)
    {
        switch (index) {
        case 1: return LDDrift::JoinLineType::Round;
        case 2: return LDDrift::JoinLineType::Bevel;
        default: return LDDrift::JoinLineType::Miter;
        }
    }

    int GetJoinLineIndex(const LDDrift::CMP_Geometry& geometry)
    {
        if (!geometry.IsEnableJoinLineAlgorithm())
            return 0;

        switch (geometry.GetJoinLineAlgorithm()) {
        case LDDrift::JoinLineType::Round: return 1;
        case LDDrift::JoinLineType::Bevel: return 2;
        case LDDrift::JoinLineType::Miter:
        case LDDrift::JoinLineType::Null:
        default: return 0;
        }
    }

    void EnsurePolygonPointStorage(std::pmr::vector<int>& positions, const int pointCount)
    {
        const std::size_t requiredSize = static_cast<std::size_t>(pointCount) * 2;
        const std::size_t oldPointCount = positions.size() / 2;
        if (positions.size() == requiredSize)
            return;

        positions.resize(requiredSize, 0);
        constexpr float DefaultRadius = 70.0f;
        constexpr float DefaultCenterX = 180.0f;
        constexpr float DefaultCenterY = 150.0f;
        constexpr float TwoPi = 2.0f * std::numbers::pi_v<float>;

        for (std::size_t index = oldPointCount; index < static_cast<std::size_t>(pointCount); ++index) {
            const float angle = TwoPi * static_cast<float>(index) / static_cast<float>(pointCount);
            positions[index * 2] = static_cast<int>(std::lround(DefaultCenterX + DefaultRadius * std::cos(angle)));
            positions[index * 2 + 1] = static_cast<int>(std::lround(DefaultCenterY + DefaultRadius * std::sin(angle)));
        }
    }

    std::pmr::vector<LDDrift::VecPos2D> MakePolygonPoints(const std::pmr::vector<int>& pointPositions)
    {
        std::pmr::vector<LDDrift::VecPos2D> points;
        points.reserve(pointPositions.size() / 2);
        for (std::size_t index = 0; index + 1 < pointPositions.size(); index += 2) {
            points.emplace_back(
                static_cast<float>(pointPositions[index]),
                static_cast<float>(pointPositions[index + 1])
            );
        }
        return points;
    }
}

void LDDrift::GUI::CircleConfigureWindowHandler(DefaultWindowsData* window) {
    if (window == nullptr || window->name != CIRCLE_CONFIGURE_WINDOW_NAME)
        return;

    static int mode = 0;
    static int pointCount = 48;
    static float radius = 50.0f;
    static float center[2] = {180.0f, 150.0f};
    static float color[4] = {0.15f, 0.65f, 0.75f, 1.0f};
    static bool useOutline = false;
    static float outlineThickness = 2.0f;
    static std::string loadedActorName;
    static char configureName[256]{};
    static char deleteName[256]{};
    static std::string message;

    ImGui::RadioButton("Create", &mode, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Configure", &mode, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Delete", &mode, 2);
    ImGui::Separator();

    LDDrift::Scene* scene = GetCurrentEditorScene();
    if (scene == nullptr) {
        ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "No active scene.");
        return;
    }

    const auto drawCreationSettings = [&]() {
        ImGui::InputInt("Point count", &pointCount);
        pointCount = std::clamp(pointCount, 8, 512);
        ImGui::InputFloat("Radius", &radius, 1.0f, 10.0f, "%.1f");
        radius = std::max(radius, 1.0f);
        ImGui::InputFloat2("Center", center, "%.1f");
        DrawShapeColorEditor("Color", color);
        ImGui::Checkbox("Round outline", &useOutline);
        if (useOutline) {
            ImGui::InputFloat("Outline thickness", &outlineThickness, 0.5f, 2.0f, "%.1f");
            outlineThickness = std::max(outlineThickness, 0.1f);
        }
    };

    if (mode == 0) {
        ImGui::TextUnformatted("Create Circle Actor");
        ImGui::InputTextWithHint("##NewCircleName", "Actor name", window->Buffer, sizeof(window->Buffer));
        drawCreationSettings();

        if (ImGui::Button("Create Circle")) {
            const std::string actorName = window->Buffer;
            const auto points = BuildCirclePoints(center[0], center[1], radius, pointCount);
            const LDDrift::VecCol actorColor{color[0], color[1], color[2], color[3]};
            const bool created = CreateGeometryActor(
                *scene, actorName, points, actorColor,
                useOutline ? outlineThickness : -1.0f,
                useOutline ? LDDrift::JoinLineType::Round : LDDrift::JoinLineType::Null
            );
            message = created ? "Circle created successfully." :
                "Could not create circle. Check its name and make sure it is unique.";
            if (created)
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("Close"))
            window->Show = false;
    } else if (mode == 1) {
        ImGui::TextUnformatted("Configure Circle Actor");
        ImGui::InputTextWithHint("##ConfigureCircleName", "Actor name", configureName, sizeof(configureName));
        ImGui::SameLine();

        if (ImGui::Button("Load")) {
            LDDrift::CMP_Geometry* geometry = nullptr;
            LDDrift::CMP_Transform* transform = nullptr;
            std::pmr::vector<LDDrift::VecPos2D> points;

            if (LoadActorColorAndPoints(*scene, configureName, geometry, transform, points, color)) {
                pointCount = std::clamp(static_cast<int>(points.size()), 8, 512);
                LDDrift::VecPos2D calculatedCenter{0.0f, 0.0f};
                for (const auto& point : points)
                    calculatedCenter += point;
                calculatedCenter /= static_cast<float>(points.size());
                center[0] = calculatedCenter.X;
                center[1] = calculatedCenter.Y;
                radius = (points.front() - calculatedCenter).Length();
                useOutline = geometry->IsEnableThickness() && geometry->IsEnableJoinLineAlgorithm();
                if (useOutline)
                    outlineThickness = geometry->GetThickness();
                loadedActorName = configureName;
                message = "Actor loaded.";
            } else {
                loadedActorName.clear();
                message = "Actor not found or it has no Geometry and Transform components.";
            }
        }

        if (!loadedActorName.empty()) {
            ImGui::TextDisabled("Editing: %s", loadedActorName.c_str());
            drawCreationSettings();
            if (ImGui::Button("Apply Changes")) {
                LDDrift::CMP_Geometry* geometry = nullptr;
                LDDrift::CMP_Transform* transform = nullptr;
                if (GetActorGeometryAndTransform(*scene, loadedActorName, geometry, transform)) {
                    const auto points = BuildCirclePoints(center[0], center[1], radius, pointCount);
                    geometry->SetPointCount(points.size());
                    for (std::size_t index = 0; index < points.size(); ++index)
                        geometry->SetPoint(static_cast<std::uint32_t>(index), points[index]);
                    ApplyGeometryColorAndOutline(
                        *geometry,
                        LDDrift::VecCol{color[0], color[1], color[2], color[3]},
                        useOutline, outlineThickness, LDDrift::JoinLineType::Round
                    );
                    RefreshActorInShapeRenderer(*scene, loadedActorName);
                    message = "Circle updated.";
                } else {
                    message = "The selected actor no longer has the required components.";
                    loadedActorName.clear();
                }
            }
        }

        if (ImGui::Button("Close"))
            window->Show = false;
    } else {
        ImGui::TextUnformatted("Delete Circle Actor");
        ImGui::InputTextWithHint("##DeleteCircleName", "Actor name", deleteName, sizeof(deleteName));
        if (ImGui::Button("Delete Circle")) {
            const bool removed = RemoveSceneActorAndRendererData(*scene, deleteName);
            message = removed ? "Circle actor removed." : "Actor not found.";
            if (removed) {
                if (loadedActorName == deleteName)
                    loadedActorName.clear();
                deleteName[0] = '\0';
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Close"))
            window->Show = false;
    }

    if (!message.empty())
        ImGui::TextWrapped("%s", message.c_str());
}

void LDDrift::GUI::LineConfigureWindowHandler(DefaultWindowsData* window) const {
    if (window == nullptr || window->name != LINE_CONFIGURE_WINDOW_NAME)
        return;

    static int mode = 0;
    static float start[2] = {80.0f, 100.0f};
    static float end[2] = {260.0f, 180.0f};
    static float thickness = 6.0f;
    static float color[4] = {0.85f, 0.75f, 0.25f, 1.0f};
    static char configureName[256]{};
    static char deleteName[256]{};
    static std::string loadedActorName;
    static std::string message;

    ImGui::RadioButton("Create", &mode, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Configure", &mode, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Delete", &mode, 2);
    ImGui::Separator();

    LDDrift::Scene* scene = GetCurrentEditorScene();
    if (scene == nullptr) {
        ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "No active scene.");
        return;
    }

    const auto drawLineSettings = [&]() {
        ImGui::InputFloat2("Start", start, "%.1f");
        ImGui::InputFloat2("End", end, "%.1f");
        ImGui::InputFloat("Width", &thickness, 0.5f, 2.0f, "%.1f");
        thickness = std::max(thickness, 0.1f);
        DrawShapeColorEditor("Color", color);
    };

    if (mode == 0) {
        ImGui::TextUnformatted("Create Line Actor");
        ImGui::InputTextWithHint("##NewLineName", "Actor name", window->Buffer, sizeof(window->Buffer));
        drawLineSettings();
        if (ImGui::Button("Create Line")) {
            std::pmr::vector<LDDrift::VecPos2D> points;
            const bool validLine = BuildLineQuad(
                LDDrift::VecPos2D{start[0], start[1]},
                LDDrift::VecPos2D{end[0], end[1]},
                thickness,
                points
            );

            if (!validLine) {
                message = "Start and End must be different points.";
            } else {
                const bool created = CreateGeometryActor(
                    *scene,
                    window->Buffer,
                    points,
                    LDDrift::VecCol{color[0], color[1], color[2], color[3]}
                );
                message = created ? "Line created successfully." :
                    "Could not create line. Check its name and make sure it is unique.";
                if (created)
                    std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Close"))
            window->Show = false;
    } else if (mode == 1) {
        ImGui::TextUnformatted("Configure Line Actor");
        ImGui::InputTextWithHint("##ConfigureLineName", "Actor name", configureName, sizeof(configureName));
        ImGui::SameLine();
        if (ImGui::Button("Load")) {
            LDDrift::CMP_Geometry* geometry = nullptr;
            LDDrift::CMP_Transform* transform = nullptr;
            std::pmr::vector<LDDrift::VecPos2D> points;
            if (LoadActorColorAndPoints(*scene, configureName, geometry, transform, points, color) && points.size() == 4) {
                const LDDrift::VecPos2D startPoint = (points[0] + points[3]) / 2.0f;
                const LDDrift::VecPos2D endPoint = (points[1] + points[2]) / 2.0f;
                start[0] = startPoint.X;
                start[1] = startPoint.Y;
                end[0] = endPoint.X;
                end[1] = endPoint.Y;
                thickness = (points[3] - points[0]).Length();
                loadedActorName = configureName;
                message = "Line loaded.";
            } else {
                loadedActorName.clear();
                message = "Actor not found or it is not a four-vertex line actor.";
            }
        }

        if (!loadedActorName.empty()) {
            ImGui::TextDisabled("Editing: %s", loadedActorName.c_str());
            drawLineSettings();
            if (ImGui::Button("Apply Changes")) {
                std::pmr::vector<LDDrift::VecPos2D> points;
                const bool validLine = BuildLineQuad(
                    LDDrift::VecPos2D{start[0], start[1]},
                    LDDrift::VecPos2D{end[0], end[1]},
                    thickness,
                    points
                );

                LDDrift::CMP_Geometry* geometry = nullptr;
                LDDrift::CMP_Transform* transform = nullptr;
                if (!validLine) {
                    message = "Start and End must be different points.";
                } else if (GetActorGeometryAndTransform(*scene, loadedActorName, geometry, transform)) {
                    geometry->SetPointCount(points.size());
                    for (std::size_t index = 0; index < points.size(); ++index)
                        geometry->SetPoint(static_cast<std::uint32_t>(index), points[index]);
                    ApplyGeometryColorAndOutline(
                        *geometry,
                        LDDrift::VecCol{color[0], color[1], color[2], color[3]},
                        false,
                        -1.0f,
                        LDDrift::JoinLineType::Null
                    );
                    RefreshActorInShapeRenderer(*scene, loadedActorName);
                    message = "Line updated.";
                } else {
                    message = "The selected actor no longer has the required components.";
                    loadedActorName.clear();
                }
            }
        }
        if (ImGui::Button("Close"))
            window->Show = false;
    } else {
        ImGui::TextUnformatted("Delete Line Actor");
        ImGui::InputTextWithHint("##DeleteLineName", "Actor name", deleteName, sizeof(deleteName));
        if (ImGui::Button("Delete Line")) {
            const bool removed = RemoveSceneActorAndRendererData(*scene, deleteName);
            message = removed ? "Line actor removed." : "Actor not found.";
            if (removed) {
                if (loadedActorName == deleteName)
                    loadedActorName.clear();
                deleteName[0] = '\0';
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Close"))
            window->Show = false;
    }

    if (!message.empty())
        ImGui::TextWrapped("%s", message.c_str());
}

void LDDrift::GUI::PolygonConfigureWindowHandler(DefaultWindowsData* window) const {
    if (window == nullptr || window->name != POLYGON_CONFIGURE_WINDOW_NAME)
        return;

    static int mode = 0;
    static int pointCount = 3;
    static std::pmr::vector<int> pointPositions{100, 100, 240, 100, 170, 220};
    static float color[4] = {0.20f, 0.62f, 0.36f, 1.0f};
    static bool useOutline = false;
    static float outlineThickness = 3.0f;
    static int joinTypeIndex = 0;
    static char configureName[256]{};
    static char deleteName[256]{};
    static std::string loadedActorName;
    static std::string message;

    ImGui::RadioButton("Create", &mode, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Configure", &mode, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Delete", &mode, 2);
    ImGui::Separator();

    LDDrift::Scene* scene = GetCurrentEditorScene();
    if (scene == nullptr) {
        ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "No active scene.");
        return;
    }

    const auto drawPolygonSettings = [&]() {
        if (ImGui::InputInt("Point count", &pointCount)) {
            pointCount = std::clamp(pointCount, 3, 100);
            EnsurePolygonPointStorage(pointPositions, pointCount);
        }
        pointCount = std::clamp(pointCount, 3, 100);
        EnsurePolygonPointStorage(pointPositions, pointCount);

        DrawShapeColorEditor("Fill color", color);
        ImGui::Checkbox("Outline", &useOutline);
        if (useOutline) {
            ImGui::InputFloat("Outline thickness", &outlineThickness, 0.5f, 2.0f, "%.1f");
            outlineThickness = std::max(outlineThickness, 0.1f);
            const char* joinTypes[] = {"Miter", "Round", "Bevel"};
            ImGui::Combo("Join algorithm", &joinTypeIndex, joinTypes, IM_ARRAYSIZE(joinTypes));
        }

        ImGui::Separator();
        ImGui::TextUnformatted("Vertex positions");
        ImGui::BeginChild("##PolygonPointInputs", ImVec2(0.0f, 220.0f), true);
        for (int pointIndex = 0; pointIndex < pointCount; ++pointIndex) {
            ImGui::PushID(pointIndex);
            ImGui::Text("Point %d", pointIndex);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(105.0f);
            ImGui::InputInt("X", &pointPositions[static_cast<std::size_t>(pointIndex) * 2]);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(105.0f);
            ImGui::InputInt("Y", &pointPositions[static_cast<std::size_t>(pointIndex) * 2 + 1]);
            ImGui::PopID();
        }
        ImGui::EndChild();
    };

    if (mode == 0) {
        ImGui::TextUnformatted("Create Polygon Actor");
        ImGui::InputTextWithHint("##NewPolygonName", "Actor name", window->Buffer, sizeof(window->Buffer));
        drawPolygonSettings();
        if (ImGui::Button("Create Polygon")) {
            const auto points = MakePolygonPoints(pointPositions);
            const LDDrift::VecCol actorColor{color[0], color[1], color[2], color[3]};
            const bool created = CreateGeometryActor(
                *scene,
                window->Buffer,
                points,
                actorColor,
                useOutline ? outlineThickness : -1.0f,
                useOutline ? GetJoinLineTypeFromIndex(joinTypeIndex) : LDDrift::JoinLineType::Null
            );
            message = created ? "Polygon created successfully." :
                "Could not create polygon. Check its name and vertex positions.";
            if (created)
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("Close"))
            window->Show = false;
    } else if (mode == 1) {
        ImGui::TextUnformatted("Configure Polygon Actor");
        ImGui::InputTextWithHint("##ConfigurePolygonName", "Actor name", configureName, sizeof(configureName));
        ImGui::SameLine();
        if (ImGui::Button("Load")) {
            LDDrift::CMP_Geometry* geometry = nullptr;
            LDDrift::CMP_Transform* transform = nullptr;
            std::pmr::vector<LDDrift::VecPos2D> points;
            if (LoadActorColorAndPoints(*scene, configureName, geometry, transform, points, color)) {
                pointCount = std::clamp(static_cast<int>(points.size()), 3, 100);
                pointPositions.resize(static_cast<std::size_t>(pointCount) * 2);
                for (int index = 0; index < pointCount; ++index) {
                    pointPositions[static_cast<std::size_t>(index) * 2] =
                        static_cast<int>(std::lround(points[static_cast<std::size_t>(index)].X));
                    pointPositions[static_cast<std::size_t>(index) * 2 + 1] =
                        static_cast<int>(std::lround(points[static_cast<std::size_t>(index)].Y));
                }
                useOutline = geometry->IsEnableThickness() && geometry->IsEnableJoinLineAlgorithm();
                if (useOutline) {
                    outlineThickness = geometry->GetThickness();
                    joinTypeIndex = GetJoinLineIndex(*geometry);
                }
                loadedActorName = configureName;
                message = "Polygon loaded.";
            } else {
                loadedActorName.clear();
                message = "Actor not found or it has no Geometry and Transform components.";
            }
        }

        if (!loadedActorName.empty()) {
            ImGui::TextDisabled("Editing: %s", loadedActorName.c_str());
            drawPolygonSettings();
            if (ImGui::Button("Apply Changes")) {
                LDDrift::CMP_Geometry* geometry = nullptr;
                LDDrift::CMP_Transform* transform = nullptr;
                if (GetActorGeometryAndTransform(*scene, loadedActorName, geometry, transform)) {
                    const auto points = MakePolygonPoints(pointPositions);
                    geometry->SetPointCount(points.size());
                    for (std::size_t index = 0; index < points.size(); ++index)
                        geometry->SetPoint(static_cast<std::uint32_t>(index), points[index]);
                    ApplyGeometryColorAndOutline(
                        *geometry,
                        LDDrift::VecCol{color[0], color[1], color[2], color[3]},
                        useOutline,
                        outlineThickness,
                        GetJoinLineTypeFromIndex(joinTypeIndex)
                    );
                    RefreshActorInShapeRenderer(*scene, loadedActorName);
                    message = "Polygon updated.";
                } else {
                    message = "The selected actor no longer has the required components.";
                    loadedActorName.clear();
                }
            }
        }
        if (ImGui::Button("Close"))
            window->Show = false;
    } else {
        ImGui::TextUnformatted("Delete Polygon Actor");
        ImGui::InputTextWithHint("##DeletePolygonName", "Actor name", deleteName, sizeof(deleteName));
        if (ImGui::Button("Delete Polygon")) {
            const bool removed = RemoveSceneActorAndRendererData(*scene, deleteName);
            message = removed ? "Polygon actor removed." : "Actor not found.";
            if (removed) {
                if (loadedActorName == deleteName)
                    loadedActorName.clear();
                deleteName[0] = '\0';
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Close"))
            window->Show = false;
    }

    if (!message.empty())
        ImGui::TextWrapped("%s", message.c_str());
}

void LDDrift::GUI::SetKeyTargetWindowHandler(DefaultWindowsData* window) {
    if (window->name != SET_KEY_TARGET_WINDOW_NAME) {
        return;
    }
    this->SearchableCombo(window->Buffer,
                          LDDrift::KeyBoardKeyName);
    ImGui::Separator();
    if (ImGui::Button("Set")) {
        LDDrift::input::Keyboard::SetKeyTarget(std::string(window->Buffer));
        options.emplace_back(window->Buffer);
        window->Show = false;
        std::memset(window->Buffer, '\0', sizeof(window->Buffer));
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear")) {
        std::memset(window->Buffer, '\0', sizeof(window->Buffer));
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        window->Show = false;
        std::memset(window->Buffer, '\0', sizeof(window->Buffer));
    }
}

void LDDrift::GUI::TransformString(std::string& text) {
    std::size_t pos = 0;

    while ((pos = text.find('\t', pos)) != std::string::npos) {
        text.replace(pos, 1, "    ");
        pos += 4;
    }
}

bool LDDrift::GUI::ValidChar(const char c) {
    return (c >= 65 && c <= 90) ||
        (c >= 97 && c <= 122) ||
        (c >= '0' && c <= '9') ||
        c == ':' || c == '_';
}

void LDDrift::GUI::PopupCompletionLogic() {
    TextEditor& editor = ImGuiEditorWindow.editorWindow;
    if (!popupCompletionState.ShowPopup) {
        popupCompletionState.WasOpen = false;
        editor.SetCodeSuggestionPopupOpen(false);
        return;
    }
    std::string line = editor.GetCurrentLineText();
    TransformString(line);
    const TextEditor::Coordinates cursorPos = editor.GetCursorPosition();
    int startPos = cursorPos.mColumn - 1;
    while (startPos > LOWER_BOUND_WHILE_LOOP && ValidChar(line[startPos])) {
        --startPos;
    }
    ++startPos;

    const std::string text = line.substr(startPos, cursorPos.mColumn - startPos);


    if (const std::pmr::vector<std::string> suggestions = CORE_PTR->codePathfinder.GetSuggestions(text);
        DrawCodeSuggestionPopup(popupCompletionState.ShowPopup, suggestions,
                                popupCompletionState.selectedSuggestion, {
                                    editor.GetCursorScreenPosition().x + 20,
                                    editor.GetCursorScreenPosition().y
                                })) {
        RemoveTextFromCurrentLine(editor, text);
        editor.InsertText(popupCompletionState.selectedSuggestion);
        popupCompletionState.selectedSuggestion.clear();
    }
}

void LDDrift::GUI::EndRenderGUI() {
    EditorShellState& editorState = GetEditorShellState();

    DrawEditorRoot(*this, editorState);

    if (editorState.showProject) {
        DrawProjectExplorerPanel(*this, editorState);
    }

    if (editorState.showEngine) {
        if (ImGui::Begin(MAIN_WINDOW_NAME, &editorState.showEngine))
            mainWindow.Render();
        ImGui::End();
    }

    if (editorState.showInspector)
        DrawInspectorPanel(editorState.showInspector, editorState);

    if (editorState.showConsole) {
        if (ImGui::Begin(CONSOLE_WINDOW_NAME, &editorState.showConsole))
            consoleWindow.Render();
        ImGui::End();
    }

    for (DefaultWindowsData& window : defaultWindows) {
        if (!window.Show || window.name.empty()) {
            continue;
        }

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize;
        ImGui::SetNextWindowSizeConstraints(
            ImVec2(0.0f, 0.0f),
            ImVec2(FLT_MAX, 500.0f)
        );

        if (!window.canResizeWindow)
            flags |= ImGuiWindowFlags_NoResize;
        if (!window.canMoveWindow)
            flags |= ImGuiWindowFlags_NoMove;

        const bool isUtilityWindow =
            window.name == CIRCLE_CONFIGURE_WINDOW_NAME ||
            window.name == POLYGON_CONFIGURE_WINDOW_NAME ||
            window.name == LINE_CONFIGURE_WINDOW_NAME ||
            window.name == SET_KEY_TARGET_WINDOW_NAME ||
            window.name == EXIT_WARNING_WINDOW_NAME ||
            window.name == GAME_SETTING_WINDOW_NAME ||
            window.name == SEE_OBJECTS_WINDOW_NAME ||
            window.name == SEE_KEY_TARGETS_WINDOW_NAME ||
            window.name == TEXTURE_MANAGER_WINDOW_NAME ||
            window.name == SCENE_MANAGEMENT_WINDOW_NAME;

        if (!isUtilityWindow) {
            ImGui::SetNextWindowSize(ImVec2(window.size.X, window.size.Y), ImGuiCond_FirstUseEver);
            ImGui::SetNextWindowPos(ImVec2(window.position.X, window.position.Y), ImGuiCond_FirstUseEver);
        }

        if (ImGui::Begin(window.name.c_str(), nullptr, flags)) {
            CircleConfigureWindowHandler(&window);
            LineConfigureWindowHandler(&window);
            PolygonConfigureWindowHandler(&window);
            GameSettingWindowHandler(&window);
            SetKeyTargetWindowHandler(&window);
            SeeObjectsWindowHandler(&window);
            SeeKeyTargetsOfKeyboardWindowHandler(&window);
            TextureManagerWindowHandler(&window);
            SceneManagementWindowHandler(&window);

            for (const std::string& text : window.textPrintInWindow)
                ImGui::TextUnformatted(text.c_str());
        }

        ImGui::End();
    }

    if (ImGuiEditorWindow.Show && !ImGuiEditorWindow.name.empty()) {
        if (editorState.centralDockNode != 0)
            ImGui::SetNextWindowDockID(editorState.centralDockNode, ImGuiCond_FirstUseEver);

        if (ImGui::Begin(ImGuiEditorWindow.name.c_str(), &ImGuiEditorWindow.Show)) {
            if (ImGui::Button("Save"))
                SaveCurrentEditorDocument(*this);

            ImGui::SameLine();

            if (ImGui::Button("Close"))
                ImGuiEditorWindow.Show = false;

            ImGui::SameLine();
            ImGui::TextDisabled("Ctrl + T  Code suggestions");

            ImGui::Separator();

            auto& editor = ImGuiEditorWindow.editorWindow;

            if (LDDrift::input::Keyboard::IsKeyHeld(
                    LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
                LDDrift::input::Keyboard::IsKeyPressed(
                    LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_T)) {
                popupCompletionState.ShowPopup = true;
            }

            PopupCompletionLogic();
            editor.SetCodeSuggestionPopupOpen(popupCompletionState.IsOpenInBeforeFrame);

            editor.Render(
                "##Code",
                ImVec2(-1.0f, -1.0f),
                true
            );

            popupCompletionState.IsOpenInBeforeFrame = false;
            editor.SetCodeSuggestionPopupOpen(popupCompletionState.ShowPopup);
        }

        ImGui::End();
    }

    if (popupCompletionState.ShowPopup) {
        if (ImGuiWindow* popupWindow =
            ImGui::FindWindowByName("##LD_CodeSuggestionPopup")) {
            ImGui::BringWindowToDisplayFront(popupWindow);
        }
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void LDDrift::GUI::UpdateWindow(const std::string& windowName) {
    for (auto& window : defaultWindows) {
        if (window.name == windowName) {
            window.textPrintInWindow.clear();
            break;
        }
    }
}

std::string LDDrift::GUI::GetCodeBuffer() const {
    return ImGuiEditorWindow.editorWindow.GetText();
}

void LDDrift::GUI::CreateNewEditor(const std::string& name, const bool canShowWindow) {
    ImGuiEditorWindow.name = name;
    ImGuiEditorWindow.Show = canShowWindow;
}

void LDDrift::GUI::SetTextForWindow(const std::string& windowName, const std::string& text,
                                    const bool deletePreviousMessages) {
    for (DefaultWindowsData& window : defaultWindows) {
        if (window.name == windowName) {
            if (deletePreviousMessages) {
                window.textPrintInWindow.clear();
            }
            for (const std::string& line : LDDrift::GUI::ExtractTextFromString(text)) {
                window.textPrintInWindow.push_back(line);
            }
            break;
        }
    }
}

void LDDrift::GUI::RenameEditorWindow(const std::string& newWindowName) {
    ImGuiEditorWindow.name = newWindowName;
}

void LDDrift::GUI::SetShowEditorWindow(const bool show) {
    ImGuiEditorWindow.Show = show;
}

int LDDrift::GUI::CodeEditorCallback(ImGuiInputTextCallbackData* data) {
    if (data->EventFlag == ImGuiInputTextFlags_CallbackCompletion &&
        data->EventKey == ImGuiKey_Tab) {
        constexpr const char* Indentation = "    ";

        if (data->HasSelection()) {
            const int SelectionStart = data->SelectionStart;
            const int SelectionSize =
                data->SelectionEnd - data->SelectionStart;

            data->DeleteChars(SelectionStart, SelectionSize);
            data->InsertChars(SelectionStart, Indentation);
        } else {
            data->InsertChars(data->CursorPos, Indentation);
        }
    }

    return 0;
}

void LDDrift::GUI::GameSettingWindowHandler(DefaultWindowsData* window) {
    if (window->name != GAME_SETTING_WINDOW_NAME) {
        return;
    }
    static bool checkbox = false;
    ImGui::Separator();
    ImGui::TextUnformatted("actors");
    if (ImGui::Button("Circle")) {
        DefaultWindowsData* circleWindow = GetWindowPTR(CIRCLE_CONFIGURE_WINDOW_NAME);
        NPV_assert(circleWindow)
        circleWindow->Show = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Polygon")) {
        DefaultWindowsData* polygonWindow = GetWindowPTR(POLYGON_CONFIGURE_WINDOW_NAME);
        NPV_assert(polygonWindow)
        polygonWindow->Show = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Line")) {
        DefaultWindowsData* lineWindow = GetWindowPTR(LINE_CONFIGURE_WINDOW_NAME);
        NPV_assert(lineWindow)
        lineWindow->Show = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Texture")) {
        DefaultWindowsData* textureWindow = GetWindowPTR(TEXTURE_MANAGER_WINDOW_NAME);
        NPV_assert(textureWindow)
        textureWindow->Show = true;
    }
    ImGui::SameLine();
    const std::string buttonName = "scene ( current: " + CORE_PTR->sceneManager.GetCurrentSceneName() + ')';
    if (ImGui::Button(buttonName.c_str())) {
        GetWindowPTR(SCENE_MANAGEMENT_WINDOW_NAME)->Show = true;
    }
    ImGui::Separator();
    ImGui::TextUnformatted("Camera");

    ImGui::Text("Camera Speed: %s", std::to_string(CORE_PTR->camera.GetSpeed()).c_str());
    ImGui::SameLine();
    if (ImGui::Button("-##Sub Speed")) {
        CORE_PTR->camera.SubSpeedCamera(50);
    }
    ImGui::SameLine();
    if (ImGui::Button("+##Add Speed")) {
        CORE_PTR->camera.AddSpeedCamera(50);
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset##Reset Speed Camera Value")) {
        CORE_PTR->camera.SetSpeedCamera(50);
    }
    ImGui::Text("Camera Zoom: %s", std::to_string(CORE_PTR->camera.GetZoom()).c_str());
    ImGui::SameLine();
    if (ImGui::Button("-##Sub Zoom")) {
        CORE_PTR->camera.SubZoomCamera(1.0f);
        const auto viewProjection = CORE_PTR->mainRenderer.UpdateViewMatrix();
        CORE_PTR->shape_render.SetViewMatrix(viewProjection);
    }
    ImGui::SameLine();
    if (ImGui::Button("+##Add Zoom")) {
        CORE_PTR->camera.AddZoomCamera(1.0f);
        const auto viewProjection = CORE_PTR->mainRenderer.UpdateViewMatrix();
        CORE_PTR->shape_render.SetViewMatrix(viewProjection);
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset##Reset Zoom Camera Value")) {
        CORE_PTR->camera.SetZoomCamera(1);
        const auto viewProjection = CORE_PTR->mainRenderer.UpdateViewMatrix();
        CORE_PTR->shape_render.SetViewMatrix(viewProjection);
    }
    ImGui::Separator();
    ImGui::Checkbox("See Objects## se objects window", &checkbox);
    /*if (checkbox && (CORE_PTR->sceneManager.GetCurrentScene()->circleShapes.size() != 0 || CORE_PTR->sceneManager.
        GetCurrentScene()->polygonShapes.size() != 0 || CORE_PTR->sceneManager.GetCurrentScene()->lines.size() != 0)) {
        GetWindowPTR(SEE_OBJECTS_WINDOW_NAME)->Show = true;
    } else {
        GetWindowPTR(SEE_OBJECTS_WINDOW_NAME)->Show = false;
    }*/
    if (ImGui::Button("Close")) {
        window->Show = false;
    }
}

void LDDrift::GUI::OpenWindow(const std::string& name) {
    for (auto& window : defaultWindows) {
        if (window.name == name) {
            window.Show = true;
        }
    }
}

void LDDrift::GUI::SeeObjectsWindowHandler(const DefaultWindowsData* window) const {
    /*if (window->name != SEE_OBJECTS_WINDOW_NAME) {
        return;
    }
    const auto init = [](std::pmr::vector<bool>& arr, const std::size_t sz) -> void
    {
        for (std::size_t i = 0; i < sz; ++i) {
            arr.push_back(false);
        }
    };
    const auto ConvertLineJoiningAlgorithmToString = [](const LDDrift::JoinLineType& jlt) -> const char*
    {
        if (jlt == LDDrift::JoinLineType::Miter) {
            return "Miter";
        } else if (jlt == LDDrift::JoinLineType::Round) {
            return "Round";
        } else if (jlt == LDDrift::JoinLineType::Bevel) {
            return "Bevel";
        } else {
            return NULL_STRING;
        }
    };*/
    // start - circle
    /*const std::pmr::vector<std::string> circles_name = CORE_PTR->sceneManager.GetCurrentScene()->GetCircleNames();
    const std::pmr::vector<LDDrift::Actors::Circle*> circles = CORE_PTR->sceneManager.GetCurrentScene()->GetCircles_ptr();
    static std::pmr::vector<bool> checkBoxState_circle;
    // end - circle
    //-------------//
    // start - line
    const std::pmr::vector<std::string> polygons_name = CORE_PTR->sceneManager.GetCurrentScene()->GetPolygonNames();
    const std::pmr::vector<LDDrift::Actors::Line*> lines = CORE_PTR->sceneManager.GetCurrentScene()->GetLines_ptr();
    static std::pmr::vector<bool> checkBoxState_line;
    // end - line
    //-------------//
    // start - polygon
    const std::pmr::vector<std::string> lines_name = CORE_PTR->sceneManager.GetCurrentScene()->GetLineNames();
    const std::pmr::vector<LDDrift::Actors::Polygon*> polygons = CORE_PTR->sceneManager.GetCurrentScene()->GetPolygons_ptr();
    static std::pmr::vector<bool> checkBoxState_polygon;*/
    // end - polygon

    // circle objects
    /*const std::size_t circleCount = circles.size();
    init(checkBoxState_circle, circleCount);
    for (std::size_t circleNumber = 0; circleNumber < circleCount; ++circleNumber) {
        ImGui::PushID(static_cast<int>(circleNumber));
        const LDDrift::Actors::Circle* c_ptr = circles[circleNumber];
        bool state = checkBoxState_circle[circleNumber];
        ImGui::Checkbox("##show_c", &state);
        ImGui::SameLine();
        ImGui::TextUnformatted(circles_name[circleNumber].c_str());
        checkBoxState_circle[circleNumber] = state;
        if (state) {
            ImGui::Text("Point Count: %zu", c_ptr->GetPointCount());
            ImGui::SameLine();
            ImGui::Text("radius: %.0f", c_ptr->GetRadius());
            ImGui::SameLine();
            if (c_ptr->IsHaveThickness()) {
                ImGui::Text("thick: %.0f", c_ptr->GetThickness());
                ImGui::SameLine();
            }
            ImGui::Text("position: {x: %.1f, y: %.1f}", c_ptr->GetCirclePosition().X, c_ptr->GetCirclePosition().Y);
            const LDDrift::VecCol col = c_ptr->GetPointColor(0);
            ImGui::Text("red: %.3f - green: %.3f - blue: %.3f - alpha: %.3f", col.R, col.G, col.B, col.A);
            ImGui::Separator();
        }
        ImGui::PopID();
    }*/
    // line objects
    /*const std::size_t lineCount = lines.size();
    init(checkBoxState_line, lineCount);
    for (std::size_t lineNumber = 0; lineNumber < lineCount; ++lineNumber) {
        ImGui::PushID(static_cast<int>(lineNumber));
        bool state = checkBoxState_line[lineNumber];
        ImGui::Checkbox("##show_l", &state);
        ImGui::SameLine();
        ImGui::TextUnformatted(lines_name[lineNumber].c_str());
        checkBoxState_line[lineNumber] = state;
        if (state) {
            const LDDrift::Actors::Line* l_ptr = lines[lineNumber];
            ImGui::Text("start pos: {x: %.1f, y: %.1f}", l_ptr->GetFirstPoint().X, l_ptr->GetFirstPoint().Y);
            ImGui::SameLine();
            ImGui::Text("end pod: {x: %.1f, y: %.1f}", l_ptr->GetSecondPoint().X, l_ptr->GetSecondPoint().Y);
            ImGui::SameLine();
            const LDDrift::VecCol col = l_ptr->GetColor();
            ImGui::Text("red: %.3f - green: %.3f - blue: %.3f - alpha: %.3f", col.R, col.G, col.B, col.A);
            ImGui::SameLine();
            ImGui::Text("thick: %.0f", l_ptr->GetThickness());
        }
        ImGui::PopID();
    }

    // polygon objects
    const std::size_t polygonCount = polygons.size();
    init(checkBoxState_polygon, polygonCount);
    for (std::size_t polygonNumber = 0; polygonNumber < polygonCount; ++polygonNumber) {
        ImGui::PushID(static_cast<int>(polygonNumber));
        bool state = checkBoxState_polygon[polygonNumber];
        ImGui::Checkbox("##show_p", &state);
        ImGui::SameLine();
        ImGui::TextUnformatted(polygons_name[polygonNumber].c_str());
        checkBoxState_polygon[polygonNumber] = state;
        if (state) {
            const LDDrift::Actors::Polygon* p_ptr = polygons[polygonNumber];
            ImGui::Text("point count: %zu", p_ptr->GetPointCount());
            ImGui::SameLine();
            ImGui::Text("speed: %.0f", p_ptr->GetSpeed());
            ImGui::SameLine();
            if (p_ptr->IsHaveThickness()) {
                ImGui::Text("thickness: %.0f", p_ptr->GetThickness());
                ImGui::SameLine();
                ImGui::Text("join line alg: %s",
                            ConvertLineJoiningAlgorithmToString(p_ptr->GetJoinLineAlgorithm().value()));
                const LDDrift::VecCol col = p_ptr->GetPointColor(0);
                ImGui::Text("red: %.3f - green: %.3f - blue: %.3f - alpha: %.3f", col.R, col.G, col.B, col.A);
            } else {
                for (std::size_t pointNumber = 0; pointNumber < p_ptr->GetPointCount(); ++pointNumber) {
                    const LDDrift::VecCol col = p_ptr->GetPointColor(pointNumber);
                    ImGui::Text("point %zu: red: %.3f - green: %.3f - blue: %.3f - alpha: %.3f", pointNumber, col.R,
                                col.G, col.B, col.A);
                }
            }
            for (std::size_t pointNumber = 0; pointNumber < p_ptr->GetPointCount(); ++pointNumber) {
                ImGui::Text("point %zu: {x: %0.0f, y: %0.0f}", pointNumber, p_ptr->GetGlobalPoint(pointNumber).X,
                            p_ptr->GetGlobalPoint(pointNumber).Y);
                if (pointNumber % 3 != 0) ImGui::SameLine();
            }
        }
        ImGui::PopID();
    }*/
}

void LDDrift::GUI::SeeKeyTargetsOfKeyboardWindowHandler(DefaultWindowsData* window) const {
    if (window->name != SEE_KEY_TARGETS_WINDOW_NAME) {
        return;
    }
    if (options.empty()) {
        ImGui::TextUnformatted("nothing to show");
        ImGui::Separator();
        if (ImGui::Button("Close")) {
            window->Show = false;
        }
        return;
    }
    std::size_t counter = 0;
    for (const std::string& option : options) {
        if (counter % 5 != 0 || counter == 0) {
            ImGui::SameLine();
        }
        if (counter != (options.size() - 1))
            ImGui::TextUnformatted((option + " - ").c_str());
        else
            ImGui::TextUnformatted(option.c_str());
        ++counter;
    }
    ImGui::Separator();
    if (ImGui::Button("Close")) {
        window->Show = false;
    }
}

LDDrift::GUI::~GUI() {
    if (reloadCmakeFileThread.joinable()) {
        reloadCmakeFileThread.join();
    }
}

void LDDrift::GUI::TextureManagerWindowHandler(DefaultWindowsData* window) const {
    /*if (window->name != TEXTURE_MANAGER_WINDOW_NAME) {
        return;
    }
    ImGui::InputTextWithHint("##texture name", "enter texture name: ", window->Buffer,
                             sizeof(window->Buffer));
    ImGui::Separator();
    static char texture_path[1024] = "\0";
    ImGui::InputTextWithHint("##texture path", "enter texture path: ", texture_path, sizeof(texture_path));
    ImGui::Separator();

    constexpr int point_count = 4;
    static std::pmr::vector<float> vert; // vertices
    InitializeVector(vert, point_count);
    ImGui::Separator();
    ImGui::TextUnformatted("position on display");
    ImGui::Separator();
    for (std::size_t inputPositionNumber = 0; inputPositionNumber < point_count; ++inputPositionNumber) {
        ImGui::PushID(static_cast<int>(inputPositionNumber));
        ImGui::TextUnformatted("X: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputFloat("##set value (x)", &vert[inputPositionNumber * 4 + 0], 1, 1);
        ImGui::SameLine();
        ImGui::TextUnformatted("Y: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputFloat("##set value (y)", &vert[inputPositionNumber * 4 + 1], 1, 1);
        ImGui::PopID();
    }
    ImGui::Separator();
    if (ImGui::Button("Create")) {
        //CORE_PTR->sceneManager.GetCurrentScene()->CreateTexture(
            //std::string(window->Buffer)*/ /* texture name save in this buffer
            //std::filesystem::path(texture_path), vert);
        //window->Show = false;
    }
    if (ImGui::Button("Close")) {
        window->Show = false;
    }*/
}


void LDDrift::GUI::SceneManagementWindowHandler(DefaultWindowsData* window) const {
    /*if (window->name != SCENE_MANAGEMENT_WINDOW_NAME) {
        return;
    }

    // create new scene button
    // delete scene button
    // change scene button


    static int windowState = 0;

    ImGui::RadioButton("create new scene## create new scene radio button", &windowState, 0);
    ImGui::RadioButton("Delete Scene## delete scene with name", &windowState, 1);
    ImGui::RadioButton("Change Current Scene To## change scene window", &windowState, 2);

    if (windowState == 0) {
        ImGui::InputTextWithHint("##scene name", "enter name of scene: ", window->Buffer, sizeof(window->Buffer));
        if (ImGui::Button("create")) {
            CORE_PTR->sceneManager.CreateNewScene(window->Buffer);
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            window->Show = false;
        }
        if (ImGui::Button("close")) {
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            window->Show = false;
        }
    } else if (windowState == 1) {
        ImGui::InputTextWithHint("##scene name", "enter scene name: ", window->Buffer, sizeof(window->Buffer));
        if (ImGui::Button("delete")) {
            if (CORE_PTR->sceneManager.FindScene(window->Buffer)) {
                CORE_PTR->sceneManager.DeleteScene(window->Buffer);
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
                window->Show = false;
            } else {
                LDDrift::Logger::WarningLog("Engine", "Scene",
                                            Log(std::string("can not find scene with this name -> ") + window->Buffer,
                                                LogType::FindActorFailed));
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("close")) {
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            window->Show = false;
        }
    } else if (windowState == 2) {
        ImGui::InputTextWithHint("##the name of the scene", "enter the name of the scene: ", window->Buffer,
                                 sizeof(window->Buffer));
        if (ImGui::Button("change")) {
            CORE_PTR->sceneManager.ChangeScene(window->Buffer);
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("close")) {
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
    }*/
}