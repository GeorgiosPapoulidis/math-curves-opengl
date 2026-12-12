#pragma once
#include "config.h"
#include <GL/freeglut.h>
#include <array>
#include <vector>

void initModelviewMatrices();

void windowResized(int newWidth, int newHeight);

void randomizeVectorValues(std::vector<std::array<GLfloat, 3>> &controlPoints,
    size_t pointsNeeded, int dimensionsOfCurve);

int getProjectedPointClosestToMouse(double maximumDistance,
    const std::vector<std::array<GLfloat, 3>> &controlPoints, int windowX,
    int windowY);

static void hsvToRgb(float hue, float saturation, float value, float &red,
    float &green, float &blue);

void applyBrightColor(const std::array<GLfloat, 3> &point);

std::vector<std::array<GLfloat, 3>> getBezierPlaneControlPointsDefaultPoints();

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
