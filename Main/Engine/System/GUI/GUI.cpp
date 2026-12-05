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
        CORE_PTR->projectWatchTower.WriteCodeToFile(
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
                    CORE_PTR->engineRun = false;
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

        const LDDrift::CompileBuildStatus buildStatus = CORE_PTR->compile->GetStatus();
        const bool isBuilding = buildStatus == LDDrift::CompileBuildStatus::Building;

        if (isBuilding)
            ImGui::BeginDisabled();

        if (ImGui::Button("Build", ImVec2(72.0f, 28.0f))) {
            CORE_PTR->projectWatchTower.RemoveBuildFile();
            CORE_PTR->compile.BuildProject();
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

        const std::string& projectName = CORE_PTR->projectWatchTower.GetProjectName();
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

        const std::string sourceCode{
            std::istreambuf_iterator<char>{inputFile},
            std::istreambuf_iterator<char>{}
        };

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
            const std::string& projectName = CORE_PTR->projectWatchTower.GetProjectName();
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
                } else if (CORE_PTR->projectWatchTower.FindFile(fileName)) {
                    state.projectPanelMessage = "A file with this name already exists.";
                } else {
                    CORE_PTR->projectWatchTower.CreateNewFile(relativePath);
                    CORE_PTR->projectWatchTower.SetPaths();
                    state.projectPanelMessage = "Created " + fileName;
                    state.newFileName[0] = '\0';
                }
            }

            ImGui::Separator();

            const std::filesystem::path projectPath = CORE_PTR->projectWatchTower.GetProjectPath();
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
                        CORE_PTR->projectWatchTower.SetPaths();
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
                CORE_PTR->gui.runGame = false;
                CORE_PTR->engineRun = false;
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
                "No suggestions available.");
        } else {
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

void LDDrift::GUI::CircleConfigureWindowHandler(DefaultWindowsData* window) {
    if (window->name != CIRCLE_CONFIGURE_WINDOW_NAME) {
        return;
    }
    static int CheckBoxIsOn = 0;
    static int thick = 1;
    static int useThickForCircleShape = 0;
    static int circlePointCount = 45;
    static float redValueColor = 0;
    static float greenValueColor = 0;
    static float blueValueColor = 0;
    static float alphaValueColor = 1;
    static int circleRadius = 1;
    static int circleSpeed = 1;
    static int xPos = 0;
    static int yPos = 0;
    ImGui::RadioButton("##Create New Circle", &CheckBoxIsOn, 0);
    ImGui::SameLine();
    ImGui::RadioButton("##Configure Circle", &CheckBoxIsOn, 1);
    ImGui::SameLine();
    ImGui::RadioButton("##Delete Circle", &CheckBoxIsOn, 2);
    if (CheckBoxIsOn == 0) {
        ImGui::TextUnformatted("window: Create New Circle");
        ImGui::Separator();
        ImGui::SetNextItemWidth(400);
        ImGui::InputTextWithHint("##Circle Shape Name", "Enter Circle Name: ", window->Buffer,
                                 sizeof(window->Buffer));
        ImGui::Separator();
        ImGui::TextUnformatted("Circle Point Count: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(250);
        ImGui::InputInt("##Circle Point Count", &circlePointCount, 1, 1);
        if (circlePointCount < 45) {
            circlePointCount = 45;
        }
        ImGui::Separator();
        ImGui::TextUnformatted("Circle Radius: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(285);
        ImGui::InputInt("##Circle Radius", &circleRadius, 1, 1);
        if (circleRadius < 1) {
            circleRadius = 1;
        }
        ImGui::Separator();
        ImGui::TextUnformatted("Red: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110);
        ImGui::InputFloat("##Red Circle Color", &redValueColor, 0.005, 0.005, "%.3f");
        if (redValueColor > 1) {
            redValueColor = 1;
        }
        if (redValueColor < 0) {
            redValueColor = 0;
        }
        ImGui::SameLine();
        ImGui::TextUnformatted("Green: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110);
        ImGui::InputFloat("##Green Circle Color", &greenValueColor, 0.005, 0.005, "%.3f");
        if (greenValueColor > 1) {
            greenValueColor = 1;
        }
        if (greenValueColor < 0) {
            greenValueColor = 0;
        }
        ImGui::SameLine();
        ImGui::TextUnformatted("Blue: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110);
        ImGui::InputFloat("##Blue Circle Color", &blueValueColor, 0.005, 0.005, "%.3f");
        if (blueValueColor > 1) {
            blueValueColor = 1;
        }
        if (blueValueColor < 0) {
            blueValueColor = 0;
        }
        ImGui::SameLine();
        ImGui::TextUnformatted("Alpha: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110);
        ImGui::InputFloat("##Alpha Circle Color", &alphaValueColor, 0.005, 0.005, "%.3f");
        if (alphaValueColor > 1) {
            alphaValueColor = 1;
        }
        if (alphaValueColor < 0) {
            alphaValueColor = 0;
        }
        ImGui::Separator();
        ImGui::RadioButton("Without Thick## ignore Thickness for circle shape", &useThickForCircleShape, 0);
        ImGui::SameLine();
        ImGui::RadioButton("With Thick## set Thickness for circle shape", &useThickForCircleShape, 1);
        if (useThickForCircleShape == 0) {
            ImGui::Separator();
        }
        if (useThickForCircleShape == 1) {
            ImGui::TextUnformatted("Enter thickness: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(545);
            ImGui::InputInt("##Get Thick OF Circle Shape", &thick, 1, 1);
            if (thick < 1) {
                thick = 1;
            }
            ImGui::Separator();
        }
        ImGui::TextUnformatted("Circle Speed: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110);
        ImGui::InputInt("##Circle Speed ", &circleSpeed, 1, 1);
        if (circleSpeed < 0) {
            circleSpeed = 0;
        }
        ImGui::Separator();
        ImGui::TextUnformatted("Circle Position");
        ImGui::TextUnformatted("X position: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100);
        ImGui::InputInt("##X Position", &xPos, 1, 1);
        ImGui::SameLine();
        ImGui::TextUnformatted("Y position: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100);
        ImGui::InputInt("##Y position", &yPos, 1, 1);
        ImGui::Separator();
        if (ImGui::Button("Create")) {
            if (useThickForCircleShape == 0) {}
            /*core->sceneManager.GetCurrentScene()->CreateCircleShape(std::string(window->Buffer), circlePointCount,
                                                                    circleRadius,
                                                                    circleSpeed,
                                                                    {
                                                                        static_cast<float>(xPos),
                                                                        static_cast<float>(yPos)
                                                                    },
                                                                    {
                                                                        redValueColor, greenValueColor,
                                                                        blueValueColor, alphaValueColor
                                                                    }, -1);*/
            else if (useThickForCircleShape == 1)
                /*CORE_PTR->sceneManager.GetCurrentScene()->CreateCircleShape(std::string(window->Buffer), circlePointCount,
                                                                        circleRadius,
                                                                        circleSpeed,
                                                                        {
                                                                            static_cast<float>(xPos),
                                                                            static_cast<float>(yPos)
                                                                        },
                                                                        {
                                                                            redValueColor, greenValueColor,
                                                                            blueValueColor, alphaValueColor
                                                                        },
                                                                        static_cast<float>(thick));*/
                window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("Close")) {
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
    } else if (CheckBoxIsOn == 1) {
        static std::optional<bool> inThisBrace;
        ImGui::TextUnformatted("window: Circle Configuration");
        static std::optional<LDDrift::Actors::Circle*> circle;
        if ((ImGui::InputTextWithHint("##Configure circle", "Enter Circle Name: ", window->Buffer,
                                      sizeof(window->Buffer), ImGuiInputTextFlags_EnterReturnsTrue)) &&
            !(circle.has_value())) {
            //circle = CORE_PTR->sceneManager.GetCurrentScene()->GetCircle(std::string(window->Buffer));
            if (circle.value() == nullptr) {
                this->SetTextForWindow(
                    CIRCLE_CONFIGURE_WINDOW_NAME,
                    std::string("not available circle actor with this name -> ") + window->Buffer, true);
                return;
            }
        }
        if (circle.has_value() && circle.value() != nullptr) {
            if (!inThisBrace.has_value()) {
                circlePointCount = static_cast<int>(circle.value()->GetPointCount());
                circleRadius = static_cast<int>(circle.value()->GetRadius());
                circleSpeed = static_cast<int>(circle.value()->GetSpeed());
                redValueColor = circle.value()->GetPointColor(0).R;
                greenValueColor = circle.value()->GetPointColor(0).G;
                blueValueColor = circle.value()->GetPointColor(0).B;
                alphaValueColor = circle.value()->GetPointColor(0).A;
                xPos = static_cast<int>(circle.value()->GetCirclePosition().X);
                yPos = static_cast<int>(circle.value()->GetCirclePosition().Y);
                inThisBrace = true;
            }
            ImGui::Separator();
            ImGui::TextUnformatted("Circle Point Count: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(250);
            ImGui::InputInt("##Circle Point Count", &circlePointCount, 1, 1);
            if (circlePointCount < 45) {
                circlePointCount = 45;
            }
            ImGui::Separator();
            ImGui::TextUnformatted("Circle Radius: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(285);
            ImGui::InputInt("##Circle Radius", &circleRadius, 1, 1);
            if (circleRadius < 1) {
                circleRadius = 1;
            }
            ImGui::Separator();
            ImGui::TextUnformatted("Red: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(110);
            ImGui::InputFloat("##Red Circle Color", &redValueColor, 0.005, 0.005, "%.3f");
            if (redValueColor > 1) {
                redValueColor = 1;
            }
            if (redValueColor < 0) {
                redValueColor = 0;
            }
            ImGui::SameLine();
            ImGui::TextUnformatted("Green: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(110);
            ImGui::InputFloat("##Green Circle Color", &greenValueColor, 0.005, 0.005, "%.3f");
            if (greenValueColor > 1) {
                greenValueColor = 1;
            }
            if (greenValueColor < 0) {
                greenValueColor = 0;
            }
            ImGui::SameLine();
            ImGui::TextUnformatted("Blue: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(110);
            ImGui::InputFloat("##Blue Circle Color", &blueValueColor, 0.005, 0.005, "%.3f");
            if (blueValueColor > 1) {
                blueValueColor = 1;
            }
            if (blueValueColor < 0) {
                blueValueColor = 0;
            }
            ImGui::SameLine();
            ImGui::TextUnformatted("Alpha: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(110);
            ImGui::InputFloat("##Alpha Circle Color", &alphaValueColor, 0.005, 0.005, "%.3f");
            if (alphaValueColor > 1) {
                alphaValueColor = 1;
            }
            if (alphaValueColor < 0) {
                alphaValueColor = 0;
            }
            ImGui::Separator();
            ImGui::TextUnformatted("Circle Speed: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(110);
            ImGui::InputInt("##Circle Speed ", &circleSpeed, 1, 1);
            if (circleSpeed < 0) {
                circleSpeed = 0;
            }
            ImGui::Separator();
            ImGui::TextUnformatted("Circle Position");
            ImGui::TextUnformatted("X position: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(100);
            ImGui::InputInt("##X Position", &xPos, 1, 1);
            ImGui::SameLine();
            ImGui::TextUnformatted("Y position: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(100);
            ImGui::InputInt("##Y position", &yPos, 1, 1);
            ImGui::Separator();
            static int withThick = 0;
            static int thickness = 1;
            ImGui::RadioButton("Without thick## config without thickness", &withThick, 0);
            ImGui::SameLine();
            ImGui::RadioButton("with thick## config with thickness", &withThick, 1);
            if (withThick == 1) {
                ImGui::TextUnformatted("Enter Thickness: ");
                ImGui::SameLine();
                ImGui::InputInt("##enter thick", &thickness, 1, 1);
            }
            if (ImGui::Button("Configure")) {
                if (withThick == 1) {
                    circle.value()->SetJoinLineAlgorithm(LDDrift::JoinLineType::Bevel);
                    circle.value()->SetThickness(static_cast<float>(thickness));
                }
                circle.value()->SetCirclePosition({static_cast<float>(xPos), static_cast<float>(yPos)});
                circle.value()->SetPointCount(circlePointCount);
                circle.value()->SetScreenSize(CORE_PTR->window.GetWindowSize());
                circle.value()->SetRadius(static_cast<float>(circleRadius));
                circle.value()->SetSpeed(static_cast<float>(circleSpeed));
                circle.value()->SetAllPointsColor({redValueColor, greenValueColor, blueValueColor, alphaValueColor});
                circle.value()->Rebuild();
                circle.value()->SetOriginalPositionToCenter();
                //CORE_PTR->sceneManager.GetCurrentScene()->MarkSendDataToGPU();
                //this->CORE_PTR->sceneManager.GetCurrentScene()->ReSendShapesToRender();
                window->Show = false;
                inThisBrace = false;
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            }
            ImGui::SameLine();
            if (ImGui::Button("Close")) {
                window->Show = false;
                inThisBrace = false;
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            }
        } else {
            if (ImGui::Button("Close")) {
                window->Show = false;
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            }
        }
    } else if (CheckBoxIsOn == 2) {
        ImGui::Separator();
        ImGui::TextUnformatted("window: Delete Circle");
        ImGui::InputTextWithHint("##Circle name", "Enter Circle name: ", window->Buffer,
                                 sizeof(window->Buffer));
        static std::optional<bool> foundCircle;
        if (ImGui::Button("Delete")) {
            //foundCircle = CORE_PTR->sceneManager.GetCurrentScene()->FindCircleWithName(std::string(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("Close")) {
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
        if (foundCircle.has_value() && foundCircle.value() == false) {
            ImGui::TextUnformatted(("Can not find circle with name -> " + std::string(window->Buffer)).c_str());
        } else if (foundCircle.has_value() && foundCircle.value() == true) {
            //CORE_PTR->sceneManager.GetCurrentScene()->DeleteCircleShape(std::string(window->Buffer));
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            foundCircle = std::nullopt;
        }
    }
}

void LDDrift::GUI::LineConfigureWindowHandler(DefaultWindowsData* window) const {
    if (window->name != LINE_CONFIGURE_WINDOW_NAME) {
        return;
    }
    static int radioButton = 0;
    static int startPos[2] = {0, 0};
    static int endPos[2] = {0, 0};
    static float color[4] = {0, 0, 0, 1};
    static int thickness = 1;
    ImGui::RadioButton("##Create New Line", &radioButton, 0);
    ImGui::SameLine();
    ImGui::RadioButton("##Create New Polygon", &radioButton, 1);
    ImGui::SameLine();
    ImGui::RadioButton("##Delete Line", &radioButton, 2);
    if (radioButton == 0) {
        ImGui::TextUnformatted("Window: Create New Line");
        ImGui::Separator();
        ImGui::SetNextItemWidth(400);
        ImGui::InputTextWithHint("##Line Name", "Enter Line name:", window->Buffer, sizeof(window->Buffer));
        ImGui::Separator();
        ImGui::TextUnformatted("Start Pos");
        ImGui::TextUnformatted("X pos: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputInt("##X Start Pos", &startPos[0], 1, 1);
        ImGui::SameLine();
        ImGui::TextUnformatted("Y pos: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputInt("##Y Start Pos", &startPos[1], 1, 1);
        ImGui::Separator();
        ImGui::TextUnformatted("End Pos");
        ImGui::TextUnformatted("X pos: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputInt("##X End Pos", &endPos[0], 1, 1);
        ImGui::SameLine();
        ImGui::TextUnformatted("Y pos: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputInt("##Y End Pos", &endPos[1], 1, 1);
        ImGui::Separator();
        ImGui::TextUnformatted("Thickness: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(93);
        ImGui::InputInt("##Thickness Of Line", &thickness, 1, 1);
        if (thickness < 1) {
            thickness = 1;
        }
        ImGui::Separator();
        ImGui::TextUnformatted("Color Of Line");
        ImGui::TextUnformatted("Red: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputFloat("##Red Line Color", &color[0], 0.005, 0.005, "%.3f");
        if (color[0] > 1) {
            color[0] = 1;
        }
        if (color[0] < 0) {
            color[0] = 0;
        }
        ImGui::SameLine();
        ImGui::TextUnformatted("Green: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputFloat("##Green Line Color", &color[1], 0.005, 0.005, "%.3f");
        if (color[1] > 1) {
            color[1] = 1;
        }
        if (color[1] < 0) {
            color[1] = 0;
        }
        ImGui::SameLine();
        ImGui::TextUnformatted("Blue: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputFloat("##Blue Line Color", &color[2], 0.005, 0.005, "%.3f");
        if (color[2] > 1) {
            color[2] = 1;
        }
        if (color[2] < 0) {
            color[2] = 0;
        }
        ImGui::SameLine();
        ImGui::TextUnformatted("Alpha: ");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputFloat("##Alpha Line Color", &color[3], 0.005, 0.005, "%.3f");
        if (color[3] > 1) {
            color[3] = 1;
        }
        if (color[3] < 0) {
            color[3] = 0;
        }
        ImGui::Separator();
        if (ImGui::Button("Create")) {
            //CORE_PTR->sceneManager.GetCurrentScene()->CreateLineActor(std::string(window->Buffer), thickness, startPos,
            //                         endPos,
            //                       {color[0], color[1], color[2], color[3]});
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("Close")) {
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
    } else if (radioButton == 1) {
        static std::optional<bool> initialized = false;
        static std::optional<bool> findLineWithName = std::nullopt;
        ImGui::TextUnformatted("Window: configure line");
        if ((findLineWithName.has_value() && findLineWithName.value() == true) || ImGui::InputTextWithHint(
            "##Line Configuration", "Enter Line Name: ", window->Buffer,
            sizeof(window->Buffer), ImGuiInputTextFlags_EnterReturnsTrue)) {
            if ((findLineWithName.has_value() && findLineWithName.value() == true) ||
                CORE_PTR->sceneManager.GetCurrentScene()->FoundedActor(std::string(window->Buffer))) {
                findLineWithName = true;
                if (initialized.has_value() && initialized.value() == false) {
                    initialized = true;
                    Scene::ActorInfo lineActor = CORE_PTR->sceneManager.GetCurrentScene()->GetActor(std::string(window->Buffer));
                    startPos[0] = 0;
                    startPos[1] = 0;
                    endPos[0] = 0;
                    endPos[1] = 0;
                    color[0] = 0;
                    color[1] = 0;
                    color[2] = 0;
                    color[3] = 0;
                }
                ImGui::Separator();
                ImGui::SetNextItemWidth(400);
                ImGui::InputTextWithHint("##Line Name", "Enter Line name:", window->Buffer,
                                         sizeof(window->Buffer));
                ImGui::Separator();
                ImGui::TextUnformatted("Start Pos");
                ImGui::TextUnformatted("X pos: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputInt("##X Start Pos", &startPos[0], 1, 1);
                ImGui::SameLine();
                ImGui::TextUnformatted("Y pos: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputInt("##Y Start Pos", &startPos[1], 1, 1);
                ImGui::Separator();
                ImGui::TextUnformatted("End Pos");
                ImGui::TextUnformatted("X pos: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputInt("##X End Pos", &endPos[0], 1, 1);
                ImGui::SameLine();
                ImGui::TextUnformatted("Y pos: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputInt("##Y End Pos", &endPos[1], 1, 1);
                ImGui::Separator();
                ImGui::TextUnformatted("Thickness: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(93);
                ImGui::InputInt("##Thickness Of Line", &thickness, 1, 1);
                if (thickness < 1) {
                    thickness = 1;
                }
                ImGui::Separator();
                ImGui::TextUnformatted("Color Of Line");
                ImGui::TextUnformatted("Red: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Red Line Color", &color[0], 0.005, 0.005, "%.3f");
                if (color[0] > 1) {
                    color[0] = 1;
                }
                if (color[0] < 0) {
                    color[0] = 0;
                }
                ImGui::SameLine();
                ImGui::TextUnformatted("Green: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Green Line Color", &color[1], 0.005, 0.005, "%.3f");
                if (color[1] > 1) {
                    color[1] = 1;
                }
                if (color[1] < 0) {
                    color[1] = 0;
                }
                ImGui::SameLine();
                ImGui::TextUnformatted("Blue: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Blue Line Color", &color[2], 0.005, 0.005, "%.3f");
                if (color[2] > 1) {
                    color[2] = 1;
                }
                if (color[2] < 0) {
                    color[2] = 0;
                }
                ImGui::SameLine();
                ImGui::TextUnformatted("Alpha: ");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Alpha Line Color", &color[3], 0.005, 0.005, "%.3f");
                if (color[3] > 1) {
                    color[3] = 1;
                }
                if (color[3] < 0) {
                    color[3] = 0;
                }
                ImGui::Separator();
                if (ImGui::Button("Configuration")) {
                    CMP_Geometry
                    window->Show = false;
                    std::memset(window->Buffer, '\0', sizeof(window->Buffer));
                }
                if (ImGui::Button("Close")) {
                    window->Show = false;
                    std::memset(window->Buffer, '\0', sizeof(window->Buffer));
                }
            } else {
                findLineWithName = false;
            }
        }
        if (!findLineWithName.has_value() || findLineWithName.value() == false) {
            if (ImGui::Button("Close")) {
                window->Show = false;
            }
        }
        if (findLineWithName.has_value() && findLineWithName.value() == false) {
            ImGui::TextUnformatted(("Can not find polygon wit name -> " + std::string(window->Buffer)).c_str());
        }
    } else if (radioButton == 2) {
        ImGui::Separator();
        ImGui::TextUnformatted("window: Delete Line");
        ImGui::InputTextWithHint("##Line Name", "Enter Line name: ", window->Buffer,
                                 sizeof(window->Buffer));
        static std::optional<bool> foundLine;
        if (ImGui::Button("Delete")) {
            foundLine = CORE_PTR->sceneManager.GetCurrentScene()->FindLineWithName(std::string(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("Close")) {
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            foundLine = std::nullopt;
        }
        if (foundLine.has_value() && foundLine.value() == false) {
            ImGui::TextUnformatted(("can not find line with name -> " + std::string(window->Buffer)).c_str());
        } else if (foundLine.has_value() && foundLine.value() == true) {
            CORE_PTR->sceneManager.GetCurrentScene()->DeleteLineShape(std::string(window->Buffer));
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            foundLine = std::nullopt;
        }
    }
}

void LDDrift::GUI::PolygonConfigureWindowHandler(DefaultWindowsData* window) const {
    if (window->name != POLYGON_CONFIGURE_WINDOW_NAME) {
        return;
    }
    // 0 = fill color with one color value
    // for example: filled shape with ( red color ) or ( blue color ) or ...
    // 1 = Each vertex has its own color value.
    /*
     *  for example:
     *      point shape of number 0 -> is red
     *      point shape of number 1 -> is blue
     *      and ...
     */
    static int fillColorWithOneColorOrEachVertexHaveAColor = 0;
    static int if_withThick = 0;
    static int drawThicknessRadioButton = 0;
    static int thickness = 1;
    static int radioButton = 0;
    static int polygonActorPointCount = 3;
    static float polygonActorRedColor = 0;
    static float polygonActorGreenColor = 0;
    static float polygonActorBlueColor = 0;
    static float polygonActorAlpha = 1;
    static int polygonActorSpeed = 1;
    static std::pmr::vector<LDDrift::VecCol> pointColors;
    const auto initPointColor = []()
    {
        if (pointColors.empty() || pointColors.size() != polygonActorPointCount) {
            pointColors.clear();
            for (std::size_t i = 0; i < polygonActorPointCount; ++i) {
                pointColors.emplace_back(0.0f, 0.0f, 0.0f, 1.0f);
            }
        }
    };
    ImGui::RadioButton("Create##Create New Polygon", &radioButton, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Configure##Configure Polygon", &radioButton, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Delete##Delete polygon", &radioButton, 2);

    if (radioButton == 0) {
        ImGui::TextUnformatted("window: create new polygon");
        ImGui::SetNextItemWidth(300);
        ImGui::InputTextWithHint("##Polygon Name (00)", "Enter Polygon Actor Name:", window->Buffer,
                                 sizeof(window->Buffer));
        ImGui::TextUnformatted("Polygon Point Count: "); // START --- point count of Polygon
        ImGui::SameLine();
        ImGui::SetNextItemWidth(145);
        ImGui::InputInt("##Polygon Point Count (00)", &polygonActorPointCount, 1, 1);
        if (polygonActorPointCount < 3) {
            polygonActorPointCount = 3;
        }
        polygonActorPointCount = std::clamp(polygonActorPointCount, 3, 100);
        ImGui::Separator(); // END --- point count of polygon
        ImGui::RadioButton("without Thickness## not use thickness for polygon shapes", &if_withThick, 0);
        ImGui::SameLine();
        ImGui::RadioButton("With thickness## use thickness for polygon shapes", &if_withThick, 1);
        if (if_withThick == 0) {
            ImGui::Separator();
        } else if (if_withThick == 1) {
            ImGui::TextUnformatted("Enter Thickness: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(580);
            ImGui::InputInt("##Thickness for shape", &thickness, 1, 1);
            if (thickness < 1) {
                thickness = 1;
            }
            ImGui::RadioButton("Mitter## Miter join line algorithm", &drawThicknessRadioButton, 0);
            ImGui::SameLine();
            ImGui::RadioButton("Round## round join line algorithm", &drawThicknessRadioButton, 1);
            ImGui::SameLine();
            ImGui::RadioButton("Bevel## bevel join line algorithm", &drawThicknessRadioButton, 2);
            ImGui::Separator();
        }
        ImGui::RadioButton("fill shape with##fill shape (00)", &fillColorWithOneColorOrEachVertexHaveAColor, 0);
        ImGui::SameLine();
        ImGui::RadioButton("set color for any vertexes##each vertex have a color (00)",
                           &fillColorWithOneColorOrEachVertexHaveAColor, 1);
        if (if_withThick == 1) {
            fillColorWithOneColorOrEachVertexHaveAColor = 0;
        }
        if (fillColorWithOneColorOrEachVertexHaveAColor == 0) {
            ImGui::TextUnformatted("Red: "); // START --- Red Color Of Polygon
            ImGui::SameLine();
            ImGui::SetNextItemWidth(120);
            ImGui::InputFloat("##polygon Red Color value (00)", &polygonActorRedColor, 0.005, 0.005, "%.3f");
            if (polygonActorRedColor > 1) {
                polygonActorRedColor = 1;
            }
            if (polygonActorRedColor < 0) {
                polygonActorRedColor = 0;
            }
            ImGui::SameLine(); // END --- Red Color Of Polygon
            ImGui::TextUnformatted("Green: "); // START --- Green Color Of Polygon
            ImGui::SameLine();
            ImGui::SetNextItemWidth(120);
            ImGui::InputFloat("##Polygon Green Color Value", &polygonActorGreenColor, 0.005, 0.005, "%.3f");
            if (polygonActorGreenColor > 1) {
                polygonActorGreenColor = 1;
            }
            if (polygonActorGreenColor < 0) {
                polygonActorGreenColor = 0;
            }
            ImGui::SameLine(); // END --- Green Color Of Polygon
            ImGui::TextUnformatted("Blue: "); // START --- Blue Color Of Polygon
            ImGui::SameLine();
            ImGui::SetNextItemWidth(120);
            ImGui::InputFloat("##Polygon Blue Color Value (00)", &polygonActorBlueColor, 0.005, 0.005, "%.3f");
            if (polygonActorBlueColor > 1) {
                polygonActorBlueColor = 1;
            }
            if (polygonActorBlueColor < 0) {
                polygonActorBlueColor = 0;
            }
            ImGui::SameLine(); // END --- Blue Color Of Polygon
            ImGui::TextUnformatted("Alpha: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(120);
            ImGui::InputFloat("##Polygon Alpha Color Value (00)", &polygonActorAlpha, 0.005, 0.005, "%.3f");
            if (polygonActorAlpha > 1) {
                polygonActorAlpha = 1;
            }
            if (polygonActorAlpha < 0) {
                polygonActorAlpha = 0;
            }
            ImGui::Separator();
        }
        if (fillColorWithOneColorOrEachVertexHaveAColor == 1) {
            initPointColor();
            for (std::size_t pointIndex = 0; pointIndex < polygonActorPointCount; ++pointIndex) {
                ImGui::PushID(static_cast<int>(pointIndex));
                ImGui::Text("point %s ( RED ): ", std::to_string(pointIndex).c_str());
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Polygon red Color Value %s (001)", &pointColors[pointIndex].R, 0.005, 0.005,
                                  "%.3f");
                if (pointColors[pointIndex].R > 1) {
                    pointColors[pointIndex].R = 1;
                }
                if (pointColors[pointIndex].R < 0) {
                    pointColors[pointIndex].R = 0;
                }
                ImGui::SameLine();
                ImGui::Text("point %s ( BLUE ): ", std::to_string(pointIndex).c_str());
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Polygon blue Color Value (001)", &pointColors[pointIndex].B, 0.005, 0.005,
                                  "%.3f");
                if (pointColors[pointIndex].B > 1) {
                    pointColors[pointIndex].B = 1;
                }
                if (pointColors[pointIndex].B < 0) {
                    pointColors[pointIndex].B = 0;
                }
                ImGui::SameLine();
                ImGui::Text("point %s ( GREEN ): ", std::to_string(pointIndex).c_str());
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Polygon green Color Value (001)", &pointColors[pointIndex].G, 0.005, 0.005,
                                  "%.3f");
                if (pointColors[pointIndex].G > 1) {
                    pointColors[pointIndex].G = 1;
                }
                if (pointColors[pointIndex].G < 0) {
                    pointColors[pointIndex].G = 0;
                }
                ImGui::SameLine();
                ImGui::Text("point %s ( ALPHA ): ", std::to_string(pointIndex).c_str());
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                ImGui::InputFloat("##Polygon alpha Color Value (001)", &pointColors[pointIndex].A, 0.005, 0.005,
                                  "%.3f");
                if (pointColors[pointIndex].A > 1) {
                    pointColors[pointIndex].A = 1;
                }
                if (pointColors[pointIndex].A < 0) {
                    pointColors[pointIndex].A = 0;
                }
                ImGui::Separator();
                ImGui::PopID();
            }
        }
        ImGui::TextUnformatted("Polygon Speed Value: "); // START --- speed of polygon
        ImGui::SameLine();
        ImGui::SetNextItemWidth(555);
        ImGui::InputInt("##Polygon Speed Value", &polygonActorSpeed, 1, 1);
        if (polygonActorSpeed < 0) {
            polygonActorSpeed = 0;
        }
        ImGui::Separator(); // END --- speed of polygon
        ImGui::TextUnformatted("Set Point Position");
        static std::pmr::vector<int> pointPositions(polygonActorPointCount * 2);
        pointPositions.resize(polygonActorPointCount * 2);
        for (int pointIndex = 0; pointIndex < polygonActorPointCount; ++pointIndex) {
            ImGui::TextUnformatted("X Position: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(100);
            ImGui::InputInt((std::string("##X Position Of point ") + std::to_string(pointIndex)).c_str(),
                            &pointPositions[pointIndex * 2], 1, 1);
            ImGui::SameLine();
            ImGui::TextUnformatted("Y Position: ");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(100);
            ImGui::InputInt((std::string("##Y Position Of point ") + std::to_string(pointIndex)).c_str(),
                            &pointPositions[pointIndex * 2 + 1], 1, 1);
            ImGui::Separator();
        }

        if (ImGui::Button("Create")) {
            if (fillColorWithOneColorOrEachVertexHaveAColor == 0) {
                if (if_withThick == 0) {
                    /*CORE_PTR->sceneManager.GetCurrentScene()->CreatePolygonShape(
                        std::string(window->Buffer), polygonActorPointCount,
                        polygonActorSpeed,
                        pointPositions.data(), {
                            polygonActorRedColor, polygonActorGreenColor,
                            polygonActorBlueColor,
                            polygonActorAlpha
                        }, -1, -1);*/
                } else if (if_withThick == 1) {
                    /*CORE_PTR->sceneManager.GetCurrentScene()->CreatePolygonShape(
                        std::string(window->Buffer), polygonActorPointCount,
                        polygonActorSpeed,
                        pointPositions.data(), {
                            polygonActorRedColor, polygonActorGreenColor,
                            polygonActorBlueColor,
                            polygonActorAlpha
                        }, static_cast<float>(thickness), drawThicknessRadioButton);*/
                }
                window->Show = false;
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            } else if (fillColorWithOneColorOrEachVertexHaveAColor == 1) {
                if (if_withThick == 0) {
                    /*CORE_PTR->sceneManager.GetCurrentScene()->CreatePolygonShape(
                        std::string(window->Buffer), polygonActorPointCount,
                        polygonActorSpeed,
                        pointPositions.data(), pointColors, -1, -1);*/
                } else if (if_withThick == 1) {
                    /*CORE_PTR->sceneManager.GetCurrentScene()->CreatePolygonShape(
                        std::string(window->Buffer), polygonActorPointCount,
                        polygonActorSpeed,
                        pointPositions.data(), pointColors, static_cast<float>(thickness),
                        drawThicknessRadioButton);*/
                }
                window->Show = false;
                std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Close")) {
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
        }
    } else if (radioButton == 1) {
        static std::optional<LDDrift::Actors::Polygon*> polygonActor = std::nullopt;
        static std::optional<bool> variablesInitialized = false;
        static std::optional<bool> findShapeWithName = std::nullopt;
        static std::pmr::vector<int> pointPositions;
        ImGui::TextUnformatted("window: polygon configuration");
        if ((findShapeWithName.has_value() && findShapeWithName.value() == true) || ImGui::InputTextWithHint(
            "##Polygon Name", "Enter Polygon Name: ", window->Buffer,
            sizeof(window->Buffer), ImGuiInputTextFlags_EnterReturnsTrue)) {
            /*if ((findShapeWithName.has_value() && findShapeWithName.value() == true) || CORE_PTR->sceneManager.
                GetCurrentScene()->
                FindPolygonWithName(std::string(window->Buffer))) {
                findShapeWithName.operator=(true);
                if (variablesInitialized.has_value() && variablesInitialized.value() == false) {
                    variablesInitialized = true;
                    polygonActorPointCount = std::clamp(polygonActorPointCount, 3, 100);

                    pointColors.assign(static_cast<std::size_t>(polygonActorPointCount),
                                       LDDrift::VecCol(0.0f, 0.0f, 0.0f, 1.0f));
                    ;polygonActor = CORE_PTR->sceneManager.GetCurrentScene()->GetPolygon(std::string(window->Buffer));
                    polygonActorPointCount = static_cast<int>(polygonActor.value()->GetPointCount());
                    polygonActorRedColor = polygonActor.value()->GetPointColor(0).R;
                    polygonActorGreenColor = polygonActor.value()->GetPointColor(0).G;
                    polygonActorBlueColor = polygonActor.value()->GetPointColor(0).B;
                    polygonActorAlpha = polygonActor.value()->GetPointColor(0).A;
                    polygonActorSpeed = static_cast<int>(polygonActor.value()->GetSpeed());
                    for (std::size_t point = 0; point < polygonActorPointCount; ++point) {
                        const LDDrift::VecPos2D& pointPos = polygonActor.value()->GetGlobalPoint(point);
                        pointPositions.push_back(static_cast<int>(pointPos.X));
                        pointPositions.push_back(static_cast<int>(pointPos.Y));
                    }
                    if_withThick = 0;
                    thickness = 1;
                    drawThicknessRadioButton = 0;
                    fillColorWithOneColorOrEachVertexHaveAColor = 0;
                }
                ImGui::SetNextItemWidth(300);
                ImGui::InputTextWithHint("##Polygon Name", "Enter Polygon Actor Name:", window->Buffer,
                                         sizeof(window->Buffer));
                ImGui::TextUnformatted("Polygon Point Count: "); // START --- point count of Polygon
                ImGui::SameLine();
                ImGui::SetNextItemWidth(145);
                if (ImGui::InputInt("##Polygon Point Count", &polygonActorPointCount, 1, 1)) {
                    polygonActorPointCount = std::clamp(polygonActorPointCount, 3, 100);

                    pointPositions.resize(static_cast<std::size_t>(polygonActorPointCount) * 2);

                    pointColors.assign(static_cast<std::size_t>(polygonActorPointCount),
                                       LDDrift::VecCol(0.0f, 0.0f, 0.0f, 1.0f));
                }
                polygonActorPointCount = std::clamp(polygonActorPointCount, 3, 100);
                ImGui::Separator(); // END --- point count of polygon
                ImGui::RadioButton("without thickness", &if_withThick, 0);
                ImGui::SameLine();
                ImGui::RadioButton("with thickness", &if_withThick, 1);
                if (if_withThick == 1) {
                    ImGui::TextUnformatted("enter thick: ");
                    ImGui::SameLine();
                    ImGui::InputInt("##enter thickness input int", &thickness, 1, 1);
                    ImGui::RadioButton("Miter##miter line join alg", &drawThicknessRadioButton, 0);
                    ImGui::SameLine();
                    ImGui::RadioButton("Round##round line join alg", &drawThicknessRadioButton, 1);
                    ImGui::SameLine();
                    ImGui::RadioButton("Bevel##bevel line join alg", &drawThicknessRadioButton, 2);
                }
                ImGui::Separator();
                ImGui::RadioButton("fill shape with a color##_FILL_", &fillColorWithOneColorOrEachVertexHaveAColor, 0);
                ImGui::SameLine();
                ImGui::RadioButton("set color for any vertices##_SET_COLOR_FOR_ANY_VERTICES",
                                   &fillColorWithOneColorOrEachVertexHaveAColor, 1);
                if (if_withThick == 1) {
                    fillColorWithOneColorOrEachVertexHaveAColor = 0;
                }
                if (fillColorWithOneColorOrEachVertexHaveAColor == 0) {
                    ImGui::TextUnformatted("Red: "); // START --- Red Color Of Polygon
                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(120);
                    ImGui::InputFloat("##polygon Red Color value", &polygonActorRedColor, 0.005, 0.005, "%.3f");
                    if (polygonActorRedColor > 1) {
                        polygonActorRedColor = 1;
                    }
                    if (polygonActorRedColor < 0) {
                        polygonActorRedColor = 0;
                    }
                    ImGui::SameLine(); // END --- Red Color Of Polygon
                    ImGui::TextUnformatted("Green: "); // START --- Green Color Of Polygon
                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(120);
                    ImGui::InputFloat("##Polygon Green Color Value", &polygonActorGreenColor, 0.005, 0.005, "%.3f");
                    if (polygonActorGreenColor > 1) {
                        polygonActorGreenColor = 1;
                    }
                    if (polygonActorGreenColor < 0) {
                        polygonActorGreenColor = 0;
                    }
                    ImGui::SameLine(); // END --- Green Color Of Polygon
                    ImGui::TextUnformatted("Blue: "); // START --- Blue Color Of Polygon
                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(120);
                    ImGui::InputFloat("##Polygon Blue Color Value", &polygonActorBlueColor, 0.005, 0.005, "%.3f");
                    if (polygonActorBlueColor > 1) {
                        polygonActorBlueColor = 1;
                    }
                    if (polygonActorBlueColor < 0) {
                        polygonActorBlueColor = 0;
                    }
                    ImGui::SameLine(); // END --- Blue Color Of Polygon
                    ImGui::TextUnformatted("Alpha: ");
                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(120);
                    ImGui::InputFloat("##Polygon Alpha Color Value", &polygonActorAlpha, 0.005, 0.005, "%.3f");
                    if (polygonActorAlpha > 1) {
                        polygonActorAlpha = 1;
                    }
                    if (polygonActorAlpha < 0) {
                        polygonActorAlpha = 0;
                    }
                } else if (fillColorWithOneColorOrEachVertexHaveAColor == 1) {
                    for (std::size_t pointIndex = 0; pointIndex < polygonActorPointCount; ++pointIndex) {
                        ImGui::PushID(static_cast<int>(pointIndex));
                        ImGui::TextUnformatted("RED: ");
                        ImGui::SameLine();
                        ImGui::SetNextItemWidth(120);
                        ImGui::InputFloat("##RED_COLOR_VALUE", &pointColors[pointIndex].R, 0.005, 0.005, "%.3f");
                        ImGui::SameLine();
                        ImGui::TextUnformatted("GREEN: ");
                        ImGui::SameLine();
                        ImGui::SetNextItemWidth(120);
                        ImGui::InputFloat("##GREEN_COLOR_VALUE", &pointColors[pointIndex].G, 0.005, 0.005, "%.3f");
                        ImGui::SameLine();
                        ImGui::TextUnformatted("BLUE: ");
                        ImGui::SameLine();
                        ImGui::SetNextItemWidth(120);
                        ImGui::InputFloat("##BLUE_COLOR_VALUE", &pointColors[pointIndex].B, 0.005, 0.005, "%.3f");
                        ImGui::SameLine();
                        ImGui::TextUnformatted("ALPHA: ");
                        ImGui::SameLine();
                        ImGui::SetNextItemWidth(120);
                        ImGui::InputFloat("##ALPHA_COLOR_VALUE", &pointColors[pointIndex].A, 0.005, 0.005, "%.3f");
                        ImGui::Separator();
                        ImGui::PopID();
                    }
                }
                ImGui::Separator();
                ImGui::TextUnformatted("Polygon Speed Value: "); // START --- speed of polygon
                ImGui::SameLine();
                ImGui::SetNextItemWidth(555);
                ImGui::InputInt("##Polygon Speed Value", &polygonActorSpeed, 1, 1);
                if (polygonActorSpeed < 0) {
                    polygonActorSpeed = 0;
                }
                ImGui::Separator(); // END --- speed of polygon
                ImGui::TextUnformatted("Set Point Position");
                for (int pointIndex = 0; pointIndex < polygonActorPointCount; ++pointIndex) {
                    ImGui::TextUnformatted("X Position: ");
                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(100);
                    ImGui::InputInt((std::string("##X Position Of point ") + std::to_string(pointIndex)).c_str(),
                                    &pointPositions[pointIndex * 2], 1, 1);
                    ImGui::SameLine();
                    ImGui::TextUnformatted("Y Position: ");
                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(100);
                    ImGui::InputInt((std::string("##Y Position Of point ") + std::to_string(pointIndex)).c_str(),
                                    &pointPositions[pointIndex * 2 + 1], 1, 1);
                    ImGui::Separator();
                }
                if (ImGui::Button("Configure")) {
                    if (if_withThick == 1) {
                        if (drawThicknessRadioButton == 0) {
                            polygonActor.value()->SetJoinLineAlgorithm(LDDrift::JoinLineType::Miter);
                        } else if (drawThicknessRadioButton == 1) {
                            polygonActor.value()->SetJoinLineAlgorithm(LDDrift::JoinLineType::Round);
                        } else if (drawThicknessRadioButton == 2) {
                            polygonActor.value()->SetJoinLineAlgorithm(LDDrift::JoinLineType::Bevel);
                        }
                        polygonActor.value()->SetThickness(static_cast<float>(thickness));
                    }
                    polygonActor.value()->SetPointCount(polygonActorPointCount);
                    polygonActor.value()->SetScreenSize(CORE_PTR->window.GetViewportSize());
                    polygonActor.value()->SetSpeed(static_cast<float>(polygonActorSpeed));
                    if (fillColorWithOneColorOrEachVertexHaveAColor == 0) {
                        polygonActor.value()->SetAllPointsColor({
                            polygonActorRedColor, polygonActorGreenColor, polygonActorBlueColor, polygonActorAlpha
                        });
                    } else if (fillColorWithOneColorOrEachVertexHaveAColor == 1) {
                        std::size_t counter = 0;
                        for (const LDDrift::VecCol& color : pointColors) {
                            polygonActor.value()->SetPointColor(counter++, color);
                        }
                    }
                    for (int pointIndex = 0; pointIndex < polygonActorPointCount; ++pointIndex) {
                        polygonActor.value()->SetPoint(pointIndex, {
                                                           static_cast<float>(pointPositions[pointIndex * 2]),
                                                           static_cast<float>(pointPositions[pointIndex * 2 + 1])
                                                       });
                    }
                    CORE_PTR->sceneManager.GetCurrentScene()->MarkSendDataToGPU();
                    CORE_PTR->sceneManager.GetCurrentScene()->ReSendShapesToRender();
                    window->Show = false;
                }
                if (ImGui::Button("Close")) {
                    window->Show = false;
                }
            } else {
                findShapeWithName.operator=(false);
            }*/
        }
        if (!findShapeWithName.has_value() || findShapeWithName.value() == false) {
            if (ImGui::Button("Close")) {
                window->Show = false;
            }
        }
        if (findShapeWithName.has_value() && findShapeWithName.value() == false) {
            ImGui::TextUnformatted(("Can not find polygon wit name -> " + std::string(window->Buffer)).c_str());
        }
    } else if (radioButton == 2) {
        ImGui::Separator();
        ImGui::TextUnformatted("window: Delete Polygon");
        ImGui::InputTextWithHint("##polygon name", "Enter polygon Name: ", window->Buffer,
                                 sizeof(window->Buffer));
        static std::optional<bool> foundPolygon;
        if (ImGui::Button("Delete")) {
            //foundPolygon = CORE_PTR->sceneManager.GetCurrentScene()->FindPolygonWithName(std::string(window->Buffer));
        }
        ImGui::SameLine();
        if (ImGui::Button("Close")) {
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            foundPolygon = std::nullopt;
        }
        if (foundPolygon.has_value() && foundPolygon.value() == false) {
            ImGui::TextUnformatted(("can not find polygon with name -> " + std::string(window->Buffer)).c_str());
        } else if (foundPolygon.has_value() && foundPolygon.value() == true) {
            //CORE_PTR->sceneManager.GetCurrentScene()->DeletePolygonShape(std::string(window->Buffer));
            window->Show = false;
            std::memset(window->Buffer, '\0', sizeof(window->Buffer));
            foundPolygon = std::nullopt;
        }
    }
}

bool LDDrift::GUI::SearchableCombo(char* buffer, const std::pmr::vector<std::string>& options) {
    bool selected = false;
    ImGui::SetNextItemWidth(250.0f);
    ImGui::InputTextWithHint("##Set Keys of Target", "Search...", buffer, 256);
    const std::string searchText = buffer;
    if (ImGui::IsItemActivated() || ImGui::IsItemActive()) { ImGui::OpenPopup("##Set Keys of Target"); }
    if (ImGui::BeginPopup("##Set Keys of Target")) {
        for (const std::string& option : options) {
            if (!searchText.empty()) { if (option.find(searchText) == std::string::npos) continue; }
            if (ImGui::Selectable(option.c_str())) {
                const size_t length = std::min(option.size(), static_cast<std::size_t>(255));
                std::copy_n(option.data(), length, buffer);
                buffer[length] = '\0';
                selected = true;
            }
        }
        ImGui::EndPopup();
    }
    return selected;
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
