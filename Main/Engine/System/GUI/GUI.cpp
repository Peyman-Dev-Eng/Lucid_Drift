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

#include "GUI.h"

#include <cmath>
#include "System/Core/Core.h"
#include "System/Scene/Scene.h"
#include "System/SceneManager/MainSceneManager/SceneManager.h"
#include "Components/GeometryComponent/CMP_Geometry.h"
#include "Components/SRenderComponent/CMP_SRender.h"
#include "Components/TransComponent/CMP_Transform.h"
#include "Components/ColliderComponent/CMP_Collider.h"
#include "SubSystems/ProjectExplorer/ProjectWatchTower.h"
#include "System/Compilation/Compile.h"
#include "API/EngineAPI.h"
#include "TextEditor.h"

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <memory_resource>
#include <chrono>
#include <cctype>
#include <cmath>
#include <fstream>
#include <limits>
#include <memory>
#include <numbers>
#include <string_view>
#include <system_error>
#include <stdexcept>
#include <utility>
#include <vector>

namespace
{
    constexpr std::string_view RootWindowName = "##LucidDriftEditorRoot";
    constexpr std::string_view ProjectWindowName = "Project";
    constexpr std::string_view HierarchyWindowName = "Hierarchy";
    constexpr std::string_view InspectorWindowName = "Inspector";
    constexpr std::string_view ConsoleWindowName = "Console";
    constexpr std::string_view BuildWindowName = "Build";
    constexpr std::string_view SceneWindowName = "Scenes";
    constexpr std::string_view CodeEditorWindowName = "Code Editor";
    constexpr std::string_view ViewportWindowName = "Viewport";
    constexpr std::size_t NoDocument = std::numeric_limits<std::size_t>::max();

    struct ActorInValidStatus
    {
        bool hasGeometryComponent = false;
        bool hasTransformComponent = false;
        bool hasColliderComponent = false;
        bool hasSRenderComponent = false;
        bool hasTRenderComponent = false;
        bool hasTextureComponent = false;
    };

    struct FileExplorerState
    {
        bool homeSection = false;
        bool downloadsSection = false;
        bool documentsSection = false;
        bool projectFilesSection = true;
        bool selected;

        std::filesystem::path currentPath;
        std::filesystem::path selectedFilePath;
        std::filesystem::path openTargetPath;

        void UseHomeSection() {
            homeSection = true;
            downloadsSection = false;
            documentsSection = false;
            projectFilesSection = false;
        }

        void UseDownloadsSection() {
            homeSection = false;
            downloadsSection = true;
            documentsSection = false;
            projectFilesSection = false;
        }

        void UseDocumentsSection() {
            homeSection = false;
            downloadsSection = false;
            documentsSection = true;
            projectFilesSection = false;
        }

        void UseProjectFilesSection() {
            homeSection = false;
            downloadsSection = false;
            documentsSection = false;
            projectFilesSection = true;
        }
    };

    struct ProjectNode
    {
        std::filesystem::path path;
        std::string name;
        bool directory = false;
        std::vector<ProjectNode> children;
    };

    struct EditorDocument
    {
        std::filesystem::path path;
        std::unique_ptr<TextEditor> editor;
        std::string savedText;
        bool dirty = false;
    };

    // local file vars
    FileExplorerState FileExplorer;

    // local file functions
    [[nodiscard]] std::string ToLower(std::string value) {
        std::ranges::transform(value, value.begin(), [](const unsigned char character)
        {
            return static_cast<char>(std::tolower(character));
        });
        return value;
    }

    [[nodiscard]] bool IsIgnoredProjectDirectory(const std::filesystem::path& path) {
        const std::string name = path.filename().string();
        const std::string lowerName = ToLower(name);
        return lowerName == ".git" || lowerName == ".idea" || lowerName == "build" ||
            lowerName == "build-linux" || lowerName == "build-windows" ||
            lowerName == "build-macos" || lowerName == "out" || lowerName == ".cache" ||
            lowerName.starts_with("cmake-build-");
    }

    [[nodiscard]] ProjectNode BuildProjectNode(const std::filesystem::path& path) {
        ProjectNode node;
        node.path = path;
        node.name = path.filename().string();

        std::error_code statusError;
        const std::filesystem::file_status status = symlink_status(path, statusError);
        if (statusError)
            return node;

        // Do not follow directory symlinks: a project may contain a symlink back to its root.
        node.directory = is_directory(status) && !is_symlink(status);
        if (!node.directory)
            return node;

        std::error_code iteratorError;
        std::filesystem::directory_iterator iterator(
            path,
            std::filesystem::directory_options::skip_permission_denied,
            iteratorError
        );
        const std::filesystem::directory_iterator end;

        while (!iteratorError && iterator != end) {
            const std::filesystem::directory_entry entry = *iterator;
            const std::filesystem::path& childPath = entry.path();
            std::error_code childStatusError;
            const auto childStatus = entry.symlink_status(childStatusError);

            if (!childStatusError) {
                const bool childDirectory =
                    is_directory(childStatus) && !is_symlink(childStatus);
                if (!childDirectory || !IsIgnoredProjectDirectory(childPath))
                    node.children.push_back(BuildProjectNode(childPath));
            }

            iterator.increment(iteratorError);
        }

        std::ranges::sort(node.children, [](const ProjectNode& left, const ProjectNode& right)
        {
            if (left.directory != right.directory)
                return left.directory;
            return ToLower(left.name) < ToLower(right.name);
        });

        return node;
    }

    [[nodiscard]] bool ProjectNodeMatches(const ProjectNode& node, const std::string& filter) {
        if (filter.empty())
            return true;
        if (ToLower(node.name).find(filter) != std::string::npos)
            return true;
        return std::ranges::any_of(node.children, [&filter](const ProjectNode& child)
        {
            return ProjectNodeMatches(child, filter);
        });
    }

    [[nodiscard]] bool IsSourceFile(const std::filesystem::path& path) {
        static constexpr std::array<std::string_view, 11> sourceExtensions = {
            ".cpp", ".cc", ".cxx", ".c", ".h", ".hpp", ".hh", ".hxx"
        };
        const std::string extension = ToLower(path.extension().string());
        return std::ranges::find(sourceExtensions, extension) != sourceExtensions.end();
    }

    [[nodiscard]] bool IsGLSLShaderSourceFile(const std::filesystem::path& path) {
        static constexpr std::array<std::string_view, 3> sourceExtensions = {
            ".glsl", ".vert", ".frag"
        };
        const std::string extension = ToLower(path.extension().string());
        return std::ranges::find(sourceExtensions, extension) != sourceExtensions.end();
    }

    void SetEditorLanguage(TextEditor& editor, const std::filesystem::path& path) {
        const std::string extension = ToLower(path.extension().string());
        if (extension == ".glsl" || extension == ".vert" || extension == ".frag")
            editor.SetLanguageDefinition(TextEditor::LanguageDefinition::GLSL());
        else if (extension == ".c")
            editor.SetLanguageDefinition(TextEditor::LanguageDefinition::C());
        else if (IsSourceFile(path))
            editor.SetLanguageDefinition(TextEditor::LanguageDefinition::CPlusPlus());
    }

    template <typename StateT>
    void UpdateSelectedShapeGUiData(StateT& state, LDDrift::Core& core) {
        const auto scene = core.sceneManager.GetCurrentScene();
        const auto actor = scene->GetActor(state.selectedEntityName);
        const bool use_texture =
            actor.textureConfig.has_value() &&
            actor.textureConfig.value() != nullptr &&
            actor.textureConfig.value()->isLoaded();
        if (use_texture) {
            state.textureRenderHasActivated = true;
            state.shapeRenderHasActivated = false;
        } else {
            state.textureRenderHasActivated = false;
            state.shapeRenderHasActivated = true;
        }
    }

    template <typename StateT>
    void SetSelectedShapeGuiDataToHasShape(StateT& state) {
        state.textureRenderHasActivated = false;
        state.shapeRenderHasActivated = true;
    }

    template <typename StateT>
    void SetSelectedShapeGuiDataToHasShapeTextured(StateT& state) {
        state.textureRenderHasActivated = true;
        state.shapeRenderHasActivated = false;
    }

    void ApplyEditorTheme() {
        ImGui::StyleColorsDark();
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowPadding = ImVec2(10.0f, 9.0f);
        style.FramePadding = ImVec2(8.0f, 5.0f);
        style.CellPadding = ImVec2(7.0f, 5.0f);
        style.ItemSpacing = ImVec2(8.0f, 7.0f);
        style.ItemInnerSpacing = ImVec2(6.0f, 5.0f);
        style.IndentSpacing = 18.0f;
        style.ScrollbarSize = 12.0f;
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
        colors[ImGuiCol_Text] = ImVec4(0.89f, 0.91f, 0.94f, 1.00f);
        colors[ImGuiCol_TextDisabled] = ImVec4(0.48f, 0.54f, 0.62f, 1.00f);
        colors[ImGuiCol_WindowBg] = ImVec4(0.070f, 0.080f, 0.100f, 1.00f);
        colors[ImGuiCol_ChildBg] = ImVec4(0.080f, 0.092f, 0.115f, 1.00f);
        colors[ImGuiCol_PopupBg] = ImVec4(0.085f, 0.100f, 0.125f, 0.98f);
        colors[ImGuiCol_Border] = ImVec4(0.20f, 0.24f, 0.29f, 0.75f);
        colors[ImGuiCol_FrameBg] = ImVec4(0.125f, 0.145f, 0.180f, 1.00f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.17f, 0.21f, 0.26f, 1.00f);
        colors[ImGuiCol_FrameBgActive] = ImVec4(0.19f, 0.25f, 0.30f, 1.00f);
        colors[ImGuiCol_TitleBg] = ImVec4(0.060f, 0.070f, 0.090f, 1.00f);
        colors[ImGuiCol_TitleBgActive] = ImVec4(0.095f, 0.115f, 0.145f, 1.00f);
        colors[ImGuiCol_MenuBarBg] = ImVec4(0.085f, 0.100f, 0.125f, 1.00f);
        colors[ImGuiCol_ScrollbarBg] = ImVec4(0.055f, 0.065f, 0.080f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.22f, 0.27f, 0.33f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.29f, 0.37f, 0.44f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.35f, 0.46f, 0.54f, 1.00f);
        colors[ImGuiCol_CheckMark] = ImVec4(0.36f, 0.74f, 0.79f, 1.00f);
        colors[ImGuiCol_SliderGrab] = ImVec4(0.30f, 0.65f, 0.72f, 1.00f);
        colors[ImGuiCol_SliderGrabActive] = ImVec4(0.40f, 0.77f, 0.82f, 1.00f);
        colors[ImGuiCol_Button] = ImVec4(0.14f, 0.23f, 0.29f, 1.00f);
        colors[ImGuiCol_ButtonHovered] = ImVec4(0.19f, 0.34f, 0.40f, 1.00f);
        colors[ImGuiCol_ButtonActive] = ImVec4(0.24f, 0.43f, 0.49f, 1.00f);
        colors[ImGuiCol_Header] = ImVec4(0.14f, 0.23f, 0.29f, 1.00f);
        colors[ImGuiCol_HeaderHovered] = ImVec4(0.19f, 0.34f, 0.40f, 1.00f);
        colors[ImGuiCol_HeaderActive] = ImVec4(0.23f, 0.41f, 0.47f, 1.00f);
        colors[ImGuiCol_Separator] = ImVec4(0.20f, 0.24f, 0.29f, 1.00f);
        colors[ImGuiCol_SeparatorHovered] = ImVec4(0.30f, 0.58f, 0.64f, 1.00f);
        colors[ImGuiCol_SeparatorActive] = ImVec4(0.36f, 0.70f, 0.76f, 1.00f);
        colors[ImGuiCol_Tab] = ImVec4(0.105f, 0.125f, 0.155f, 1.00f);
        colors[ImGuiCol_TabHovered] = ImVec4(0.21f, 0.37f, 0.43f, 1.00f);
        colors[ImGuiCol_TabSelected] = ImVec4(0.15f, 0.25f, 0.30f, 1.00f);
        colors[ImGuiCol_DockingPreview] = ImVec4(0.30f, 0.66f, 0.72f, 0.55f);
        colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.060f, 0.070f, 0.090f, 1.00f);
        colors[ImGuiCol_TextSelectedBg] = ImVec4(0.22f, 0.43f, 0.49f, 0.45f);
    }

    template <typename StateT>
    void SetStatus(StateT& state, const std::string& message) {
        state.statusMessage = std::move(message);
        state.statusTimestamp = std::chrono::steady_clock::now();
    }

    bool IsImageFile(const std::filesystem::path& path) {
        if (is_directory(path)) return false;
        constexpr const char* const Formats[] = {".png", ".jpg"};
        constexpr std::size_t size_typesArray = 2;
        const std::string stringPath = path.filename().string();
        bool imageFile = false;
        for (const auto& Format : Formats) {
            if (stringPath.find(Format) != std::string::npos) {
                imageFile = true;
                break;
            }
        }
        return imageFile;
    }

    template <typename StateT>
    void RefreshProjectTree(StateT& state, LDDrift::ProjectWatchTower* project) {
        state.projectRoot = {};
        state.projectTreeReady = true;
        if (project == nullptr)
            return;

        const std::filesystem::path root = project->GetProjectPath();
        std::error_code error;
        if (!is_directory(root, error) || error)
            return;

        state.projectRoot = BuildProjectNode(root);
    }

    template <typename StateT>
    void DrawProjectNode(StateT& state, LDDrift::GUI& gui, const ProjectNode& node,
                         const std::string& filter) {
        if (!ProjectNodeMatches(node, filter))
            return;

        ImGui::PushID(node.path.generic_string().c_str());
        if (node.directory) {
            ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_SpanAvailWidth |
                ImGuiTreeNodeFlags_OpenOnArrow |
                ImGuiTreeNodeFlags_OpenOnDoubleClick;
            if (!filter.empty())
                flags |= ImGuiTreeNodeFlags_DefaultOpen;

            const bool opened = ImGui::TreeNodeEx(node.name.c_str(), flags);
            if (opened) {
                for (const ProjectNode& child : node.children) {
                    DrawProjectNode(state, gui, child, filter);
                }
                ImGui::TreePop();
            }
        } else {
            const bool selected = state.selectedProjectFile == node.path;
            constexpr const char* header_ext = "H    ";
            constexpr const char* cpp_ext = "C++  ";
            const std::string label =
                std::string(IsSourceFile(node.path)
                                ? node.path.extension() == ".cpp"
                                      ? cpp_ext
                                      : header_ext
                                : "FILE  ") + node.name;
            if (ImGui::Selectable(label.c_str(), selected, ImGuiSelectableFlags_SpanAvailWidth)) {
                state.selectedProjectFile = node.path;
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    gui.OpenDocument(node.path);
            }
            if (IsImageFile(node.path) && ImGui::BeginDragDropSource()) {
                const std::string texturePath =
                    LDDrift::CORE_PTR->projectWatchTower.GetProjectPath() / node.path.lexically_normal().string();
                ImGui::SetDragDropPayload("LUCID_DRIFT_TEXTURE_PATH", texturePath.c_str(), texturePath.length() + 1);
                ImGui::Text("Texture path: %s", texturePath.c_str());
                ImGui::EndDragDropSource();
            }
        }
        ImGui::PopID();
    }

    template <typename StateT>
    void DrawProjectPanel(StateT& state, LDDrift::GUI& gui, LDDrift::ProjectWatchTower* project) {
        if (!state.showProject)
            return;

        if (ImGui::Begin(ProjectWindowName.data(), &state.showProject)) {
            if (project == nullptr) {
                ImGui::TextDisabled("Project service is not connected.");
            } else {
                ImGui::TextColored(ImVec4(0.37f, 0.73f, 0.79f, 1.0f), "%s",
                                   project->GetProjectName().empty()
                                       ? "UNTITLED PROJECT"
                                       : project->GetProjectName().c_str());
                ImGui::SameLine();
                ImGui::TextDisabled("PROJECT FILES");

                ImGui::SetNextItemWidth(-1.0f);
                ImGui::InputTextWithHint("##ProjectSearch", "Filter files...", state.projectSearch,
                                         sizeof(state.projectSearch));

                ImGui::SetNextItemWidth(-ImGui::GetFrameHeightWithSpacing() - 40.0f);
                ImGui::InputTextWithHint("##NewProjectFile", "Create file (e.g. src/player.cpp)",
                                         state.newFileName, sizeof(state.newFileName));
                ImGui::SameLine();
                if (ImGui::Button("Create", ImVec2(64.0f, 0.0f))) {
                    const std::filesystem::path relative(state.newFileName);
                    const std::filesystem::path normalized = relative.lexically_normal();
                    const bool invalid = relative.empty() || relative.is_absolute() ||
                        normalized.empty() || *normalized.begin() == "..";

                    if (invalid) {
                        SetStatus(state, "Enter a project-relative path without '..'.");
                    } else {
                        const std::filesystem::path destination = project->GetProjectPath() / normalized;
                        std::error_code error;
                        create_directories(destination.parent_path(), error);
                        if (!error && !exists(destination, error)) {
                            std::ofstream output(destination, std::ios::binary | std::ios::trunc);
                            if (output) {
                                output.close();
                                project->SetPaths();
                                RefreshProjectTree(state, project);
                                state.selectedProjectFile = destination;
                                state.newFileName[0] = '\0';
                                SetStatus(state, "Created " + normalized.generic_string());
                            } else {
                                SetStatus(state, "Could not create the requested file.");
                            }
                        } else {
                            SetStatus(state, error
                                                 ? "Could not create the parent directory."
                                                 : "The file already exists.");
                        }
                    }
                }

                if (ImGui::Button("Refresh", ImVec2(-1.0f, 0.0f))) {
                    project->SetPaths();
                    RefreshProjectTree(state, project);
                    SetStatus(state, "Project tree refreshed.");
                }
                ImGui::Separator();

                if (!state.projectTreeReady)
                    RefreshProjectTree(state, project);

                ImGui::BeginChild("##ProjectTree", ImVec2(0.0f, -88.0f), false);
                if (!state.projectRoot.path.empty()) {
                    for (const ProjectNode& child : state.projectRoot.children)
                        DrawProjectNode(state, gui, child, ToLower(state.projectSearch));
                } else {
                    ImGui::TextDisabled("The project directory is unavailable.");
                }
                ImGui::EndChild();

                ImGui::Separator();
                if (state.selectedProjectFile.empty()) {
                    ImGui::TextDisabled("No file selected");
                } else {
                    ImGui::TextWrapped("%s", state.selectedProjectFile.filename().string().c_str());
                    if (ImGui::Button("Open", ImVec2(68.0f, 0.0f)))
                        gui.OpenDocument(state.selectedProjectFile);
                    ImGui::SameLine();
                    if (ImGui::Button("Delete", ImVec2(68.0f, 0.0f)))
                        ImGui::OpenPopup("Confirm project file deletion");
                }

                if (ImGui::BeginPopupModal("Confirm project file deletion", nullptr,
                                           ImGuiWindowFlags_AlwaysAutoResize)) {
                    const bool openDocumentHasUnsavedChanges = std::ranges::any_of(state.documents,
                        [&state](const auto& document)
                        {
                            return document->path == state.selectedProjectFile &&
                                document->editor->GetText() != document->savedText;
                        });
                    ImGui::TextWrapped("Delete '%s' from disk? Any open tab for this file will be closed.",
                                       state.selectedProjectFile.filename().string().c_str());
                    if (openDocumentHasUnsavedChanges)
                        ImGui::TextColored(ImVec4(0.94f, 0.70f, 0.36f, 1.0f),
                                           "Warning: unsaved changes in this tab will be discarded.");
                    ImGui::Separator();
                    if (ImGui::Button("Delete", ImVec2(90.0f, 0.0f))) {
                        std::error_code error;
                        const bool removed = std::filesystem::remove(state.selectedProjectFile, error);
                        if (removed && !error) {
                            std::size_t removedDocumentIndex = NoDocument;
                            for (std::size_t index = 0; index < state.documents.size(); ++index) {
                                if (state.documents[index]->path == state.selectedProjectFile) {
                                    removedDocumentIndex = index;
                                    break;
                                }
                            }
                            if (removedDocumentIndex != NoDocument) {
                                state.documents.erase(state.documents.begin() +
                                    static_cast<std::ptrdiff_t>(removedDocumentIndex));
                                if (state.activeDocument == removedDocumentIndex) {
                                    state.activeDocument = state.documents.empty()
                                                               ? NoDocument
                                                               : std::min(removedDocumentIndex,
                                                                          state.documents.size() - 1);
                                } else if (state.activeDocument > removedDocumentIndex &&
                                    state.activeDocument != NoDocument) {
                                    --state.activeDocument;
                                }
                                if (state.pendingCloseDocument == removedDocumentIndex) {
                                    state.pendingCloseDocument = NoDocument;
                                } else if (state.pendingCloseDocument > removedDocumentIndex &&
                                    state.pendingCloseDocument != NoDocument) {
                                    --state.pendingCloseDocument;
                                }
                            }
                            project->SetPaths();
                            RefreshProjectTree(state, project);
                            SetStatus(state, "Project file deleted.");
                            state.selectedProjectFile.clear();
                        } else {
                            SetStatus(state, "The selected file could not be deleted.");
                        }
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f)))
                        ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
            }
        }
        ImGui::End();
    }

    [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> BuildRectangle(const LDDrift::VecPos2D& LeftUp_Point,
                                                                     const std::float32_t width,
                                                                     const std::float32_t height) {
        std::pmr::vector<LDDrift::VecPos2D> points;
        points.push_back(LeftUp_Point);
        points.push_back(LDDrift::VecPos2D{LeftUp_Point.X + width, LeftUp_Point.Y});
        points.push_back(LDDrift::VecPos2D{LeftUp_Point.X + width, LeftUp_Point.Y - height});
        points.push_back(LDDrift::VecPos2D{LeftUp_Point.X, LeftUp_Point.Y - height});
        return points;
    }

    [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> BuildRegularPolygon(const std::float32_t radius,
                                                                          const int pointCount) {
        std::pmr::vector<LDDrift::VecPos2D> points;
        points.reserve(static_cast<std::size_t>(pointCount));
        const std::float32_t step = 2.0f * std::numbers::pi_v<float> / static_cast<float>(pointCount);
        for (int index = 0; index < pointCount; ++index) {
            const float angle = step * static_cast<float>(index);
            points.emplace_back(radius * std::cos(angle), radius * std::sin(angle));
        }
        return points;
    }

    [[nodiscard]] bool BuildLineQuad(const LDDrift::VecPos2D& start, const LDDrift::VecPos2D& end,
                                     const float width, std::pmr::vector<LDDrift::VecPos2D>& points) {
        const LDDrift::VecPos2D direction = end - start;
        const float length = direction.Length();
        if (length <= std::numeric_limits<float>::epsilon() || width <= 0.0f)
            return false;

        const LDDrift::VecPos2D normal{-direction.Y / length, direction.X / length};
        const LDDrift::VecPos2D offset = normal * (width * 0.5f);
        points = {start + offset, end + offset, end - offset, start - offset};
        return true;
    }

    template <typename StateT>
    void CreateEntity(StateT& state, LDDrift::Core& core) {
        if (core.gui.runGame || LDDrift::SceneManager::HasPlayingAnimation()) {
            SetStatus(state, "Entity creation is disabled while the game or a scene animation is running.");
            return;
        }

        LDDrift::Scene* const scene = core.sceneManager.GetCurrentScene();
        if (scene == nullptr) {
            SetStatus(state, "There is no active scene.");
            return;
        }

        const std::string entityName = state.createEntityName;
        if (entityName.empty() || scene->FoundedActor(entityName)) {
            SetStatus(state, "Enter a unique entity name.");
            return;
        }

        std::pmr::vector<LDDrift::VecPos2D> points;
        switch (state.createPrimitive) {
        case 0:
            points = BuildRectangle(LDDrift::VecPos2D{state.rectangleLeftUpPoint[0], state.rectangleLeftUpPoint[1]},
                                    state.rectangleWidth, state.rectangleHeight);
            break;
        case 1:
            points = BuildRegularPolygon(state.primitiveRadius, 64);
            break;
        case 2:
            {
                const LDDrift::VecPos2D start{-state.lineLength * 0.5f, 0.0f};
                const LDDrift::VecPos2D end{state.lineLength * 0.5f, 0.0f};
                if (!BuildLineQuad(start, end, state.lineWidth, points)) {
                    SetStatus(state, "Line length and width must be positive.");
                    return;
                }
                break;
            }
        case 3:
            points = BuildRegularPolygon(state.primitiveRadius, state.polygonSides);
            break;
        default:
            SetStatus(state, "Unknown primitive type.");
            return;
        }

        const LDDrift::VecCol color{
            state.createColor[0], state.createColor[1], state.createColor[2], state.createColor[3]
        };

        LDDrift::Scene::AddActorInfo actorInfo{};
        actorInfo.EntityName = entityName;
        actorInfo.transformConfig = LDDrift::Scene::TransformConfig{
            .rot = LDDrift::Angle{0.0f},
            .scl = LDDrift::CMP_Transform::Scale{.x = 1.0f, .y = 1.0f},
            .trs = LDDrift::VecPos2D{0.0f, 0.0f}
        };

        LDDrift::Scene::GeometryConfig geometry{};
        geometry.colors = color;
        geometry.positions = points;
        geometry.thickness = -1.0f;
        geometry.joinLineType = LDDrift::JoinLineType::Null;
        actorInfo.geometryConfig = std::move(geometry);

        LDDrift::Scene::SRenderConfig render{};
        render.colors = color;
        render.positions = points;
        render.ColorMultiplierOnRenderColorActor_ = 1.0f;
        actorInfo.sRenderConfig = std::move(render);
        if (state.createCollider) {
            LDDrift::Scene::ColliderConfig collider{};
            collider.points = points;
            actorInfo.colliderConfig = std::move(collider);
        }

        LDDrift::Scene::TextureConfig textureConfig;
        textureConfig.TopLeftPointOfImage = {0, 0};
        textureConfig.TexturePath = DEFAULT_TEXTURE_PATH;
        actorInfo.textureConfig = std::move(textureConfig);

        LDDrift::Scene::TRenderConfig tRenderConfig{};
        tRenderConfig.ColorMul = {1.0f, 1.0f, 1.0f, 1.0f};
        actorInfo.tRenderConfig = std::move(tRenderConfig);

        try {
            scene->CreateActor(actorInfo);
            const auto entityID = scene->FindActorID(entityName);
            if (!entityID.has_value()) {
                SetStatus(state, "The scene did not register the created entity.");
                return;
            }

            const LDDrift::Scene::ActorInfo created = scene->GetActor(entityName);
            if (!created.sRenderConfig.has_value() || created.sRenderConfig.value() == nullptr) {
                scene->RemoveActor(entityName);
                SetStatus(state, "The entity was created without a Render component and was rolled back.");
                return;
            }

            core.shape_render.AddActor(created.sRenderConfig.value());
        } catch (const std::exception& exception) {
            if (scene->FoundedActor(entityName))
                scene->RemoveActor(entityName);
            SetStatus(state, std::string("Entity creation failed: ") + exception.what());
            return;
        }
        state.selectedEntityName = entityName;
        state.createEntityName[0] = '\0';
        SetStatus(state, "Created entity '" + entityName + "'.");
        state.showCreateEntityPopup = false;
        ImGui::CloseCurrentPopup();
    }

    template <typename StateT>
    void DrawCreateEntityPopup(StateT& state, LDDrift::Core& core) {
        if (state.showCreateEntityPopup)
            ImGui::OpenPopup("Create Entity");

        if (!ImGui::BeginPopupModal("Create Entity", &state.showCreateEntityPopup,
                                    ImGuiWindowFlags_AlwaysAutoResize))
            return;

        ImGui::TextDisabled("The entity is built from Transform, Geometry and Render components.");
        ImGui::SetNextItemWidth(310.0f);
        ImGui::InputTextWithHint("##EntityName", "Entity name", state.createEntityName, sizeof(state.createEntityName));

        const char* primitiveNames[] = {
            "Rectangle", "Circle (polygon mesh)", "Line (filled quad)", "Regular polygon"
        };
        ImGui::SetNextItemWidth(220.0f);
        ImGui::Combo("Primitive", &state.createPrimitive, primitiveNames, IM_ARRAYSIZE(primitiveNames));

        if (state.createPrimitive == 0) {
            ImGui::DragFloat("Width", &state.rectangleWidth, 1.0f, 1.0f, 10000.0f, "%.1f");
            ImGui::DragFloat("Height", &state.rectangleHeight, 1.0f, 1.0f, 10000.0f, "%.1f");
        } else if (state.createPrimitive == 1) {
            ImGui::DragFloat("Radius", &state.primitiveRadius, 1.0f, 1.0f, 10000.0f, "%.1f");
            ImGui::TextDisabled("A circle is represented by a 64-vertex convex polygon.");
        } else if (state.createPrimitive == 2) {
            ImGui::DragFloat("Length", &state.lineLength, 1.0f, 1.0f, 10000.0f, "%.1f");
            ImGui::DragFloat("Width", &state.lineWidth, 0.5f, 0.1f, 1000.0f, "%.1f");
            ImGui::TextDisabled("The current Geometry component requires at least three vertices.");
        } else if (state.createPrimitive == 3) {
            ImGui::DragInt("Sides", &state.polygonSides, 1.0f, 3, 128);
            ImGui::DragFloat("Radius", &state.primitiveRadius, 1.0f, 1.0f, 10000.0f, "%.1f");
        }

        if (state.createPrimitive != 1)
            ImGui::ColorEdit4("Fill color", state.createColor, ImGuiColorEditFlags_AlphaBar);
        ImGui::Checkbox("Add collider", &state.createCollider);
        ImGui::Separator();

        if (ImGui::Button("Create", ImVec2(120.0f, 0.0f)))
            CreateEntity(state, core);
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120.0f, 0.0f))) {
            state.showCreateEntityPopup = false;
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }

    template <typename StateT>
    void DrawHierarchyPanel(StateT& state, LDDrift::Core& core) {
        if (!state.showHierarchy)
            return;

        if (ImGui::Begin(HierarchyWindowName.data(), &state.showHierarchy)) {
            const LDDrift::Scene* const scene = core.sceneManager.GetCurrentScene();
            if (scene == nullptr) {
                ImGui::TextDisabled("No active scene.");
            } else {
                ImGui::TextColored(ImVec4(0.37f, 0.73f, 0.79f, 1.0f), "%s",
                                   core.sceneManager.GetCurrentSceneName().c_str());
                ImGui::SameLine();
                ImGui::TextDisabled("ENTITIES");

                ImGui::BeginDisabled(core.gui.runGame || LDDrift::SceneManager::HasPlayingAnimation());
                if (ImGui::Button("+ Create Entity", ImVec2(-1.0f, 0.0f))) {
                    state.createEntityName[0] = '\0';
                    state.showCreateEntityPopup = true;
                }
                ImGui::EndDisabled();

                ImGui::SetNextItemWidth(-1.0f);
                ImGui::InputTextWithHint("##HierarchySearch", "Search entities...", state.hierarchySearch,
                                         sizeof(state.hierarchySearch));
                ImGui::Separator();

                const std::pmr::vector<std::string> entityNames = scene->GetActorNames();
                ImGui::BeginChild("##EntityList", ImVec2(0.0f, -28.0f), false);
                for (const std::string& entityName : entityNames) {
                    if (state.hierarchySearch[0] != '\0' &&
                        ToLower(entityName).find(ToLower(state.hierarchySearch)) == std::string::npos)
                        continue;

                    ImGui::PushID(entityName.c_str());
                    const bool selected = state.selectedEntityName == entityName;
                    if (ImGui::Selectable(("ENTITY  " + entityName).c_str(), selected,
                                          ImGuiSelectableFlags_SpanAvailWidth)) {
                        state.selectedEntityName = entityName;
                        state.selectedSceneName = core.sceneManager.GetCurrentSceneName();
                        UpdateSelectedShapeGUiData(state, core);
                    }
                    ImGui::PopID();
                }
                ImGui::EndChild();
                ImGui::Separator();
                ImGui::TextDisabled("%zu entities", entityNames.size());
            }

            if (state.selectedSceneName != core.sceneManager.GetCurrentSceneName())
                state.selectedEntityName.clear();
        }
        ImGui::End();
    }

    [[nodiscard]] double PolygonCross(const LDDrift::VecPos2D& a,
                                      const LDDrift::VecPos2D& b,
                                      const LDDrift::VecPos2D& c) noexcept {
        return (static_cast<double>(b.X) - a.X) * (static_cast<double>(c.Y) - a.Y) -
            (static_cast<double>(b.Y) - a.Y) * (static_cast<double>(c.X) - a.X);
    }

    [[nodiscard]] bool PointOnSegment(const LDDrift::VecPos2D& point,
                                      const LDDrift::VecPos2D& a,
                                      const LDDrift::VecPos2D& b,
                                      const double crossTolerance,
                                      const double coordinateTolerance) noexcept {
        if (std::abs(PolygonCross(a, b, point)) > crossTolerance)
            return false;

        return point.X >= std::min(a.X, b.X) - coordinateTolerance &&
            point.X <= std::max(a.X, b.X) + coordinateTolerance &&
            point.Y >= std::min(a.Y, b.Y) - coordinateTolerance &&
            point.Y <= std::max(a.Y, b.Y) + coordinateTolerance;
    }

    [[nodiscard]] bool SegmentsIntersect(const LDDrift::VecPos2D& a,
                                         const LDDrift::VecPos2D& b,
                                         const LDDrift::VecPos2D& c,
                                         const LDDrift::VecPos2D& d,
                                         const double crossTolerance,
                                         const double coordinateTolerance) noexcept {
        const double abC = PolygonCross(a, b, c);
        const double abD = PolygonCross(a, b, d);
        const double cdA = PolygonCross(c, d, a);
        const double cdB = PolygonCross(c, d, b);

        const auto sign = [crossTolerance](const double value) noexcept
        {
            if (value > crossTolerance) return 1;
            if (value < -crossTolerance) return -1;
            return 0;
        };

        const int first = sign(abC);
        const int second = sign(abD);
        const int third = sign(cdA);
        const int fourth = sign(cdB);

        if (first * second < 0 && third * fourth < 0)
            return true;

        return (first == 0 && PointOnSegment(c, a, b, crossTolerance, coordinateTolerance)) ||
            (second == 0 && PointOnSegment(d, a, b, crossTolerance, coordinateTolerance)) ||
            (third == 0 && PointOnSegment(a, c, d, crossTolerance, coordinateTolerance)) ||
            (fourth == 0 && PointOnSegment(b, c, d, crossTolerance, coordinateTolerance));
    }

    [[nodiscard]] bool IsValidSimplePolygon(
        const std::pmr::vector<LDDrift::VecPos2D>& points) noexcept {
        const std::size_t count = points.size();
        if (count < 3)
            return false;

        double minimumX = std::numeric_limits<double>::max();
        double minimumY = std::numeric_limits<double>::max();
        double maximumX = std::numeric_limits<double>::lowest();
        double maximumY = std::numeric_limits<double>::lowest();
        double maximumMagnitude = 1.0;
        for (const LDDrift::VecPos2D& point : points) {
            if (!std::isfinite(point.X) || !std::isfinite(point.Y))
                return false;
            minimumX = std::min(minimumX, static_cast<double>(point.X));
            minimumY = std::min(minimumY, static_cast<double>(point.Y));
            maximumX = std::max(maximumX, static_cast<double>(point.X));
            maximumY = std::max(maximumY, static_cast<double>(point.Y));
            maximumMagnitude = std::max(maximumMagnitude,
                                        std::max(std::abs(static_cast<double>(point.X)),
                                                 std::abs(static_cast<double>(point.Y))));
        }

        const double extent = std::max({1.0e-6, maximumX - minimumX, maximumY - minimumY});
        const double coordinateTolerance = std::max(
            extent * 1.0e-6, maximumMagnitude * std::numeric_limits<float>::epsilon() * 2.0);
        const double crossTolerance = std::max(extent * extent * 1.0e-7,
                                               coordinateTolerance * extent * 2.0);
        const double duplicateDistanceSquared = coordinateTolerance * coordinateTolerance;
        double twiceSignedArea = 0.0;

        for (std::size_t index = 0; index < count; ++index) {
            const LDDrift::VecPos2D& current = points[index];
            const LDDrift::VecPos2D& next = points[(index + 1) % count];
            const double dx = static_cast<double>(next.X) - current.X;
            const double dy = static_cast<double>(next.Y) - current.Y;
            if (dx * dx + dy * dy <= duplicateDistanceSquared)
                return false;

            twiceSignedArea += static_cast<double>(current.X) * next.Y -
                static_cast<double>(next.X) * current.Y;

            const LDDrift::VecPos2D& previous = points[(index + count - 1) % count];
            if (std::abs(PolygonCross(previous, current, next)) <= crossTolerance)
                return false;

            for (std::size_t other = index + 1; other < count; ++other) {
                const double otherDx = static_cast<double>(points[other].X) - current.X;
                const double otherDy = static_cast<double>(points[other].Y) - current.Y;
                if (otherDx * otherDx + otherDy * otherDy <= duplicateDistanceSquared)
                    return false;
            }
        }

        if (std::abs(twiceSignedArea) <= crossTolerance)
            return false;

        for (std::size_t first = 0; first < count; ++first) {
            const std::size_t firstNext = (first + 1) % count;
            for (std::size_t second = first + 1; second < count; ++second) {
                const std::size_t secondNext = (second + 1) % count;
                const bool adjacent = first == second || firstNext == second || secondNext == first;
                if (adjacent)
                    continue;
                if (SegmentsIntersect(points[first], points[firstNext],
                                      points[second], points[secondNext],
                                      crossTolerance, coordinateTolerance))
                    return false;
            }
        }

        return true;
    }

    [[nodiscard]] LDDrift::JoinLineType JoinTypeFromIndex(const int index) {
        switch (index) {
        case 0: return LDDrift::JoinLineType::Miter;
        case 1: return LDDrift::JoinLineType::Round;
        case 2: return LDDrift::JoinLineType::Bevel;
        default: return LDDrift::JoinLineType::Miter;
        }
    }

    void TriangulateWithAlgorithm(std::pmr::vector<LDDrift::VecPos2D>& points, const float& thickness,
                                  const LDDrift::JoinLineType& jlt) {
        if (!points.empty()) {
            if (jlt == LDDrift::JoinLineType::Miter) {
                points = LDDrift::Triangulation_S::MiterTriangulation(points, thickness);
                return;
            }
            if (jlt == LDDrift::JoinLineType::Round) {
                points = LDDrift::Triangulation_S::RoundTriangulation(points, thickness);
                return;
            }
            if (jlt == LDDrift::JoinLineType::Bevel) {
                points = LDDrift::Triangulation_S::BevelTriangulation(points, thickness);
                return;
            }
        }
        points = LDDrift::Triangulation_S::TriangulateForConvexOrConcaveShapes(points);
    }

    [[nodiscard]] int JoinTypeToIndex(const LDDrift::JoinLineType joinType) {
        switch (joinType) {
        case LDDrift::JoinLineType::Miter: return 0;
        case LDDrift::JoinLineType::Round: return 1;
        case LDDrift::JoinLineType::Bevel: return 2;
        case LDDrift::JoinLineType::Null: return 0;
        }
        return 0;
    }

    ActorInValidStatus CheckValidActorStatus(const LDDrift::Scene::ActorInfo& actorInfo) {
        ActorInValidStatus status;
        // first condition
        if (actorInfo.geometryConfig.has_value() &&
            actorInfo.geometryConfig.value() != nullptr)
            status.hasGeometryComponent = true;
        // second condition
        if (actorInfo.colliderConfig.has_value() &&
            actorInfo.colliderConfig.value() != nullptr)
            status.hasColliderComponent = true;
        // thurid condition
        if (actorInfo.sRenderConfig.has_value() &&
            actorInfo.sRenderConfig.value() != nullptr)
            status.hasSRenderComponent = true;
        // fourth condition
        if (actorInfo.tRenderConfig.has_value() &&
            actorInfo.tRenderConfig.value() != nullptr)
            status.hasTRenderComponent = true;
        // fifth condition
        if (actorInfo.transformConfig.has_value() &&
            actorInfo.transformConfig.value() != nullptr)
            status.hasTransformComponent = true;
        // sixth condition
        if (actorInfo.textureConfig.has_value() &&
            actorInfo.textureConfig.value() != nullptr) {
            status.hasTextureComponent = true;
        }
        return status;
    }

    LDDrift::AutomaticUVTextureDetectionAlgorithm TransformToAutomaticUVTextureDetectionAlgorithm(
        const std::string& AlgorithmStringValue) {
        if (AlgorithmStringValue == BOUNDING_BOX_STRING) {
            return LDDrift::AutomaticUVTextureDetectionAlgorithm::BoundingBox;
        } else if (AlgorithmStringValue == RADIAL_STRING) {
            return LDDrift::AutomaticUVTextureDetectionAlgorithm::Radial;
        } else if (AlgorithmStringValue == CENTER_EPSILON_STRING) {
            return LDDrift::AutomaticUVTextureDetectionAlgorithm::CenterEpsilon;
        }
        return LDDrift::AutomaticUVTextureDetectionAlgorithm::Manual;
    }

    std::string TransformToString(const LDDrift::AutomaticUVTextureDetectionAlgorithm& algorithm) {
        if (algorithm == LDDrift::AutomaticUVTextureDetectionAlgorithm::BoundingBox) {
            return BOUNDING_BOX_STRING;
        } else if (algorithm == LDDrift::AutomaticUVTextureDetectionAlgorithm::Radial) {
            return RADIAL_STRING;
        } else if (algorithm == LDDrift::AutomaticUVTextureDetectionAlgorithm::CenterEpsilon) {
            return CENTER_EPSILON_STRING;
        }
        return MANUAL_STRING;
    }

    template <typename StateT>
    void RebuildEntity(StateT& state, LDDrift::Core& core, const std::string& entityName) {
        const auto scene = core.sceneManager.GetCurrentScene();
        const auto entityID = scene->FindActorID(entityName);
        if (!entityID.has_value()) return;

        const auto currentStatus = scene->GetActor(entityName);
        if (state.shapeRenderHasActivated) {
            const ActorInValidStatus ValidStatus = CheckValidActorStatus(currentStatus);
            if (ValidStatus.hasGeometryComponent) {
                core.textureRender.RemoveTexture(entityID.value());
                core.shape_render.RemoveActor(entityID.value());
                auto points = currentStatus.geometryConfig.value()->GetPoints();
                if (ValidStatus.hasTransformComponent) {
                    points = currentStatus.transformConfig.value()->Calculate(points);
                }
                if (ValidStatus.hasColliderComponent) {
                    currentStatus.colliderConfig.value()->Load(points);
                }
                TriangulateWithAlgorithm(points, currentStatus.geometryConfig.value()->GetThickness(),
                                         currentStatus.geometryConfig.value()->GetJoinLineAlgorithm());
                if (ValidStatus.hasSRenderComponent) {
                    currentStatus.sRenderConfig.value()->SetPoints(points);
                    currentStatus.sRenderConfig.value()->SetColors(currentStatus.geometryConfig.value()->GetColors());
                    if (currentStatus.sRenderConfig.value()->GetActive())
                        core.shape_render.AddActor(currentStatus.sRenderConfig.value());
                }
            }
        } else if (state.textureRenderHasActivated) {
            const ActorInValidStatus ValidStatus = CheckValidActorStatus(currentStatus);
            if (ValidStatus.hasTextureComponent) {
                core.textureRender.RemoveTexture(entityID.value());
                core.shape_render.RemoveActor(entityID.value());
                auto points = currentStatus.geometryConfig.value()->GetPoints();
                points = currentStatus.transformConfig.value()->Calculate(points);
                if (ValidStatus.hasColliderComponent)
                    currentStatus.colliderConfig.value()->Load(points);
                currentStatus.tRenderConfig.value()->SetMainData(points);
                currentStatus.tRenderConfig.value()->SetSubData(currentStatus.textureConfig.value()->GetImageWidth(),
                                                                currentStatus.textureConfig.value()->GetImageHeight(),
                                                                currentStatus.textureConfig.value()->GetImageChannels(),
                                                                currentStatus.textureConfig.value()->GetImagePixels());
                core.textureRender.AddTexture(currentStatus.tRenderConfig.value());
            }
        }
        UpdateSelectedShapeGUiData(state, core);
    }

    template <typename StateT>
    void RefreshEntityRender(StateT& state, LDDrift::Core& core, const std::string& entityName) {
        const auto scene = core.sceneManager.GetCurrentScene();
        const auto entityID = scene->FindActorID(entityName);
        if (!entityID.has_value())
            return;


        const auto currentStatus = scene->GetActor(entityName);
        if (state.shapeRenderHasActivated) {
            const ActorInValidStatus ValidStatus = CheckValidActorStatus(currentStatus);

            if (ValidStatus.hasGeometryComponent) {
                auto points = currentStatus.geometryConfig.value()->GetPoints();
                if (ValidStatus.hasTransformComponent) {
                    points = currentStatus.transformConfig.value()->Calculate(points);
                }
                if (ValidStatus.hasColliderComponent) {
                    currentStatus.colliderConfig.value()->Load(currentStatus.geometryConfig.value()->GetPoints());
                }
                // triangulation
                TriangulateWithAlgorithm(points, currentStatus.geometryConfig.value()->GetThickness(),
                                         currentStatus.geometryConfig.value()->GetJoinLineAlgorithm());
                if (ValidStatus.hasSRenderComponent) {
                    currentStatus.sRenderConfig.value()->SetPoints(points);
                    currentStatus.sRenderConfig.value()->SetColors(currentStatus.geometryConfig.value()->GetColors());
                    if (currentStatus.sRenderConfig.value()->GetActive())
                        core.shape_render.UpdateEntityDataInVRAM(entityID.value());
                }
            }
        } else if (state.textureRenderHasActivated) {
            const ActorInValidStatus ValidStatus = CheckValidActorStatus(currentStatus);
            if (ValidStatus.hasGeometryComponent) {
                auto points = currentStatus.geometryConfig.value()->GetPoints();
                points = currentStatus.transformConfig.value()->Calculate(points);
                currentStatus.tRenderConfig.value()->SetMainDataWithoutUVDetector(points);
                const LDDrift::ArrayTextureData SendTextureDataToTextureRenderSystem =
                    currentStatus.tRenderConfig.value()->GetRenderData().OpenGLRenderData_;
                core.textureRender.UploadNewTextureData(entityID.value(), SendTextureDataToTextureRenderSystem);
            }
        }
        core.collision_detection.UseUpdateCollisionData(true);
    }

    [[nodiscard]] bool IsFolder(const std::filesystem::path& FilePath) {
        return is_directory(FilePath);
    }

    void RemoveEntity(LDDrift::Core& core, LDDrift::Scene& scene, const std::string& entityName) {
        const auto entityID = scene.FindActorID(entityName);
        if (!entityID.has_value())
            return;
        core.shape_render.RemoveActor(entityID.value());
        core.textureRender.RemoveTexture(entityID.value());
        scene.RemoveActor(entityName);
    }

    [[nodiscard]] std::string GetFileContent(const std::filesystem::path& FilePath) {
        std::ifstream inputFile(FilePath, std::ios::binary);
        if (!inputFile.is_open()) {
            return NULL_STRING;
        }
        inputFile.seekg(0);
        std::string FileContent;
        FileContent.resize(file_size(FilePath));
        if (!inputFile.read(FileContent.data(), FileContent.size())) {
            return NULL_STRING;
        }
        return FileContent;
    }

    [[nodiscard]] bool IsPathWithinRootDirectory(const std::filesystem::path& TargetPath) {
        bool isWithinRootDirectory;
        const std::filesystem::path& MainProjectPath = LDDrift::CORE_PTR->projectWatchTower.GetProjectPath();
        if (TargetPath.string().find(MainProjectPath) != std::string::npos) {
            isWithinRootDirectory = true;
        } else {
            isWithinRootDirectory = false;
        }
        return isWithinRootDirectory;
    }

    template <typename StateT>
    void DrawFileExplorer(StateT& state, LDDrift::Core& core) {
        if (!state.showFileExplorer) return;
        using Path = std::filesystem::path;
        constexpr ImGuiWindowFlags FileExplorerWindowFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoDocking |
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize;
        if (ImGui::Begin("File Explorer Window## Project File Explorer", nullptr, FileExplorerWindowFlags)) {
            std::string CurrentPathString = FileExplorer.currentPath.string();
            ImGui::InputText("## Current Path", CurrentPathString.data(), 512, ImGuiInputTextFlags_ReadOnly);
            if (IsPathWithinRootDirectory(FileExplorer.currentPath.parent_path()) && (
                ImGui::IsKeyDown(ImGuiKey_LeftCtrl) && ImGui::IsKeyPressed(ImGuiKey_Z))) {
                FileExplorer.currentPath = FileExplorer.currentPath.parent_path();
            }

            std::filesystem::directory_iterator iterator(FileExplorer.currentPath);
            for (const std::filesystem::directory_entry& entry : iterator) {
                if (ImGui::Selectable(entry.path().filename().c_str())) {
                    FileExplorer.selected = true;
                    FileExplorer.selectedFilePath = entry.path();
                }
            }


            const float FooterHeight = ImGui::GetFrameHeightWithSpacing() + ImGui::GetStyle().ItemSpacing.y;
            // Main content
            if (ImGui::BeginChild("FileExplorerContent", ImVec2(0, -FooterHeight), ImGuiChildFlags_Borders)) {
                bool DisableButton = !FileExplorer.selected;
                const char* ButtonText = "Open";
                if (!IsFolder(FileExplorer.selectedFilePath)) {
                    if (!IsGLSLShaderSourceFile(FileExplorer.selectedFilePath)) {
                        DisableButton = true;
                        ButtonText = "Open";
                    } else {
                        ButtonText = "Add Shader Program File To Rendering Entity";
                    }
                }
                ImGui::BeginDisabled(DisableButton);
                if (ImGui::Button(ButtonText)) {
                    if (IsFolder(FileExplorer.selectedFilePath)) {
                        FileExplorer.selected = false;
                        FileExplorer.currentPath = FileExplorer.selectedFilePath;
                        FileExplorer.selectedFilePath.clear();
                    } else {
                        LDDrift::EntityShaderSource shaderSource;
                        shaderSource.ID = core.sceneManager.GetCurrentScene()->FindActorID(state.selectedEntityName).
                                               value();
                        if (IsGLSLShaderSourceFile(FileExplorer.selectedFilePath)) {
                            const Path Extension = FileExplorer.selectedFilePath.extension();
                            if (Extension.string() == ".frag") {
                                shaderSource.FragmentShaderSource = GetFileContent(FileExplorer.selectedFilePath);
                                shaderSource.FragmentShaderSourceLocation = FileExplorer.selectedFilePath;
                            } else if (Extension.string() == ".vert") {
                                shaderSource.VertexShaderSource = GetFileContent(FileExplorer.selectedFilePath);
                                shaderSource.VertexShaderSourceLocation = FileExplorer.selectedFilePath;
                            }
                        }
                        core.entityShaderSourceManager.AddShaderSource(shaderSource);
                        state.NotRefreshShaderSources = true;
                        state.showFileExplorer = false;
                    }
                }
                ImGui::EndDisabled();
                if (ImGui::Button("Close")) {
                    state.showFileExplorer = false;
                }
            }
            ImGui::EndChild();
            ImGui::End();
        }
    }

    template <typename StateT>
    void TryToCreateTextureAsset(StateT& state, LDDrift::Core& core, const std::string& entityName,
                                 const std::filesystem::path& TexturePath) {
        const auto scene = core.sceneManager.GetCurrentScene();
        const auto actor = scene->GetActor(entityName);
        actor.textureConfig.value()->Load(TexturePath);
        auto points = actor.geometryConfig.value()->GetPoints();
        points = actor.transformConfig.value()->Calculate(points);
        if (actor.colliderConfig.has_value() && actor.colliderConfig.value() != nullptr)
            actor.colliderConfig.value()->Load(points);
        actor.tRenderConfig.value()->SetMainData(points);
        actor.tRenderConfig.value()->SetSubData(actor.textureConfig.value()->GetImageWidth(),
                                                actor.textureConfig.value()->GetImageHeight(),
                                                actor.textureConfig.value()->GetImageChannels(),
                                                actor.textureConfig.value()->GetImagePixels());
        core.textureRender.AddTexture(actor.tRenderConfig.value());
        UpdateSelectedShapeGUiData(state, core);
    }

    template <typename StateT>
    void DrawInspectorPanel(StateT& state, LDDrift::GUI& gui, LDDrift::Core& core) {
        if (!state.showInspector)
            return;

        if (ImGui::Begin(InspectorWindowName.data(), &state.showInspector)) {
            LDDrift::Scene* const scene = core.sceneManager.GetCurrentScene();
            if (scene == nullptr || state.selectedEntityName.empty() ||
                !scene->FindActorID(state.selectedEntityName).has_value()) {
                ImGui::TextDisabled("No entity selected.");
                ImGui::TextWrapped("Select an entity in the Hierarchy panel to inspect its components.");
            } else {
                const std::string entityName = state.selectedEntityName;
                const std::uint64_t entityID = scene->FindActorID(entityName).value();
                auto [ID_, NAME_, transformConfig, geometryConfig,
                    colliderConfig, sRenderConfig,
                    tRndConfig, texConfig] = scene->GetActor(entityName);
                state.textureRenderHasActivated = texConfig.value()->isLoaded();
                state.shapeRenderHasActivated = !state.textureRenderHasActivated;
                ImGui::TextColored(ImVec4(0.37f, 0.73f, 0.79f, 1.0f), "%s", entityName.c_str());
                ImGui::SameLine();
                ImGui::TextDisabled("ENTITY");
                ImGui::Separator();

                const bool editingDisabled = gui.runGame || LDDrift::SceneManager::HasPlayingAnimation();
                if (editingDisabled)
                    ImGui::BeginDisabled();

                bool needToRebuildEntity = false;
                bool componentChanged = false;

                if (transformConfig.has_value() && transformConfig.value() != nullptr &&
                    ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
                    LDDrift::CMP_Transform* const transform = transformConfig.value();
                    float translation[2] = {
                        transform->GetTranslation().X,
                        transform->GetTranslation().Y
                    };
                    float rotation = transform->GetRotation().angle;
                    auto [x, y] = transform->GetScale();

                    ImGui::TextDisabled("Translation");
                    if (ImGui::DragFloat2("Position", translation, 1.0f, -100000.0f, 100000.0f, "%.2f")) {
                        transform->SetTranslation({translation[0], translation[1]});
                        componentChanged = true;
                    }

                    if (ImGui::DragFloat("Rotation", &rotation, 1.0f, -361.0f, 361.0f, "%.2f deg")) {
                        transform->SetRotation(LDDrift::Angle{rotation});
                        componentChanged = true;
                    }

                    float scaleValues[2] = {x, y};
                    if (ImGui::DragFloat2("Scale", scaleValues, 0.01f, 0.1f, 1000.0f, "%.3f")) {
                        transform->SetScale({.x = scaleValues[0], .y = scaleValues[1]});
                        componentChanged = true;
                    }
                }

                if (state.textureRenderHasActivated == false && geometryConfig.has_value() && geometryConfig.value() !=
                    nullptr &&
                    ImGui::CollapsingHeader("Geometry", ImGuiTreeNodeFlags_DefaultOpen)) {
                    LDDrift::CMP_Geometry* const geometry = geometryConfig.value();
                    const LDDrift::VecCol currentColor = geometry->GetColors();
                    float color[4] = {currentColor.R, currentColor.G, currentColor.B, currentColor.A};
                    if (ImGui::ColorEdit4("Fill color", color, ImGuiColorEditFlags_AlphaBar)) {
                        geometry->SetFillColor({color[0], color[1], color[2], color[3]});
                        componentChanged = true;
                    }

                    const std::pmr::vector<LDDrift::VecPos2D> points = geometry->GetPoints();
                    ImGui::TextDisabled("Vertices: %zu", points.size());
                    if (ImGui::TreeNode("Vertex positions")) {
                        for (std::size_t index = 0; index < points.size(); ++index) {
                            ImGui::PushID(static_cast<int>(index));
                            float position[2] = {points[index].X, points[index].Y};
                            if (ImGui::DragFloat2("Point", position, 0.25f, -100000.0f, 100000.0f, "%.2f")) {
                                std::pmr::vector<LDDrift::VecPos2D> candidatePoints = points;
                                candidatePoints[index] = {position[0], position[1]};
                                if (IsValidSimplePolygon(candidatePoints)) {
                                    geometry->SetPoint(static_cast<std::uint32_t>(index),
                                                       {position[0], position[1]});
                                    componentChanged = true;
                                } else {
                                    SetStatus(
                                        state,
                                        "The edit was rejected: the polygon must remain simple and non-degenerate.");
                                }
                            }
                            ImGui::PopID();
                        }
                        ImGui::TreePop();
                    }

                    bool strokeEnabled = geometry->IsEnableThickness() && geometry->IsEnableJoinLineAlgorithm();
                    float strokeThickness = geometry->IsEnableThickness() ? geometry->GetThickness() : 2.0f;
                    int joinType = geometry->IsEnableJoinLineAlgorithm()
                                       ? JoinTypeToIndex(geometry->GetJoinLineAlgorithm())
                                       : 0;

                    if (ImGui::Checkbox("Edge extrusion", &strokeEnabled)) {
                        if (strokeEnabled) {
                            geometry->EnableThickness(std::max(strokeThickness, 0.1f));
                            geometry->EnableJoinLineAlgorithm(JoinTypeFromIndex(joinType));
                        } else {
                            geometry->DisableThickness();
                            geometry->DisableJoinLineAlgorithm();
                        }
                        needToRebuildEntity = true;
                    }
                    if (strokeEnabled) {
                        if (ImGui::DragFloat("Thickness", &strokeThickness, 0.1f, 1.0f, 500.0f, "%.2f")) {
                            geometry->EnableThickness(std::max(strokeThickness, 1.0f));
                            componentChanged = true;
                        }
                        const char* joins[] = {"Miter", "Round", "Bevel"};
                        if (ImGui::Combo("Join algorithm", &joinType, joins, IM_COUNTOF(joins))) {
                            geometry->EnableJoinLineAlgorithm(JoinTypeFromIndex(joinType));
                            needToRebuildEntity = true;
                        }
                    }

                    ImGui::TextDisabled("Topology: %s",
                                        geometry->IsConvexGeometry()
                                            ? "Convex"
                                            : geometry->IsConcaveGeometry()
                                            ? "Concave"
                                            : "Degenerate / unknown");
                }

                if (colliderConfig.has_value() && colliderConfig.value() != nullptr &&
                    ImGui::CollapsingHeader("Collider")) {
                    const LDDrift::CMP_Collider* const collider = colliderConfig.value();
                    ImGui::Text("Bounding vertices: %zu", collider->GetBounds().size());
                    ImGui::Text("Normals: %zu", collider->GetNormals().size());
                    ImGui::TextDisabled("Collider editing is not exposed by the current component API.");
                }

                if (state.textureRenderHasActivated == false && sRenderConfig.has_value() && sRenderConfig.value() !=
                    nullptr &&
                    ImGui::CollapsingHeader("Shape Render", ImGuiTreeNodeFlags_DefaultOpen)) {
                    LDDrift::CMP_SRender* const render = sRenderConfig.value();
                    bool visible = render->GetActive();
                    if (ImGui::Checkbox("Visible", &visible)) {
                        if (entityID) {
                            if (visible) {
                                render->ActivateRender();
                                core.shape_render.AddActor(render);
                            } else {
                                core.shape_render.RemoveActor(entityID);
                                render->DeactivateRender();
                            }
                        }
                    }
                    constexpr const char* Options[] = {"Render On Display", "Render On World"};
                    int RenderOn = render->isViewProjectionActive() ? 1 : 0;
                    if (ImGui::Combo("Rendering", &RenderOn, Options, IM_COUNTOF(Options))) {
                        const auto EntityID = scene->FindActorID(entityName);
                        if (EntityID.has_value()) {
                            if (RenderOn == 0) {
                                render->DeactivateViewProjection();
                            } else if (RenderOn == 1) {
                                render->ActivateViewProjection();
                            }
                            core.shape_render.ValidateViewProjection(EntityID.value(),
                                                                     render->isViewProjectionActive());
                        }
                    }
                    ImGui::TextDisabled("Render data is generated from Geometry and Transform.");
                }

                if (state.textureRenderHasActivated && tRndConfig.has_value() && tRndConfig.value() != nullptr &&
                    ImGui::CollapsingHeader("Texture Render")) {
                    LDDrift::CMP_TRender* const render = tRndConfig.value();
                    bool visible = render->GetActivateRenderStatus();
                    if (ImGui::Checkbox("Visible", &visible)) {
                        if (visible) {
                            render->ActivateRender();
                            core.textureRender.AddTexture(render);
                        } else {
                            render->DeactivateRender();
                            core.textureRender.RemoveTexture(entityID);
                        }
                    }
                    constexpr const char* Options[] = {"Render On Display", "Render On World"};
                    int RenderOn = render->GetViewProjectionUsageStatus() ? 1 : 0;
                    if (ImGui::Combo("Rendering", &RenderOn, Options, IM_COUNTOF(Options))) {
                        const auto EntityID = scene->FindActorID(entityName);
                        if (EntityID.has_value()) {
                            if (RenderOn == 0) {
                                render->DeactivateViewProjection();
                            } else if (RenderOn == 1) {
                                render->ActivateViewProjection();
                            }
                            core.textureRender.ValidateViewProjection(EntityID.value(),
                                                                      render->GetViewProjectionUsageStatus());
                        }
                    }
                }

                if (ImGui::CollapsingHeader("Shaders")) {
                    constexpr float Rounding = 10.0f;
                    constexpr ImGuiChildFlags ChildFlags = ImGuiChildFlags_FrameStyle | ImGuiChildFlags_AutoResizeY;
                    // vertex shader section
                    if (state.NotRefreshShaderSources && ImGui::Button("Refresh", {
                                                                           ImGui::CalcTextSize("Refresh").x * 3, 0
                                                                       })) {
                        if (state.textureRenderHasActivated) {
                            core.textureRender.UpdateShaderSourceFromID(entityID);
                        } else if (state.shapeRenderHasActivated) {
                            core.shape_render.UpdateShaderSourceFromID(entityID);
                        }
                        state.NotRefreshShaderSources = false;
                    }
                    ImGui::BeginChild("vertex shader source management child window", {0, 0}, ChildFlags);
                    ImGui::Bullet();
                    ImGui::SameLine();
                    ImGui::Text(" Vertex Shader");
                    ImGui::SameLine();
                    const char* vertexShaderEntityStatus = "DEFAULT";
                    ImU32 Vertex_RectColor = IM_COL32(85, 95, 110, 255);
                    ImU32 Vertex_TextColor = IM_COL32(230, 230, 230, 255);
                    if (core.entityShaderSourceManager.IsUseVertexShader(entityID)) {
                        vertexShaderEntityStatus = "CUSTOM";
                        Vertex_RectColor = IM_COL32(45, 115, 170, 255);
                        Vertex_TextColor = IM_COL32(255, 255, 255, 255);
                    }
                    ImDrawList* drawList = ImGui::GetWindowDrawList();
                    const ImVec2 Vertex_TextSize = ImGui::CalcTextSize(vertexShaderEntityStatus);
                    const ImVec2 Vertex_Position = ImGui::GetCursorScreenPos();
                    drawList->AddRectFilled(
                        Vertex_Position,
                        ImVec2(Vertex_Position.x + Vertex_TextSize.x + 20,
                               Vertex_Position.y + Vertex_TextSize.y + 3),
                        Vertex_RectColor, Rounding);
                    ImVec2 Vertex_TextPos = {
                        static_cast<float>(Vertex_Position.x + 10), static_cast<float>(Vertex_Position.y + 1.25)
                    };
                    drawList->AddText(Vertex_TextPos, Vertex_TextColor, vertexShaderEntityStatus);
                    ImGui::NewLine();
                    if (vertexShaderEntityStatus == std::string("DEFAULT")) {
                        ImGui::TextDisabled("Engine Default Vertex Shader");
                        ImGui::SameLine();
                        constexpr const char* ButtonTextAlign = "+ Assign source";
                        const ImVec2 ButtonTextSize = ImGui::CalcTextSize(ButtonTextAlign);
                        const ImVec2 ChildWindowSize = ImGui::GetWindowSize();
                        const float buttonPositionX = ChildWindowSize.x - ButtonTextSize.x - 20;
                        ImGui::SetCursorPosX(buttonPositionX);
                        if (ImGui::Button(ButtonTextAlign)) {
                            state.showFileExplorer = true;
                        }
                    } else {
                        constexpr const char* ButtonTextRemove = "Remove";
                        const ImVec2 ButtonTextSize = ImGui::CalcTextSize(ButtonTextRemove);
                        const ImVec2 ChildWindowSize = ImGui::GetWindowSize();
                        const float buttonPositionX = ChildWindowSize.x - ButtonTextSize.x - 20;

                        const auto VertexShaderLocation =
                            core.entityShaderSourceManager.GetShaderSourceLocation(
                                entityID, LDDrift::ShaderSourceType::VertexShader);
                        if (VertexShaderLocation.has_value()) {
                            const std::string StringPath = VertexShaderLocation.value().string();
                            ImGui::TextDisabled("%s", StringPath.c_str());
                        } else {
                            ImGui::TextDisabled("not available file location");
                        }

                        ImGui::SameLine();

                        ImGui::SetCursorPosX(buttonPositionX);
                        if (ImGui::Button(ButtonTextRemove)) {
                            core.entityShaderSourceManager.RemoveShaderSource(
                                entityID, LDDrift::ShaderSourceType::VertexShader);
                            if (state.textureRenderHasActivated) {
                                core.textureRender.UpdateShaderSourceFromID(entityID);
                            } else if (state.shapeRenderHasActivated) {
                                core.shape_render.UpdateShaderSourceFromID(entityID);
                            }
                        }
                    }

                    ImGui::EndChild();
                    // fragment shader section
                    ImGui::BeginChild("Fragment shader source management child window", {0, 0}, ChildFlags);
                    ImGui::Bullet();
                    ImGui::SameLine();
                    ImGui::Text(" Fragment Shader");
                    ImGui::SameLine();
                    const char* fragmentShaderEntityStatus = "DEFAULT";
                    ImU32 Fragment_RectColor = IM_COL32(85, 95, 110, 255);
                    ImU32 Fragment_TextColor = IM_COL32(230, 230, 230, 255);
                    if (core.entityShaderSourceManager.IsUseFragmentShader(entityID)) {
                        fragmentShaderEntityStatus = "CUSTOM";
                        Fragment_RectColor = IM_COL32(45, 115, 170, 255);
                        Fragment_TextColor = IM_COL32(255, 255, 255, 255);
                    }
                    const ImVec2 Fragment_TextSize = ImGui::CalcTextSize(vertexShaderEntityStatus);
                    const ImVec2 Fragment_Position = ImGui::GetCursorScreenPos();
                    drawList->AddRectFilled(
                        Fragment_Position,
                        ImVec2(Fragment_Position.x + Fragment_TextSize.x + 20,
                               Fragment_Position.y + Fragment_TextSize.y + 3),
                        Fragment_RectColor, Rounding);
                    ImVec2 Fragment_TextPos = {
                        static_cast<float>(Fragment_Position.x + 10), static_cast<float>(Fragment_Position.y + 1.25)
                    };
                    drawList->AddText(Fragment_TextPos, Fragment_TextColor, fragmentShaderEntityStatus);
                    ImGui::NewLine();
                    if (fragmentShaderEntityStatus == std::string("DEFAULT")) {
                        constexpr const char* ButtonTextAssign = "+ Assign source";
                        ImGui::TextDisabled("Engine Default Fragment Shader");
                        ImGui::SameLine();
                        const ImVec2 ButtonTextSize = ImGui::CalcTextSize(ButtonTextAssign);
                        const ImVec2 ChildWindowSize = ImGui::GetWindowSize();
                        const float buttonPositionX = ChildWindowSize.x - ButtonTextSize.x - 20;
                        ImGui::SetCursorPosX(buttonPositionX);
                        if (ImGui::Button(ButtonTextAssign)) {
                            state.showFileExplorer = true;
                        }
                    } else {
                        constexpr const char* ButtonTextRemove = "Remove";
                        const ImVec2 ButtonTextSize = ImGui::CalcTextSize(ButtonTextRemove);
                        const ImVec2 ChildWindowSize = ImGui::GetWindowSize();
                        const float buttonPositionX = ChildWindowSize.x - ButtonTextSize.x - 20;

                        const auto FragmentShaderLocation =
                            core.entityShaderSourceManager.GetShaderSourceLocation(
                                entityID, LDDrift::ShaderSourceType::FragmentShader);
                        if (FragmentShaderLocation.has_value()) {
                            const std::string StringPath = FragmentShaderLocation.value().string();
                            ImGui::TextDisabled("%s", StringPath.c_str());
                        } else {
                            ImGui::TextDisabled("not available file location");
                        }
                        ImGui::SameLine();
                        ImGui::SetCursorPosX(buttonPositionX);
                        if (ImGui::Button(ButtonTextRemove)) {
                            core.entityShaderSourceManager.RemoveShaderSource(
                                entityID, LDDrift::ShaderSourceType::FragmentShader);
                            if (state.textureRenderHasActivated) {
                                core.textureRender.UpdateShaderSourceFromID(entityID);
                            } else if (state.shapeRenderHasActivated) {
                                core.shape_render.UpdateShaderSourceFromID(entityID);
                            }
                        }
                    }
                    ImGui::EndChild();
                }

                if (texConfig.has_value() && texConfig.value() != nullptr &&
                    ImGui::CollapsingHeader("Texture", ImGuiTreeNodeFlags_DefaultOpen)) {
                    if (state.textureRenderHasActivated) {
                        ImGui::TextDisabled("to unload texture");
                        ImGui::SameLine();

                        if (ImGui::Button("Click")) {
                            const std::string PopupName =
                                "Unload Texture##" + std::to_string(entityID);

                            ImGui::OpenPopup(PopupName.c_str());
                        }

                        const std::string PopupName =
                            "Unload Texture##" + std::to_string(entityID);

                        if (ImGui::BeginPopupModal(PopupName.c_str(), nullptr,
                                                   ImGuiWindowFlags_AlwaysAutoResize)) {
                            ImGui::TextDisabled(
                                "Are you sure you want to unload the texture from this entity?"
                            );

                            if (ImGui::Button("Unload", {300, 0})) {
                                core.textureRender.RemoveTexture(entityID);
                                needToRebuildEntity = true;
                                SetSelectedShapeGuiDataToHasShape(state);
                                texConfig.value()->Unload();
                                ImGui::CloseCurrentPopup();
                            }

                            ImGui::SameLine();

                            if (ImGui::Button("Cancel", {300, 0})) {
                                ImGui::CloseCurrentPopup();
                            }

                            ImGui::EndPopup();
                        }
                        ImGui::SameLine();
                        ImGui::TextDisabled("here");
                    }
                    const bool Drag = state.textureRenderHasActivated;
                    if (Drag) {
                        static int SelectedChoice = 0;
                        constexpr const char* TextureUvDetectionAlgorithms[] = {
                            "Bounding Box", "Center Epsilon", "Radial"
                        };
                        if (ImGui::Combo(
                            "UV-Detection Algorithm##Use Algorithm for detect uv position from Auto UV Detect sub system",
                            &SelectedChoice, TextureUvDetectionAlgorithms, IM_COUNTOF(TextureUvDetectionAlgorithms))) {
                            auto points = geometryConfig.value()->GetPoints();
                            tRndConfig.value()->SetMainData(points,
                                                            TransformToAutomaticUVTextureDetectionAlgorithm(
                                                                TextureUvDetectionAlgorithms[SelectedChoice]));
                            points = transformConfig.value()->Calculate(points);
                            if (colliderConfig.has_value()) {
                                colliderConfig.value()->Load(points);
                            }
                            tRndConfig.value()->SetMainDataWithoutUVDetector(points);
                            core.textureRender.UploadNewTextureData(
                                entityID, tRndConfig.value()->GetRenderData().OpenGLRenderData_);
                        }
                    }
                    ImDrawList* drawList = ImGui::GetWindowDrawList();
                    const ImVec2 rectMin = ImGui::GetCursorScreenPos();
                    const float window_x_sz = ImGui::GetContentRegionAvail().x;
                    const ImVec2 rectSize(window_x_sz, 160.0f);
                    const ImVec2 rectMax(rectMin.x + rectSize.x, rectMin.y + rectSize.y);
                    ImGui::GetWindowDrawList()->AddRectFilled(rectMin, rectMax,IM_COL32(40, 40, 40, 255));
                    ImGui::Dummy(rectSize);
                    const char* message = "Drop Texture";
                    const ImVec2 textSize = ImGui::CalcTextSize(message);
                    // Calculate center position
                    const ImVec2 textPos(
                        rectMin.x + (rectMax.x - rectMin.x - textSize.x) * 0.5f,
                        rectMin.y + (rectMax.y - rectMin.y - textSize.y) * 0.5f
                    );
                    // Draw text
                    drawList->AddText(textPos,IM_COL32(180, 180, 180, 255), message);

                    if (ImGui::BeginDragDropTarget()) {
                        if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("LUCID_DRIFT_TEXTURE_PATH")) {
                            const std::filesystem::path& TexturePath = static_cast<const char*>(payload->Data);
                            std::function<void()> workFunction = [
                                    transformConfig, geometryConfig, texConfig,
                                    colliderConfig, tRndConfig, TexturePath,
                                    entityName, &state]() -> void
                            {
                                state.dragedTextureAsset = true;
                                const auto TargetScene = LDDrift::CORE_PTR->sceneManager.GetCurrentScene();
                                LDDrift::CORE_PTR->shape_render.RemoveActor(TargetScene->FindActorID(entityName).value());
                                LDDrift::CORE_PTR->textureRender.RemoveTexture(TargetScene->FindActorID(entityName).value());
                                texConfig.value()->Load(TexturePath);
                                auto points = geometryConfig.value()->GetPoints();
                                points = transformConfig.value()->Calculate(points);
                                if (colliderConfig.has_value() && colliderConfig.value() != nullptr)
                                    colliderConfig.value()->Load(points);
                                tRndConfig.value()->SetMainData(points);
                                tRndConfig.value()->SetSubData(texConfig.value()->GetImageWidth(),
                                                               texConfig.value()->GetImageHeight(),
                                                               texConfig.value()->GetImageChannels(),
                                                               texConfig.value()->GetImagePixels());
                                LDDrift::CORE_PTR->textureRender.AddTexture(tRndConfig.value());
                                UpdateSelectedShapeGUiData(state, *LDDrift::CORE_PTR);
                            };
                            core.cpu_thread_manager.AddWork("Texture Load Asset Thread", workFunction, LDDrift::TaskPriority::Normal);
                        }
                        ImGui::EndDragDropTarget();
                    }
                }

                if (state.dragedTextureAsset && core.cpu_thread_manager.HasEndWork("Texture Load Asset Thread")) {
                    needToRebuildEntity = true;
                    state.textureRenderHasActivated = true;
                    state.shapeRenderHasActivated = false;
                    state.dragedTextureAsset = false;
                    core.cpu_thread_manager.PopID("Texture Load Asset Thread");
                }

                if (needToRebuildEntity)
                    RebuildEntity(state, core, entityName);

                if (componentChanged)
                    RefreshEntityRender(state, core, entityName);

                if (editingDisabled)
                    ImGui::EndDisabled();

                ImGui::Separator();
                ImGui::BeginDisabled(editingDisabled);
                if (ImGui::Button("Delete Entity", ImVec2(-1.0f, 0.0f)))
                    ImGui::OpenPopup("Confirm entity deletion");
                ImGui::EndDisabled();

                if (!editingDisabled && ImGui::BeginPopupModal("Confirm entity deletion", nullptr,
                                                               ImGuiWindowFlags_AlwaysAutoResize)) {
                    ImGui::TextWrapped("Remove '%s' and all of its components from the active scene?",
                                       entityName.c_str());
                    ImGui::Separator();
                    if (ImGui::Button("Delete", ImVec2(90.0f, 0.0f))) {
                        RemoveEntity(core, *scene, entityName);
                        state.selectedEntityName.clear();
                        SetStatus(state, "Entity removed from the active scene.");
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f)))
                        ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
            }
        }
        ImGui::End();
    }

    template <typename StateT>
    void ChangeActiveScene(StateT& state, LDDrift::Core& core, const std::string& sceneName) {
        if (core.gui.runGame || core.sceneManager.FindScene(sceneName) == false ||
            LDDrift::SceneManager::HasPlayingAnimation()) {
            SetStatus(state, "Scene switch is unavailable while a scene animation is playing.");
            return;
        }

        if (sceneName == core.sceneManager.GetCurrentSceneName())
            return;

        core.shape_render.DeleteBuffer();
        core.sceneManager.ChangeScene(sceneName);
        core.sceneManager.SendCurrentSceneDataToRendererSystem();
        state.selectedEntityName.clear();
        state.selectedSceneName = sceneName;
        SetStatus(state, "Active scene: " + sceneName);
    }

    template <typename StateT>
    void DrawSceneManagerPanel(StateT& state, LDDrift::GUI& gui, LDDrift::Core& core) {
        if (!state.showScenes)
            return;

        if (ImGui::Begin(SceneWindowName.data(), &state.showScenes)) {
            ImGui::TextDisabled("SCENE COLLECTION");
            ImGui::Separator();

            const std::pmr::vector<std::string> sceneNames = core.sceneManager.GetSceneNames();
            const std::string currentScene = core.sceneManager.GetCurrentSceneName();
            ImGui::BeginDisabled(gui.runGame || LDDrift::SceneManager::HasPlayingAnimation());
            for (const std::string& sceneName : sceneNames) {
                ImGui::PushID(sceneName.c_str());
                const bool active = sceneName == currentScene;
                if (active)
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.42f, 0.78f, 0.68f, 1.0f));
                if (ImGui::Selectable(sceneName.c_str(), active, ImGuiSelectableFlags_SpanAvailWidth))
                    ChangeActiveScene(state, core, sceneName);
                if (active)
                    ImGui::PopStyleColor();
                ImGui::PopID();
            }

            ImGui::Separator();
            ImGui::InputTextWithHint("##NewSceneName", "New scene name", state.newSceneName,
                                     sizeof(state.newSceneName));
            if (ImGui::Button("Create Scene", ImVec2(-1.0f, 0.0f))) {
                const std::string name = state.newSceneName;
                if (name.empty() || name == "default" || core.sceneManager.FindScene(name)) {
                    SetStatus(state, "Enter a new scene name. The name 'default' is reserved.");
                } else {
                    core.sceneManager.CreateNewScene(name);
                    state.newSceneName[0] = '\0';
                    ChangeActiveScene(state, core, name);
                }
            }
            ImGui::EndDisabled();

            ImGui::Separator();
            ImGui::TextDisabled("Active: %s", currentScene.c_str());
            if (currentScene != "default") {
                ImGui::BeginDisabled(gui.runGame || LDDrift::SceneManager::HasPlayingAnimation());
                if (ImGui::Button("Delete Active Scene", ImVec2(-1.0f, 0.0f)))
                    ImGui::OpenPopup("Delete active scene");

                if (ImGui::BeginPopupModal("Delete active scene", nullptr,
                                           ImGuiWindowFlags_AlwaysAutoResize)) {
                    ImGui::TextWrapped("Delete scene '%s'? The editor will return to the default scene.",
                                       currentScene.c_str());
                    ImGui::Separator();
                    if (ImGui::Button("Delete", ImVec2(90.0f, 0.0f))) {
                        core.shape_render.DeleteBuffer();
                        core.sceneManager.DeleteScene(currentScene);
                        core.sceneManager.SendCurrentSceneDataToRendererSystem();
                        state.selectedEntityName.clear();
                        state.selectedSceneName = "default";
                        SetStatus(state, "Scene deleted. Active scene is now default.");
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f)))
                        ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
                ImGui::EndDisabled();
            } else {
                ImGui::TextDisabled("The default scene cannot be deleted.");
            }
        }
        ImGui::End();
    }

    template <typename StateT>
    void AppendConsoleOutput(StateT& state, LDDrift::Core& core) {
        core.consoleBuffer.clear();
        const std::streampos writePosition = core.consoleBuffer.tellp();
        if (writePosition == std::streampos(-1))
            return;

        const std::streamoff endOffset = static_cast<std::streamoff>(writePosition);
        if (endOffset < state.consoleReadOffset) {
            state.consoleLines.clear();
            state.consolePendingLine.clear();
            state.consoleReadOffset = 0;
        }

        if (endOffset > state.consoleReadOffset) {
            const std::streamsize available = static_cast<std::streamsize>(endOffset - state.consoleReadOffset);
            std::string chunk(static_cast<std::size_t>(available), '\0');
            core.consoleBuffer.seekg(state.consoleReadOffset, std::ios::beg);
            core.consoleBuffer.read(chunk.data(), available);
            chunk.resize(static_cast<std::size_t>(core.consoleBuffer.gcount()));
            core.consoleBuffer.clear();
            state.consoleReadOffset = endOffset;

            std::size_t lineStart = 0;
            for (std::size_t index = 0; index < chunk.size(); ++index) {
                if (chunk[index] != '\n')
                    continue;
                state.consolePendingLine.append(chunk, lineStart, index - lineStart);
                state.consoleLines.push_back(std::move(state.consolePendingLine));
                state.consolePendingLine.clear();
                lineStart = index + 1;
            }
            state.consolePendingLine.append(chunk, lineStart, chunk.size() - lineStart);

            constexpr std::size_t MaximumConsoleLines = 10000;
            if (state.consoleLines.size() > MaximumConsoleLines) {
                const std::size_t excess = state.consoleLines.size() - MaximumConsoleLines;
                state.consoleLines.erase(state.consoleLines.begin(),
                                         state.consoleLines.begin() + static_cast<std::ptrdiff_t>(excess));
            }
        }
    }

    [[nodiscard]] ImVec4 ConsoleLineColor(const std::string& line) {
        if (line.find("ERROR") != std::string::npos)
            return {0.94f, 0.40f, 0.43f, 1.0f};
        if (line.find("WARNING") != std::string::npos)
            return {0.94f, 0.73f, 0.38f, 1.0f};
        if (line.find("DEBUG") != std::string::npos)
            return {0.48f, 0.78f, 0.60f, 1.0f};
        if (line.find("INFO") != std::string::npos)
            return {0.78f, 0.84f, 0.89f, 1.0f};
        return {0.70f, 0.75f, 0.81f, 1.0f};
    }

    template <typename StateT>
    void DrawConsolePanel(StateT& state, LDDrift::Core& core) {
        if (!state.showConsole)
            return;

        AppendConsoleOutput(state, core);
        if (ImGui::Begin(ConsoleWindowName.data(), &state.showConsole)) {
            static bool autoScroll = true;
            if (ImGui::Button("Clear")) {
                core.consoleBuffer.str(std::string{});
                core.consoleBuffer.clear();
                core.consoleBuffer.seekg(0, std::ios::beg);
                core.consoleBuffer.seekp(0, std::ios::beg);
                state.consoleLines.clear();
                state.consolePendingLine.clear();
                state.consoleReadOffset = 0;
            }
            ImGui::SameLine();
            ImGui::Checkbox("Auto-scroll", &autoScroll);
            ImGui::SameLine();
            ImGui::TextDisabled("%zu lines", state.consoleLines.size() +
                                (state.consolePendingLine.empty() ? 0u : 1u));
            ImGui::Separator();

            ImGui::BeginChild("##ConsoleOutput", ImVec2(0.0f, 0.0f), false,
                              ImGuiWindowFlags_HorizontalScrollbar);
            const bool wasAtBottom = ImGui::GetScrollY() >=
                ImGui::GetScrollMaxY() - ImGui::GetTextLineHeightWithSpacing();

            ImGuiListClipper clipper;
            const int lineCount = static_cast<int>(state.consoleLines.size() +
                (state.consolePendingLine.empty() ? 0u : 1u));
            clipper.Begin(lineCount);
            while (clipper.Step()) {
                for (int lineIndex = clipper.DisplayStart; lineIndex < clipper.DisplayEnd; ++lineIndex) {
                    const std::string& line = static_cast<std::size_t>(lineIndex) < state.consoleLines.size()
                                                  ? state.consoleLines[static_cast<std::size_t>(lineIndex)]
                                                  : state.consolePendingLine;
                    ImGui::PushStyleColor(ImGuiCol_Text, ConsoleLineColor(line));
                    ImGui::TextUnformatted(line.c_str());
                    ImGui::PopStyleColor();
                }
            }

            if (autoScroll && wasAtBottom)
                ImGui::SetScrollHereY(1.0f);
            ImGui::EndChild();
        }
        ImGui::End();
    }

    template <typename StateT>
    void OpenBuildDiagnostic(StateT& state, LDDrift::GUI& gui, const LDDrift::Compile::CompileError& error) {
        std::filesystem::path path(error.file);
        if (path.is_relative() && state.projectRoot.path.empty() == false)
            path = state.projectRoot.path / path;

        if (gui.OpenDocument(path)) {
            for (std::size_t index = 0; index < state.documents.size(); ++index) {
                std::error_code absoluteError;
                const std::filesystem::path absolutePath =
                    absolute(path, absoluteError).lexically_normal();
                if (!absoluteError && state.documents[index]->path == absolutePath) {
                    state.activeDocument = index;
                    state.showEditor = true;
                    const int maximumLine = std::max(state.documents[index]->editor->GetTotalLines() - 1, 0);
                    const int line = std::clamp(error.line - 1, 0, maximumLine);
                    const int column = std::max(error.column - 1, 0);
                    state.documents[index]->editor->SetCursorPosition({line, column});
                    break;
                }
            }
        }
    }

    template <typename StateT>
    void DrawBuildPanel(StateT& state, LDDrift::GUI& gui, LDDrift::Compile* compile) {
        if (!state.showBuild)
            return;

        if (ImGui::Begin(BuildWindowName.data(), &state.showBuild)) {
            if (compile == nullptr) {
                ImGui::TextDisabled("Build service is not connected.");
            } else {
                const LDDrift::CompileBuildStatus status = compile->GetStatus();
                const char* statusText = "Idle";
                ImVec4 statusColor(0.60f, 0.65f, 0.72f, 1.0f);
                switch (status) {
                case LDDrift::CompileBuildStatus::Building:
                    statusText = "Building";
                    statusColor = ImVec4(0.94f, 0.74f, 0.39f, 1.0f);
                    break;
                case LDDrift::CompileBuildStatus::Succeeded:
                    statusText = "Succeeded";
                    statusColor = ImVec4(0.43f, 0.80f, 0.62f, 1.0f);
                    break;
                case LDDrift::CompileBuildStatus::Failed:
                    statusText = "Failed";
                    statusColor = ImVec4(0.92f, 0.43f, 0.43f, 1.0f);
                    break;
                case LDDrift::CompileBuildStatus::Idle:
                    break;
                }
                ImGui::TextUnformatted("Latest build:");
                ImGui::SameLine();
                ImGui::TextColored(statusColor, "%s", statusText);
                ImGui::Separator();

                const std::pmr::vector<LDDrift::Compile::CompileError> errors = compile->GetErrorLog();
                if (errors.empty()) {
                    ImGui::TextDisabled(status == LDDrift::CompileBuildStatus::Succeeded
                                            ? "No compiler diagnostics."
                                            : "No diagnostics are available.");
                } else {
                    ImGui::Text("%zu diagnostics", errors.size());
                    ImGui::BeginChild("##BuildDiagnostics", ImVec2(0.0f, 0.0f), false,
                                      ImGuiWindowFlags_HorizontalScrollbar);
                    for (std::size_t index = 0; index < errors.size(); ++index) {
                        const auto& error = errors[index];
                        ImGui::PushID(static_cast<int>(index));
                        const bool isError = error.severity == "error";
                        const ImVec4 color = isError
                                                 ? ImVec4(0.93f, 0.43f, 0.43f, 1.0f)
                                                 : ImVec4(0.94f, 0.74f, 0.39f, 1.0f);
                        ImGui::TextColored(color, "%s", error.severity.c_str());
                        ImGui::SameLine();
                        ImGui::TextDisabled("%s:%d:%d", error.file.c_str(), error.line, error.column);
                        ImGui::TextWrapped("%s", error.message.c_str());
                        if (ImGui::SmallButton("Open source location"))
                            OpenBuildDiagnostic(state, gui, error);
                        ImGui::Separator();
                        ImGui::PopID();
                    }
                    ImGui::EndChild();
                }
            }
        }
        ImGui::End();
    }

    template <typename StateT>
    [[nodiscard]] bool HasUnsavedDocuments(const StateT& state) {
        return std::ranges::any_of(state.documents, [](const auto& document)
        {
            return document->editor->GetText() != document->savedText;
        });
    }

    template <typename StateT>
    void SaveDocument(StateT& state, EditorDocument& document) {
        const std::string content = document.editor->GetText();
        const bool contentChanged = content != document.savedText;
        std::ofstream output(document.path, std::ios::binary | std::ios::trunc);
        if (!output) {
            SetStatus(state, "Could not write " + document.path.filename().string());
            return;
        }

        output.write(content.data(), static_cast<std::streamsize>(content.size()));
        output.flush();
        if (!output) {
            SetStatus(state, "Write failed for " + document.path.filename().string());
            return;
        }

        document.savedText = content;
        document.dirty = false;
        if (contentChanged) {
            if (state.buildInProgress)
                state.sourceChangedDuringBuild = true;
            else
                state.sourceChangedSinceBuild = true;
        }
        SetStatus(state, "Saved " + document.path.filename().string());
    }

    template <typename StateT>
    void SaveActiveDocument(StateT& state) {
        if (state.activeDocument >= state.documents.size()) {
            SetStatus(state, "No source document is open.");
            return;
        }
        SaveDocument(state, *state.documents[state.activeDocument]);
    }

    template <typename StateT>
    void SaveAllDocuments(StateT& state) {
        bool allSaved = true;
        for (const auto& document : state.documents) {
            document->dirty = document->editor->GetText() != document->savedText;
            if (!document->dirty)
                continue;
            SaveDocument(state, *document);
            allSaved = allSaved && document->editor->GetText() == document->savedText;
        }
        SetStatus(state, allSaved ? "All open documents were saved." : "One or more documents could not be saved.");
    }

    template <typename StateT>
    void DrawCodeEditor(StateT& state) {
        if (!state.showEditor)
            return;

        if (state.centralDockNode != 0)
            ImGui::SetNextWindowDockID(state.centralDockNode, ImGuiCond_FirstUseEver);

        if (ImGui::Begin(CodeEditorWindowName.data(), &state.showEditor)) {
            if (state.documents.empty()) {
                ImGui::TextDisabled("No source file is open.");
                ImGui::TextWrapped("Open a source file from the Project panel. The editor supports multiple tabs.");
            } else {
                if (ImGui::Button("Save"))
                    SaveActiveDocument(state);
                ImGui::SameLine();
                if (ImGui::Button("Save All"))
                    SaveAllDocuments(state);
                ImGui::SameLine();
                if (ImGui::Button("Close Tab")) {
                    if (state.activeDocument < state.documents.size()) {
                        EditorDocument& document = *state.documents[state.activeDocument];
                        document.dirty = document.editor->GetText() != document.savedText;
                        if (document.dirty) {
                            state.pendingCloseDocument = state.activeDocument;
                            ImGui::OpenPopup("Unsaved document");
                        } else {
                            state.documents.erase(state.documents.begin() +
                                static_cast<std::ptrdiff_t>(state.activeDocument));
                            state.activeDocument = state.documents.empty()
                                                       ? NoDocument
                                                       : std::min(state.activeDocument, state.documents.size() - 1);
                        }
                    }
                }

                ImGui::Separator();
                if (ImGui::BeginTabBar("##OpenDocuments",
                                       ImGuiTabBarFlags_Reorderable |
                                       ImGuiTabBarFlags_FittingPolicyScroll)) {
                    for (std::size_t index = 0; index < state.documents.size(); ++index) {
                        EditorDocument& document = *state.documents[index];

                        document.dirty = document.editor->GetText() != document.savedText;

                        std::string label = document.path.filename().string();

                        if (document.dirty)
                            label += " *";

                        label += "###" + document.path.generic_string();

                        if (ImGui::BeginTabItem(label.c_str())) {
                            state.activeDocument = index;

                            ImGui::TextDisabled("%s", document.path.string().c_str());
                            ImGui::Separator();

                            document.editor->Render(
                                "##SourceEditor",
                                ImVec2(0.0f, 0.0f),
                                false
                            );

                            ImGui::EndTabItem();
                        }
                    }

                    ImGui::EndTabBar();
                }

                if (state.pendingCloseDocument < state.documents.size()) {
                    ImGui::OpenPopup("Unsaved document");
                    if (ImGui::BeginPopupModal("Unsaved document", nullptr,
                                               ImGuiWindowFlags_AlwaysAutoResize)) {
                        const EditorDocument& document = *state.documents[state.pendingCloseDocument];
                        ImGui::TextWrapped("'%s' has unsaved changes. Discard them and close the tab?",
                                           document.path.filename().string().c_str());
                        ImGui::Separator();
                        if (ImGui::Button("Discard", ImVec2(90.0f, 0.0f))) {
                            state.documents.erase(state.documents.begin() +
                                static_cast<std::ptrdiff_t>(state.pendingCloseDocument));
                            state.activeDocument = state.documents.empty()
                                                       ? NoDocument
                                                       : std::min(state.pendingCloseDocument,
                                                                  state.documents.size() - 1);
                            state.pendingCloseDocument = NoDocument;
                            ImGui::CloseCurrentPopup();
                        }
                        ImGui::SameLine();
                        if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f))) {
                            state.pendingCloseDocument = NoDocument;
                            ImGui::CloseCurrentPopup();
                        }
                        ImGui::EndPopup();
                    }
                }
            }
        }
        ImGui::End();
    }

    template <typename StateT>
    void DrawToolbar(StateT& state, LDDrift::GUI& gui, LDDrift::Core& core,
                     LDDrift::Compile* compile, LDDrift::ProjectWatchTower* project) {
        ImGui::BeginChild("##EditorToolbar", ImVec2(0.0f, 43.0f), false,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 6.0f);
        ImGui::TextColored(ImVec4(0.37f, 0.73f, 0.79f, 1.0f), "LUCID DRIFT");
        ImGui::SameLine();
        ImGui::TextDisabled("ENGINE EDITOR");
        ImGui::SameLine(0.0f, 18.0f);

        const LDDrift::CompileBuildStatus buildStatus = compile != nullptr
                                                            ? compile->GetStatus()
                                                            : LDDrift::CompileBuildStatus::Idle;
        const bool building = buildStatus == LDDrift::CompileBuildStatus::Building;
        if (state.refreshProjectAfterBuild && !building) {
            if (project != nullptr) {
                project->SetPaths();
                RefreshProjectTree(state, project);
            }
            state.buildInProgress = false;
            state.sourceChangedSinceBuild =
                buildStatus != LDDrift::CompileBuildStatus::Succeeded || state.sourceChangedDuringBuild;
            state.sourceChangedDuringBuild = false;
            state.refreshProjectAfterBuild = false;
        }
        if (building || gui.runGame)
            ImGui::BeginDisabled();

        if (ImGui::Button("Build", ImVec2(72.0f, 28.0f))) {
            if (project != nullptr && compile != nullptr) {
                SaveAllDocuments(state);
                if (HasUnsavedDocuments(state)) {
                    SetStatus(state, "Build cancelled: save every modified source file successfully first.");
                } else {
                    project->RemoveBuildFile();
                    if (compile->BuildProject()) {
                        state.refreshProjectAfterBuild = true;
                        state.buildInProgress = true;
                        state.sourceChangedDuringBuild = false;
                        state.sourceChangedSinceBuild = true;
                        SetStatus(state, "Build started.");
                    }
                }
            }
        }
        if (building || gui.runGame)
            ImGui::EndDisabled();

        ImGui::SameLine(0.0f, 6.0f);
        const bool canRun = buildStatus == LDDrift::CompileBuildStatus::Succeeded &&
            !state.sourceChangedSinceBuild && !HasUnsavedDocuments(state);
        if (!gui.runGame && !canRun)
            ImGui::BeginDisabled();
        if (ImGui::Button(gui.runGame ? "Stop" : "Play", ImVec2(72.0f, 28.0f))) {
            if (gui.runGame) {
                gui.runGame = false;
                SetStatus(state, "Play mode stopped.");
            } else if (canRun) {
                LDDrift::EngineAPI::AfterCompileProject();
                gui.runGame = true;
                SetStatus(state, "Play mode started.");
            }
        }
        if (!gui.runGame && !canRun)
            ImGui::EndDisabled();

        ImGui::SameLine(0.0f, 6.0f);
        if (ImGui::Button("Save", ImVec2(68.0f, 28.0f)))
            SaveActiveDocument(state);

        ImGui::SameLine(0.0f, 14.0f);
        ImGui::TextDisabled("|");
        ImGui::SameLine(0.0f, 14.0f);
        ImGui::TextDisabled("Scene: %s", core.sceneManager.GetCurrentSceneName().c_str());

        ImGui::SameLine(0.0f, 18.0f);
        ImVec4 statusColor(0.58f, 0.63f, 0.70f, 1.0f);
        const char* statusText = "Idle";
        switch (buildStatus) {
        case LDDrift::CompileBuildStatus::Building:
            statusColor = ImVec4(0.94f, 0.74f, 0.39f, 1.0f);
            statusText = "Building";
            break;
        case LDDrift::CompileBuildStatus::Succeeded:
            statusColor = ImVec4(0.43f, 0.80f, 0.62f, 1.0f);
            statusText = "Build succeeded";
            break;
        case LDDrift::CompileBuildStatus::Failed:
            statusColor = ImVec4(0.92f, 0.43f, 0.43f, 1.0f);
            statusText = "Build failed";
            break;
        case LDDrift::CompileBuildStatus::Idle:
            break;
        }
        ImGui::TextColored(statusColor, "%s", statusText);
        ImGui::EndChild();
    }

    template <typename StateT>
    void DrawMenuBar(StateT& state, LDDrift::GUI& gui, LDDrift::Core& core) {
        if (!ImGui::BeginMenuBar())
            return;

        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Save", "Ctrl+S", false, state.activeDocument < state.documents.size()))
                SaveActiveDocument(state);
            if (ImGui::MenuItem("Save All", "Ctrl+Shift+S", false, !state.documents.empty()))
                SaveAllDocuments(state);
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) {
                const bool hasUnsavedDocuments = HasUnsavedDocuments(state);
                if (gui.runGame || hasUnsavedDocuments)
                    state.showExitPopup = true;
                else
                    core.engineRun = false;
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Edit")) {
            ImGui::BeginDisabled(gui.runGame || LDDrift::SceneManager::HasPlayingAnimation());
            if (ImGui::MenuItem("Create Entity"))
                state.showCreateEntityPopup = true;
            ImGui::EndDisabled();
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Viewport", nullptr, &state.showViewport);
            ImGui::MenuItem("Project", nullptr, &state.showProject);
            ImGui::MenuItem("Hierarchy", nullptr, &state.showHierarchy);
            ImGui::MenuItem("Inspector", nullptr, &state.showInspector);
            ImGui::MenuItem("Console", nullptr, &state.showConsole);
            ImGui::MenuItem("Build", nullptr, &state.showBuild);
            ImGui::MenuItem("Scenes", nullptr, &state.showScenes);
            ImGui::MenuItem("Code Editor", nullptr, &state.showEditor);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Scene")) {
            if (ImGui::MenuItem("Scene Manager"))
                state.showScenes = true;
            ImGui::BeginDisabled(gui.runGame || LDDrift::SceneManager::HasPlayingAnimation());
            if (ImGui::MenuItem("Create Entity"))
                state.showCreateEntityPopup = true;
            ImGui::EndDisabled();
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Window")) {
            if (ImGui::MenuItem("Reset Workspace Layout"))
                state.resetLayout = true;
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Help")) {
            ImGui::TextDisabled("Lucid Drift Editor");
            ImGui::Text("C++ / OpenGL / Dear ImGui");
            ImGui::EndMenu();
        }

        ImGui::EndMenuBar();
    }

    template <typename StateT>
    void DrawStatusBar(StateT& state, LDDrift::GUI& gui, LDDrift::Core& core) {
        ImGui::BeginChild("##EditorStatusBar", ImVec2(0.0f, 23.0f), false,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        const ImVec4 modeColor = gui.runGame
                                     ? ImVec4(0.43f, 0.80f, 0.62f, 1.0f)
                                     : ImVec4(0.37f, 0.73f, 0.79f, 1.0f);
        ImGui::TextColored(modeColor, "%s", gui.runGame ? "PLAY MODE" : "EDIT MODE");

        const std::string projectName = core.projectWatchTower.GetProjectName();
        if (!projectName.empty()) {
            ImGui::SameLine(0.0f, 15.0f);
            ImGui::TextDisabled("Project: %s", projectName.c_str());
        }

        if (!state.statusMessage.empty() &&
            std::chrono::steady_clock::now() - state.statusTimestamp < std::chrono::seconds(7)) {
            ImGui::SameLine(0.0f, 15.0f);
            ImGui::TextDisabled("%s", state.statusMessage.c_str());
        }

        const ImGuiIO& io = ImGui::GetIO();
        ImGui::SameLine();
        ImGui::SetCursorPosX(std::max(0.0f, ImGui::GetWindowWidth() - 145.0f));
        ImGui::TextDisabled("%.0f FPS  |  %.2f ms", io.Framerate,
                            io.Framerate > 0.0f ? 1000.0f / io.Framerate : 0.0f);
        ImGui::EndChild();
    }

    template <typename StateT>
    void BuildDefaultLayout(StateT& state, const ImGuiID dockSpaceID, const ImVec2& size) {
        ImGui::DockBuilderRemoveNode(dockSpaceID);
        ImGui::DockBuilderAddNode(dockSpaceID, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(dockSpaceID, size);

        ImGuiID left = 0;
        ImGuiID remaining = 0;
        ImGui::DockBuilderSplitNode(dockSpaceID, ImGuiDir_Left, 0.22f, &left, &remaining);

        ImGuiID right = 0;
        ImGuiID centerAndBottom = 0;
        ImGui::DockBuilderSplitNode(remaining, ImGuiDir_Right, 0.25f, &right, &centerAndBottom);

        ImGuiID bottom = 0;
        ImGuiID center = 0;
        ImGui::DockBuilderSplitNode(centerAndBottom, ImGuiDir_Down, 0.27f, &bottom, &center);

        ImGuiID hierarchy = 0;
        ImGuiID project = 0;
        ImGui::DockBuilderSplitNode(left, ImGuiDir_Down, 0.48f, &hierarchy, &project);

        ImGui::DockBuilderDockWindow(ProjectWindowName.data(), project);
        ImGui::DockBuilderDockWindow(HierarchyWindowName.data(), hierarchy);
        ImGui::DockBuilderDockWindow(InspectorWindowName.data(), right);
        ImGui::DockBuilderDockWindow(ConsoleWindowName.data(), bottom);
        ImGui::DockBuilderDockWindow(BuildWindowName.data(), bottom);
        ImGui::DockBuilderDockWindow(SceneWindowName.data(), right);
        ImGui::DockBuilderDockWindow(CodeEditorWindowName.data(), center);

        state.centralDockNode = center;
        ImGui::DockBuilderFinish(dockSpaceID);
    }

    template <typename StateT>
    void DrawExitPopup(StateT& state, LDDrift::GUI& gui, LDDrift::Core& core) {
        if (state.showExitPopup)
            ImGui::OpenPopup("Exit Lucid Drift");

        if (ImGui::BeginPopupModal("Exit Lucid Drift", &state.showExitPopup,
                                   ImGuiWindowFlags_AlwaysAutoResize)) {
            const bool hasUnsavedDocuments = HasUnsavedDocuments(state);

            if (gui.runGame)
                ImGui::TextUnformatted("Play mode is active.");
            if (hasUnsavedDocuments)
                ImGui::TextUnformatted("There are source documents with unsaved changes.");
            ImGui::TextUnformatted("Save your work before closing the editor?");
            ImGui::Separator();

            if (ImGui::Button("Save & Exit", ImVec2(110.0f, 0.0f))) {
                SaveAllDocuments(state);
                const bool saveFailed = HasUnsavedDocuments(state);
                if (!saveFailed) {
                    gui.runGame = false;
                    core.engineRun = false;
                    state.showExitPopup = false;
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Discard & Exit", ImVec2(120.0f, 0.0f))) {
                gui.runGame = false;
                core.engineRun = false;
                state.showExitPopup = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f))) {
                state.showExitPopup = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }

    bool IsValidWindowSize(float Size[2]) {
        return Size[0] != 0.0f && Size[1] != 0.0f;
    }

    template <typename StateT>
    void DrawViewport(StateT& state, LDDrift::Core& core) {
        if (!state.showViewport) return;
        ImGui::SetNextWindowDockID(state.centralDockNode, ImGuiCond_FirstUseEver);
        if (!ImGui::Begin(ViewportWindowName.data())) {
            ImGui::End();
            return;
        }
        const auto viewportSize = ImGui::GetContentRegionAvail();
        core.window.SetViewportSize(static_cast<int>(viewportSize.x), static_cast<int>(viewportSize.y));
        if (viewportSize.x <= 0.0f || viewportSize.y <= 0.0f) {
            ImGui::End();
            return;
        }
        GLint previousDrawFramebuffer = 0;
        GLint previousReadFramebuffer = 0;
        GLint previousTexture = 0;
        GLint previousViewport[4] = {};

        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousDrawFramebuffer);
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousReadFramebuffer);
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);
        glGetIntegerv(GL_VIEWPORT, previousViewport);

        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previousDrawFramebuffer);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, previousReadFramebuffer);

        if (!state.FrameBufferObjectInitialized) {
            state.FrameBufferObjectInitialized =
                core.FBO_system.Initialize(
                    static_cast<GLsizei>(viewportSize.x),
                    static_cast<GLsizei>(viewportSize.y)
                );
        }

        if (state.FrameBufferObjectInitialized == false) {
            glBindTexture(GL_TEXTURE_2D, previousTexture);

            ImGui::TextDisabled("Could not initialize the viewport. Check the engine log for details.");
            ImGui::End();
            return;
        }

        core.FBO_system.Resize(static_cast<int>(viewportSize.x), static_cast<int>(viewportSize.y));
        core.FBO_system.BindFrameBuffer();
        glViewport(0, 0, static_cast<GLsizei>(viewportSize.x),
                   static_cast<GLsizei>(viewportSize.y));
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        const glm::mat4 ViewMatrix = core.mainRenderer.UpdateViewMatrix();
        core.shape_render.SetViewMatrix(ViewMatrix);
        core.textureRender.SetViewMatrix(ViewMatrix);
        core.textureRender.Render();
        core.shape_render.render();
        core.FBO_system.Resolve();
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previousDrawFramebuffer);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, previousReadFramebuffer);

        glBindTexture(GL_TEXTURE_2D, previousTexture);

        glViewport(
            previousViewport[0],
            previousViewport[1],
            previousViewport[2],
            previousViewport[3]
        );
        ImGui::Image(core.FBO_system.GetFinalTexture(), viewportSize,
                     ImVec2(0.0f, 1.0f), ImVec2(1.0f, 0.0f));
        ImGui::End();
    }
}

struct LDDrift::GUI::State
{
    bool FrameBufferObjectInitialized = false;
    bool showViewport = true;
    bool showProject = true;
    bool showHierarchy = true;
    bool showInspector = true;
    bool showFileExplorer = false;
    bool showConsole = true;
    bool showBuild = true;
    bool showScenes = false;
    bool showEditor = false;
    bool resetLayout = false;
    bool showCreateEntityPopup = false;
    bool showExitPopup = false;
    bool projectTreeReady = false;
    bool refreshProjectAfterBuild = false;
    bool buildInProgress = false;
    bool sourceChangedDuringBuild = false;
    bool sourceChangedSinceBuild = true;
    bool textureRenderHasActivated = false;
    bool shapeRenderHasActivated = false;
    bool dragedTextureAsset = false;

    ImGuiID centralDockNode = 0;
    ProjectNode projectRoot;
    std::filesystem::path selectedProjectFile;
    std::string selectedEntityName;
    std::string selectedSceneName = "default";
    std::string UV_DetectorAlgorithm = BOUNDING_BOX_STRING;
    std::vector<std::unique_ptr<EditorDocument>> documents;
    std::vector<std::string> consoleLines;
    std::string consolePendingLine;
    std::streamoff consoleReadOffset = 0;
    std::size_t activeDocument = NoDocument;
    std::size_t pendingCloseDocument = NoDocument;

    char projectSearch[160]{};
    char newFileName[256]{};
    char hierarchySearch[128]{};
    char newSceneName[128]{};
    char createEntityName[128]{};
    int createPrimitive = 0;
    int polygonSides = 5;
    bool createCollider = false;
    bool NotRefreshShaderSources = false;
    bool createTexture = false;
    float rectangleWidth = 120.0f;
    float rectangleHeight = 80.0f;
    float primitiveRadius = 60.0f;
    float centerCirclePosition[3] = {0.0f, 0.0f, 0.0f};
    float lineLength = 150.0f;
    float lineWidth = 8.0f;
    float createColor[4] = {0.25f, 0.65f, 0.80f, 1.0f};
    float rectangleLeftUpPoint[3]{0.0f, 0.0f, 0.0f};

    std::string statusMessage;
    std::chrono::steady_clock::time_point statusTimestamp{};
};

LDDrift::GUI::GUI() : state(std::make_unique<State>()) {}

void LDDrift::GUI::SetCorePTR(Core* corePTR) noexcept {
    core = corePTR;
}

void LDDrift::GUI::SetCompilePTR(Compile* compilePTR) noexcept {
    compile = compilePTR;
}

void LDDrift::GUI::SetProjectWatchTower_PTR(ProjectWatchTower* projectWatchTowerPTR) noexcept {
    projectWatchTower = projectWatchTowerPTR;
    if (state)
        state->projectTreeReady = false;
}


void LDDrift::GUI::Initialize(GLFWwindow* glfwWindow) {
    if (initialized)
        return;
    if (glfwWindow == nullptr)
        throw std::invalid_argument("GUI::Initialize received a null GLFW window.");

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.IniFilename = "/home/Development/CLionProjects/Lucid_Drift/imgui.ini";
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    ImFontConfig config;
    config.OversampleH = 3;
    config.OversampleV = 2;
    config.PixelSnapH = false;

    const ImFont* DefaultFont = io.Fonts->AddFontFromFileTTF(
        "/usr/share/fonts/inter/Inter.ttc",
        17.0f,
        &config
    );

    if (DefaultFont == nullptr) {
        throw std::runtime_error("Failed to load Inter font");
    }

    if (!ImGui_ImplGlfw_InitForOpenGL(glfwWindow, true)) {
        ImGui::DestroyContext();
        throw std::runtime_error("Failed to initialize the GLFW ImGui backend.");
    }
    if (!ImGui_ImplOpenGL3_Init("#version 460 core")) {
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        throw std::runtime_error("Failed to initialize the OpenGL ImGui backend.");
    }

    ApplyEditorTheme();
    initialized = true;
    FileExplorer.currentPath = core->projectWatchTower.GetProjectPath();
}

void LDDrift::GUI::BeginRenderGUI() {
    if (ImGui::GetCurrentContext() == nullptr)
        return;

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

bool LDDrift::GUI::OpenDocument(const std::filesystem::path& requestedPath) const {
    if (!state || requestedPath.empty())
        return false;

    std::error_code pathError;
    const std::filesystem::path path = absolute(requestedPath, pathError).lexically_normal();
    if (pathError || !is_regular_file(path, pathError) || pathError) {
        SetStatus(*state, "Unable to open the selected file.");
        return false;
    }

    for (std::size_t index = 0; index < state->documents.size(); ++index) {
        if (state->documents[index]->path == path) {
            state->activeDocument = index;
            state->showEditor = true;
            return true;
        }
    }

    constexpr std::uintmax_t MaximumEditableFileSize = 16u * 1024u * 1024u;
    pathError.clear();
    const std::uintmax_t fileSize = file_size(path, pathError);
    if (pathError || fileSize > MaximumEditableFileSize) {
        SetStatus(*state, "The selected file is too large or its size could not be determined.");
        return false;
    }

    std::ifstream input(path, std::ios::binary);
    if (!input) {
        SetStatus(*state, "Unable to read " + path.filename().string());
        return false;
    }

    const std::string source(
        std::istreambuf_iterator<char>{input},
        std::istreambuf_iterator<char>{}
    );

    if (source.find('\0') != std::string::npos) {
        SetStatus(*state, "The selected file appears to be binary and cannot be opened as source text.");
        return false;
    }

    auto document = std::make_unique<EditorDocument>();
    document->path = path;
    document->editor = std::make_unique<TextEditor>();
    SetEditorLanguage(*document->editor, path);
    document->editor->SetText(source);
    document->savedText = source;
    state->documents.push_back(std::move(document));
    state->activeDocument = state->documents.size() - 1;
    state->showEditor = true;
    SetStatus(*state, "Opened " + path.filename().string());
    return true;
}

void LDDrift::GUI::DrawEditor() {
    if (!initialized || core == nullptr || !state)
        return;

    State& editorState = *state;
    const ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && io.KeyShift && ImGui::IsKeyPressed(ImGuiKey_Enter))
        SaveAllDocuments(editorState);
    else if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Enter))
        SaveActiveDocument(editorState);

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize({viewport->Size.x, viewport->Size.y});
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
        ImGuiWindowFlags_MenuBar |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_AlwaysAutoResize;

    ImGui::Begin(RootWindowName.data(), nullptr, rootFlags);
    ImGui::PopStyleVar(3);

    DrawMenuBar(editorState, *this, *core);
    DrawToolbar(editorState, *this, *core, compile, projectWatchTower);
    if (!runGame && !LDDrift::SceneManager::HasPlayingAnimation()) {
        DrawCreateEntityPopup(editorState, *core);
    } else {
        editorState.showCreateEntityPopup = false;
    }

    ImGui::BeginChild("##EditorDockingRegion", ImVec2(0.0f, -25.0f), false,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    const ImGuiID dockSpaceID = ImGui::GetID("LucidDrift_Workspace");
    const ImVec2 dockSpaceSize = ImGui::GetContentRegionAvail();
    if (editorState.resetLayout || ImGui::DockBuilderGetNode(dockSpaceID) == nullptr) {
        BuildDefaultLayout(editorState, dockSpaceID, dockSpaceSize);
        editorState.resetLayout = false;
    }

    // The central node is deliberately left empty. The engine's viewport remains
    // owned by the renderer/window layer and may be integrated there independently.
    ImGui::DockSpace(dockSpaceID, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);
    if (const ImGuiDockNode* const centralNode = ImGui::DockBuilderGetCentralNode(dockSpaceID))
        editorState.centralDockNode = centralNode->ID;
    ImGui::EndChild();
    DrawStatusBar(editorState, *this, *core);
    DrawExitPopup(editorState, *this, *core);
    ImGui::End();

    DrawFileExplorer(editorState, *core);
    DrawViewport(editorState, *core);
    DrawProjectPanel(editorState, *this, projectWatchTower);
    DrawHierarchyPanel(editorState, *core);
    DrawInspectorPanel(editorState, *this, *core);
    DrawConsolePanel(editorState, *core);
    DrawBuildPanel(editorState, *this, compile);
    DrawSceneManagerPanel(editorState, *this, *core);
    DrawCodeEditor(editorState);
}

void LDDrift::GUI::EndRenderGUI() {
    if (!initialized)
        return;

    DrawEditor();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void LDDrift::GUI::Shutdown() noexcept {
    if (!initialized)
        return;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    initialized = false;
}

LDDrift::GUI::~GUI() {
    const ImGuiIO& io = ImGui::GetIO();
    ImGui::SaveIniSettingsToDisk(io.IniFilename);
    Shutdown();
}
