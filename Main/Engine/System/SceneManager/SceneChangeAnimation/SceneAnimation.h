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

#ifndef LUCID_DRIFT_SCENE_ANIMATION_H
#define LUCID_DRIFT_SCENE_ANIMATION_H
#include <optional>
#include <chrono>
#include <VecCol.h>
#include <VecPos2D.h>
#define ANIMATION_IN_DEFAULT_MODE (-1)

namespace
{
    namespace ch = std::chrono;
}

namespace LDDrift
{
    namespace Actors
    {
        class Texture;
    }

    namespace Actors
    {
        class Shape;
        class Line;
    }

    class Scene;

    enum class ChangeSceneMode : unsigned int
    {
        Smooth = 0b10,
        Suddenly = 0b101,
        WindFromLeftToRight = 0b1010,
        WindFromRightToLeft = 0b10101,
        WindFromTopToBottom = 0b101010,
        WindFromBottomToTop = 0b1010101
    };

    class EndAnimation final
    {
    public:
        EndAnimation();
        ~EndAnimation();
    };

    class SceneAnimation final
    {
    private:
        using chs = ch::steady_clock;
        using chd_double = std::chrono::duration<double>;

    public:
        struct AnimationState
        {
            bool canFree;
            bool nowPlaying; // Indicates whether the animation is currently playing
            double animationProcess; // Current animation progress (normalized between 0.0 and 1.0)
            std::float32_t duration; // Total animation duration
            chs::time_point startAnimationTime; // Animation start time
            double elapsedTime; // Time elapsed since the animation started
        };

        AnimationState animation;

    private:
        void initPlayAnimation(const LDDrift::Scene* cs, const LDDrift::Scene* ns);
        void freePlayAnimation(LDDrift::Scene* cs, LDDrift::Scene* ns);
        [[nodiscard]] bool checkDefaultSetting() const;
        [[nodiscard]] bool CheckAnimation(const LDDrift::ChangeSceneMode& mode) const;

    public:
        static double CalculateAnimationProcess(const chs::time_point& startTime, const double& Duration);

    private:
        const std::float32_t SmoothAnimationDurationTime = 3;
        const std::float32_t SuddenlyAnimationDurationTime = 0.1;

        static const char* SystemName;

        std::optional<ChangeSceneMode> changeSceneMode;

    public:
        SceneAnimation();
        ~SceneAnimation();
        [[nodiscard]] double GetAnimationProcess() const;
        // smooth algorithm functions
        void SmoothAnimation(LDDrift::Scene* currentScene, LDDrift::Scene* nextScene);
        // suddenly algorithm functions
        void SuddenlyAnimation(LDDrift::Scene* currentScene, LDDrift::Scene* nextScene);
        static std::string GetSystemName();
    };
}

#endif
