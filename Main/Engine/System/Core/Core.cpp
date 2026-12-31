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

#include "Core.h"
#define LUCID_DRIFT_ENGINE_FPS_LIMIT 14

const char* LDDrift::Core::SystemName = "Core System";

LDDrift::Core::Core() = default;

void LDDrift::Core::InitCore() {
    // save core object address in memory
    CORE_PTR = this;
    // save default C_OUT buffer
    oldC_outBuf = std::cout.rdbuf(consoleBuffer.rdbuf());
    // create default project
    projectWatchTower.CreateNewProject("TestProject");
    // window initialization
    window.SetCorePTR(this);
    window.CreateFullscreenWindow();
    window.SetTitle("TEST");
    window.SetFillScreenColor({0, 0, 0, 1});
    camera.InitializeCameraSystem(this);
    // shape render system initialization
    shape_render.Initialize();
    window.SetRendererPTR(&shape_render);
    // gui system initialization
    gui.SetCorePTR(this);
    gui.SetProjectWatchTower_PTR(&projectWatchTower);
    gui.Initialize(window.GetWindow());
    LDDrift::input::Keyboard::Init();
    LDDrift::input::Mouse::Init();
    LDDrift::input::Keyboard::SetKeyTarget({
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_ESC,
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LSHIFT,
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL,
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_T,
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_A,
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_D,
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_W,
        LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_S
    });
    LDDrift::func::InitDeltaTime();
    gui.SetCompilePTR(&compile);
    compile.init(&projectWatchTower);
    // scene manager system initialization
    sceneManager.Initialize();
    codePathfinder.initializeCodePathfinder();
    textureRender.SetCorePTR(this);
    textureRender.Initialize();
    // api initialization
    LDDrift::EngineAPI::SetProjectWatchTowerPTR(&projectWatchTower);
    cpu_thread_manager.PowerOnSystem();
}

void LDDrift::Core::Begin() {
    this->InitCore();
}

void LDDrift::Core::CameraController() {
    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_A)) {
        camera.MoveLeft();
    }
    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_D)) {
        camera.MoveRight();
    }
    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_W)) {
        camera.MoveUp();
    }
    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_S)) {
        camera.MoveDown();
    }

    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Mouse::IsRightMouseButtonHeld() == false &&
        LDDrift::input::Mouse::ScrollUp()) {
        camera.AddSpeedCamera(5.0f);
        const auto viewProjection = mainRenderer.UpdateViewMatrix();
        shape_render.SetViewMatrix(viewProjection);
        textureRender.SetViewMatrix(viewProjection);
    }
    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Mouse::IsRightMouseButtonHeld() == false &&
        LDDrift::input::Mouse::ScrollDown()) {
        camera.SubSpeedCamera(5.0f);
        const auto viewProjection = mainRenderer.UpdateViewMatrix();
        shape_render.SetViewMatrix(viewProjection);
        textureRender.SetViewMatrix(viewProjection);
    }

    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Mouse::IsRightMouseButtonHeld() &&
        LDDrift::input::Mouse::ScrollDown()) {
        camera.SubZoomCamera(0.1f);
        const auto viewProjection = mainRenderer.UpdateViewMatrix();
        shape_render.SetViewMatrix(viewProjection);
        textureRender.SetViewMatrix(viewProjection);
    }
    if (LDDrift::input::Keyboard::IsKeyHeld(LDDrift::Event::Keyboard::LinuxKeyboardKeyCode::Key_LCONTROL) &&
        LDDrift::input::Mouse::IsRightMouseButtonHeld() &&
        LDDrift::input::Mouse::ScrollUp()) {
        camera.AddZoomCamera(0.1f);
        const auto viewProjection = mainRenderer.UpdateViewMatrix();
        shape_render.SetViewMatrix(viewProjection);
        textureRender.SetViewMatrix(viewProjection);
    }
}

void LDDrift::Core::RunEngineFrame() {
    LDDrift::func::TickDeltaTime();
    LDDrift::input::Keyboard::GetKeyInputEvent();
    LDDrift::input::Mouse::GetMouseInputEvent();
    LDDrift::GUI::BeginRenderGUI();
    LDDrift::Core::CameraController();
    cpu_thread_manager.UpdateSystem();
    shape_render.render();
    textureRender.Render();
    gui.EndRenderGUI();
    window.Update();
    LDDrift::input::Keyboard::Update();
    LDDrift::input::Mouse::Update();
    std::this_thread::sleep_for(std::chrono::milliseconds(LUCID_DRIFT_ENGINE_FPS_LIMIT));
}

void LDDrift::Core::RunGameFrame() {
    if (gui.runGame == false) {
        return;
    }
    EngineAPI::beginPlay();
    while (gui.runGame) {
        LDDrift::func::TickDeltaTime();
        input::Keyboard::GetKeyInputEvent();
        input::Mouse::GetMouseInputEvent();
        GUI::BeginRenderGUI();
        EngineAPI::tick(LDDrift::func::GetDeltaTime());
        cpu_thread_manager.UpdateSystem();
        gui.EndRenderGUI();
        window.Update();
        input::Keyboard::Update();
        input::Mouse::Update();
        std::this_thread::sleep_for(std::chrono::milliseconds(LUCID_DRIFT_ENGINE_FPS_LIMIT));
    }
    EngineAPI::endPlay();
}

void LDDrift::Core::EngineHandler() {
    projectWatchTower.SetPaths();
    while (window.ScreenIsOpen() && engineRun) {
        collision_detection.UpdateCollisionStatus();
        RunEngineFrame();
        RunGameFrame();
    }
}

void LDDrift::Core::End() {
    std::cout.rdbuf(oldC_outBuf);
    LDDrift::input::Keyboard::Destroy();
    LDDrift::input::Mouse::Destroy();
    cpu_thread_manager.PowerOffSystem();
    LDDrift::EngineAPI::DestroyEngineAPI();
    FBO_system.Free();
    window.DestroyWindow();
}

const char* LDDrift::Core::GetSystemName() {
    return SystemName;
}

LDDrift::Core::~Core() = default;
