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

#include "Window.h"
#include <Renderer/ShapeRender/ShapeRender.h>
#include <System/Core/Core.h>
#include "System/Input/input.h"
#include "SubSystems/Transformer/Transformer.h"

const char* LDDrift::Window::SystemName = "Window System";

LDDrift::Window::Window() : s_renderer(nullptr) {
    glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_FALSE);
    glfwWindowHintString(GLFW_WAYLAND_APP_ID, "lucid-drift");
    glfwWindowHint(GLFW_STENCIL_BITS, 8);

    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    GLB_assert(glfwInit())

    settings.title = "NONE";
    settings.width = 500;
    settings.height = 500;
    settings.CanResize = true;
    settings.FillColorScreen = {0.0f, 0.0f, 0.0f, 1.0f};
    this->monitor = glfwGetPrimaryMonitor();
    mode = glfwGetVideoMode(monitor);
    settings.WindowResolution = LDDrift::VecPos2D{
        static_cast<std::float32_t>(mode->width), static_cast<std::float32_t>(mode->height)
    };

    HandCursor = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
    VRESIZECursor = glfwCreateStandardCursor(GLFW_VRESIZE_CURSOR);
    HRESIZECursor = glfwCreateStandardCursor(GLFW_HRESIZE_CURSOR);
    NWSEResizeCursor = glfwCreateStandardCursor(GLFW_RESIZE_NWSE_CURSOR);
    NESWResizeCursor = glfwCreateStandardCursor(GLFW_RESIZE_NESW_CURSOR);
    ArrowCursor = glfwCreateStandardCursor(GLFW_ARROW_CURSOR);
}

void LDDrift::Window::SetCorePTR(LDDrift::Core* core_ptr) {
    core = core_ptr;
}

void LDDrift::Window::CreateWindow() {
    screen = glfwCreateWindow(settings.width, settings.height, settings.title.c_str(), nullptr, nullptr);
    if (screen == nullptr) {
        const char* description = nullptr;
        const int code = glfwGetError(&description);

        LDDrift::Logger::ErrorLog("Engine", "Window",
                                  Log(std::string("GLFW window creation failed! Error code: ") + std::to_string(code) +
                                      " Description: " + std::string(description),
                                      LogType::CreateWindowFromGLFWFailed));
        return;
    }
    settings.IsOpen = true;
    glfwMakeContextCurrent(screen);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GLB_assert(gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    glfwSetWindowUserPointer(screen, this);
}

LDDrift::VecPos2D LDDrift::Window::GetViewportSize() const {
    return {static_cast<std::float32_t>(settings.viewPortWidth), static_cast<std::float32_t>(settings.viewPortHeight)};
}

void LDDrift::Window::CreateFullscreenWindow() {
    glfwWindowHintString(
        GLFW_WAYLAND_APP_ID,
        "lucid-drift"
    );
    settings.FPS = 1000 / mode->refreshRate;
    screen = glfwCreateWindow(mode->width - 300, mode->height - 300, settings.title.c_str(), nullptr, nullptr);
    if (screen == nullptr) {
        const char* description = nullptr;
        const int code = glfwGetError(&description);

        LDDrift::Logger::ErrorLog("Engine", "Window",
                                  Log(std::string("GLFW window creation failed! Error code: ") + std::to_string(code) +
                                      " Description: " + std::string(description),
                                      LogType::CreateWindowFromGLFWFailed));

        return;
    }
    glfwSetWindowAttrib(screen, GLFW_DECORATED, GLFW_FALSE);
    settings.IsOpen = true;
    glfwMakeContextCurrent(screen);
    GLB_assert(gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    glfwSetWindowUserPointer(screen, this);
    glViewport(350, 180, mode->width - 350 - 300, mode->height - 180 - 300);
    settings.width = mode->width - 300;
    settings.height = mode->height - 300;
    settings.viewPortWidth = mode->width - 350 - 300;
    settings.viewPortHeight = mode->height - 180 - 300;
    glfwSetFramebufferSizeCallback(screen, LDDrift::Window::FrameBufferSizeCallback);
    LDDrift::Transformer::widthScreen = settings.viewPortWidth;
    LDDrift::Transformer::heightScreen = settings.viewPortHeight;
    LDDrift::Transformer::halfWidthScreen = settings.viewPortWidth / 2;
    LDDrift::Transformer::halfHeightScreen = settings.viewPortHeight / 2;

    int width = 0;
    int height = 0;
    int channels = 0;

    unsigned char* pixels = stbi_load(
        "docs/images/LucidDrift_Blue_Water_Emblem.png",
        &width,
        &height,
        &channels,
        4
    );

    if (pixels == nullptr) {
        LDDrift::Logger::ErrorLog("Engine", "Window", Log("can not load engine icon", LogType::LoadImageFailed));
    } else {
        GLFWimage icon;
        icon.width = width;
        icon.height = height;
        icon.pixels = pixels;

        if (glfwGetPlatform() != GLFW_PLATFORM_WAYLAND) {
            glfwSetWindowIcon(screen, 1, &icon);
        }

        stbi_image_free(pixels);
    }

    glfwSetWindowSizeLimits(screen, 800, 600, GLFW_DONT_CARE, GLFW_DONT_CARE);

    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLint stencilBits = 0;
    glGetIntegerv(GL_STENCIL_BITS, &stencilBits);
    if (stencilBits < 8) {
        std::cerr << "stencil bits must be at least 8" << std::endl;
    }

#ifdef __WIN32
    glfwSetScrollCallback(screen, LDDrift::input::Mouse::ScrollCallback);
#endif

    glfwGetWindowPos(screen, &settings.pos_x, &settings.pos_y);
    glfwGetWindowSize(screen, &settings.width, &settings.height);
    glfwSetCursor(screen, ArrowCursor);
}

void LDDrift::Window::SetTitle(const char* title) {
    std::string FinalTitle = title;
    FinalTitle += " ( Lucid-Drift ) ";
    glfwSetWindowTitle(screen, FinalTitle.c_str());
    settings.title = title;
}

void LDDrift::Window::SetSize(const int width, const int height) {
    glfwSetWindowSize(screen, width, height);
    settings.width = width;
    settings.height = height;
    settings.viewPortWidth = width - 350;
    settings.viewPortHeight = height - 180;
    glViewport(350, 180, settings.viewPortWidth, settings.viewPortHeight);
    LDDrift::Transformer::widthScreen = settings.viewPortWidth;
    LDDrift::Transformer::heightScreen = settings.viewPortHeight;
    LDDrift::Transformer::halfWidthScreen = settings.viewPortWidth / 2;
    LDDrift::Transformer::halfHeightScreen = settings.viewPortHeight / 2;
}

void LDDrift::Window::SetFillScreenColor(const LDDrift::VecCol& color) {
    settings.FillColorScreen = color;
}

void LDDrift::Window::SetRendererPTR(LDDrift::ShapeRender* rendererPTR) {
    s_renderer = rendererPTR;
}

void LDDrift::Window::ClearBuffer() const {
    glfwMakeContextCurrent(screen);
    glClearColor(settings.FillColorScreen.R, settings.FillColorScreen.G, settings.FillColorScreen.B,
                 settings.FillColorScreen.A);
    glClear(GL_COLOR_BUFFER_BIT);
    glViewport(350, 180, settings.viewPortWidth, settings.viewPortHeight);
}

void LDDrift::Window::SetPosition(const int x, const int y) {
    glfwSetWindowPos(screen, x, y);
    settings.pos_x = x;
    settings.pos_y = y;
}

void LDDrift::Window::DestroyWindow() const {
    glfwDestroyWindow(screen);
    glfwTerminate();
}

bool LDDrift::Window::ScreenIsOpen() const {
    return settings.IsOpen;
}

void LDDrift::Window::Update() {
    glfwMakeContextCurrent(screen);
    glfwSwapBuffers(screen);
    glfwPollEvents();
    if (glfwWindowShouldClose(screen)) {
        settings.IsOpen = false;
    }
    WindowMovement();
}

void LDDrift::Window::FrameBufferSizeCallback(GLFWwindow* window, const int width, const int height) {
    LDDrift::Window* currentWindow = static_cast<LDDrift::Window*>(glfwGetWindowUserPointer(window));
    currentWindow->settings.width = width;
    currentWindow->settings.height = height;
    currentWindow->settings.viewPortWidth = (width - 350);
    currentWindow->settings.viewPortHeight = (height - 180);
    LDDrift::Transformer::widthScreen = currentWindow->settings.viewPortWidth;
    LDDrift::Transformer::heightScreen = currentWindow->settings.viewPortHeight;
    LDDrift::Transformer::halfWidthScreen = (currentWindow->settings.viewPortWidth / 2);
    LDDrift::Transformer::halfHeightScreen = (currentWindow->settings.viewPortHeight / 2);
    glViewport(350, 180, width - 350, height - 180);
    const auto viewProjection = currentWindow->core->mainRenderer.UpdateViewMatrix();
    currentWindow->s_renderer->SetViewMatrix(viewProjection);
    currentWindow->core->textureRender.SetViewMatrix(viewProjection);
}

LDDrift::VecCol LDDrift::Window::GetFillScreenColor() const {
    return settings.FillColorScreen;
}

LDDrift::VecPos2D LDDrift::Window::GetWindowSize() const {
    return LDDrift::VecPos2D{static_cast<std::float32_t>(settings.width), static_cast<std::float32_t>(settings.height)};
}

LDDrift::VecPos2D LDDrift::Window::GetPosition() const {
    return LDDrift::VecPos2D{static_cast<std::float32_t>(settings.pos_x), static_cast<std::float32_t>(settings.pos_y)};
}

const char* LDDrift::Window::GetTitle() const {
    return settings.title.c_str();
}

LDDrift::VecPos2D LDDrift::Window::GetCenterPosition() const {
    return LDDrift::VecPos2D{
        static_cast<std::float32_t>(settings.width) / 2, static_cast<std::float32_t>(settings.height) / 2
    };
}

int LDDrift::Window::GetWidth() const {
    return settings.width;
}

int LDDrift::Window::GetHeight() const {
    return settings.height;
}

GLFWwindow* LDDrift::Window::GetWindow() const {
    return screen;
}

LDDrift::Window::~Window() {
    this->DestroyWindow();
}

void LDDrift::Window::SetViewportSize(const LDDrift::VecPos2D& size) {
    settings.viewPortWidth = static_cast<int>(size.X);
    settings.viewPortHeight = static_cast<int>(size.Y);
}

void LDDrift::Window::SetViewportSize(const int width, const int height) {
    settings.viewPortWidth = width;
    settings.viewPortHeight = height;
}

const LDDrift::VecPos2D& LDDrift::Window::GetWindowResolution() const {
    return settings.WindowResolution;
}

int LDDrift::Window::GetRefreshRate() const {
    return mode->refreshRate;
}

int LDDrift::Window::GetFPS() const {
    return settings.FPS;
}

std::string LDDrift::Window::GetSystemName() {
    return SystemName;
}

bool LDDrift::Window::PointPositionInTitleBarSection(const LDDrift::VecPos2D& point) const {
    bool InSection = false;
    if (point.X >= settings.pos_x + 313 && point.X <= settings.pos_x + settings.width &&
        point.Y >= settings.pos_y && point.Y <= settings.pos_y + 30) {
        InSection = true;
    }
    return InSection;
}

bool LDDrift::Window::HasAvailableMouseMovement(const LDDrift::VecPos2D& MouseMovement) {
    return MouseMovement.X != 0 && MouseMovement.Y != 0;
}

void LDDrift::Window::WindowMovement() {
    const LDDrift::VecPos2D GlobalMousePosition = LDDrift::input::Mouse::GetCursorGlobalPos(screen);
    bool HasPressedLeftMouseButton = false;
    if (input::Mouse::IsLeftMouseButtonPressed()) {
        HasPressedLeftMouseButton = PointPositionInTitleBarSection(GlobalMousePosition);
    }
    if ((settings.InMoveWindowState) || (HasPressedLeftMouseButton)) {
        if (!settings.InMoveWindowState) {
            settings.ClickedTitleBarPosition = LDDrift::input::Mouse::GetCursorLocalPos(screen);
        }

        settings.InMoveWindowState = true;
        const LDDrift::VecPos2D TargetPosition = LDDrift::VecPos2D{
            GlobalMousePosition.X - settings.ClickedTitleBarPosition.X,
            GlobalMousePosition.Y
        };
        SetPosition(TargetPosition.X, TargetPosition.Y);
    }
    if (input::Mouse::IsLeftMouseButtonReleased()) {
        settings.InMoveWindowState = false;
    }
}

bool LDDrift::Window::HasAvailableMouseLocalPosition(const LDDrift::VecPos2D& LocalPos) const {
    return LocalPos.X >= 0 && LocalPos.Y >= 0 &&
        LocalPos.X <= settings.width && LocalPos.Y <= settings.height;
}

void LDDrift::Window::ReloadSystem() {
    glfwGetWindowPos(screen, &settings.pos_x, &settings.pos_y);
    glfwGetWindowSize(screen, &settings.width, &settings.height);
    glfwSetCursor(screen, ArrowCursor);
}
