#ifndef LUCID_DRIFT_FUNCTIONS_H
#define LUCID_DRIFT_FUNCTIONS_H
#include <filesystem>
#include <stdfloat>
#include <string>
#include <vector>
#include "../../EngineLibraries/VecPosition2D/VecPos2D.h"
#include "Components/TextureComponent/CMP_Texture.h"
#ifdef _WIN32
#include <windows.h>
#endif
#include "/home/Development/CLionProjects/Lucid_Drift/glad/include/glad/glad.h"
#include <GLFW/glfw3.h>
#include "../Components/GeometryComponent/CMP_Geometry.h"

inline double lastTime;
inline double currentTime;
inline float deltaTime;

namespace LDDrift
{
    namespace func
    {
        std::string GetHostName();
        std::filesystem::path GetExecutablePath();
        std::filesystem::path GetDefaultDiskPath();
        void InitDeltaTime();
        void TickDeltaTime();
        float GetDeltaTime();
        float DotProduct(const LDDrift::VecPos2D& firstVector, const LDDrift::VecPos2D& secondVector);
        float CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b);
        float CrossProduct(const LDDrift::VecPos2D& a, const LDDrift::VecPos2D& b, const LDDrift::VecPos2D& c);
        LDDrift::CMP_Geometry CreateLineGeometry(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2,
                                                 const float thickness);
        bool HasConvexGeometry(const std::pmr::vector<LDDrift::VecPos2D>& geometry);
        LDDrift::VecPos2D GetMaxPoint(const std::pmr::vector<LDDrift::VecPos2D>& Data);
        [[nodiscard]] bool isEqualString(const std::string& str0, const std::string& str1);
    }

    namespace PointMath
    {
        struct EquationOfaLine
        {
            float a;
            float b;
        };
        // This function calculates the slope of a line given two points that lie on the line as input.
        float GetLineSlope(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2);
        // This function is like getting the slope, but with the difference that this function's output is the width of the line from the origin.
        float GetVerticalIntercept(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2);
        EquationOfaLine GetLineData(const LDDrift::VecPos2D& v1, const LDDrift::VecPos2D& v2);
        LDDrift::VecPos2D GetIntersectPointWithLines(const EquationOfaLine& line1, const EquationOfaLine& line2);
    }
}

#endif
