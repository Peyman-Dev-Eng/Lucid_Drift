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

#include "CpuThreadManager.h"

#include <string>

#include "Except.h"
#include "Logger.h"

const char* LDDrift::CpuThreadManager::SystemName = "Cpu Thread Manager System";

LDDrift::CpuThreadManager::CpuThreadManager() {
    ThreadWorker1CommandRun = [this]() -> void
    {
        while (ContainsWork_MainFrame) {
            const auto Work = GetNewWork();
            if (Work.has_value()) {
                Worker1OnProccess = true;
                Work.value().WorkFunction();
                Worker1OnProccess = false;
                EndedWorks.insert(Work.value());
            }
        }
    };

    ThreadWorker2CommandRun = [this]() -> void
    {
        while (ContainsWork_MainFrame) {
            const auto Work = GetNewWork();
            if (Work.has_value()) {
                Worker2OnProccess = true;
                Work.value().WorkFunction();
                Worker2OnProccess = false;
                EndedWorks.insert(Work.value());
            }
        }
    };

    ThreadWorker3CommandRun = [this]() -> void
    {
        while (ContainsWork_MainFrame) {
            const auto Work = GetNewWork();
            if (Work.has_value()) {
                Worker3OnProccess = true;
                Work.value().WorkFunction();
                Worker3OnProccess = false;
                EndedWorks.insert(Work.value());
            }
        }
    };
}

LDDrift::CpuThreadManager::~CpuThreadManager() {
    PowerOffSystem();
}

void LDDrift::CpuThreadManager::PushWorkToWorkList(const Work& TargetWork, const TaskPriority& task_priority) {
    if (task_priority == TaskPriority::High) {
        HighPriorityWorkQueue.push_back(TargetWork);
        WorkList.insert({TargetWork.WorkStringID, HIGH_WORK_LIST_STRING_NAME});
    } else if (task_priority == TaskPriority::Normal) {
        NormalPriorityWorkQueue.push_back(TargetWork);
        WorkList.insert({TargetWork.WorkStringID, NORMAL_WORK_LIST_STRING_NAME});
    } else if (task_priority == TaskPriority::Low) {
        LowPriorityWorkQueue.push_back(TargetWork);
        WorkList.insert({TargetWork.WorkStringID, LOW_WORK_LIST_STRING_NAME});
    }
}

void LDDrift::CpuThreadManager::AddWork(const std::string& str_id, const ThreadWork& WorkFunction,
                                        const TaskPriority& task_priority) {
    const Work newWork{
        .tastPriority = task_priority,
        .WorkStringID = str_id,
        .WorkFunction = WorkFunction
    };
    if (!WorkList.contains(newWork.WorkStringID)) {
        PushWorkToWorkList(newWork, task_priority);
    }
}

bool LDDrift::CpuThreadManager::HasEndWork(const std::string& Work_strID) const {
    for (const auto& work : EndedWorks) {
        if (work.WorkStringID == Work_strID) {
            return true;
        }
    }
    return false;
}

void LDDrift::CpuThreadManager::ReUseWorkFromEndedWorks(const std::string& str_id) {
    for (const auto& work : EndedWorks) {
        if (work.WorkStringID == str_id) {
            PushWorkToWorkList(work, work.tastPriority);
            EndedWorks.erase(work);
        }
    }
}

void LDDrift::CpuThreadManager::IsContainWork() {
    if (!HighPriorityWorkQueue.empty() || !NormalPriorityWorkQueue.empty() || !LowPriorityWorkQueue.empty()) {
        ContainsWork_MainFrame = true;
    } else {
        ContainsWork_MainFrame = false;
    }
}

void LDDrift::CpuThreadManager::PowerOnSystem() {
    Worker1.thread = std::jthread(ThreadWorker1CommandRun);
    Worker2.thread = std::jthread(ThreadWorker2CommandRun);
    Worker3.thread = std::jthread(ThreadWorker3CommandRun);
}

void LDDrift::CpuThreadManager::PowerOffSystem() {
    if (HasDeadSystem) return;
    if (Worker1.thread.joinable()) {
        Worker1.thread.join();
    }
    if (Worker2.thread.joinable()) {
        Worker2.thread.join();
    }
    if (Worker3.thread.joinable()) {
        Worker3.thread.join();
    }
    HasDeadSystem = true;
}

std::optional<LDDrift::Work> LDDrift::CpuThreadManager::GetNewWork() {
    std::lock_guard guard(Mutex);
    if (!HighPriorityWorkQueue.empty()) {
        Work targetWork = HighPriorityWorkQueue.back();
        HighPriorityWorkQueue.pop_back();
        return targetWork;
    }
    if (!NormalPriorityWorkQueue.empty()) {
        Work targetWork = NormalPriorityWorkQueue.back();
        NormalPriorityWorkQueue.pop_back();
        return targetWork;
    }
    if (!LowPriorityWorkQueue.empty()) {
        Work targetWork = LowPriorityWorkQueue.back();
        LowPriorityWorkQueue.pop_back();
        return targetWork;
    }
    return std::nullopt;
}

void LDDrift::CpuThreadManager::PopWorkFromWorkList(const std::string& str_id) {
    if (WorkList.contains(str_id)) {
        const std::string& listName = WorkList[str_id];
        if (listName == HIGH_WORK_LIST_STRING_NAME) {
            for (std::size_t index = 0; index < HighPriorityWorkQueue.size(); ++index) {
                if (HighPriorityWorkQueue[index].WorkStringID == str_id) {
                    HighPriorityWorkQueue.erase(HighPriorityWorkQueue.begin() +
                        static_cast<VectorDifference_t>(index));
                    WorkList.erase(listName);
                    return;
                }
            }
        } else if (listName == NORMAL_WORK_LIST_STRING_NAME) {
            for (std::size_t index = 0; index < NormalPriorityWorkQueue.size(); ++index) {
                if (NormalPriorityWorkQueue[index].WorkStringID == str_id) {
                    NormalPriorityWorkQueue.erase(NormalPriorityWorkQueue.begin() +
                        static_cast<VectorDifference_t>(index));
                    WorkList.erase(listName);
                }
            }
        } else if (listName == LOW_WORK_LIST_STRING_NAME) {
            for (std::size_t index = 0; index < LowPriorityWorkQueue.size(); ++index) {
                if (LowPriorityWorkQueue[index].WorkStringID == str_id) {
                    LowPriorityWorkQueue.erase(LowPriorityWorkQueue.begin() +
                        static_cast<VectorDifference_t>(index));
                    WorkList.erase(listName);
                }
            }
        }
    }
}

void LDDrift::CpuThreadManager::ReloadSystem() {
    Worker1.thread = std::jthread(ThreadWorker1CommandRun);
    Worker2.thread = std::jthread(ThreadWorker2CommandRun);
    Worker3.thread = std::jthread(ThreadWorker3CommandRun);
}

void LDDrift::CpuThreadManager::UpdateSystem() {
    ContainsWork_BeforeFrame = ContainsWork_MainFrame;
    IsContainWork();
    if (ContainsWork_BeforeFrame == false && ContainsWork_MainFrame == true) {
        ReloadSystem();
    } else if (ContainsWork_BeforeFrame == true && ContainsWork_MainFrame == false) {
        JoindWorkerThreads();
    }
}

void LDDrift::CpuThreadManager::JoindWorkerThreads() {
    if (Worker1.thread.joinable()) {
        Worker1.thread.join();
    }
    if (Worker2.thread.joinable()) {
        Worker2.thread.join();
    }
    if (Worker3.thread.joinable()) {
        Worker3.thread.join();
    }
}

void LDDrift::CpuThreadManager::PopID(const std::string& str_id) {
    if (WorkList.contains(str_id)) {
        WorkList.erase(str_id);
    }
}

std::optional<std::size_t> LDDrift::CpuThreadManager::FindThreadInReservedThreadList(const std::string& str_id) const {
    const std::size_t reservedListSize = ReservedThreads.size();
    for (std::size_t thread = 0; thread < reservedListSize; ++thread) {
        if (ReservedThreads[thread].ThreadStringID == str_id) {
            return thread;
        }
    }
    return std::nullopt;
}

void LDDrift::CpuThreadManager::ReserveThread(const std::string& str_id,
                                              const std::function<void()>& TargetWorkFunction) {
    if (FindThreadInReservedThreadList(str_id).has_value()) return;


    ReservedThreads.emplace_back(str_id);

    RThread& NewThread = ReservedThreads.back();

    NewThread.ThreadStringID = str_id;
    NewThread.thread = std::jthread([&NewThread, TargetWorkFunction]() -> void
    {
        TargetWorkFunction();
        NewThread.IsFinished.store(true, std::memory_order_relaxed);
    });
}

void LDDrift::CpuThreadManager::BreakReservedThread(const std::string& str_id) {
    const std::optional<std::size_t> ThreadLocation = FindThreadInReservedThreadList(str_id);
    if (!ThreadLocation.has_value())
        throw LDDrift::Except(
            ENGINE_PROGRAM, CPU_THREAD_MANAGER_SYSTEM,
            std::string(RUNTIME_ERROR_TITLE) + ": can not find thread with id: " + str_id);
    RThread& targetThread = ReservedThreads[ThreadLocation.value()];

    if (targetThread.IsFinished.load(std::memory_order_relaxed)) {
        throw LDDrift::Except(
            ENGINE_PROGRAM, CPU_THREAD_MANAGER_SYSTEM,
            std::string(RUNTIME_ERROR_TITLE) + ": has finihed thread work -> thread string id: " + str_id);
    }
    if (!targetThread.thread.request_stop()) {
        throw LDDrift::Except(
            ENGINE_PROGRAM, CPU_THREAD_MANAGER_SYSTEM,
            std::string(LOGIC_ERROR_TITLE) +
            ": can not send request stop for thread -> target thread string id: " +
            str_id);
    }
}

std::string LDDrift::CpuThreadManager::GetSystemName() {
    return SystemName;
}
