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

#include "ProjectWatchTower.h"

#include "../Logger/Logger.h"

LDDrift::ProjectWatchTower::ProjectWatchTower() {
    projectPath = LDDrift::func::GetHostName();
}

void LDDrift::ProjectWatchTower::SetProjectPath(const std::filesystem::path& ProjectPath) {
    projectPath = LDDrift::func::GetHostName() / ProjectPath;
}

void LDDrift::ProjectWatchTower::CreateNewProject(const std::string& _projectName) {
    projectName = _projectName;
    projectPath = std::filesystem::path(LDDrift::func::GetHostName()) / _projectName;
    create_directories(projectPath);
    CreateCmakeListsTxtFile();
    CreateBuildFolder();
    CreateCompileLogFile();
}

void LDDrift::ProjectWatchTower::CreateCompileLogFile() {
    compileLogFilePath = buildFolderPath / "compile.log";
    std::ofstream outFile(compileLogFilePath.string());
    outFile.close();
}

bool LDDrift::ProjectWatchTower::isCmakeFile(const std::filesystem::path& path) {
    const std::string stringPath = path.string();
    if (const std::size_t pathLen = stringPath.size();
        stringPath[pathLen - 1] == 't' &&
        stringPath[pathLen - 2] == 'x' &&
        stringPath[pathLen - 3] == 't' &&
        stringPath[pathLen - 4] == '.') {
        return true;
    }
    return false;
}

void LDDrift::ProjectWatchTower::CreateCmakeListsTxtFile() const {
    if (FindFile("CMakeLists.txt")) {
        if (std::filesystem::path filePath = projectPath / "CMakeLists.txt";
            is_regular_file(filePath) && file_size(filePath) != 0) {
            return;
        }
    }
    std::filesystem::path executablePath = LDDrift::func::GetExecutablePath();
    executablePath = (executablePath.parent_path().parent_path()) / "Main";
    std::string initMainFile =
        "#include <iostream>\n#include <EngineAPI.h>\n\n#if defined (_WIN32)\n\t#define LUCID_DRIFT_GAME_EXPORT __declspec(dllexport)\n"
        "#else\n\t#define LUCID_DRIFT_GAME_EXPORT __attribute__((visibility(\"default\")))\n#endif\n\n"
        "extern \"C\" {\n\tLUCID_DRIFT_GAME_EXPORT void BeginPlay() {}\n\n"
        "\tLUCID_DRIFT_GAME_EXPORT void Tick(std::float32_t deltaTime) {}\n\n"
        "\tLUCID_DRIFT_GAME_EXPORT void EndPlay() {}\n}";
    std::ofstream mainFile((projectPath / "main.cpp").string());
    mainFile << initMainFile;
    std::string cmakeTemplate = R"(cmake_minimum_required(VERSION 4.3)
project({} CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(")" + executablePath.string() + R"(" "${CMAKE_BINARY_DIR}/LucidDriftEngine")

add_library({} SHARED main.cpp)

target_compile_definitions({} PRIVATE LD_PLUGIN_BUILD)

target_link_libraries({} PUBLIC Engine)
)";
    size_t pos = 0;
    while ((pos = cmakeTemplate.find("{}", pos)) != std::string::npos) {
        cmakeTemplate.replace(pos, 2, projectName);
        pos += projectName.length();
    }

    if (std::ofstream outFile(this->projectPath / "CMakeLists.txt"); outFile.is_open()) {
        outFile << cmakeTemplate;
        outFile.close();
    } else {
        std::cerr << "Error: Failed to create the CMakeLists.txt file." << std::endl;
        return;
    }
}

const std::filesystem::path& LDDrift::ProjectWatchTower::GetBuildFolderPath() const {
    return buildFolderPath;
}

std::pmr::vector<std::string> LDDrift::ProjectWatchTower::Extract::ExtractPaths(const std::filesystem::path& path) {
    std::pmr::vector<std::string> result;
    const std::string pathString = path.string();
    std::size_t lastPos = path.string().size() - 1;
    std::size_t currentPos = lastPos - 1;
    while (currentPos > 0) {
        while (pathString[currentPos] != '/') {
            --currentPos;
        }
        result.push_back(pathString.substr(currentPos + 1, lastPos - currentPos));
        lastPos = currentPos - 1;
        currentPos = lastPos - 1;
    }
    return result;
}

std::string LDDrift::ProjectWatchTower::Extract::GetLastFileName(const std::string& _path) {
    const int _pathLength = static_cast<int>(_path.size());
    std::string result;
    int counter = _pathLength - 1;
    while (counter >= LOWER_BOUND_WHILE_LOOP && _path[counter] != '/') {
        result += _path[counter];
        --counter;
    }
    if (counter < LOWER_BOUND_WHILE_LOOP) {
        std::cerr << RED << "Error: Failed to extract the last file name because the maximum search limit was exceeded."
            << RESET << std::endl;
        return NULL_STRING;
    }
    std::ranges::reverse(result);
    return result;
}

bool LDDrift::ProjectWatchTower::isFilePath(const std::filesystem::path& path) {
    bool isFile = true;
    for (const char& ch : path.string()) {
        if (ch == '/') {
            isFile = false;
            break;
        }
    }
    return isFile;
}

const std::pmr::vector<std::filesystem::path>& LDDrift::ProjectWatchTower::GetPaths() {
    return paths;
}

void LDDrift::ProjectWatchTower::SetPaths() {
    if (!paths.empty()) {
        paths.clear();
    }
    for (std::filesystem::recursive_directory_iterator iterator(projectPath);
         const std::filesystem::directory_entry& entry : iterator) {
        if (entry.path().filename() == "cmake-build-debug" || entry.path().filename() == ".idea" ||
            entry.path().filename() == "BUILD") {
            if (entry.is_directory()) {
                iterator.disable_recursion_pending();
            }
            continue;
        }
        paths.push_back(entry.path());
    }
}

const std::filesystem::path& LDDrift::ProjectWatchTower::GetCompileLogPath() const {
    return compileLogFilePath;
}

std::string LDDrift::ProjectWatchTower::Extract::GetBodyWithoutLastFileName(
    const std::string& fileName, std::pmr::vector<std::filesystem::path>& _paths) {
    for (std::filesystem::path& path : _paths) {
        if (std::string lastFileName = LDDrift::ProjectWatchTower::Extract::GetLastFileName(path.string());
            lastFileName == NULL_STRING || lastFileName != fileName) {
            continue;
        }
        std::size_t counter = path.string().size() - 1;
        while (counter < UPPER_BOUND_WHILE_LOOP && path.string()[counter] != '/') {
            --counter;
        }
        GLB_assert(counter > 0)
        return path.string().substr(0, counter);
    }
    return NULL_STRING;
}

bool LDDrift::ProjectWatchTower::PathIsFile(const std::filesystem::path& path) {
    const std::size_t _pathLength = path.string().size() - 1;
    if (const std::string pathString = path.string();
        (pathString[_pathLength] == 'h' && pathString[_pathLength - 1] == '.') ||
        (pathString[_pathLength] == 'p' &&
            pathString[_pathLength - 1] == 'p' &&
            pathString[_pathLength - 2] == 'c' &&
            pathString[_pathLength - 3] == '.')) {
        return true;
    }
    return false;
}

std::string LDDrift::ProjectWatchTower::IsAvailableFileInProject(const std::string& fileName) const {
    std::string _is = NULL_STRING;
    for (const std::filesystem::directory_entry& entry : std::filesystem::recursive_directory_iterator(projectPath)) {
        std::string lastFileName =
            LDDrift::ProjectWatchTower::Extract::GetLastFileName(entry.path().string());
        if (lastFileName == NULL_STRING) {
            continue;
        }
        if (fileName == lastFileName) {
            _is = entry.path().string();
            break;
        }
    }
    return _is;
}

const std::filesystem::path& LDDrift::ProjectWatchTower::GetProjectPath() const {
    return projectPath;
}

std::string LDDrift::ProjectWatchTower::Extract::GetBodyWithoutLastFileName(
    const std::filesystem::path& filePath) {
    long int counter = static_cast<long int>(filePath.string().size() - 1);
    while (counter > LOWER_BOUND_WHILE_LOOP && filePath.string()[counter] != '/') {
        --counter;
    }
    return filePath.string().substr(0, counter);
}

void LDDrift::ProjectWatchTower::WriteCodeToFile(const std::filesystem::path& fileName, const char* text) const {
    NPV_assert(text);
    std::ofstream out(fileName.string());
    out.seekp(std::ios::beg);
    out.write(text, static_cast<std::streamsize>(strlen(text)));
    LDDrift::Logger::InfoLog("Engine", "Project Watch Tower",
                             Log(std::string("Successfully written project: ") + (projectPath / fileName.string()).
                                 string(), LDDrift::LogType::Null));
    out.close();
}

void LDDrift::ProjectWatchTower::CreateNewFile(const std::filesystem::path& fileName) const {
    if (isFilePath(fileName)) {
        std::ofstream out(projectPath / fileName.string());
        LDDrift::Logger::InfoLog("Engine", "Project Watch Tower",
                                 Log(std::string("File created successfully. You can now use the file. PATH: ") + (
                                         projectPath / fileName.string()).string(), LDDrift::LogType::Null));
        return;
    } else {
        create_directories(projectPath / LDDrift::ProjectWatchTower::Extract::GetBodyWithoutLastFileName(fileName));
        std::ofstream out(projectPath / fileName.string());
        LDDrift::Logger::InfoLog("Engine", "Project Watch Tower",
                                 Log(std::string("File created successfully. You can now use the file. PATH: ") + (
                                         projectPath / fileName.string()).string(), LDDrift::LogType::Null));
        return;
    }
}

bool LDDrift::ProjectWatchTower::FindFile(const std::string& fileName) const {
    for (const std::filesystem::directory_entry& entry : std::filesystem::recursive_directory_iterator(projectPath)) {
        if (Extract::GetLastFileName(entry.path().string()) == fileName) {
            return true;
        }
    }
    return false;
}

std::pmr::vector<std::string> LDDrift::ProjectWatchTower::GetProjectDetails() const {
    std::pmr::vector<std::string> projectDetails;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(projectPath)) {
        projectDetails.push_back(entry.path().string());
    }
    return projectDetails;
}

const std::string& LDDrift::ProjectWatchTower::GetProjectName() const {
    return projectName;
}

void LDDrift::ProjectWatchTower::CreateBuildFolder() {
#ifdef __linux__
    const constexpr char* ext = ".so";
#elifdef _WIN32
    const constexpr char* ext = ".dll";
#endif
    objectFileName = "lib" + projectName + ext;
    buildFolderPath = projectPath / "BUILD";
    create_directories(buildFolderPath);
    std::string runCommand = "cmake -S ";
    runCommand += projectPath.string();
    runCommand += " -B ";
    runCommand += buildFolderPath.string();
    runCommand += " -G Ninja";
    std::thread createBuildFolderThread([runCommand]()
    {
        std::system(runCommand.c_str());
    });
    if (createBuildFolderThread.joinable()) {
        createBuildFolderThread.join();
    }
}

void LDDrift::ProjectWatchTower::RemoveBuildFile() const {
    bool foundObjectFile = false;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(buildFolderPath)) {
        if (entry.path().filename() == objectFileName) {
            foundObjectFile = true;
            break;
        }
    }
    if (!foundObjectFile) {
        return;
    }
    std::filesystem::remove(buildFolderPath / objectFileName);
}

void LDDrift::ProjectWatchTower::RemoveFile(const std::string& fileName) const {
    for (const std::filesystem::directory_entry& entry : std::filesystem::recursive_directory_iterator(projectPath)) {
        if (Extract::GetLastFileName(entry.path().string()) == fileName) {
            if (std::filesystem::remove(entry.path().string())) {
                LDDrift::Logger::InfoLog("Engine", "Project Watch Tower",
                                          LDDrift::Log("successfully remove file: " + fileName,
                                                       LDDrift::LogType::RemoveFileSucceeded));
            } else {
                LDDrift::Logger::WarningLog("Engine", "Project Watch Tower",
                                            LDDrift::Log("failed to remove file: " + fileName,
                                                         LDDrift::LogType::RemoveFileFailed));
            }
        }
    }
}

LDDrift::ProjectWatchTower::~ProjectWatchTower() = default;
