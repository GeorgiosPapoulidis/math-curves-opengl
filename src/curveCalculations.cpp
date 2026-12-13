#include "curveCalculations.h"
#include "config.h"
#include "mathUtils.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <array>
#include <vector>

void calculateBezierSplinesCurvePoints() {
  int segments = (static_cast<int>(bezierSplinesControlPoints.size()) - 1) /
                 BEZIER_SPLINES_CURVE_DEGREE;
  int N = BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
  int totalPoints = N + (segments - 1) * (N - 1);

  bezierSplinesCurvePoints.clear();
  bezierSplinesCurvePoints.reserve(totalPoints);

  for (int part = 0;
      part < (static_cast<int>(bezierSplinesControlPoints.size()) - 1) /
                 BEZIER_SPLINES_CURVE_DEGREE;
      part++) {
    std::vector<std::array<GLfloat, 3>>::const_iterator
        firstCurvePointIterator = bezierSplinesControlPoints.begin() +
                                  (part * BEZIER_SPLINES_CURVE_DEGREE);
    std::vector<std::array<GLfloat, 3>>::const_iterator
        finalCurvePointIterator =
            firstCurvePointIterator + BEZIER_SPLINES_CURVE_DEGREE + 1;
    std::vector<std::array<GLfloat, 3>> segmentPoints(
        firstCurvePointIterator, finalCurvePointIterator);

    // Avoid redrawing the connection points
    int startIndex = (part == 0) ? 0 : 1;

    for (int curvePointIndex = startIndex;
        curvePointIndex < BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      double parameter =
          (double)curvePointIndex /
          (BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1);
      std::array<GLfloat, 3> curvePoint = evaluateBezierCurve3D(
          (GLfloat)parameter, BEZIER_SPLINES_CURVE_DEGREE, segmentPoints);
      bezierSplinesCurvePoints.emplace_back(curvePoint);
    }
  }
}

void calculateClosedBezierCurveCurvePoints() {
  closedBezierCurveCurvePoints.clear();
  if (closedBezierCurveControlPoints.size() ==
      CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE + 1) {
    closedBezierCurveCurvePoints.reserve(
        CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE);
    for (int curvePointIndex = 0;
        curvePointIndex < CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE;
        curvePointIndex++) {
      double parameter = (double)curvePointIndex /
                         (CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE - 1);
      std::array<GLfloat, 3> curvePoint = evaluateBezierCurve3D(
          (GLfloat)parameter, CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE,
          closedBezierCurveControlPoints);
      closedBezierCurveCurvePoints.emplace_back(curvePoint);
    }
  }
}

void calculateBSplinesCurvePoints() {
  int segments =
      std::max(0, static_cast<int>(bSplinesControlPoints.size()) - 3);
  int pointsPerSegment = B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
  int totalPoints = pointsPerSegment + (segments - 1) * (pointsPerSegment - 1);

  bSplinesCurvePoints.clear();
  bSplinesCurvePoints.reserve(totalPoints);

  for (int part = 0;
      part < (static_cast<int>(bSplinesControlPoints.size()) - 3); part++) {
    std::vector<std::array<GLfloat, 3>>::const_iterator
        firstCurvePointIterator = bSplinesControlPoints.begin() + part;
    std::vector<std::array<GLfloat, 3>>::const_iterator
        finalCurvePointIterator = firstCurvePointIterator + 4;

    std::vector<std::array<GLfloat, 3>> segmentPoints(
        firstCurvePointIterator, finalCurvePointIterator);

    int startIndex = (part == 0) ? 0 : 1;

    for (int curvePointIndex = startIndex;
        curvePointIndex < B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      double parameter = (double)curvePointIndex /
                         (B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1);
      std::array<GLfloat, 3> curvePoint =
          evaluateCubicBSplineCurve3D((GLfloat)parameter, segmentPoints);
      bSplinesCurvePoints.emplace_back(curvePoint);
    }
  }
}

void calculateBezierSurfaceCurvePoints() {
  bezierSurfaceCurvePoints.clear();
  int totalPoints = BEZIER_SURFACE_WIDTH_POINTS * BEZIER_SURFACE_HEIGHT_POINTS;
  bezierSurfaceCurvePoints.reserve(totalPoints);

  for (int j = 0; j < BEZIER_SURFACE_HEIGHT_POINTS; j++) {
    GLfloat v = (GLfloat)j / (GLfloat)(BEZIER_SURFACE_HEIGHT_POINTS - 1);

    for (int i = 0; i < BEZIER_SURFACE_WIDTH_POINTS; i++) {
      GLfloat u = (GLfloat)i / (GLfloat)(BEZIER_SURFACE_WIDTH_POINTS - 1);

      std::array<GLfloat, 3> surfacePoint =
          evaluateBezierSurface3D(u, v, BEZIER_SURFACE_DEGREE_OF_U_PARAMETER,
              BEZIER_SURFACE_DEGREE_OF_V_PARAMETER, bezierSurfaceControlPoints);

      bezierSurfaceCurvePoints.push_back(surfacePoint);
    }
  }
}
