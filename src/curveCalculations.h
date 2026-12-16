#pragma once
#include <GL/freeglut.h>
#include <array>
#include <optional>
#include <span>
#include <vector>

struct BezierSurfaceData {
  std::vector<std::array<double, 3>> points;
  std::vector<std::array<GLfloat, 3>> colors;
};

std::optional<std::vector<std::array<double, 3>>>
calculateBezierSplinesCurvePoints(
    std::span<const std::array<double, 3>> controlPoints);

std::optional<std::vector<std::array<double, 3>>>
calculateClosedBezierCurveCurvePoints(
    std::span<const std::array<double, 3>> controlPoints);

std::optional<std::vector<std::array<double, 3>>> calculateBSplinesCurvePoints(
    std::span<const std::array<double, 3>> controlPoints);

std::optional<BezierSurfaceData> calculateBezierSurfaceSurfacePoints(
    std::span<const std::array<double, 3>> controlPoints);
