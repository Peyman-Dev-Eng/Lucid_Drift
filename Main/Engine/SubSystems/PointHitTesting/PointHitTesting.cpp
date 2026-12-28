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

#include "PointHitTesting.h"

bool LDDrift::PointHitTesting::PointInValidRange(
    const LDDrift::VecPos2D& targetPoint,
    const std::pair<LDDrift::VecPos2D, LDDrift::VecPos2D>& pointsOfLine) {
    return (targetPoint.Y > pointsOfLine.first.Y)
        != (targetPoint.Y > pointsOfLine.second.Y);
}

bool LDDrift::PointHitTesting::pointHitTesting(
    const LDDrift::VecPos2D& targetPoint,
    const std::pmr::vector<LDDrift::VecPos2D>& pointsOfTargetShape) {
    const std::size_t shapePointCount = pointsOfTargetShape.size();
    bool pointInsideShape = false;
    for (std::size_t currentPoint = 0; currentPoint < shapePointCount; ++currentPoint) {
        const std::size_t previousPoint = currentPoint == 0 ? shapePointCount - 1 : currentPoint - 1;
        if (!LDDrift::PointHitTesting::PointInValidRange(
            targetPoint, {
                pointsOfTargetShape[currentPoint],
                pointsOfTargetShape[previousPoint]
            })) {
            continue;
        }
        const std::float32_t distanceFromCurrentLinePoints = pointsOfTargetShape[currentPoint].Y - pointsOfTargetShape[
            previousPoint].Y;
        const std::float32_t distanceFromTargetPointToFirstPointOfLine = targetPoint.Y - pointsOfTargetShape[previousPoint].Y;
        const std::float32_t targetPathProgress = distanceFromTargetPointToFirstPointOfLine / distanceFromCurrentLinePoints;

        const std::float32_t xDistanceFromLinePoints = std::abs(
            pointsOfTargetShape[previousPoint].X - pointsOfTargetShape[currentPoint].X);

        if (const std::float32_t intersectionX_Position = pointsOfTargetShape[previousPoint].X + (xDistanceFromLinePoints *
                targetPathProgress);
            targetPoint.X < intersectionX_Position) {
            pointInsideShape = !pointInsideShape;
        }
    }
    return pointInsideShape;
}
