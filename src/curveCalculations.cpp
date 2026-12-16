#include "curveCalculations.h"
#include "config.h"
#include "mathUtils.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <span>
#include <vector>

void calculateBezierSplinesCurvePoints() {
  static const auto basisTable = []() {
    std::array<std::array<GLfloat, BEZIER_SPLINES_CURVE_DEGREE + 1>,
        BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT>
        table;
    for (std::size_t curvePointIndex = 0;
        curvePointIndex < BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      GLfloat parameter =
          static_cast<GLfloat>(curvePointIndex) /
          static_cast<GLfloat>(
              BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1);
      for (std::size_t polynomialIndex = 0;
          polynomialIndex <= BEZIER_SPLINES_CURVE_DEGREE; polynomialIndex++) {
        table[curvePointIndex][polynomialIndex] =
            bernstein(polynomialIndex, BEZIER_SPLINES_CURVE_DEGREE, parameter);
      }
    }
    return table;
  }();

  const std::size_t segmentCount =
      (bezierSplinesControlPoints.size() > 1)
          ? ((bezierSplinesControlPoints.size() - 1) /
                BEZIER_SPLINES_CURVE_DEGREE)
          : 0;
  const std::size_t totalPoints =
      (segmentCount > 0)
          ? (BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT +
                (segmentCount - 1) *
                    (BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1))
          : 0;

  bezierSplinesCurvePoints.clear();
  bezierSplinesCurvePoints.reserve(totalPoints);

  const std::span<const std::array<GLfloat, 3>> controlPointsView(
      bezierSplinesControlPoints);

  for (std::size_t segmentIndex = 0; segmentIndex < segmentCount;
      segmentIndex++) {
    std::span<const std::array<GLfloat, 3>> segmentPoints =
        controlPointsView.subspan(segmentIndex * BEZIER_SPLINES_CURVE_DEGREE,
            BEZIER_SPLINES_CURVE_DEGREE + 1);

    // Avoid redrawing the connection points
    std::size_t startIndex = (segmentIndex == 0) ? 0 : 1;

    for (std::size_t curvePointIndex = startIndex;
        curvePointIndex < BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      bezierSplinesCurvePoints.emplace_back(evaluateCurveFromBasisWeights3D(
          basisTable[curvePointIndex], segmentPoints));
    }
  }
}

void calculateClosedBezierCurveCurvePoints() {
  static const auto basisTable = []() {
    std::array<std::array<GLfloat, CLOSED_BEZIER_CURVE_TOTAL_CONTROL_POINTS>,
        CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE>
        table;
    for (std::size_t curvePointIndex = 0;
        curvePointIndex < CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE;
        curvePointIndex++) {
      GLfloat parameter =
          static_cast<GLfloat>(curvePointIndex) /
          static_cast<GLfloat>(
              CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE - 1);
      for (std::size_t polynomialIndex = 0;
          polynomialIndex <= CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE;
          polynomialIndex++) {
        table[curvePointIndex][polynomialIndex] = bernstein(polynomialIndex,
            CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE, parameter);
      }
    }
    return table;
  }();

  closedBezierCurveCurvePoints.clear();
  if (closedBezierCurveControlPoints.size() ==
      CLOSED_BEZIER_CURVE_TOTAL_CONTROL_POINTS) {
    closedBezierCurveCurvePoints.reserve(
        CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE);
    for (std::size_t curvePointIndex = 0;
        curvePointIndex < CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE;
        curvePointIndex++) {
      closedBezierCurveCurvePoints.emplace_back(evaluateCurveFromBasisWeights3D(
          basisTable[curvePointIndex], closedBezierCurveControlPoints));
    }
  }
}

void calculateBSplinesCurvePoints() {
  static const auto basisTable = []() {
    std::array<std::array<GLfloat, 4>,
        B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT>
        table;
    for (std::size_t curvePointIndex = 0;
        curvePointIndex < B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      GLfloat parameter =
          static_cast<GLfloat>(curvePointIndex) /
          static_cast<GLfloat>(
              B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1);
      for (std::size_t basisIndex = 0; basisIndex < 4; basisIndex++) {
        table[curvePointIndex][basisIndex] =
            cubicBSplineBasis(basisIndex, parameter);
      }
    }
    return table;
  }();

  const std::size_t segmentCount = (bSplinesControlPoints.size() >= 4)
                                       ? (bSplinesControlPoints.size() - 3)
                                       : 0;
  const std::size_t totalPoints =
      (segmentCount > 0)
          ? (B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT +
                (segmentCount - 1) *
                    (B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1))
          : 0;

  bSplinesCurvePoints.clear();
  bSplinesCurvePoints.reserve(totalPoints);

  const std::span<const std::array<GLfloat, 3>> controlPointsView(
      bSplinesControlPoints);

  for (std::size_t segmentIndex = 0; segmentIndex < segmentCount;
      segmentIndex++) {
    std::span<const std::array<GLfloat, 3>> segmentPoints =
        controlPointsView.subspan(segmentIndex, 4);

    std::size_t startIndex = (segmentIndex == 0) ? 0 : 1;

    for (std::size_t curvePointIndex = startIndex;
        curvePointIndex < B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      bSplinesCurvePoints.emplace_back(evaluateCurveFromBasisWeights3D(
          basisTable[curvePointIndex], segmentPoints));
    }
  }
}

void calculateBezierSurfaceSurfacePoints() {
  bezierSurfaceSurfacePoints.clear();
  bezierSurfaceSurfaceColors.clear();
  if (bezierSurfaceControlPoints.size() !=
      BEZIER_SURFACE_TOTAL_CONTROL_POINTS) {
    return;
  }
  const std::size_t totalPoints = BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS *
                                  BEZIER_SURFACE_NUMBER_OF_ROW_POINTS;
  bezierSurfaceSurfacePoints.reserve(totalPoints);
  bezierSurfaceSurfaceColors.reserve(totalPoints);

  static const auto rowBasisTable = []() {
    std::array<std::array<GLfloat, BEZIER_SURFACE_CONTROL_POINT_ROWS>,
        BEZIER_SURFACE_NUMBER_OF_ROW_POINTS>
        table;
    for (std::size_t rowIndex = 0;
        rowIndex < BEZIER_SURFACE_NUMBER_OF_ROW_POINTS; rowIndex++) {
      GLfloat rowParameter =
          static_cast<GLfloat>(rowIndex) /
          static_cast<GLfloat>(BEZIER_SURFACE_NUMBER_OF_ROW_POINTS - 1);
      for (std::size_t rowBasisIndex = 0;
          rowBasisIndex <= BEZIER_SURFACE_ROW_DEGREE; rowBasisIndex++) {
        table[rowIndex][rowBasisIndex] =
            bernstein(rowBasisIndex, BEZIER_SURFACE_ROW_DEGREE, rowParameter);
      }
    }
    return table;
  }();

  static const auto columnBasisTable = []() {
    std::array<std::array<GLfloat, BEZIER_SURFACE_CONTROL_POINT_COLUMNS>,
        BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS>
        table;
    for (std::size_t columnIndex = 0;
        columnIndex < BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS; columnIndex++) {
      GLfloat columnParameter =
          static_cast<GLfloat>(columnIndex) /
          static_cast<GLfloat>(BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS - 1);
      for (std::size_t columnBasisIndex = 0;
          columnBasisIndex <= BEZIER_SURFACE_COLUMN_DEGREE;
          columnBasisIndex++) {
        table[columnIndex][columnBasisIndex] = bernstein(
            columnBasisIndex, BEZIER_SURFACE_COLUMN_DEGREE, columnParameter);
      }
    }
    return table;
  }();

  for (std::size_t rowIndex = 0; rowIndex < BEZIER_SURFACE_NUMBER_OF_ROW_POINTS;
      rowIndex++) {
    const std::span<const GLfloat> rowBlendingWeights = rowBasisTable[rowIndex];

    for (std::size_t columnIndex = 0;
        columnIndex < BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS; columnIndex++) {
      const std::span<const GLfloat> columnBlendingWeights =
          columnBasisTable[columnIndex];

      std::array<GLfloat, 3> surfacePoint =
          evaluateSurfaceFromBasisWeights3D(columnBlendingWeights,
              rowBlendingWeights, bezierSurfaceControlPoints);

      bezierSurfaceSurfacePoints.emplace_back(surfacePoint);
      bezierSurfaceSurfaceColors.emplace_back(computeBrightColor(surfacePoint));
    }
  }
}
