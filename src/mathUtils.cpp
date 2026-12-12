#include "mathUtils.h"
#include <GL/freeglut.h>
#include <array>
#include <cmath>
#include <vector>

double xChooseY(int x, int y) {
  if (x < 0 || y < 0)
    return -1;
  if (y > x)
    return 0;

  if (y > x - y)
    y = x - y;

  long double result = 1.0;
  for (int i = 1; i <= y; i++) {
    result *= (x - y + i);
    result /= i;
  }
  return (double)result;
}

GLfloat bernstein(int polynomialIndex, int degreeOfCurve, GLfloat parameter) {
  if (polynomialIndex < 0 || polynomialIndex > degreeOfCurve)
    return 0.0f;

  return (GLfloat)(xChooseY(degreeOfCurve, polynomialIndex) *
                   std::pow(parameter, polynomialIndex) *
                   std::pow(1.0f - parameter, degreeOfCurve - polynomialIndex));
}

std::array<GLfloat, 3> evaluateBezierCurve3D(GLfloat parameter,
    int degreeOfCurve,
    const std::vector<std::array<GLfloat, 3>> &controlPoints) {
  std::array<GLfloat, 3> p = {0.0f, 0.0f, 0.0f};
  for (int polynomialIndex = 0; polynomialIndex <= degreeOfCurve;
      polynomialIndex++) {
    GLfloat blendingPolynomial =
        bernstein(polynomialIndex, degreeOfCurve, parameter);
    p[0] += controlPoints[polynomialIndex][0] * blendingPolynomial;
    p[1] += controlPoints[polynomialIndex][1] * blendingPolynomial;
    p[2] += controlPoints[polynomialIndex][2] * blendingPolynomial;
  }
  return p;
}

std::array<GLfloat, 3> evaluateBezierSurface3D(GLfloat parameterU,
    GLfloat parameterV, int degreeOfU, int degreeOfV,
    const std::vector<std::array<GLfloat, 3>> &controlPoints) {
  std::array<GLfloat, 3> surfacePoint = {0.0f, 0.0f, 0.0f};

  for (int basisIndexU = 0; basisIndexU <= degreeOfU; basisIndexU++) {
    GLfloat blendingWeightU = bernstein(basisIndexU, degreeOfU, parameterU);

    for (int basisIndexV = 0; basisIndexV <= degreeOfV; basisIndexV++) {
      GLfloat blendingWeightV = bernstein(basisIndexV, degreeOfV, parameterV);

      int controlPointIndex = basisIndexU * (degreeOfV + 1) + basisIndexV;
      const std::array<GLfloat, 3> &controlPoint =
          controlPoints[controlPointIndex];

      surfacePoint[0] += controlPoint[0] * blendingWeightU * blendingWeightV;
      surfacePoint[1] += controlPoint[1] * blendingWeightU * blendingWeightV;
      surfacePoint[2] += controlPoint[2] * blendingWeightU * blendingWeightV;
    }
  }

  return surfacePoint;
}

GLfloat cubicBSplineBasis(int basisIndex, GLfloat parameter) {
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
  }
  return 0.0f;
}

std::array<GLfloat, 3> evaluateCubicBSplineCurve3D(GLfloat parameter,
    const std::vector<std::array<GLfloat, 3>> &controlPoints) {
  std::array<GLfloat, 3> curvePoint = {0.0f, 0.0f, 0.0f};

  for (int basisIndex = 0; basisIndex < 4; basisIndex++) {
    GLfloat blendingWeight = cubicBSplineBasis(basisIndex, parameter);
    const std::array<GLfloat, 3> &controlPoint = controlPoints[basisIndex];

    curvePoint[0] += controlPoint[0] * blendingWeight;
    curvePoint[1] += controlPoint[1] * blendingWeight;
    curvePoint[2] += controlPoint[2] * blendingWeight;
  }

  return curvePoint;
}
