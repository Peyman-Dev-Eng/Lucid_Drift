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

#ifndef LUCID_DRIFT_SYSTEMTHREADDISPATCHER_H
#define LUCID_DRIFT_SYSTEMTHREADDISPATCHER_H

#include <vector>
#include <string>
#include <concepts>
#include <functional>
#include <System/Core/Core.h>

namespace LDDrift
{
    template <typename T> concept HasRunSystem = requires(T system)
    {
        { system.RunSystem() } -> std::same_as<void>;
    };

    class SystemThreadDispatcher final
    {
    private:
        LDDrift::Core* core = nullptr;

        std::pmr::vector<std::string> IgnoringSystem;

    public:
        SystemThreadDispatcher();
        ~SystemThreadDispatcher();
        void InitIgnoringSystemList();
        void SetCorePointer(LDDrift::Core* const _core_);

        template <typename System_T> requires std::is_class_v<System_T>
        void ConnectSystemToThread(const System_T& system) {
            const std::string name = system.GetSystemName();
            if (std::ranges::find(IgnoringSystem, name) != IgnoringSystem.end()) {
                return;
            }

            if constexpr (HasRunSystem<System_T>) {
                IgnoringSystem.push_back(name);
                const std::function<void()> WorkFunction = [system]() -> void
                {
                    system.RunSystem();
                };

                core->cpu_thread_manager.ReserveThread(name, WorkFunction);
            }
        }

        template <typename System_T> requires std::is_class_v<System_T>
        void DisconnectSystemFromThread(const System_T& system) {
            const std::string name = system.GetSystemName();
            const  auto it = std::ranges::find(IgnoringSystem, name);
            if (it == IgnoringSystem.end()) return;

            try {
                core->cpu_thread_manager.BreakReservedThread(name);
            } catch (const LDDrift::Except& e) {
                LDDrift::Logger::ErrorLog(e.program, e.ErrorFromLocation, Log(e.message, LDDrift::LogType::Null));
                return;
            }
            IgnoringSystem.erase(it);
        };
    };
} // LDDrift

#endif //LUCID_DRIFT_SYSTEMTHREADDISPATCHER_H
