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
#include <utility>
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

static std::array<std::array<GLfloat, 3>, 4> computeDefaultBezierSurfaceCorners(
    GLfloat viewportWidth, GLfloat viewportHeight,
    GLfloat minimumViewportDimension) {
  return {{
      {-1.5f / 5.0f * viewportWidth, -1.5f / 5.0f * viewportHeight,
          1.5f / 5.0f * minimumViewportDimension},
      {-1.5f / 5.0f * viewportWidth, -1.5f / 5.0f * viewportHeight,
          -1.5f / 5.0f * minimumViewportDimension},
      {1.5f / 5.0f * viewportWidth, -1.5f / 5.0f * viewportHeight,
          1.5f / 5.0f * minimumViewportDimension},
      {1.5f / 5.0f * viewportWidth, -1.5f / 5.0f * viewportHeight,
          -1.5f / 5.0f * minimumViewportDimension},
  }};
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

bool randomizeControlPoints(std::vector<std::array<GLfloat, 3>> &controlPoints,
    std::size_t pointsNeeded, RandomPointDimensions pointDimensions) {
  std::vector<std::array<GLfloat, 3>> newControlPoints(pointsNeeded);

  const std::array<GLdouble, 16> &modelviewMatrix =
      modelviewMatrices[currentQuestionID];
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
    GLdouble worldX, worldY, worldZ;
    if (gluUnProject(windowX, windowY, windowZ, modelviewMatrix.data(),
            projectionMatrix.data(), viewport.data(), &worldX, &worldY,
            &worldZ) == GL_FALSE) {
      std::cerr << "Failed to unproject random control point.\n";
      return false;
    }

    newControlPoints[pointIndex] = {static_cast<GLfloat>(worldX),
        static_cast<GLfloat>(worldY), static_cast<GLfloat>(worldZ)};
  }

  controlPoints = std::move(newControlPoints);
  return true;
}

std::optional<std::size_t> getProjectedPointClosestToMouse(
    double maximumDistance,
    const std::vector<std::array<GLfloat, 3>> &controlPoints, int windowX,
    int windowY) {
  assert(maximumDistance >= 0.0 &&
         "Maximum point selection distance cannot be negative.");
  std::optional<std::size_t> closestPointIndex = std::nullopt;
  double shortestDistanceSquared = maximumDistance * maximumDistance;

  const std::array<GLdouble, 16> &modelviewMatrix =
      modelviewMatrices[currentQuestionID];
  std::array<GLdouble, 16> projectionMatrix = getProjectionMatrix();
  std::array<GLint, 4> viewport = getViewport();

  for (std::size_t controlPointIndex = 0;
      controlPointIndex < controlPoints.size(); controlPointIndex++) {
    GLdouble windowPointProjectionX, windowPointProjectionY,
        windowPointProjectionZ;

    if (gluProject(static_cast<GLdouble>(controlPoints[controlPointIndex][0]),
            static_cast<GLdouble>(controlPoints[controlPointIndex][1]),
            static_cast<GLdouble>(controlPoints[controlPointIndex][2]),
            modelviewMatrix.data(), projectionMatrix.data(), viewport.data(),
            &windowPointProjectionX, &windowPointProjectionY,
            &windowPointProjectionZ) == GL_FALSE) {
      std::cerr << "Failed to project control point while finding closest "
                   "point to mouse.\n";
      return std::nullopt;
    }

    double deltaX = static_cast<double>(windowX) - windowPointProjectionX;
    double deltaY = static_cast<double>(windowY) - windowPointProjectionY;
    double currentDistanceSquared = deltaX * deltaX + deltaY * deltaY;

    if (currentDistanceSquared <= shortestDistanceSquared) {
      shortestDistanceSquared = currentDistanceSquared;
      closestPointIndex = controlPointIndex;
    }
  }

  return closestPointIndex;
}

std::array<GLfloat, 3> computeBrightColor(const std::array<GLfloat, 3> &point) {
  GLfloat pointX = point[0];
  GLfloat pointY = point[1];
  GLfloat pointZ = point[2];

  // Color changes as the point rotates around the Z axis.
  GLfloat hue =
      std::atan2(pointY, pointX) * 180.0f / std::numbers::pi_v<GLfloat>;
  if (hue < 0.0f) {
    hue += 360.0f;
  }

  // Give points at different depths gradually different colors
  hue += pointZ * SURFACE_DEPTH_HUE_MULTIPLIER;

  return hsvToRgb(hue, 1.0f, 1.0f);
}

std::vector<std::array<GLfloat, 3>>
getBezierSurfaceControlPointsDefaultPoints() {
  static_assert(
      BEZIER_SURFACE_COLUMN_DEGREE == 3 && BEZIER_SURFACE_ROW_DEGREE == 3,
      "Update getBezierSurfaceControlPointsDefaultPoints() when changing "
      "Bezier surface degrees.");
  const std::array<GLint, 4> viewport = getViewport();
  GLfloat viewportWidth = static_cast<GLfloat>(viewport[2]);
  GLfloat viewportHeight = static_cast<GLfloat>(viewport[3]);
  GLfloat minimumViewportDimension = std::min(viewportWidth, viewportHeight);
  const std::array<std::array<GLfloat, 3>, 4> corners =
      computeDefaultBezierSurfaceCorners(
          viewportWidth, viewportHeight, minimumViewportDimension);

  return std::vector<std::array<GLfloat, 3>>{
      // Row 0 (low X)
      corners[0],
      {-1.5f / 5.0f * viewportWidth, -0.5f / 5.0f * viewportHeight,
          0.0f / 5.0f * minimumViewportDimension},
      {-1.0f / 5.0f * viewportWidth, 0.5f / 5.0f * viewportHeight,
          -1.0f / 5.0f * minimumViewportDimension},
      corners[1],

      // Row 1
      {-0.5f / 5.0f * viewportWidth, -1.0f / 5.0f * viewportHeight,
          0.5f / 5.0f * minimumViewportDimension},
      {-0.5f / 5.0f * viewportWidth, 0.0f / 5.0f * viewportHeight,
          -0.5f / 5.0f * minimumViewportDimension},
      {0.5f / 5.0f * viewportWidth, 1.0f / 5.0f * viewportHeight,
          0.0f / 5.0f * minimumViewportDimension},
      {-1.0f / 5.0f * viewportWidth, -1.0f / 5.0f * viewportHeight,
          -1.0f / 5.0f * minimumViewportDimension},

      // Row 2
      {0.5f / 5.0f * viewportWidth, -1.0f / 5.0f * viewportHeight,
          -0.5f / 5.0f * minimumViewportDimension},
      {0.5f / 5.0f * viewportWidth, 0.0f / 5.0f * viewportHeight,
          0.5f / 5.0f * minimumViewportDimension},
      {1.0f / 5.0f * viewportWidth, 1.0f / 5.0f * viewportHeight,
          -1.0f / 5.0f * minimumViewportDimension},
      {-1.0f / 5.0f * viewportWidth, 0.0f / 5.0f * viewportHeight,
          0.0f / 5.0f * minimumViewportDimension},

      // Row 3 (high X)
      corners[2],
      {1.5f / 5.0f * viewportWidth, -0.5f / 5.0f * viewportHeight,
          0.0f / 5.0f * minimumViewportDimension},
      {0.5f / 5.0f * viewportWidth, 0.5f / 5.0f * viewportHeight,
          -0.5f / 5.0f * minimumViewportDimension},
      corners[3],
  };
}

void applyDefaultBezierSurfaceCorners(
    std::vector<std::array<GLfloat, 3>> &controlPoints) {
  assert(controlPoints.size() == BEZIER_SURFACE_TOTAL_CONTROL_POINTS &&
         "Bezier surface control points size mismatch.");
  const std::array<GLint, 4> viewport = getViewport();
  GLfloat viewportWidth = static_cast<GLfloat>(viewport[2]);
  GLfloat viewportHeight = static_cast<GLfloat>(viewport[3]);
  GLfloat minimumViewportDimension = std::min(viewportWidth, viewportHeight);
  const std::array<std::array<GLfloat, 3>, 4> corners =
      computeDefaultBezierSurfaceCorners(
          viewportWidth, viewportHeight, minimumViewportDimension);

  for (std::size_t cornerIndex = 0;
      cornerIndex < BEZIER_SURFACE_CORNER_INDICES.size(); cornerIndex++) {
    controlPoints[BEZIER_SURFACE_CORNER_INDICES[cornerIndex]] =
        corners[cornerIndex];
  }
}
