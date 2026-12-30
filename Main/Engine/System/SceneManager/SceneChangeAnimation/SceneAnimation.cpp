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

#include "SceneAnimation.h"
#include <System/Scene/Scene.h>

const char* LDDrift::SceneAnimation::SystemName = "Scene Animation System";

LDDrift::SceneAnimation::SceneAnimation() :
    animation(false, false, 0.0, 0.0, chs::time_point::min(), 0.0) {}

LDDrift::SceneAnimation::~SceneAnimation() = default;

bool LDDrift::SceneAnimation::CheckAnimation(const LDDrift::ChangeSceneMode& mode) const {
    if (changeSceneMode.has_value() && changeSceneMode.value() == mode) {
        return true;
    }
    return false;
}

double LDDrift::SceneAnimation::CalculateAnimationProcess(const ch::time_point<ch::steady_clock>& startTime,
                                                          const double& Duration) {
    return chd_double(chs::now() - startTime).count() / Duration;
}

void LDDrift::SceneAnimation::initPlayAnimation(const LDDrift::Scene* cs, const LDDrift::Scene* ns) {
    if (animation.nowPlaying == true) return;
    animation.nowPlaying = true;
    animation.canFree = false;
    animation.startAnimationTime = chs::now();
    if (CheckAnimation(LDDrift::ChangeSceneMode::Smooth)) {
        animation.duration = SmoothAnimationDurationTime;
    } else if (CheckAnimation(LDDrift::ChangeSceneMode::Suddenly)) {
        animation.duration = SuddenlyAnimationDurationTime;
    }
}

void LDDrift::SceneAnimation::freePlayAnimation(LDDrift::Scene* cs, LDDrift::Scene* ns) {
    animation.nowPlaying = false;
    animation.duration = 0.0f;
    animation.animationProcess = 0.0f;
    animation.startAnimationTime = chs::time_point::min();
    animation.elapsedTime = 0.0f;
    animation.canFree = false;
    changeSceneMode = std::nullopt;
}

bool LDDrift::SceneAnimation::checkDefaultSetting() const {
    return animation.nowPlaying == false && animation.duration == 0.0f && animation.animationProcess == 0.0f &&
        animation.startAnimationTime == chs::time_point::min() && animation.elapsedTime == 0.0f;
}

void LDDrift::SceneAnimation::SmoothAnimation(LDDrift::Scene* currentScene, LDDrift::Scene* nextScene) {
    changeSceneMode = LDDrift::ChangeSceneMode::Smooth;
    initPlayAnimation(currentScene, nextScene);
    animation.elapsedTime = chd_double(chs::now() - animation.startAnimationTime).count();
    animation.animationProcess = animation.elapsedTime / animation.duration;
    if (animation.elapsedTime >= animation.duration) {
        animation.canFree = true;
    }

    if (animation.canFree) {
        freePlayAnimation(currentScene, nextScene);
        throw EndAnimation();
    }
}

void LDDrift::SceneAnimation::SuddenlyAnimation(LDDrift::Scene* cs, LDDrift::Scene* ns) {
    changeSceneMode = LDDrift::ChangeSceneMode::Suddenly;
    animation.animationProcess = 0.0f;
    initPlayAnimation(cs, ns);
    animation.canFree = true;
    freePlayAnimation(cs, ns);
    throw EndAnimation();
}

double LDDrift::SceneAnimation::GetAnimationProcess() const {
    if (checkDefaultSetting()) {
        return ANIMATION_IN_DEFAULT_MODE;
    }
    return animation.animationProcess;
}

std::string LDDrift::SceneAnimation::GetSystemName() {
    return SystemName;
}

LDDrift::EndAnimation::EndAnimation() = default;

LDDrift::EndAnimation::~EndAnimation() = default;
