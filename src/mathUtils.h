#pragma once
#include <array>
#include <cstddef>
#include <span>

double bernstein(
    std::size_t polynomialIndex, std::size_t degreeOfCurve, double parameter);

std::array<double, 3> evaluateCurveFromBasisWeights3D(
    std::span<const double> blendingWeights,
    std::span<const std::array<double, 3>> controlPoints);

std::array<double, 3> evaluateSurfaceFromBasisWeights3D(
    std::span<const double> columnBlendingWeights,
    std::span<const double> rowBlendingWeights,
    std::span<const std::array<double, 3>> controlPoints);

double cubicBSplineBasis(std::size_t basisIndex, double parameter);

void enforceBezierSplinesC1Continuity(
    std::span<std::array<double, 3>> controlPoints, std::size_t curveDegree,
    std::size_t segmentCount);
