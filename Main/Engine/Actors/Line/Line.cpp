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

#include "Line.h"

LDDrift::Actors::Line::Line() = default;

LDDrift::Actors::Line::Line(const LDDrift::VecPos2D& FPoint, const LDDrift::VecPos2D& SPoint) :
    FirstPoint(FPoint), SecondPoint(SPoint), Thick(1) {}

void LDDrift::Actors::Line::CreateTriangles() {
    if (!Points.empty()) {
        Points.clear();
    }
    const std::float32_t HalfThickness = Thick / 2.0f;
    LDDrift::VecPos2D normal = LDDrift::VecPos2D::NormalLine(FirstPoint, SecondPoint);
    normal *= HalfThickness;
    Points.push_back({
        .Point_1 = FirstPoint - normal, .Point_2 = FirstPoint + normal, .Point_3 = SecondPoint - normal
    });
    Points.push_back({
        .Point_1 = FirstPoint + normal,
        .Point_2 = SecondPoint + normal,
        .Point_3 = SecondPoint - normal
    });
}

std::float32_t LDDrift::Actors::Line::GetThickness() const {
    return Thick;
}

void LDDrift::Actors::Line::SetFirstPoint(const LDDrift::VecPos2D& FPoint) {
    FirstPoint = FPoint;
}

void LDDrift::Actors::Line::SetSecondPoint(const LDDrift::VecPos2D& SPoint) {
    SecondPoint = SPoint;
}

void LDDrift::Actors::Line::SetLineColor(const LDDrift::VecCol& color) {
    lineColor = color;
}

LDDrift::VecPos2D LDDrift::Actors::Line::GetFirstPoint() const {
    return FirstPoint;
}

LDDrift::VecPos2D LDDrift::Actors::Line::GetSecondPoint() const {
    return SecondPoint;
}

const std::pmr::vector<LDDrift::Actors::Line::PNT>& LDDrift::Actors::Line::GetPoints() const {
    return Points;
}

void LDDrift::Actors::Line::SetThickness(const std::float32_t thick) {
    Thick = thick;
}

void LDDrift::Actors::Line::SetScreenSize(const LDDrift::VecPos2D& WindowSize) {
    WidthScreen = static_cast<int>(WindowSize.X);
    HeightScreen = static_cast<int>(WindowSize.Y);
}

const LDDrift::VecCol& LDDrift::Actors::Line::GetColor() const {
    return lineColor;
}

std::pmr::vector<LDDrift::Actors::Line::PNT> LDDrift::Actors::Line::Translate() const {
    const std::float32_t HalfWidth = static_cast<std::float32_t>(WidthScreen) / 2.0f;
    const std::float32_t HalfHeight = static_cast<std::float32_t>(HeightScreen) / 2.0f;
    std::pmr::vector<LDDrift::Actors::Line::PNT> CopyPoints = Points;
    CopyPoints[0].Point_1.X = (CopyPoints[0].Point_1.X - HalfWidth) / HalfWidth;
    CopyPoints[0].Point_1.Y = (CopyPoints[0].Point_1.Y - HalfHeight) / HalfHeight;
    CopyPoints[0].Point_2.X = (CopyPoints[0].Point_2.X - HalfWidth) / HalfWidth;
    CopyPoints[0].Point_2.Y = (CopyPoints[0].Point_2.Y - HalfHeight) / HalfHeight;
    CopyPoints[0].Point_3.X = (CopyPoints[0].Point_3.X - HalfWidth) / HalfWidth;
    CopyPoints[0].Point_3.Y = (CopyPoints[0].Point_3.Y - HalfHeight) / HalfHeight;

    CopyPoints[1].Point_1.X = (CopyPoints[1].Point_1.X - HalfWidth) / HalfWidth;
    CopyPoints[1].Point_1.Y = (CopyPoints[1].Point_1.Y - HalfHeight) / HalfHeight;
    CopyPoints[1].Point_2.X = (CopyPoints[1].Point_2.X - HalfWidth) / HalfWidth;
    CopyPoints[1].Point_2.Y = (CopyPoints[1].Point_2.Y - HalfHeight) / HalfHeight;
    CopyPoints[1].Point_3.X = (CopyPoints[1].Point_3.X - HalfWidth) / HalfWidth;
    CopyPoints[1].Point_3.Y = (CopyPoints[1].Point_3.Y - HalfHeight) / HalfHeight;
    return CopyPoints;
}

LDDrift::Actors::Line::~Line() = default;
