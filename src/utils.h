#pragma once
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <optional>
#include <vector>

enum class RandomPointDimensions { TWO_D, THREE_D };

inline std::array<GLint, 4> getViewport() {
  std::array<GLint, 4> viewport;
  glGetIntegerv(GL_VIEWPORT, viewport.data());
  return viewport;
}

inline std::array<GLdouble, 16> getProjectionMatrix() {
  std::array<GLdouble, 16> matrix;
  glGetDoublev(GL_PROJECTION_MATRIX, matrix.data());
  return matrix;
}

void windowResized(int newWidth, int newHeight);

bool randomizeControlPoints(std::vector<std::array<GLfloat, 3>> &controlPoints,
    std::size_t pointsNeeded, RandomPointDimensions pointDimensions);

std::optional<std::size_t> getProjectedPointClosestToMouse(
    double maximumDistance,
    const std::vector<std::array<GLfloat, 3>> &controlPoints, int windowX,
    int windowY);

std::array<GLfloat, 3> computeBrightColor(const std::array<GLfloat, 3> &point);

std::vector<std::array<GLfloat, 3>>
getBezierSurfaceControlPointsDefaultPoints();

void applyDefaultBezierSurfaceCorners(
    std::vector<std::array<GLfloat, 3>> &controlPoints);
