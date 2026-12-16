#include "utils.h"
#include "config.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <numbers>
#include <optional>
#include <span>
#include <vector>

static std::array<GLfloat, 3> hsvToRgb(
    GLfloat hue, GLfloat saturation, GLfloat value) {
  hue = std::fmod(hue, 360.0f);
  if (hue < 0.0f) {
    hue += 360.0f;
  }

  GLfloat chroma = value * saturation;
  GLfloat secondLargestComponent =
      chroma * (1.0f - std::fabs(std::fmod(hue / 60.0f, 2.0f) - 1.0f));
  GLfloat brightnessOffset = value - chroma;

  GLfloat redPrime;
  GLfloat greenPrime;
  GLfloat bluePrime;

  if (hue < 60.0f) {
    redPrime = chroma;
    greenPrime = secondLargestComponent;
    bluePrime = 0.0f;
  } else if (hue < 120.0f) {
    redPrime = secondLargestComponent;
    greenPrime = chroma;
    bluePrime = 0.0f;
  } else if (hue < 180.0f) {
    redPrime = 0.0f;
    greenPrime = chroma;
    bluePrime = secondLargestComponent;
  } else if (hue < 240.0f) {
    redPrime = 0.0f;
    greenPrime = secondLargestComponent;
    bluePrime = chroma;
  } else if (hue < 300.0f) {
    redPrime = secondLargestComponent;
    greenPrime = 0.0f;
    bluePrime = chroma;
  } else {
    redPrime = chroma;
    greenPrime = 0.0f;
    bluePrime = secondLargestComponent;
  }

  return {redPrime + brightnessOffset, greenPrime + brightnessOffset,
      bluePrime + brightnessOffset};
}

static std::array<double, 3> scaleSurfacePointByViewport(
    const std::array<double, 3> &ratios, double viewportWidth,
    double viewportHeight, double minimumViewportDimension) {
  return {ratios[0] * viewportWidth, ratios[1] * viewportHeight,
      ratios[2] * minimumViewportDimension};
}

void windowResized(int newWidth, int newHeight) {
  if (newWidth <= 0 || newHeight <= 0) {
    return;
  }

  glViewport(0, 0, newWidth, newHeight);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  double halfWidth = newWidth / 2.0;
  double halfHeight = newHeight / 2.0;
  double halfDepth = std::max(halfWidth, halfHeight);

  glOrtho(
      -halfWidth, halfWidth, -halfHeight, halfHeight, -halfDepth, halfDepth);
}

std::optional<std::array<double, 3>> projectWorldPointToWindow(
    const std::array<double, 3> &worldPoint,
    const std::array<GLdouble, 16> &modelviewMatrix,
    const std::array<GLdouble, 16> &projectionMatrix,
    const std::array<GLint, 4> &viewport) {
  GLdouble windowX, windowY, windowZ;
  if (gluProject(worldPoint[0], worldPoint[1], worldPoint[2],
          modelviewMatrix.data(), projectionMatrix.data(), viewport.data(),
          &windowX, &windowY, &windowZ) == GL_FALSE) {
    std::cerr << "Failed to project world point to window.\n";
    return std::nullopt;
  }

  return std::array<double, 3>{windowX, windowY, windowZ};
}

std::optional<std::array<double, 3>> unprojectWindowPointToWorld(
    const std::array<double, 3> &windowPoint,
    const std::array<GLdouble, 16> &modelviewMatrix,
    const std::array<GLdouble, 16> &projectionMatrix,
    const std::array<GLint, 4> &viewport) {
  GLdouble worldX, worldY, worldZ;
  if (gluUnProject(windowPoint[0], windowPoint[1], windowPoint[2],
          modelviewMatrix.data(), projectionMatrix.data(), viewport.data(),
          &worldX, &worldY, &worldZ) == GL_FALSE) {
    std::cerr << "Failed to unproject window point to world.\n";
    return std::nullopt;
  }

  return std::array<double, 3>{worldX, worldY, worldZ};
}

std::optional<std::vector<std::array<double, 3>>> randomizeControlPoints(
    std::size_t pointsNeeded, RandomPointDimensions pointDimensions,
    const std::array<GLdouble, 16> &modelviewMatrix) {
  std::vector<std::array<double, 3>> newControlPoints(pointsNeeded);

  std::array<GLdouble, 16> projectionMatrix = getProjectionMatrix();
  std::array<GLint, 4> viewport = getViewport();

  for (std::size_t pointIndex = 0; pointIndex < pointsNeeded; pointIndex++) {
    // Get random point that is inside the visible area
    GLdouble randomPercentWithMarginX =
        RANDOM_POINT_VIEWPORT_MARGIN +
        (globalNormalizedDoubleDistribution(globalRNG) *
            RANDOM_POINT_VIEWPORT_SPAN);
    GLdouble randomPercentWithMarginY =
        RANDOM_POINT_VIEWPORT_MARGIN +
        (globalNormalizedDoubleDistribution(globalRNG) *
            RANDOM_POINT_VIEWPORT_SPAN);
    GLdouble randomPercentWithMarginZ =
        RANDOM_POINT_VIEWPORT_MARGIN +
        (globalNormalizedDoubleDistribution(globalRNG) *
            RANDOM_POINT_VIEWPORT_SPAN);

    GLdouble windowX = viewport[0] + (randomPercentWithMarginX * viewport[2]);
    GLdouble windowY = viewport[1] + (randomPercentWithMarginY * viewport[3]);
    GLdouble windowZ = randomPercentWithMarginZ;

    if (pointDimensions == RandomPointDimensions::TWO_D) {
      windowZ = 0.5;
    }

    // Translate the random point from the camera space to the world space
    std::optional<std::array<double, 3>> worldPoint =
        unprojectWindowPointToWorld({windowX, windowY, windowZ},
            modelviewMatrix, projectionMatrix, viewport);
    if (!worldPoint.has_value()) {
      return std::nullopt;
    }

    newControlPoints[pointIndex] = worldPoint.value();
  }

  return newControlPoints;
}

std::optional<std::size_t> getProjectedPointClosestToMouse(
    double maximumDistance,
    std::span<const std::array<double, 3>> controlPoints, int windowX,
    int windowY, const std::array<GLdouble, 16> &modelviewMatrix) {
  assert(maximumDistance >= 0.0 &&
         "Maximum point selection distance cannot be negative.");
  std::optional<std::size_t> closestPointIndex = std::nullopt;
  double shortestDistanceSquared = maximumDistance * maximumDistance;

  std::array<GLdouble, 16> projectionMatrix = getProjectionMatrix();
  std::array<GLint, 4> viewport = getViewport();

  for (std::size_t controlPointIndex = 0;
      controlPointIndex < controlPoints.size(); controlPointIndex++) {
    std::optional<std::array<double, 3>> projectedPoint =
        projectWorldPointToWindow(controlPoints[controlPointIndex],
            modelviewMatrix, projectionMatrix, viewport);
    if (!projectedPoint.has_value()) {
      return std::nullopt;
    }

    double deltaX = static_cast<double>(windowX) - projectedPoint.value()[0];
    double deltaY = static_cast<double>(windowY) - projectedPoint.value()[1];
    double currentDistanceSquared = deltaX * deltaX + deltaY * deltaY;

    if (currentDistanceSquared <= shortestDistanceSquared) {
      shortestDistanceSquared = currentDistanceSquared;
      closestPointIndex = controlPointIndex;
    }
  }

  return closestPointIndex;
}

std::array<GLfloat, 3> computeBrightColor(const std::array<double, 3> &point) {
  double pointX = point[0];
  double pointY = point[1];
  double pointZ = point[2];

  // Color changes as the point rotates around the Z axis.
  double hue = std::atan2(pointY, pointX) * 180.0 / std::numbers::pi;
  if (hue < 0.0) {
    hue += 360.0;
  }

  // Give points at different depths gradually different colors
  hue += pointZ * SURFACE_DEPTH_HUE_MULTIPLIER;

  return hsvToRgb(static_cast<GLfloat>(hue), 1.0f, 1.0f);
}

std::vector<std::array<double, 3>>
getBezierSurfaceControlPointsDefaultPoints() {
  const std::array<GLint, 4> viewport = getViewport();
  double viewportWidth = static_cast<double>(viewport[2]);
  double viewportHeight = static_cast<double>(viewport[3]);
  double minimumViewportDimension = std::min(viewportWidth, viewportHeight);

  std::vector<std::array<double, 3>> defaultPoints;
  defaultPoints.reserve(BEZIER_SURFACE_TOTAL_CONTROL_POINTS);
  for (const std::array<double, 3> &ratios :
      BEZIER_SURFACE_DEFAULT_CONTROL_POINT_VIEWPORT_RATIOS) {
    defaultPoints.emplace_back(scaleSurfacePointByViewport(
        ratios, viewportWidth, viewportHeight, minimumViewportDimension));
  }
  return defaultPoints;
}

void applyDefaultBezierSurfaceCorners(
    std::span<std::array<double, 3>> controlPoints) {
  assert(controlPoints.size() == BEZIER_SURFACE_TOTAL_CONTROL_POINTS &&
         "Bezier surface control points size mismatch.");
  const std::array<GLint, 4> viewport = getViewport();
  double viewportWidth = static_cast<double>(viewport[2]);
  double viewportHeight = static_cast<double>(viewport[3]);
  double minimumViewportDimension = std::min(viewportWidth, viewportHeight);

  for (std::size_t cornerIndex : BEZIER_SURFACE_CORNER_INDICES) {
    controlPoints[cornerIndex] = scaleSurfacePointByViewport(
        BEZIER_SURFACE_DEFAULT_CONTROL_POINT_VIEWPORT_RATIOS[cornerIndex],
        viewportWidth, viewportHeight, minimumViewportDimension);
  }
}

void clearQuestionPointInteraction(QuestionID questionID) {
  switch (questionID) {
  case BEZIER_SPLINES_QUESTION_ID:
    bezierSplinesSelectedPointIndex.reset();
    bezierSplinesCreatingNewPoint = false;
    break;
  case CLOSED_BEZIER_CURVE_QUESTION_ID:
    closedBezierCurveSelectedPointIndex.reset();
    closedBezierCurveCreatingNewPoint = false;
    break;
  case B_SPLINES_QUESTION_ID:
    bSplinesSelectedPointIndex.reset();
    bSplinesCreatingNewPoint = false;
    break;
  case BEZIER_SURFACE_QUESTION_ID:
    break;
  default:
    std::cerr << "Invalid question ID for clearing point interaction.\n";
    break;
  }
}

void clearAllPointInteractions() {
  bezierSplinesSelectedPointIndex.reset();
  bezierSplinesCreatingNewPoint = false;
  closedBezierCurveSelectedPointIndex.reset();
  closedBezierCurveCreatingNewPoint = false;
  bSplinesSelectedPointIndex.reset();
  bSplinesCreatingNewPoint = false;
}

void clearInputState() {
  leftMouseButtonHeldDown = false;
  zKeyHeldDown = false;
  leftShiftKeyHeldDown = false;
  rightShiftKeyHeldDown = false;
  leftCtrlKeyHeldDown = false;
  rightCtrlKeyHeldDown = false;
  keyboardModifiers = 0;

  clearAllPointInteractions();
}
