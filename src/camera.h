#pragma once
#include "utils.h"
#include <GL/freeglut.h>
#include <array>

inline float getCameraX() { return getViewport()[2] / 2.0f; }

inline float getCameraY() { return getViewport()[3] / 2.0f; }

inline float getCameraZ() {
  std::array<GLint, 4> viewport = getViewport();
  return -(std::max(viewport[2], viewport[3]) / 2.0f);
}

void moveCamera(float translationX, float translationY, float translationZ);

void rotateCamera(float angle, float aroundXNormalized, float aroundYNormalized,
    float aroundZNormalized);
