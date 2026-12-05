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

#include "GraphicalUserInterfaceWindowHandler.h"
#include <System/Core/Core.h>

#include "Compile.h"

void LDDrift::DefaultWindowsData::SetTextPrintInWindow(const std::string& text) {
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
    textPrintInWindow = std::move(result);
}

///////////// Main /////////////

LDDrift::Main_GraphicalWindow::Main_GraphicalWindow() = default;

LDDrift::Main_GraphicalWindow::~Main_GraphicalWindow() = default;

void LDDrift::Main_GraphicalWindow::Initialize() {
    const LDDrift::VecPos2D windowSize = CORE_PTR->window.GetWindowSize();

    name = MAIN_WINDOW_NAME;
    position = {0, 0};
    size = {350, windowSize.Y / 2};
    Show = true;
    canMoveWindow = false;
    canResizeWindow = false;
    std::memset(Buffer, '\0', sizeof(Buffer));
    SetTextPrintInWindow("");
}

void LDDrift::Main_GraphicalWindow::Resize() {
    const LDDrift::VecPos2D windowSize = CORE_PTR->window.GetWindowSize();

    position = {0, 0};
    size = {350, windowSize.Y / 2};
}

void LDDrift::Main_GraphicalWindow::Render() const {
    static std::atomic_bool cmakeReloadRunning{false};
    static bool showExitConfirmation = false;

    const LDDrift::CompileBuildStatus buildStatus = CORE_PTR->compile->GetStatus();
    const bool isBuilding = buildStatus == LDDrift::CompileBuildStatus::Building;
    const bool canRun = buildStatus == LDDrift::CompileBuildStatus::Succeeded;

    ImGui::TextColored(
        ImVec4(0.40f, 0.74f, 0.79f, 1.0f),
        "ENGINE"
    );
    ImGui::SameLine();
    ImGui::TextDisabled("CONTROLS");

    ImGui::Separator();

    if (ImGui::CollapsingHeader("Build & Play", ImGuiTreeNodeFlags_DefaultOpen)) {
        if (isBuilding)
            ImGui::BeginDisabled();

        if (ImGui::Button("Build Project", ImVec2(-1.0f, 0.0f))) {
            CORE_PTR->projectWatchTower.RemoveBuildFile();
            CORE_PTR->compile.BuildProject();
        }

        if (isBuilding)
            ImGui::EndDisabled();

        const bool disableRunButton = !CORE_PTR->gui.runGame && !canRun;
        if (disableRunButton)
            ImGui::BeginDisabled();

        const char* playButtonLabel = CORE_PTR->gui.runGame ? "Pause Game" : "Run Game";
        if (ImGui::Button(playButtonLabel, ImVec2(-1.0f, 0.0f))) {
            if (CORE_PTR->gui.runGame) {
                CORE_PTR->gui.runGame = false;
            } else if (canRun) {
                CORE_PTR->gui.runGame = true;
                LDDrift::EngineAPI::AfterCompileProject();
            }
        }

        if (disableRunButton)
            ImGui::EndDisabled();

        ImGui::Spacing();
        ImGui::TextUnformatted("Build status");

        ImVec4 statusColor(0.58f, 0.62f, 0.68f, 1.0f);
        const char* statusText = "Idle";

        switch (buildStatus) {
        case LDDrift::CompileBuildStatus::Building:
            statusColor = ImVec4(0.93f, 0.73f, 0.38f, 1.0f);
            statusText = "Building...";
            break;
        case LDDrift::CompileBuildStatus::Succeeded:
            statusColor = ImVec4(0.43f, 0.79f, 0.59f, 1.0f);
            statusText = "Succeeded";
            break;
        case LDDrift::CompileBuildStatus::Failed:
            statusColor = ImVec4(0.91f, 0.43f, 0.43f, 1.0f);
            statusText = "Failed";
            break;
        case LDDrift::CompileBuildStatus::Idle:
            break;
        }

        ImGui::SameLine();
        ImGui::TextColored(statusColor, "%s", statusText);

        const auto errors = CORE_PTR->compile.GetErrorLog();
        if (!errors.empty() && ImGui::TreeNode("Build Diagnostics", "Build Diagnostics (%zu)", errors.size())) {
            ImGui::BeginChild(
                "##LD_BuildDiagnostics",
                ImVec2(0.0f, 150.0f),
                true,
                ImGuiWindowFlags_HorizontalScrollbar
            );

            for (std::size_t index = 0; index < errors.size(); ++index) {
                const auto& error = errors[index];
                ImGui::PushID(static_cast<int>(index));

                const bool isError = error.severity == "error";
                const ImVec4 color = isError
                    ? ImVec4(0.92f, 0.43f, 0.43f, 1.0f)
                    : ImVec4(0.93f, 0.73f, 0.38f, 1.0f);

                ImGui::TextColored(
                    color,
                    "%s  %s:%d:%d",
                    error.severity.c_str(),
                    error.file.c_str(),
                    error.line,
                    error.column
                );
                ImGui::TextWrapped("%s", error.message.c_str());
                ImGui::Separator();

                ImGui::PopID();
            }

            ImGui::EndChild();
            ImGui::TreePop();
        }
    }

    ImGui::Spacing();

    if (ImGui::CollapsingHeader("Project Tools", ImGuiTreeNodeFlags_DefaultOpen)) {
#ifdef __linux__
        const bool reloadRunning = cmakeReloadRunning.load(std::memory_order_acquire);
        if (reloadRunning)
            ImGui::BeginDisabled();

        if (ImGui::Button("Reload CMake Configuration", ImVec2(-1.0f, 0.0f))) {
            if (CORE_PTR->gui.reloadCmakeFileThread.joinable())
                CORE_PTR->gui.reloadCmakeFileThread.join();

            const std::string command =
                "cmake -S \"" + CORE_PTR->projectWatchTower.GetProjectPath().string() +
                "\" -B \"" + CORE_PTR->projectWatchTower.GetBuildFolderPath().string() +
                "\" 2>&1";

            cmakeReloadRunning.store(true, std::memory_order_release);
            CORE_PTR->gui.reloadCmakeFileThread = std::thread([command]() {
                FILE* pipe = popen(command.c_str(), "r");

                if (pipe == nullptr) {
                    LDDrift::Logger::ErrorLog(
                        "Engine",
                        "CMake",
                        Log("Failed to start CMake configuration.", LogType::InitCmakeFailed)
                    );
                    cmakeReloadRunning.store(false, std::memory_order_release);
                    return;
                }

                char buffer[4096];
                std::stringstream output;

                while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
                    output << buffer;

                const int exitCode = pclose(pipe);
                const std::string result = output.str();

                if (exitCode == 0) {
                    LDDrift::Logger::InfoLog(
                        "Engine",
                        "CMake",
                        Log(result.empty() ? "CMake configuration completed." : result, LogType::Null)
                    );
                } else {
                    LDDrift::Logger::ErrorLog(
                        "Engine",
                        "CMake",
                        Log(result.empty() ? "CMake configuration failed." : result, LogType::InitCmakeFailed)
                    );
                }

                cmakeReloadRunning.store(false, std::memory_order_release);
            });
        }

        if (reloadRunning)
            ImGui::EndDisabled();

        if (cmakeReloadRunning.load(std::memory_order_acquire))
            ImGui::TextColored(ImVec4(0.93f, 0.73f, 0.38f, 1.0f), "CMake is running...");
#endif

        if (ImGui::Button("Game Settings", ImVec2(-1.0f, 0.0f)))
            CORE_PTR->gui.OpenWindow(GAME_SETTING_WINDOW_NAME);

#ifdef __linux__
        if (ImGui::Button("Add Keyboard Target", ImVec2(-1.0f, 0.0f)))
            CORE_PTR->gui.OpenWindow(SET_KEY_TARGET_WINDOW_NAME);

        if (ImGui::Button("View Keyboard Targets", ImVec2(-1.0f, 0.0f)))
            CORE_PTR->gui.OpenWindow(SEE_KEY_TARGETS_WINDOW_NAME);
#endif
    }

    ImGui::Spacing();
    ImGui::Separator();

    if (ImGui::Button("Exit Editor", ImVec2(-1.0f, 0.0f))) {
        if (CORE_PTR->gui.runGame) {
            showExitConfirmation = true;
            ImGui::OpenPopup("Exit Editor Confirmation");
        } else {
            CORE_PTR->engineRun = false;
        }
    }

    if (ImGui::BeginPopupModal(
        "Exit Editor Confirmation",
        &showExitConfirmation,
        ImGuiWindowFlags_AlwaysAutoResize
    )) {
        ImGui::TextWrapped("The game is currently running. Stop it and close the editor?");
        ImGui::Separator();

        if (ImGui::Button("Exit", ImVec2(90.0f, 0.0f))) {
            CORE_PTR->gui.runGame = false;
            CORE_PTR->engineRun = false;
            showExitConfirmation = false;
            ImGui::CloseCurrentPopup();
        }

        ImGui::SameLine();

        if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f))) {
            showExitConfirmation = false;
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}

const LDDrift::VecPos2D& LDDrift::Main_GraphicalWindow::GetPosition() const {
    return position;
}

const LDDrift::VecPos2D& LDDrift::Main_GraphicalWindow::GetSize() const {
    return size;
}

///////////// project watch tower /////////////

LDDrift::ProjectWatchTower_GraphicalWindow::ProjectWatchTower_GraphicalWindow() = default;

LDDrift::ProjectWatchTower_GraphicalWindow::~ProjectWatchTower_GraphicalWindow() = default;

void LDDrift::ProjectWatchTower_GraphicalWindow::Initialize() {
    const LDDrift::VecPos2D windowSize = CORE_PTR->window.GetWindowSize();

    name = PROJECT_WATCH_TOWER_WINDOW_NAME;
    position = {0, windowSize.Y / 2};
    size = {350, windowSize.Y / 2};
    Show = true;
    canMoveWindow = false;
    canResizeWindow = false;
    std::memset(Buffer, '\0', sizeof(Buffer));
    SetTextPrintInWindow("");
}

void LDDrift::ProjectWatchTower_GraphicalWindow::Resize() {
    const LDDrift::VecPos2D windowSize = CORE_PTR->window.GetWindowSize();

    position = {0, windowSize.Y / 2};
    size = {350, windowSize.Y / 2};
}

void LDDrift::ProjectWatchTower_GraphicalWindow::Render() {
    ImGui::InputTextWithHint("##Create New File in User Project", "Enter File Name: ", FileBufferName,
                             sizeof(FileBufferName));
    if (ImGui::Button("Create New File")) {
        if (CORE_PTR->projectWatchTower.FindFile(std::filesystem::path(FileBufferName))) {
            LDDrift::Logger::WarningLog("Engine", "Project Watch Tower",
                                        Log(
                                            "Cannot create the file because a file with the same name already exists in the project.",
                                            LDDrift::LogType::FileHasBeenDetected));
            return;
        }
        CORE_PTR->projectWatchTower.CreateNewFile(std::filesystem::path(FileBufferName));
        CORE_PTR->projectWatchTower.SetPaths();
    }
    ImGui::SameLine();
    if (ImGui::Button("Remove File")) {
        CORE_PTR->projectWatchTower.RemoveFile(FileBufferName);
        CORE_PTR->projectWatchTower.SetPaths();
    }
    ImGui::Separator();
    ImGui::InputTextWithHint("##Open File Section", "Enter File Name: ", openFileBuffer, sizeof(openFileBuffer));
    ImGui::SameLine();
    if (ImGui::Button("Open")) {
        for (const std::filesystem::path& path : CORE_PTR->projectWatchTower.GetPaths()) {
            if (is_directory(path)) {
                continue;
            }
            if (path.filename().string() == std::string(openFileBuffer)) {
                std::ifstream inputFile(path, std::ios::binary);

                if (!inputFile.is_open()) {
                    LDDrift::Logger::ErrorLog("Engine", "Project Watch Tower",
                                              Log("Failed to open file: " + path.string(),
                                                  LDDrift::LogType::OpenFileFailed));

                    break;
                }

                const std::string sourceCode(
                    (std::istreambuf_iterator<char>(inputFile)),
                    std::istreambuf_iterator<char>()
                );
                CORE_PTR->gui.ImGuiEditorWindow.editorWindow.SetText(sourceCode);
                CORE_PTR->gui.ImGuiEditorWindow.name = path.string();
                CORE_PTR->gui.ImGuiEditorWindow.Show = true;

                break;
            }
        }
    }
    ImGui::Separator();
    ImGui::TextUnformatted("Project Information");
    ImGui::Separator();
    ImGui::Text("project name: %s", CORE_PTR->projectWatchTower.GetProjectName().c_str());
    ImGui::Text("project path: %s", CORE_PTR->projectWatchTower.GetProjectPath().c_str());
    ImGui::Separator();
    for (const std::filesystem::path& path : CORE_PTR->projectWatchTower.GetPaths()) {
        if (is_directory(path)) {
            continue;
        }
        ImGui::TextUnformatted(path.c_str());
    }
}

const LDDrift::VecPos2D& LDDrift::ProjectWatchTower_GraphicalWindow::GetPosition() const {
    return position;
}

const LDDrift::VecPos2D& LDDrift::ProjectWatchTower_GraphicalWindow::GetSize() const {
    return size;
}

///////////// console /////////////

LDDrift::Console_GraphicalWindow::Console_GraphicalWindow() = default;

LDDrift::Console_GraphicalWindow::~Console_GraphicalWindow() = default;

void LDDrift::Console_GraphicalWindow::Initialize() {
    const LDDrift::VecPos2D windowSize = CORE_PTR->window.GetWindowSize();
    name = CONSOLE_WINDOW_NAME;
    position = {350, windowSize.Y - 180};
    size = {windowSize.X - 350, 180};
    Show = true;
    canMoveWindow = false;
    canResizeWindow = false;
    std::memset(Buffer, '\0', sizeof(Buffer));
    SetTextPrintInWindow("");
}

void LDDrift::Console_GraphicalWindow::Resize() {
    const LDDrift::VecPos2D windowSize = CORE_PTR->window.GetWindowSize();

    position = {350, windowSize.Y - 180};
    size = {windowSize.X - 350, 180};
}

void LDDrift::Console_GraphicalWindow::SetText(const std::string& text) {
    if (text != lastInputTextForSetTextFunction || std::ranges::find(texts, text, &Text::text) == texts.end()) {
        texts.clear();
        texts = ExtractTextFromString(text);
        lastInputTextForSetTextFunction = text;
    }
}

void LDDrift::Console_GraphicalWindow::Render() const {
    static bool autoScroll = true;

    if (ImGui::Button("Clear")) {
        CORE_PTR->consoleBuffer.str("");
        CORE_PTR->consoleBuffer.clear();
    }

    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &autoScroll);
    ImGui::SameLine();
    ImGui::TextDisabled("%zu lines", texts.size());

    ImGui::Separator();

    ImGui::BeginChild(
        "##LD_ConsoleOutput",
        ImVec2(0.0f, 0.0f),
        false,
        ImGuiWindowFlags_HorizontalScrollbar
    );

    const bool wasAtBottom =
        ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - ImGui::GetTextLineHeightWithSpacing();

    for (const auto& [text, color] : texts) {
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::TextUnformatted(text.c_str());
        ImGui::PopStyleColor();
    }

    if (autoScroll && wasAtBottom)
        ImGui::SetScrollHereY(1.0f);

    ImGui::EndChild();
}

const LDDrift::VecPos2D& LDDrift::Console_GraphicalWindow::GetPosition() const {
    return position;
}

const LDDrift::VecPos2D& LDDrift::Console_GraphicalWindow::GetSize() const {
    return size;
}

std::pmr::vector<LDDrift::Console_GraphicalWindow::Text> LDDrift::Console_GraphicalWindow::ExtractTextFromString(
    const std::string& text) {
    std::pmr::vector<Text> result;
    std::size_t begin = 0;
    std::size_t end = 1;
    while (begin < text.length()) {
        while (end < text.length() && text[end] != '\n') {
            ++end;
        }
        if (std::string extracted = text.substr(begin, end - begin);
            extracted.find(INFO) != std::string::npos) {
            result.push_back({.text = extracted, .color = {1, 1, 1, 1}});
        } else if (extracted.find(WARNING) != std::string::npos) {
            result.push_back({.text = extracted, .color = {1, 0.8, 0, 1}});
        } else if (extracted.find(ERROR) != std::string::npos) {
            result.push_back({.text = extracted, .color = {1, 0.2, 0.4, 1}});
        } else if (extracted.find(DEBUG) != std::string::npos) {
            result.push_back({.text = extracted, .color = {0, 1, 0, 1}});
        } else {
            result.push_back({.text = extracted, .color = {1, 1, 1, 1}});
        }
        begin = ++end;
        ++end;
    }
    return result;
}
