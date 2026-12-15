#include "mathUtils.h"
#include <GL/freeglut.h>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <span>
#include <vector>

double binomialCoefficient(std::size_t totalItems, std::size_t chosenItems) {
  if (chosenItems > totalItems) {
    return 0.0;
  }

  if (chosenItems > totalItems - chosenItems) {
    chosenItems = totalItems - chosenItems;
  }

  long double result = 1.0;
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

std::array<GLfloat, 3> evaluateBezierCurve3D(GLfloat parameter,
    std::size_t degreeOfCurve,
    std::span<const std::array<GLfloat, 3>> controlPoints) {
  assert(controlPoints.size() >= degreeOfCurve + 1 &&
         "Control point count is smaller than Bezier curve degree + 1.");
  std::array<GLfloat, 3> curvePoint = {0.0f, 0.0f, 0.0f};
  for (std::size_t polynomialIndex = 0; polynomialIndex <= degreeOfCurve;
      polynomialIndex++) {
    GLfloat blendingWeight =
        bernstein(polynomialIndex, degreeOfCurve, parameter);
    curvePoint[0] += controlPoints[polynomialIndex][0] * blendingWeight;
    curvePoint[1] += controlPoints[polynomialIndex][1] * blendingWeight;
    curvePoint[2] += controlPoints[polynomialIndex][2] * blendingWeight;
  }
  return curvePoint;
}

std::array<GLfloat, 3> evaluateBezierSurface3DFromBasisWeights(
    std::span<const GLfloat> columnBlendingWeights,
    std::span<const GLfloat> rowBlendingWeights,
    std::span<const std::array<GLfloat, 3>> controlPoints) {
  const std::size_t columnCount = columnBlendingWeights.size();
  const std::size_t rowCount = rowBlendingWeights.size();
  assert(controlPoints.size() >= rowCount * columnCount &&
         "Control point count is smaller than Bezier surface basis grid.");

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

std::array<GLfloat, 3> evaluateBezierSurface3D(GLfloat columnParameter,
    GLfloat rowParameter, std::size_t columnDegree, std::size_t rowDegree,
    std::span<const std::array<GLfloat, 3>> controlPoints) {
  std::vector<GLfloat> rowBlendingWeights(rowDegree + 1);
  for (std::size_t rowBasisIndex = 0; rowBasisIndex <= rowDegree;
      rowBasisIndex++) {
    rowBlendingWeights[rowBasisIndex] =
        bernstein(rowBasisIndex, rowDegree, rowParameter);
  }

  std::vector<GLfloat> columnBlendingWeights(columnDegree + 1);
  for (std::size_t columnBasisIndex = 0; columnBasisIndex <= columnDegree;
      columnBasisIndex++) {
    columnBlendingWeights[columnBasisIndex] =
        bernstein(columnBasisIndex, columnDegree, columnParameter);
  }

  return evaluateBezierSurface3DFromBasisWeights(
      columnBlendingWeights, rowBlendingWeights, controlPoints);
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

std::array<GLfloat, 3> evaluateCubicBSplineCurve3D(
    GLfloat parameter, std::span<const std::array<GLfloat, 3>> controlPoints) {
  assert(controlPoints.size() >= 4 &&
         "Cubic B-spline segment requires at least 4 control points.");
  std::array<GLfloat, 3> curvePoint = {0.0f, 0.0f, 0.0f};

  for (std::size_t basisIndex = 0; basisIndex < 4; basisIndex++) {
    GLfloat blendingWeight = cubicBSplineBasis(basisIndex, parameter);
    const std::array<GLfloat, 3> &controlPoint = controlPoints[basisIndex];

    curvePoint[0] += controlPoint[0] * blendingWeight;
    curvePoint[1] += controlPoint[1] * blendingWeight;
    curvePoint[2] += controlPoint[2] * blendingWeight;
  }

  return curvePoint;
}
