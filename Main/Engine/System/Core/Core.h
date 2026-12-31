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

#ifndef LUCID_DRIFT_CORE_H
#define LUCID_DRIFT_CORE_H

// standard C++ library include
#include <chrono>
#include <string>
#include <thread>
#include <vector>

// engine files include
#include "API/EngineAPI.h"
#include <CodePathfinder.h>
#include <GUI.h>
#include <Renderer/ShapeRender/ShapeRender.h>
#include <SubSystems/PointHitTesting/PointHitTesting.h>
#include <SubSystems/ProjectExplorer/ProjectWatchTower.h>
#include <System/Camera/Camera.h>
#include <Renderer/Communicator/MainRenderer.h>
#include <System/Input/input.h>
#include <System/Scene/Scene.h>
#include <System/Triangulation/Triangulation.h>
#include <System/Window/Window.h>
#include <sstream>
#include <Renderer/TextureRender/TextureRender.h>
#include <streambuf>
#include <System/SceneManager/MainSceneManager/SceneManager.h>
#include <System/SceneManager/SceneChangeAnimation/SceneAnimation.h>
#include <System/EntityShaderSourceManager/EntityShaderSourceManager.h>

#include "Compile.h"
#include "Renderer/FrameBufferObject/FrameBufferObject.h"
#include "SubSystems/ID_Generator/IDGenerator.h"
#include "System/CollisionDetection/CollisionDetection.h"
#include "System/CpuThreadManager/CpuThreadManager.h"

namespace LDDrift
{
    class Core final
    {
    private:
        void InitCore();
        void RunEngineFrame();
        void RunGameFrame();

        void CameraController();

    public:
        static const char* SystemName;
        std::stringstream consoleBuffer;
        std::streambuf* oldC_outBuf = nullptr;
        bool engineRun = true;

    public:
        // data
        LDDrift::Camera camera;
        LDDrift::Window window;
        LDDrift::ShapeRender shape_render;
        LDDrift::ProjectWatchTower projectWatchTower;
        LDDrift::PointHitTesting pointHitTesting;
        LDDrift::GUI gui;
        LDDrift::Compile compile;
        LDDrift::CodePathfinder codePathfinder;
        LDDrift::TextureRender textureRender;
        LDDrift::MainRenderer mainRenderer;
        LDDrift::SceneManager sceneManager;
        LDDrift::IDGenerator idGenerator;
        LDDrift::SceneAnimation sceneAnimation;
        LDDrift::FrameBufferObject FBO_system;
        LDDrift::EntityShaderSourceManager entityShaderSourceManager;
        LDDrift::CollisionDetection collision_detection;
        LDDrift::CpuThreadManager cpu_thread_manager;

        // functions
        explicit Core();
        void Begin();
        void EngineHandler();
        void End();
        static const char* GetSystemName();
        ~Core();
    }; // class Core
    inline LDDrift::Core* CORE_PTR = nullptr;
}

#endif
