#include "camera.h"
#include "config.h"
#include <GL/freeglut.h>

void moveCamera(float translationX, float translationY, float translationZ) {
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glTranslatef(translationX, translationY, translationZ);

  glMultMatrixd(modelviewMatricesMap[currentQuestionID].data());
  glGetDoublev(
      GL_MODELVIEW_MATRIX, modelviewMatricesMap[currentQuestionID].data());

  glutPostRedisplay();
}

void rotateCamera(float angle, float aroundXNormalized, float aroundYNormalized,
    float aroundZNormalized) {
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glRotatef(angle, aroundXNormalized, aroundYNormalized, aroundZNormalized);

  glMultMatrixd(modelviewMatricesMap[currentQuestionID].data());
  glGetDoublev(
      GL_MODELVIEW_MATRIX, modelviewMatricesMap[currentQuestionID].data());

  glutPostRedisplay();
}
