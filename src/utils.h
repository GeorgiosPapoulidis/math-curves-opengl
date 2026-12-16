#pragma once
#include "config.h"
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <optional>
#include <span>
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

std::optional<std::array<double, 3>> projectWorldPointToWindow(
    const std::array<double, 3> &worldPoint,
    const std::array<GLdouble, 16> &modelviewMatrix,
    const std::array<GLdouble, 16> &projectionMatrix = getProjectionMatrix(),
    const std::array<GLint, 4> &viewport = getViewport());

std::optional<std::array<double, 3>> unprojectWindowPointToWorld(
    const std::array<double, 3> &windowPoint,
    const std::array<GLdouble, 16> &modelviewMatrix,
    const std::array<GLdouble, 16> &projectionMatrix = getProjectionMatrix(),
    const std::array<GLint, 4> &viewport = getViewport());

std::optional<std::vector<std::array<double, 3>>> randomizeControlPoints(
    std::size_t pointsNeeded, RandomPointDimensions pointDimensions,
    const std::array<GLdouble, 16> &modelviewMatrix);

std::optional<std::size_t> getProjectedPointClosestToMouse(
    double maximumDistance,
    std::span<const std::array<double, 3>> controlPoints, int windowX,
    int windowY, const std::array<GLdouble, 16> &modelviewMatrix);

std::array<GLfloat, 3> computeBrightColor(const std::array<double, 3> &point);

std::vector<std::array<double, 3>> getBezierSurfaceControlPointsDefaultPoints();

void applyDefaultBezierSurfaceCorners(
    std::span<std::array<double, 3>> controlPoints);

void clearQuestionPointInteraction(QuestionID questionID);

void clearAllPointInteractions();

void clearInputState();
