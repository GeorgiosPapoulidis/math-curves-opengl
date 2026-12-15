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

void moveCamera(
    GLfloat translationX, GLfloat translationY, GLfloat translationZ) {
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glTranslatef(translationX, translationY, translationZ);

  glMultMatrixd(modelviewMatrices[currentQuestionID].data());
  glGetDoublev(
      GL_MODELVIEW_MATRIX, modelviewMatrices[currentQuestionID].data());

  glutPostRedisplay();
}

void rotateCamera(GLfloat angleDegrees, GLfloat rotationAxisX,
    GLfloat rotationAxisY, GLfloat rotationAxisZ) {
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glRotatef(angleDegrees, rotationAxisX, rotationAxisY, rotationAxisZ);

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
