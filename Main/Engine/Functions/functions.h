#ifndef LUCID_DRIFT_FUNCTIONS_H
#define LUCID_DRIFT_FUNCTIONS_H
#include <filesystem>
#include <stdfloat>
#include <string>

#include "../../EngineLibraries/VecPosition2D/VecPos2D.h"
#ifdef _WIN32
#include <windows.h>
#endif
#include "/home/Develepment/CLionProjects/Lucid_Drift/glad/include/glad/glad.h"
#include <GLFW/glfw3.h>
#include "../Components/GeometryComponent/CMP_Geometry.h"

inline double lastTime;
inline double currentTime;
inline std::float32_t deltaTime;

namespace LDDrift::func
{
    std::string GetHostName();
    std::filesystem::path GetExecutablePath();
    std::filesystem::path GetDefaultDiskPath();
    void InitDeltaTime();
    void TickDeltaTime();
    std::float32_t GetDeltaTime();
    std::float32_t CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b);
    std::float32_t CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b, const LDDrift::VecPos2D& c);
    LDDrift::CMP_Geometry CreateLineGeometry(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2, const std::float32_t thickness);
}

#endif
