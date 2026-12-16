#include "curveCalculations.h"
#include "config.h"
#include "mathUtils.h"
#include "utils.h"
#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

std::optional<std::vector<std::array<double, 3>>>
calculateBezierSplinesCurvePoints(
    std::span<const std::array<double, 3>> controlPoints) {
  static const auto basisTable = []() {
    std::array<std::array<double, BEZIER_SPLINES_CURVE_DEGREE + 1>,
        BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT>
        table;
    for (std::size_t curvePointIndex = 0;
        curvePointIndex < BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      double parameter =
          static_cast<double>(curvePointIndex) /
          static_cast<double>(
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
      (controlPoints.size() > 1)
          ? ((controlPoints.size() - 1) / BEZIER_SPLINES_CURVE_DEGREE)
          : 0;
  if (segmentCount == 0) {
    return std::nullopt;
  }

  const std::size_t totalPoints =
      BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT +
      (segmentCount - 1) *
          (BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1);

  std::vector<std::array<double, 3>> curvePoints;
  curvePoints.reserve(totalPoints);

  for (std::size_t segmentIndex = 0; segmentIndex < segmentCount;
      segmentIndex++) {
    std::span<const std::array<double, 3>> segmentPoints =
        controlPoints.subspan(segmentIndex * BEZIER_SPLINES_CURVE_DEGREE,
            BEZIER_SPLINES_CURVE_DEGREE + 1);

    // Avoid redrawing the connection points
    std::size_t startIndex = (segmentIndex == 0) ? 0 : 1;

    for (std::size_t curvePointIndex = startIndex;
        curvePointIndex < BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      curvePoints.emplace_back(evaluateCurveFromBasisWeights3D(
          basisTable[curvePointIndex], segmentPoints));
    }
  }

  return curvePoints;
}

std::optional<std::vector<std::array<double, 3>>>
calculateClosedBezierCurveCurvePoints(
    std::span<const std::array<double, 3>> controlPoints) {
  static const auto basisTable = []() {
    std::array<std::array<double, CLOSED_BEZIER_CURVE_TOTAL_CONTROL_POINTS>,
        CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE>
        table;
    for (std::size_t curvePointIndex = 0;
        curvePointIndex < CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE;
        curvePointIndex++) {
      double parameter =
          static_cast<double>(curvePointIndex) /
          static_cast<double>(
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

  if (controlPoints.size() != CLOSED_BEZIER_CURVE_TOTAL_CONTROL_POINTS) {
    return std::nullopt;
  }

  std::vector<std::array<double, 3>> curvePoints;
  curvePoints.reserve(CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE);
  for (std::size_t curvePointIndex = 0;
      curvePointIndex < CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE;
      curvePointIndex++) {
    curvePoints.emplace_back(evaluateCurveFromBasisWeights3D(
        basisTable[curvePointIndex], controlPoints));
  }

  return curvePoints;
}

std::optional<std::vector<std::array<double, 3>>> calculateBSplinesCurvePoints(
    std::span<const std::array<double, 3>> controlPoints) {
  static const auto basisTable = []() {
    std::array<std::array<double, 4>,
        B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT>
        table;
    for (std::size_t curvePointIndex = 0;
        curvePointIndex < B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      double parameter = static_cast<double>(curvePointIndex) /
                         static_cast<double>(
                             B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1);
      for (std::size_t basisIndex = 0; basisIndex < 4; basisIndex++) {
        table[curvePointIndex][basisIndex] =
            cubicBSplineBasis(basisIndex, parameter);
      }
    }
    return table;
  }();

  const std::size_t segmentCount =
      (controlPoints.size() >= 4) ? (controlPoints.size() - 3) : 0;
  if (segmentCount == 0) {
    return std::nullopt;
  }

  const std::size_t totalPoints =
      B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT +
      (segmentCount - 1) * (B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT - 1);

  std::vector<std::array<double, 3>> curvePoints;
  curvePoints.reserve(totalPoints);

  for (std::size_t segmentIndex = 0; segmentIndex < segmentCount;
      segmentIndex++) {
    std::span<const std::array<double, 3>> segmentPoints =
        controlPoints.subspan(segmentIndex, 4);

    std::size_t startIndex = (segmentIndex == 0) ? 0 : 1;

    for (std::size_t curvePointIndex = startIndex;
        curvePointIndex < B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT;
        curvePointIndex++) {
      curvePoints.emplace_back(evaluateCurveFromBasisWeights3D(
          basisTable[curvePointIndex], segmentPoints));
    }
  }

  return curvePoints;
}

std::optional<BezierSurfaceData> calculateBezierSurfaceSurfacePoints(
    std::span<const std::array<double, 3>> controlPoints) {
  if (controlPoints.size() != BEZIER_SURFACE_TOTAL_CONTROL_POINTS) {
    return std::nullopt;
  }

  const std::size_t totalPoints = BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS *
                                  BEZIER_SURFACE_NUMBER_OF_ROW_POINTS;
  BezierSurfaceData surfaceData;
  surfaceData.points.reserve(totalPoints);
  surfaceData.colors.reserve(totalPoints);

  static const auto rowBasisTable = []() {
    std::array<std::array<double, BEZIER_SURFACE_CONTROL_POINT_ROWS>,
        BEZIER_SURFACE_NUMBER_OF_ROW_POINTS>
        table;
    for (std::size_t rowIndex = 0;
        rowIndex < BEZIER_SURFACE_NUMBER_OF_ROW_POINTS; rowIndex++) {
      double rowParameter =
          static_cast<double>(rowIndex) /
          static_cast<double>(BEZIER_SURFACE_NUMBER_OF_ROW_POINTS - 1);
      for (std::size_t rowBasisIndex = 0;
          rowBasisIndex <= BEZIER_SURFACE_ROW_DEGREE; rowBasisIndex++) {
        table[rowIndex][rowBasisIndex] =
            bernstein(rowBasisIndex, BEZIER_SURFACE_ROW_DEGREE, rowParameter);
      }
    }
    return table;
  }();

  static const auto columnBasisTable = []() {
    std::array<std::array<double, BEZIER_SURFACE_CONTROL_POINT_COLUMNS>,
        BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS>
        table;
    for (std::size_t columnIndex = 0;
        columnIndex < BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS; columnIndex++) {
      double columnParameter =
          static_cast<double>(columnIndex) /
          static_cast<double>(BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS - 1);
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
    const std::span<const double> rowBlendingWeights = rowBasisTable[rowIndex];

    for (std::size_t columnIndex = 0;
        columnIndex < BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS; columnIndex++) {
      const std::span<const double> columnBlendingWeights =
          columnBasisTable[columnIndex];

      std::array<double, 3> surfacePoint = evaluateSurfaceFromBasisWeights3D(
          columnBlendingWeights, rowBlendingWeights, controlPoints);

      surfaceData.points.emplace_back(surfacePoint);
      surfaceData.colors.emplace_back(computeBrightColor(surfacePoint));
    }
  }

  return surfaceData;
}
