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

#ifndef LUCID_DRIFT_WINDOW_SYSTEM_H
#define LUCID_DRIFT_WINDOW_SYSTEM_H
#include <Assertions.h>
#include <stb_image.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <VecCol.h>
#include <VecPos2D.h>
#include <GUI.h>
#include <string>
#include <format>
#include <string_view>

namespace LDDrift
{
    class Transformer;
    class Core;
    /**
     * Window class represents a graphical window in the application.
     *
     * @class Window
     *
     * @class LDDrift::Window
     * @brief Represents a graphical window.
     *
     * The Window class provides a high-level interface for creating and managing
     * a graphical window. It encapsulates various properties such as position,
     * size, title, and color, as well as methods for window management and rendering.
     *
     * @note The class uses GLFW and GLAD for window and OpenGL context management.
     * Ensure that these libraries are properly linked and initialized before using
     * this class.
     *
     * @see LDDrift::VecCol
     */
    class ShapeRender;

    class Window
    {
    private:
        struct Settings
        {
            LDDrift::VecPos2D ClickedTitleBarPosition;
            bool InMoveWindowState = false;
            LDDrift::VecPos2D WindowResolution;
            int viewPortWidth, viewPortHeight;
            int pos_x, pos_y;
            int width, height;
            bool CanResize;
            std::string title;
            int FPS;
            LDDrift::VecCol FillColorScreen;
            std::float32_t moveBackground; // move
            int direction; // 0 = left | 1 = right | 10 = up | 11 = down
            bool IsOpen;
        };

    private:
        static const char* SystemName;
        LDDrift::Core* core = nullptr;
        LDDrift::ShapeRender* s_renderer;
        GLFWwindow* screen{nullptr};
        GLFWmonitor* monitor{nullptr};
        GLFWcursor* ArrowCursor{nullptr};
        GLFWcursor* HandCursor{nullptr};
        GLFWcursor* VRESIZECursor{nullptr};
        GLFWcursor* HRESIZECursor{nullptr};
        GLFWcursor* NWSEResizeCursor{nullptr};
        GLFWcursor* NESWResizeCursor{nullptr};
        const GLFWvidmode* mode{nullptr};
        Settings settings;

    private:
        [[nodiscard]] bool PointPositionInTitleBarSection(const LDDrift::VecPos2D& point) const;
        [[nodiscard]] static bool HasAvailableMouseMovement(const LDDrift::VecPos2D& MouseMovement);
        [[nodiscard]] bool HasAvailableMouseLocalPosition(const LDDrift::VecPos2D& LocalPos) const;
        void WindowMovement();

    public:
        Window();
        [[nodiscard]] int GetRefreshRate() const;
        void SetViewportSize(const LDDrift::VecPos2D& size);
        void SetViewportSize(int width, int height);
        void SetCorePTR(LDDrift::Core* core_ptr);
        void SetRendererPTR(LDDrift::ShapeRender*);
        void CreateWindow();
        void CreateFullscreenWindow();
        void DestroyWindow() const;
        void SetFillScreenColor(const LDDrift::VecCol& color);
        [[nodiscard]] LDDrift::VecCol GetFillScreenColor() const;
        void LockWindow(); // freeze
        void ClearBuffer() const;
        void SetTitle(const char* title);
        [[nodiscard]] const char* GetTitle() const;
        void SetSize(int width, int height);
        [[nodiscard]] LDDrift::VecPos2D GetWindowSize() const;
        [[nodiscard]] LDDrift::VecPos2D GetViewportSize() const;
        void SetPosition(int x, int y);
        [[nodiscard]] VecPos2D GetPosition() const;
        [[nodiscard]] LDDrift::VecPos2D GetCenterPosition() const;
        [[nodiscard]] int GetWidth() const;
        [[nodiscard]] int GetHeight() const;
        [[nodiscard]] GLFWwindow* GetWindow() const;
        static void FrameBufferSizeCallback(GLFWwindow* window, int width, int height);
        [[nodiscard]] int GetFPS() const;
        [[nodiscard]] const LDDrift::VecPos2D& GetWindowResolution() const;
        void Update();
        [[nodiscard]] bool ScreenIsOpen() const;
        static std::string GetSystemName();
        void ReloadSystem();
        ~Window();
    };
}

#endif
