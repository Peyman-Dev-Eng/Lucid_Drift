// Copyright (C) 2026 Peyman
//
// This file is part of Lucid Drift.
// Lucid Drift is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published
// by the Free Software Foundation, either version 3 of the License,
// or (at your option) any later version.
// This software is distributed without any warranty.
// See the LICENSE file for the full license text.
// See ADDITIONAL-TERMS.md for additional terms under GPL-3.0 Section 7.

#ifndef LUCID_DRIFT_TRIANGLE_H
#define LUCID_DRIFT_TRIANGLE_H
#define UPPER_BOUND 100
#define MITER 0
#define ROUND 1
#define BEVEL 2
#include <vector>
#include <algorithm>
#include <numbers>
#include <cmath>
#include <typeinfo>
#include <oneapi/tbb/info.h>

#include "Actors/Shapes/MainShape/Shape.h"
#include "Actors/Line/Line.h"
#include <SubSystems/PointHitTesting/PointHitTesting.h>
#include <Actors/Texture/Texture.h>
#include "Logger.h"

namespace LDDrift
{
    template <typename ShapeType>
    class Triangulation_S final
    {
    private:
        [[nodiscard]] static LDDrift::VecPos2D LineIntersection(
            const LDDrift::VecPos2D& start1,
            const LDDrift::VecPos2D& direction1,
            const LDDrift::VecPos2D& start2,
            const LDDrift::VecPos2D& direction2
        ) {
            const std::float32_t t = Cross(start2 - start1, direction2) / Cross(direction1, direction2);

            return start1 + direction1 * t;
        }

        static bool find(const std::pmr::vector<LDDrift::Actors::Line::PNT>& from, const LDDrift::VecPos2D& target) {
            bool found = false;
            for (const auto& [Point_1, Point_2, Point_3] : from) {
                if (Point_1 == target || Point_2 == target || Point_3 == target) {
                    found = true;
                    break;
                }
            }
            return found;
        }

    private: // join line algorithm functions

        /// bevel join lining

        [[nodiscard]] std::pmr::vector<std::float32_t> BevelAlgorithm() const {
            std::pmr::vector<std::float32_t> vertices;
            const std::size_t pointCount = shape->GetPointCount();
            const std::pmr::vector<LDDrift::VecPos2D>& points = shape->GetGlobalPoints();
            const std::float32_t halfThick = shape->GetThickness() / 2.0f;

            for (std::size_t point = 0; point < pointCount; ++point) {
                const std::size_t previousPointNumber = (point + pointCount - 1) % pointCount;
                const std::size_t currentPointNumber = point;
                const std::size_t nextPointNumber = (point + 1) % pointCount;

                const LDDrift::VecPos2D& previousPoint = points[previousPointNumber];
                const LDDrift::VecPos2D& currentPoint = points[currentPointNumber];
                const LDDrift::VecPos2D& nextPoint = points[nextPointNumber];


                LDDrift::Actors::Line line(points[currentPointNumber], points[nextPointNumber]);
                line.SetThickness(halfThick * 2);
                line.SetScreenSize(shape->GetScreenSize());
                line.CreateTriangles();

                const std::pmr::vector<LDDrift::Actors::Line::PNT>& pointsOfTriangleForLine = line.GetPoints();

                for (std::size_t i = 0; i < 2; ++i) {
                    vertices.push_back(pointsOfTriangleForLine[i].Point_1.X);
                    vertices.push_back(pointsOfTriangleForLine[i].Point_1.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(pointsOfTriangleForLine[i].Point_2.X);
                    vertices.push_back(pointsOfTriangleForLine[i].Point_2.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(pointsOfTriangleForLine[i].Point_3.X);
                    vertices.push_back(pointsOfTriangleForLine[i].Point_3.Y);
                    vertices.push_back(0.0f);
                }

                const LDDrift::VecPos2D distanceOfLine1 = currentPoint - previousPoint;
                const LDDrift::VecPos2D distanceOfLine2 = nextPoint - currentPoint;

                const std::float32_t length1 = std::sqrt(
                    distanceOfLine1.X * distanceOfLine1.X + distanceOfLine1.Y * distanceOfLine1.Y);
                const std::float32_t length2 = std::sqrt(
                    distanceOfLine2.X * distanceOfLine2.X + distanceOfLine2.Y * distanceOfLine2.Y);

                const LDDrift::VecPos2D N1 = LDDrift::VecPos2D{-distanceOfLine1.Y, distanceOfLine1.X} / length1;
                const LDDrift::VecPos2D N2 = LDDrift::VecPos2D{-distanceOfLine2.Y, distanceOfLine2.X} / length2;

                const std::float32_t cross = Cross(distanceOfLine1, distanceOfLine2);

                if (std::abs(cross) <= 1e-6f * length1 * length2)
                    continue;

                const std::float32_t side = cross > 0.0 ? -1.0f : 1.0f;

                const LDDrift::VecPos2D resultPoint1 = currentPoint + (N1 * (halfThick * side));
                const LDDrift::VecPos2D resultPoint2 = currentPoint + (N2 * (halfThick * side));

                vertices.push_back(resultPoint1.X);
                vertices.push_back(resultPoint1.Y);
                vertices.push_back(0.0f);
                vertices.push_back(resultPoint2.X);
                vertices.push_back(resultPoint2.Y);
                vertices.push_back(0.0f);
                vertices.push_back(currentPoint.X);
                vertices.push_back(currentPoint.Y);
                vertices.push_back(0.0f);
            }
            return vertices;
        }

        /// round line joining

        [[nodiscard]] std::pmr::vector<std::float32_t> RoundAlgorithm() const {
            std::pmr::vector<std::float32_t> vertices;
            const std::size_t pointCountOfShape = shape->GetPointCount();
            const std::pmr::vector<LDDrift::VecPos2D>& points = shape->GetGlobalPoints();
            const std::float32_t thick = shape->GetThickness();
            const std::float32_t halfThick = thick / 2;
            for (std::size_t point = 0; point < pointCountOfShape; ++point) {
                const std::size_t previousPointNumber = (point + pointCountOfShape - 1) % pointCountOfShape;
                const std::size_t currentPointNumber = point;
                const std::size_t nextPointNumber = (point + 1) % pointCountOfShape;

                const LDDrift::VecPos2D& previousPoint = points[previousPointNumber];
                const LDDrift::VecPos2D& currentPoint = points[currentPointNumber];
                const LDDrift::VecPos2D& nextPoint = points[nextPointNumber];

                LDDrift::Actors::Line line(currentPoint, nextPoint);
                line.SetThickness(thick);
                line.SetScreenSize(shape->GetScreenSize());
                line.CreateTriangles();

                const std::pmr::vector<LDDrift::Actors::Line::PNT>& pointOfTriangles = line.GetPoints();

                for (std::size_t pointTriangleIndex = 0; pointTriangleIndex < 2; ++pointTriangleIndex) {
                    vertices.push_back(pointOfTriangles[pointTriangleIndex].Point_1.X);
                    vertices.push_back(pointOfTriangles[pointTriangleIndex].Point_1.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(pointOfTriangles[pointTriangleIndex].Point_2.X);
                    vertices.push_back(pointOfTriangles[pointTriangleIndex].Point_2.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(pointOfTriangles[pointTriangleIndex].Point_3.X);
                    vertices.push_back(pointOfTriangles[pointTriangleIndex].Point_3.Y);
                    vertices.push_back(0.0f);
                }

                int angle = 0;
                std::float32_t rad = static_cast<std::float32_t>(angle) * std::numbers::pi_v<std::float32_t> / 180.0f;
                std::float32_t x = currentPoint.X + halfThick * std::cos(rad);
                std::float32_t y = currentPoint.Y + halfThick * std::sin(rad);

                LDDrift::VecPos2D PP = {x, y};
                constexpr int angleRad = 360 / 20;
                for (angle = angleRad; angle <= 360; angle += angleRad) {
                    rad = static_cast<std::float32_t>(angle) * std::numbers::pi_v<std::float32_t> / 180.0f;
                    x = currentPoint.X + halfThick * std::cos(rad);
                    y = currentPoint.Y + halfThick * std::sin(rad);

                    vertices.push_back(currentPoint.X);
                    vertices.push_back(currentPoint.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(x);
                    vertices.push_back(y);
                    vertices.push_back(0.0f);
                    vertices.push_back(PP.X);
                    vertices.push_back(PP.Y);
                    vertices.push_back(0.0f);

                    PP = {x, y};
                }
            }
            return vertices;
        }

        [[nodiscard]] std::pmr::vector<std::float32_t> MiterAlgorithm() const {
            std::pmr::vector<std::float32_t> vertices;
            const std::size_t pointCount = shape->GetPointCount();
            const std::pmr::vector<LDDrift::VecPos2D>& points = shape->GetGlobalPoints();
            const std::float32_t thick = shape->GetThickness();
            const std::float32_t halfThick = thick / 2;
            for (std::size_t point = 0; point < pointCount; ++point) {
                const std::size_t previousPointNumber = (point + pointCount - 1) % pointCount;
                const std::size_t currentPointNumber = point;
                const std::size_t nextPointNumber = (point + 1) % pointCount;

                const LDDrift::VecPos2D& previousPoint = points[previousPointNumber];
                const LDDrift::VecPos2D& currentPoint = points[currentPointNumber];
                const LDDrift::VecPos2D& nextPoint = points[nextPointNumber];

                LDDrift::Actors::Line line(currentPoint, nextPoint);
                line.SetThickness(thick);
                line.SetScreenSize(shape->GetScreenSize());
                line.CreateTriangles();

                const std::pmr::vector<LDDrift::Actors::Line::PNT>& pointOfTriangles = line.GetPoints();

                for (std::size_t i = 0; i < 2; ++i) {
                    vertices.push_back(pointOfTriangles[i].Point_1.X);
                    vertices.push_back(pointOfTriangles[i].Point_1.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(pointOfTriangles[i].Point_2.X);
                    vertices.push_back(pointOfTriangles[i].Point_2.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(pointOfTriangles[i].Point_3.X);
                    vertices.push_back(pointOfTriangles[i].Point_3.Y);
                    vertices.push_back(0.0f);
                }
                const LDDrift::VecPos2D distanceOfLine1 = currentPoint - previousPoint;
                const LDDrift::VecPos2D distanceOfLine2 = nextPoint - currentPoint;

                const std::float32_t length1 = std::sqrt(
                    distanceOfLine1.X * distanceOfLine1.X + distanceOfLine1.Y * distanceOfLine1.Y);
                const std::float32_t length2 = std::sqrt(
                    distanceOfLine2.X * distanceOfLine2.X + distanceOfLine2.Y * distanceOfLine2.Y);

                const LDDrift::VecPos2D N1 = LDDrift::VecPos2D{-distanceOfLine1.Y, distanceOfLine1.X} / length1;
                const LDDrift::VecPos2D N2 = LDDrift::VecPos2D{-distanceOfLine2.Y, distanceOfLine2.X} / length2;

                const std::float32_t cross = Cross(distanceOfLine1, distanceOfLine2);

                if (std::abs(cross) <= 1e-6f * length1 * length2)
                    continue;

                const std::float32_t side = cross > 0.0 ? -1.0f : 1.0f;

                const LDDrift::VecPos2D resultPoint1 = currentPoint + (N1 * (halfThick * side));
                const LDDrift::VecPos2D resultPoint2 = currentPoint + (N2 * (halfThick * side));

                const LDDrift::VecPos2D& dir1 = currentPoint - previousPoint;
                const LDDrift::VecPos2D& dir2 = nextPoint - currentPoint;

                LDDrift::VecPos2D p = LineIntersection(resultPoint1, dir1, resultPoint2, dir2);

                vertices.push_back(currentPoint.X);
                vertices.push_back(currentPoint.Y);
                vertices.push_back(0.0f);
                vertices.push_back(resultPoint1.X);
                vertices.push_back(resultPoint1.Y);
                vertices.push_back(0.0f);
                vertices.push_back(resultPoint2.X);
                vertices.push_back(resultPoint2.Y);
                vertices.push_back(0.0f);
                vertices.push_back(resultPoint1.X);
                vertices.push_back(resultPoint1.Y);
                vertices.push_back(0.0f);
                vertices.push_back(resultPoint2.X);
                vertices.push_back(resultPoint2.Y);
                vertices.push_back(0.0f);
                vertices.push_back(p.X);
                vertices.push_back(p.Y);
                vertices.push_back(0.0f);
            }
            return vertices;
        }

        std::pmr::vector<LDDrift::VecPos2D> Vertices;

    public: // functions

        static std::float32_t DotProduct(const VecPos2D& origin, const VecPos2D& b, const VecPos2D& c) {
            return (origin.X - b.X) * (c.X - b.X)
                + (origin.Y - b.Y) * (c.Y - b.Y);
        }

        static std::float32_t DotProduct(const LDDrift::VecPos2D& p1, const LDDrift::VecPos2D& p2) {
            return p1.X * p2.X + p1.Y * p2.Y;
        }

        static std::float32_t Cross(const LDDrift::VecPos2D& vec1, const LDDrift::VecPos2D& vec2) {
            return vec1.X * vec2.Y - vec1.Y * vec2.X;
        }

        static std::float32_t Cross(const VecPos2D& a, const VecPos2D& b, const VecPos2D& c) {
            return (b.X - a.X) * (c.Y - a.Y) -
                (b.Y - a.Y) * (c.X - a.X);
        }

        static std::float32_t SignedArea2(const std::pmr::vector<LDDrift::VecPos2D>& vertices) {
            std::float32_t area = 0.0f;

            for (std::size_t i = 0; i < vertices.size(); ++i) {
                const auto& a = vertices[i];
                const auto& b = vertices[(i + 1) % vertices.size()];

                area += a.X * b.Y - b.X * a.Y;
            }

            return area;
        }

    private:
        void TrianglesForThickShapes(std::pmr::vector<std::float32_t>& vertices) const {
            const std::optional<LDDrift::JoinLineType> joinLineAlg = shape->GetJoinLineAlgorithm();
            if (!joinLineAlg.has_value()) {
                LDDrift::Logger::ErrorLog("Engine", "Triangulation",
                                          Log("Undefined Line Connection Algorithm",
                                              LDDrift::LogType::FindLineJoiningAlgorithmFailed));
                return;
            }
            if (joinLineAlg.value() == LDDrift::JoinLineType::Bevel) {
                vertices = BevelAlgorithm();
                return;
            }
            if (joinLineAlg.value() == LDDrift::JoinLineType::Round) {
                vertices = RoundAlgorithm();
                return;
            }
            if (joinLineAlg.value() == LDDrift::JoinLineType::Miter) {
                vertices = MiterAlgorithm();
                return;
            }
        }

        void TrianglesForConcaveShape(std::pmr::vector<std::float32_t>& vertices) const {
            std::pmr::vector<LDDrift::VecPos2D> points = shape->GetGlobalPoints();
            std::size_t pointCountOfShape = shape->GetPointCount();
            if (pointCountOfShape < 3) {
                throw std::runtime_error("this shape is not available");
            }
            for (std::size_t pointIndex = 0; pointIndex < pointCountOfShape; ++pointIndex) {
                if (points.size() == 3) {
                    vertices.push_back(points[0].X);
                    vertices.push_back(points[0].Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(points[1].X);
                    vertices.push_back(points[1].Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(points[2].X);
                    vertices.push_back(points[2].Y);
                    vertices.push_back(0.0f);
                    break;
                }
                const std::size_t point_A_number = pointIndex == 0 ? pointCountOfShape - 1 : pointIndex - 1;
                const std::size_t point_B_number = pointIndex;
                const std::size_t point_C_number = (pointIndex + 1) % pointCountOfShape;

                const LDDrift::VecPos2D& point_A = points[point_A_number];
                const LDDrift::VecPos2D& point_B = points[point_B_number];
                const LDDrift::VecPos2D& point_C = points[point_C_number];

                if (Cross(point_A, point_B, point_C) <= 0.0f) {
                    continue;
                }
                bool isEar = true;
                for (std::size_t point = 0; point < pointCountOfShape; ++point) {
                    if (point == point_A_number || point == point_B_number || point == point_C_number) {
                        continue;
                    }
                    if (LDDrift::PointHitTesting::pointHitTesting(points[point],
                                                                  std::pmr::vector<LDDrift::VecPos2D>{
                                                                      point_A, point_B, point_C
                                                                  })) {
                        isEar = false;
                        break;
                    }
                }
                if (isEar) {
                    vertices.push_back(point_A.X);
                    vertices.push_back(point_A.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(point_B.X);
                    vertices.push_back(point_B.Y);
                    vertices.push_back(0.0f);
                    vertices.push_back(point_C.X);
                    vertices.push_back(point_C.Y);
                    vertices.push_back(0.0f);
                    points.erase(points.begin() + static_cast<long int>(pointIndex));
                    --pointCountOfShape;
                    --pointIndex;
                }
            }
        }

        void TrianglesForConvexShape(std::pmr::vector<std::float32_t>& vertices) const {
            // get center point position of shape
            LDDrift::VecPos2D CenterPos = {0, 0};
            const std::size_t shapePointNumber = Vertices.size();
            GLB_assert(shapePointNumber != 0)
            for (std::size_t pointNumber = 0; pointNumber < shapePointNumber; ++pointNumber) {
                CenterPos += Vertices[pointNumber];
            }
            CenterPos /= shapePointNumber;
            /////////////////////////////////////////////
            // create triangles
            for (std::size_t pointNumber = 0; pointNumber < shapePointNumber; ++pointNumber) {
                const std::size_t nextPoint = pointNumber == shapePointNumber - 1 ? 0 : pointNumber + 1;
                vertices.push_back(CenterPos.X);
                vertices.push_back(CenterPos.Y);
                vertices.push_back(0.0f);
                vertices.push_back(Vertices[pointNumber].X);
                vertices.push_back(Vertices[pointNumber].Y);
                vertices.push_back(0.0f);
                vertices.push_back(Vertices[nextPoint].X);
                vertices.push_back(Vertices[nextPoint].Y);
                vertices.push_back(0.0f);
            }
        }

    public:
        Triangulation_S() {
            Vertices.reserve(3);
        }

        explicit Triangulation_S(const std::pmr::vector<LDDrift::VecPos2D>& InputVertices) : Vertices(InputVertices) {}

        [[nodiscard]] std::pmr::vector<std::float32_t> CreateTriangles() const {
            const std::size_t pointNumber = Vertices.size();
            CTM_assert(pointNumber != 0, "Vertices for create triangle is empty")
            if (pointNumber < 3) {
                LDDrift::Logger::ErrorLog("Engine", "Triangulation", Log(
                                              "The shape you are attempting to triangulate is either already a triangle or has an invalid number of vertices. Please ensure that the input data is valid before using the function's output.",
                                              LDDrift::LogType::TriangulateFailed));
                return std::pmr::vector<std::float32_t>{0.0f};
            }
            if (pointNumber == 3 && !shape->IsHaveThickness()) {
                std::pmr::vector<std::float32_t> vertices;
                for (std::size_t pointIndex = 0; pointIndex < 3; ++pointIndex) {
                    const LDDrift::VecPos2D& point = shape->GetGlobalPoint(pointIndex);
                    vertices.push_back(point.X);
                    vertices.push_back(point.Y);
                    vertices.push_back(0.0f);
                }
                return vertices;
            }
            if (shape->IsHaveThickness() || !shape->IsFillShape()) {
                std::pmr::vector<std::float32_t> vertices;
                this->TrianglesForThickShapes(vertices);
                return vertices;
            } else {
                if constexpr (std::is_same_v<ShapeType, LDDrift::ActorType::convex>) {
                    std::pmr::vector<std::float32_t> vertices;
                    this->TrianglesForConvexShape(vertices);
                    return vertices;
                } else if constexpr (std::is_same_v<ShapeType, LDDrift::ActorType::concave>) {
                    std::pmr::vector<std::float32_t> vertices;
                    try {
                        this->TrianglesForConcaveShape(vertices);
                    } catch (const std::runtime_error& e) {
                        LDDrift::Logger::ErrorLog("Engine", "Triangulation", Log(
                                                      "The shape you are attempting to triangulate is either already a triangle or has an invalid number of vertices. Please ensure that the input data is valid before using the function's output.",
                                                      LDDrift::LogType::TriangulateFailed));
                    }
                    return vertices;
                } else {
                    LDDrift::Logger::WarningLog("Engine", "Triangulation",
                                                Log(
                                                    "An issue arose in identifying the shape (whether it is convex or concave).",
                                                    LogType::ShapeTypeDetectionFailed));
                    return std::pmr::vector<std::float32_t>{0.0f};
                }
            }
        }

        ~Triangulation_S() = default;
    };
}

#endif
