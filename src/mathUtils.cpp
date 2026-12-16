#include "mathUtils.h"
#include <GL/freeglut.h>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <span>

static double binomialCoefficient(
    std::size_t totalItems, std::size_t chosenItems) {
  if (chosenItems > totalItems) {
    return 0.0;
  }

  if (chosenItems > totalItems - chosenItems) {
    chosenItems = totalItems - chosenItems;
  }

  long double result = 1.0L;
  for (std::size_t factorIndex = 1; factorIndex <= chosenItems; factorIndex++) {
    result *= static_cast<long double>(totalItems - chosenItems + factorIndex);
    result /= static_cast<long double>(factorIndex);
  }
  return static_cast<double>(result);
}

GLfloat bernstein(
    std::size_t polynomialIndex, std::size_t degreeOfCurve, GLfloat parameter) {
  if (polynomialIndex > degreeOfCurve) {
    return 0.0f;
  }

  const double parameterDouble = static_cast<double>(parameter);
  return static_cast<GLfloat>(
      binomialCoefficient(degreeOfCurve, polynomialIndex) *
      std::pow(parameterDouble, static_cast<double>(polynomialIndex)) *
      std::pow(1.0 - parameterDouble,
          static_cast<double>(degreeOfCurve - polynomialIndex)));
}

std::array<GLfloat, 3> evaluateCurveFromBasisWeights3D(
    std::span<const GLfloat> blendingWeights,
    std::span<const std::array<GLfloat, 3>> controlPoints) {
  assert(controlPoints.size() >= blendingWeights.size() &&
         "Control point count is smaller than curve basis weight count.");
  std::array<GLfloat, 3> curvePoint = {0.0f, 0.0f, 0.0f};
  for (std::size_t basisIndex = 0; basisIndex < blendingWeights.size();
      basisIndex++) {
    GLfloat blendingWeight = blendingWeights[basisIndex];
    const std::array<GLfloat, 3> &controlPoint = controlPoints[basisIndex];
    curvePoint[0] += controlPoint[0] * blendingWeight;
    curvePoint[1] += controlPoint[1] * blendingWeight;
    curvePoint[2] += controlPoint[2] * blendingWeight;
  }
  return curvePoint;
}

std::array<GLfloat, 3> evaluateSurfaceFromBasisWeights3D(
    std::span<const GLfloat> columnBlendingWeights,
    std::span<const GLfloat> rowBlendingWeights,
    std::span<const std::array<GLfloat, 3>> controlPoints) {
  const std::size_t columnCount = columnBlendingWeights.size();
  const std::size_t rowCount = rowBlendingWeights.size();
  assert(controlPoints.size() >= rowCount * columnCount &&
         "Control point count is smaller than surface basis grid.");

  std::array<GLfloat, 3> surfacePoint = {0.0f, 0.0f, 0.0f};

  for (std::size_t rowBasisIndex = 0; rowBasisIndex < rowCount;
      rowBasisIndex++) {
    GLfloat rowBlendingWeight = rowBlendingWeights[rowBasisIndex];

    for (std::size_t columnBasisIndex = 0; columnBasisIndex < columnCount;
        columnBasisIndex++) {
      GLfloat weightProduct =
          rowBlendingWeight * columnBlendingWeights[columnBasisIndex];
      const std::array<GLfloat, 3> &controlPoint =
          controlPoints[rowBasisIndex * columnCount + columnBasisIndex];

      surfacePoint[0] += controlPoint[0] * weightProduct;
      surfacePoint[1] += controlPoint[1] * weightProduct;
      surfacePoint[2] += controlPoint[2] * weightProduct;
    }
  }

  return surfacePoint;
}

GLfloat cubicBSplineBasis(std::size_t basisIndex, GLfloat parameter) {
  switch (basisIndex) {
  case 0:
    return (1.0f - parameter) * (1.0f - parameter) * (1.0f - parameter) / 6.0f;
  case 1:
    return (3.0f * parameter * parameter * parameter -
               6.0f * parameter * parameter + 4.0f) /
           6.0f;
  case 2:
    return (-3.0f * parameter * parameter * parameter +
               3.0f * parameter * parameter + 3.0f * parameter + 1.0f) /
           6.0f;
  case 3:
    return parameter * parameter * parameter / 6.0f;
  default:
    std::cerr << "Invalid basis index in cubicBSplineBasis(" << basisIndex
              << ").\n";
    assert(false && "Invalid basis index in cubicBSplineBasis.");
    return 0.0f;
  }
}

void enforceBezierSplinesC1Continuity(
    std::span<std::array<GLfloat, 3>> controlPoints, std::size_t curveDegree,
    std::size_t segmentCount) {
  assert(curveDegree >= 3 &&
         "Bezier splines require degree >= 3 for independent C1 continuity "
         "handles.");
  assert(controlPoints.size() == segmentCount * curveDegree + 1 &&
         "Bezier splines control points size mismatch.");
  for (std::size_t segmentIndex = 1; segmentIndex < segmentCount;
      segmentIndex++) {
    std::size_t connectionPointIndex = segmentIndex * curveDegree;

    controlPoints[connectionPointIndex + 1][0] =
        2.0f * controlPoints[connectionPointIndex][0] -
        controlPoints[connectionPointIndex - 1][0];
    controlPoints[connectionPointIndex + 1][1] =
        2.0f * controlPoints[connectionPointIndex][1] -
        controlPoints[connectionPointIndex - 1][1];
    controlPoints[connectionPointIndex + 1][2] =
        2.0f * controlPoints[connectionPointIndex][2] -
        controlPoints[connectionPointIndex - 1][2];
  }
}
