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

#ifndef LUCID_DRIFT_SHAPE_H
#define LUCID_DRIFT_SHAPE_H
#include <vector>
#include <VecPos2D.h>
#include <VecCol.h>
#include <Angle.h>
#include <codecvt>
#include <ShapeData.h>
#include <numeric>
#include <stdfloat>

namespace LDDrift::ActorType
{
    class NONE_TYPE {};

    class convex {};

    class concave {};
}

namespace LDDrift
{
    class Transformer;
}

namespace LDDrift::Actors
{
    enum class Dir : uint
    {
        UP, DOWN,
        LEFT, RIGHT
    };

    /**
     * Shape class represents a geometric shape with various properties and operations.
     *
     * @class Shape
     * @brief A base class for representing and manipulating geometric shapes.
     *
     * This class provides a framework for defining and manipulating geometric shapes.
     * It includes properties such as points, colors, position, speed, and other attributes.
     * Shapes can be moved, rotated, and rebuilt.
     *
     * @note This is an abstract base class and should not be instantiated directly.
     * Derived classes should implement the Rebuild method to create the specific shape.
     *
     * @see LDDrift::VecPos2D, LDDrift::VecCol, LDDrift::Angle
     */
    class Shape
    {
    private:
        std::optional<LDDrift::JoinLineType> joinLineAlgorithm;
        LDDrift::VecPos2D screenSize;
        LDDrift::VecPos2D OriginalPosition;
        std::pmr::vector<LDDrift::VecPos2D> Points;
        std::pmr::vector<LDDrift::VecCol> ColorOfPoints;
        uint PointCount;
        std::float32_t Speed;
        std::float32_t SpeedNDC_X;
        std::float32_t SpeedNDC_Y;
        bool FillShape;
        std::float32_t Thickness;
        bool HaveThickness;
        bool isConvex = false;
        bool isConcave = false;

    protected: // private functions
        void MoveUp();
        void MoveDown();
        void MoveLeft();
        void MoveRight();

    public:
        template <typename TYPE_>
        void SetType() {
            if constexpr (std::is_same_v<TYPE_, LDDrift::ActorType::convex>) {
                isConvex = true;
                isConcave = false;
            } else if (std::is_same_v<TYPE_, LDDrift::ActorType::concave>) {
                isConvex = false;
                isConcave = true;
            }
        }

        Shape();
        [[nodiscard]] const std::pmr::vector<VecPos2D>& GetGlobalPoints() const;
        [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> GetNDC_Points() const;
        void SetPointCount(std::size_t point_count);
        [[nodiscard]] std::size_t GetPointCount() const;
        void SetPoint(std::size_t point_index, const LDDrift::VecPos2D& pos);
        [[nodiscard]] const LDDrift::VecPos2D& GetGlobalPoint(std::size_t point_index) const;
        [[nodiscard]] LDDrift::VecPos2D GetNDC_Point(std::size_t point_index) const;
        [[nodiscard]] std::float32_t GetSpeed() const;
        [[nodiscard]] std::float32_t GetSpeedNDC_X() const;
        [[nodiscard]] std::float32_t GetSpeedNDC_Y() const;
        virtual void Move(Dir direction);
        virtual void Rotate(const Angle& angle);
        void SetSpeed(std::float32_t spd);
        void SetOriginalPosition(const LDDrift::VecPos2D& pos);
        void SetOriginalPositionToCenter();
        [[nodiscard]] LDDrift::VecPos2D GetOriginalPosition_NDC() const;
        [[nodiscard]] const LDDrift::VecPos2D& GetOriginalPosition_global() const;
        [[nodiscard]] LDDrift::VecPos2D GetOriginalPositionToCenter_global() const;
        void SetPointColor(uint point_index, const LDDrift::VecCol& color);
        [[nodiscard]] const LDDrift::VecCol& GetPointColor(std::size_t point_index) const;
        [[nodiscard]] const std::pmr::vector<LDDrift::VecCol>& GetColorOfPoints() const;
        [[nodiscard]] std::optional<LDDrift::JoinLineType> GetJoinLineAlgorithm() const;
        void ResetPointCount();
        void ResetPoints();
        void ResetColorOfPoints();
        void ResetOriginalPosition();
        void SetFillColor(bool IsFillShape);
        void SetJoinLineAlgorithm(LDDrift::JoinLineType _joinLineAlgorithm);
        void SetThickness(std::float32_t thickness);
        void SetScreenSize(const LDDrift::VecPos2D& size);
        void SetAllPointsColor(const LDDrift::VecCol& targetColor);
        [[nodiscard]] bool IsFillShape() const;
        [[nodiscard]] bool IsHaveThickness() const;
        [[nodiscard]] std::float32_t GetThickness() const;
        [[nodiscard]] std::pmr::vector<LDDrift::VecPos2D> TransformPoints() const;
        [[nodiscard]] virtual LDDrift::VecCol CalculateAverageVertexColor() = 0;
        [[nodiscard]] LDDrift::VecPos2D CalculateAveragePointPosition() const;
        virtual void Rebuild() = 0;
        virtual void Rebuild(int width, int height) = 0;
        virtual ~Shape();
        bool ShapeIsConvex();
        bool ShapeIsConcave();
        [[nodiscard]] const LDDrift::VecPos2D& GetScreenSize() const;
    };
}

#endif
