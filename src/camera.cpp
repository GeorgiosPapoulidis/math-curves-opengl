#include "camera.h"
#include "config.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <array>

void initModelviewMatrices() {
  modelviewMatrices.fill(IDENTITY_MATRIX_GLDOUBLE);
  previousModelviewMatrices.fill(IDENTITY_MATRIX_GLDOUBLE);
}

void resetCurrentCamera() {
  modelviewMatrices[currentQuestionID] = IDENTITY_MATRIX_GLDOUBLE;
  previousModelviewMatrices[currentQuestionID] = IDENTITY_MATRIX_GLDOUBLE;
}

void moveCamera(double translationX, double translationY, double translationZ) {
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glTranslated(translationX, translationY, translationZ);

  glMultMatrixd(modelviewMatrices[currentQuestionID].data());
  glGetDoublev(
      GL_MODELVIEW_MATRIX, modelviewMatrices[currentQuestionID].data());

  glutPostRedisplay();
}

void rotateCamera(double angleDegrees, double rotationAxisX,
    double rotationAxisY, double rotationAxisZ) {
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glRotated(angleDegrees, rotationAxisX, rotationAxisY, rotationAxisZ);

  glMultMatrixd(modelviewMatrices[currentQuestionID].data());
  glGetDoublev(
      GL_MODELVIEW_MATRIX, modelviewMatrices[currentQuestionID].data());

  glutPostRedisplay();
}

void updateCameraDragAnchor(int windowX, int windowY) {
  previousMouseWindowX = windowX;
  previousMouseWindowY = getViewport()[3] - windowY;
  previousModelviewMatrices[currentQuestionID] =
      modelviewMatrices[currentQuestionID];
}
