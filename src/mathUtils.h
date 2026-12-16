#pragma once
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <span>

GLfloat bernstein(
    std::size_t polynomialIndex, std::size_t degreeOfCurve, GLfloat parameter);

std::array<GLfloat, 3> evaluateCurveFromBasisWeights3D(
    std::span<const GLfloat> blendingWeights,
    std::span<const std::array<GLfloat, 3>> controlPoints);

std::array<GLfloat, 3> evaluateSurfaceFromBasisWeights3D(
    std::span<const GLfloat> columnBlendingWeights,
    std::span<const GLfloat> rowBlendingWeights,
    std::span<const std::array<GLfloat, 3>> controlPoints);

GLfloat cubicBSplineBasis(std::size_t basisIndex, GLfloat parameter);

void enforceBezierSplinesC1Continuity(
    std::span<std::array<GLfloat, 3>> controlPoints, std::size_t curveDegree,
    std::size_t segmentCount);
