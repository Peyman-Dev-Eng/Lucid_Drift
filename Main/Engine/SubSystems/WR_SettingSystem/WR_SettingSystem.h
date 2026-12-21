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

#ifndef LUCID_DRIFT_WR_SETTING_SYSTEM_H
#define LUCID_DRIFT_WR_SETTING_SYSTEM_H
#include <ProjectWatchTower.h>
#include <unordered_map>
#include <nlohmann/json.hpp>

#define ACTOR "actor"
#define CIRCLE "circle"
#define LINE "line"
#define POLYGON "polygon"
#define KEY_TARGETS "key_targets"
using json = nlohmann::json;

namespace LDDrift
{
    namespace Actors
    {
        class Shape;
        class Polygon;
        class Circle;
        class Line;
    }
    class Core;
    class Scene;

    class UserProjectSetting final
    {
    public: // variables
        std::pmr::vector<std::string> key_targets;
        std::pmr::vector<std::pair<std::string, LDDrift::Scene*>> Scenes;

    public:
        UserProjectSetting();
        ~UserProjectSetting();
        void SetSettings(const LDDrift::Core* core);
    };

    class WR_SettingSystem final
    {
    private:
        std::filesystem::path settingFolderPath;
        std::string settingFilename;
        std::string settingFolderName;
        LDDrift::Core* core;
        LDDrift::ProjectWatchTower* project_watch_tower;

    private:
        static std::pmr::vector<float> ConvertPointsToFloat(const std::pmr::vector<LDDrift::VecPos2D>& points);
        static std::pmr::vector<float> ConvertPointColorsToFloat(const std::pmr::vector<LDDrift::VecCol>& colors);
        static std::pmr::vector<LDDrift::VecPos2D> ConvertFloatsToVectors(const std::pmr::vector<float>& points);
        static std::pmr::vector<LDDrift::VecCol> ConvertFloatColorsToVectors(const std::pmr::vector<float>& points);
        static std::pmr::vector<float> Convert_Point_ToVector(const LDDrift::VecPos2D& point);
        static LDDrift::VecPos2D Convert_Vector_To_Point(const std::pmr::vector<float>& vector);
        void saveKeyTargetsOfKeyboard(json& j) const;
        void saveScenes(json& j) const;
        static std::string ConvertLineJoiningAlgorithmToString(const LDDrift::JoinLineType& jlt);
        static LDDrift::JoinLineType ConvertStringToLineJoiningAlgorithm(const std::string& _st);
        static std::pmr::vector<float> ConvertColorToVector(const LDDrift::VecCol& color);
        static int Convert_JLT_ToInteger(const LDDrift::JoinLineType& jlt);

    public:
        WR_SettingSystem();
        ~WR_SettingSystem();
        void SetCore_PTR(LDDrift::Core* core_ptr);
        void SetProjectWatchTowerPTR(LDDrift::ProjectWatchTower* projectWatchTowerPTR);
        void CreateSettingFolder();
        void WriteSettingsOfUserProject() const;
        void ReadSettingsOfUserProject() const;
    };
}

#endif
