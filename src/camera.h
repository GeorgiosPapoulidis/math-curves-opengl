#pragma once
#include <GL/freeglut.h>

void initModelviewMatrices();

void resetCurrentCamera();

void moveCamera(
    GLfloat translationX, GLfloat translationY, GLfloat translationZ);

void rotateCamera(GLfloat angleDegrees, GLfloat rotationAxisX,
    GLfloat rotationAxisY, GLfloat rotationAxisZ);

void updateCameraDragAnchor(int windowX, int windowY);
