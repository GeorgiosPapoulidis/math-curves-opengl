#pragma once
#include "utils.h"
#include <GL/freeglut.h>
#include <array>

void moveCamera(float translationX, float translationY, float translationZ);

void rotateCamera(float angle, float aroundXNormalized, float aroundYNormalized,
    float aroundZNormalized);
