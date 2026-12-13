#include "utils.h"
#include "config.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

void initModelviewMatrices() {
  for (int questionID : allQuestionIDs) {
    modelviewMatricesMap[questionID] = identityMatrixGLdouble;
    modelviewOldMatricesMap[questionID] = identityMatrixGLdouble;
  }
}

void windowResized(int newWidth, int newHeight) {
  glViewport(0, 0, newWidth, newHeight);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  double halfWidth = newWidth / 2.0;
  double halfHeight = newHeight / 2.0;

  glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight,
      -std::max(newWidth, newHeight) / 2.0f,
      std::max(newWidth, newHeight) / 2.0f);
}

void randomizeVectorValues(std::vector<std::array<GLfloat, 3>> &controlPoints,
    size_t pointsNeeded, int dimensionsOfCurve) {
  controlPoints.resize(pointsNeeded);

  std::array<GLdouble, 16> modelviewMatrix =
      modelviewMatricesMap[currentQuestionID];
  std::array<GLdouble, 16> projectionMatrix = getProjectionMatrix();
  std::array<GLint, 4> viewport = getViewport();

  for (size_t i = 0; i < pointsNeeded; i++) {
    // Get random point that is inside the visible area
    GLdouble randomPercentWithMarginX =
        0.2 + (globalNormalizedGLfloatDistribution(globalRNG) * 0.6);
    GLdouble randomPercentWithMarginY =
        0.2 + (globalNormalizedGLfloatDistribution(globalRNG) * 0.6);
    GLdouble randomPercentWithMarginZ =
        0.2 + (globalNormalizedGLfloatDistribution(globalRNG) * 0.6);

    GLdouble windowX = viewport[0] + (randomPercentWithMarginX * viewport[2]);
    GLdouble windowY = viewport[1] + (randomPercentWithMarginY * viewport[3]);
    GLdouble windowZ = randomPercentWithMarginZ;

    if (dimensionsOfCurve == 2) {
      windowZ = 0.5;
    }

    // Translate the random point from the camera space to the world space
    GLdouble worldX, worldY, worldZ;
    gluUnProject(windowX, windowY, windowZ, modelviewMatrix.data(),
        projectionMatrix.data(), viewport.data(), &worldX, &worldY, &worldZ);

    controlPoints[i] = {static_cast<GLfloat>(worldX),
        static_cast<GLfloat>(worldY), static_cast<GLfloat>(worldZ)};
  }
}

int getProjectedPointClosestToMouse(double maximumDistance,
    const std::vector<std::array<GLfloat, 3>> &controlPoints, int windowX,
    int windowY) {
  int closestPointIndex = -1;
  double shortestDistance = maximumDistance;

  std::array<GLdouble, 16> modelviewMatrix =
      modelviewMatricesMap[currentQuestionID];
  std::array<GLdouble, 16> projectionMatrix = getProjectionMatrix();
  std::array<GLint, 4> viewport = getViewport();

  for (size_t i = 0; i < controlPoints.size(); i++) {
    GLdouble windowPointProjectionX, windowPointProjectionY,
        windowPointProjectionZ;

    gluProject((GLdouble)controlPoints[i][0], (GLdouble)controlPoints[i][1],
        (GLdouble)controlPoints[i][2], modelviewMatrix.data(),
        projectionMatrix.data(), viewport.data(), &windowPointProjectionX,
        &windowPointProjectionY, &windowPointProjectionZ);

    double currentDistance =
        std::sqrt(((double)windowX - windowPointProjectionX) *
                      ((double)windowX - windowPointProjectionX) +
                  ((double)windowY - windowPointProjectionY) *
                      ((double)windowY - windowPointProjectionY));

    if (currentDistance <= shortestDistance) {
      shortestDistance = currentDistance;
      closestPointIndex = (int)i;
    }
  }

  return closestPointIndex;
}

void hsvToRgb(float hue, float saturation, float value, float &red,
    float &green, float &blue) {
  hue = std::fmod(hue, 360.0f);
  if (hue < 0.0f)
    hue += 360.0f;

  float chroma = value * saturation;
  float secondLargestComponent =
      chroma * (1.0f - std::fabs(std::fmod(hue / 60.0f, 2.0f) - 1.0f));
  float brightnessOffset = value - chroma;

  float redPrime;
  float greenPrime;
  float bluePrime;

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

  red = redPrime + brightnessOffset;
  green = greenPrime + brightnessOffset;
  blue = bluePrime + brightnessOffset;
}

void applyBrightColor(const std::array<GLfloat, 3> &point) {
  float x = point[0];
  float y = point[1];
  float z = point[2];

  // Color changes as the point rotates around the Z axis.
  float hue = std::atan2(y, x) * 180.0f / M_PI;
  if (hue < 0.0f)
    hue += 360.0f;

  // Give points at different depths slightly different colors
  hue += z * 2;

  float red;
  float green;
  float blue;

  hsvToRgb(hue, 1.0f, 1.0f, red, green, blue);

  glColor3f(red, green, blue);
}

std::vector<std::array<GLfloat, 3>>
getBezierSurfaceControlPointsDefaultPoints() {
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  float width = static_cast<float>(viewport[2]);
  float height = static_cast<float>(viewport[3]);
  float minDim = std::min(width, height);

  return std::vector<std::array<GLfloat, 3>>{
      // Row 0 (low Y)
      {-1.5f / 5 * height, -1.5f / 5 * width, 1.5f / 5 * minDim}, // corner
      {-1.5f / 5 * height, -0.5f / 5 * width, 0.0f / 5 * minDim},
      {-1.0f / 5 * height, 0.5f / 5 * width, -1.0f / 5 * minDim},
      {-1.5f / 5 * height, -1.5f / 5 * width, -1.5f / 5 * minDim}, // corner

      // Row 1
      {-0.5f / 5 * height, -1.0f / 5 * width, 0.5f / 5 * minDim},
      {-0.5f / 5 * height, 0.0f / 5 * width, -0.5f / 5 * minDim},
      {0.5f / 5 * height, 1.0f / 5 * width, 0.0f / 5 * minDim},
      {-1.0f / 5 * height, -1.0f / 5 * width, -1.0f / 5 * minDim},

      // Row 2
      {0.5f / 5 * height, -1.0f / 5 * width, -0.5f / 5 * minDim},
      {0.5f / 5 * height, 0.0f / 5 * width, 0.5f / 5 * minDim},
      {1.0f / 5 * height, 1.0f / 5 * width, -1.0f / 5 * minDim},
      {-1.0f / 5 * height, 0.0f / 5 * width, 0.0f / 5 * minDim},

      // Row 3 (high Y)
      {1.5f / 5 * height, -1.5f / 5 * width, 1.5f / 5 * minDim}, // corner
      {1.5f / 5 * height, -0.5f / 5 * width, 0.0f / 5 * minDim},
      {0.5f / 5 * height, 0.5f / 5 * width, -0.5f / 5 * minDim},
      {1.5f / 5 * height, -1.5f / 5 * width, -1.5f / 5 * minDim} // corner
  };
}
