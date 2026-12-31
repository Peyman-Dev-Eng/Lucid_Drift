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

#ifndef LUCID_DRIFT_COMPILE_H
#define LUCID_DRIFT_COMPILE_H
#include <filesystem>
#include <string>
#include <atomic>
#include <thread>
#include <ProjectWatchTower.h>
#include <cstdio>
#include <mutex>
#include <sstream>
#include <regex>
#include <sys/wait.h>
#include <Logger.h>

namespace LDDrift
{
    enum class CompileBuildStatus
    {
        Idle,
        Building,
        Succeeded,
        Failed
    };

    class Compile
    {
    public:
        struct CompileError
        {
            std::string file;
            int line = 0;
            int column = 0;
            std::string severity;
            std::string message;
        };

    private:
        static const char* SystemName;
        std::atomic<CompileBuildStatus> buildStatus;
        std::atomic_bool isUserProjectCompiling{false};
        std::atomic_int buildExitCode{-1};
        std::string errorLog;
        LDDrift::ProjectWatchTower* projectWatchTower = nullptr;
        std::thread compileProjectThread;
        std::pmr::vector<CompileError> compileErrors;
        mutable std::mutex errorMutex;

    public:
        Compile();
        void init(LDDrift::ProjectWatchTower* projectWatchTowerPTR);
        bool BuildProject();
        [[nodiscard]] std::pmr::vector<CompileError> GetErrorLog() const;
        [[nodiscard]] CompileBuildStatus GetStatus() const;
        static std::string GetSystemName();
        ~Compile();
    };
}

#endif
