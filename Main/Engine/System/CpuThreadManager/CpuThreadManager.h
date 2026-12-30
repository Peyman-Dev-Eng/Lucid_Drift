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

#ifndef LUCID_DRIFT_CPU_THREAD_MANAGER_H
#define LUCID_DRIFT_CPU_THREAD_MANAGER_H
#include <cstdint>
#include <thread>
#include <functional>
#include <mutex>
#include <type_traits>
#include <queue>
#include <optional>
#include <unordered_set>
#include <atomic>
#define HIGH_WORK_LIST_STRING_NAME "HIGH"
#define NORMAL_WORK_LIST_STRING_NAME "NORMAL"
#define LOW_WORK_LIST_STRING_NAME "LOW"
#define ENDED_WORK_LIST_STRING_NAME "ENDEDWORK"

namespace LDDrift
{
    using ThreadWork = std::function<void()>;

    enum class TaskPriority : std::uint8_t
    {
        High = 1 << 0,
        Normal = 1 << 1,
        Low = 1 << 2,
    };

    struct Work
    {
        TaskPriority tastPriority;
        std::string WorkStringID;
        ThreadWork WorkFunction;

        bool operator==(const Work& other) const {
            return WorkStringID == other.WorkStringID;
        }

        bool operator!=(const Work& other) const {
            return !(*this == other);
        }
    };

    struct WorkHash
    {
        std::size_t operator()(const Work& Work) const {
            return std::hash<std::string>{}(Work.WorkStringID);
        }
    };

    struct Thread
    {
        std::jthread thread;
        Work WorkOnProccess;
    };

    struct RThread /* Reserve Thread */
    {
        std::string ThreadStringID;
        std::atomic_bool IsFinished = false;
        std::jthread thread;

        RThread() = default;

        RThread(const RThread&) = delete;
        RThread& operator=(const RThread&) = delete;

        RThread(RThread&& Other) noexcept :
        IsFinished(Other.IsFinished.load(std::memory_order_relaxed)),
        thread(std::move(Other.thread)) {}
    };

    class CpuThreadManager
    {
    private:

        static const char* SystemName;

        std::function<void()> ThreadWorker1CommandRun;
        std::function<void()> ThreadWorker2CommandRun;
        std::function<void()> ThreadWorker3CommandRun;

        using VectorDifference_t = std::pmr::vector<Work>::difference_type;

        std::mutex Mutex;
        std::pmr::unordered_set<Work, WorkHash> EndedWorks;
        /*            work queues             */
        std::pmr::vector<Work> HighPriorityWorkQueue;
        std::pmr::vector<Work> NormalPriorityWorkQueue;
        std::pmr::vector<Work> LowPriorityWorkQueue;
        Thread Worker1;
        Thread Worker2;
        Thread Worker3;

        bool Worker1OnProccess = false;
        bool Worker2OnProccess = false;
        bool Worker3OnProccess = false;

        bool ContainsWork_BeforeFrame = false;
        bool ContainsWork_MainFrame = false;

        bool HasDeadSystem = false;

        std::pmr::vector<RThread> ReservedThreads;

        // std::string = work name  | - |  std::string = list name
        std::unordered_map<std::string, std::string> WorkList;

    private:
        void JoindWorkerThreads();
        void PushWorkToWorkList(const Work& TargetWork, const TaskPriority& task_priority);
        void PopWorkFromWorkList(const std::string& str_id);
        std::optional<Work> GetNewWork();
        void IsContainWork();
        [[nodiscard]] std::optional<std::size_t> FindThreadInReservedThreadList(const std::string& str_id) const;

    public:
        CpuThreadManager();
        ~CpuThreadManager();
        void PopID(const std::string& str_id);
        void PowerOnSystem();
        void PowerOffSystem();
        void ReloadSystem();
        void AddWork(const std::string& str_id, const ThreadWork& WorkFunction,
                     const TaskPriority& task_priority = TaskPriority::Low);
        void ReserveThread(const std::string& str_id, const std::function<void()>& TargetWorkFunction);
        void BreakReservedThread(const std::string& str_id);
        [[nodiscard]] bool HasEndWork(const std::string& Work_strID) const;
        void ReUseWorkFromEndedWorks(const std::string& str_id);
        void UpdateSystem();
        static std::string GetSystemName();
    };
} // LDDrift

#endif //LUCID_DRIFT_CPU_THREAD_MANAGER_H
