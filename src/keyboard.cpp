#include "keyboard.h"
#include "camera.h"
#include "config.h"
#include <GL/freeglut.h>

void keyboard(unsigned char key, int windowX, int windowY) {
  // Handle all modified Z key presses. Different languages are not handled
  if (key == 'z' || key == 'Z' || key == ('Z' & 0x1F) || key == ('z' & 0x1F)) {
    zButtonHeldDown = true;
    windowY = getViewport()[3] - windowY;
    previousMouseWindowX = windowX;
    previousMouseWindowY = windowY;
    modelviewOldMatricesMap[currentQuestionID] = 
	modelviewMatricesMap[currentQuestionID];
    glutPostRedisplay();
  }
}

void keyboardUp(unsigned char key, int windowX, int windowY) {
  // Handle all modified Z key presses. Different languages are not handled
  if (key == 'z' || key == 'Z' || key == ('Z' & 0x1F) || key == ('z' & 0x1F)) {
    zButtonHeldDown = false;
    windowY = getViewport()[3] - windowY;
    previousMouseWindowX = windowX;
    previousMouseWindowY = windowY;
    modelviewOldMatricesMap[currentQuestionID] = 
	modelviewMatricesMap[currentQuestionID];
    glutPostRedisplay();
  }
}

void special(int key, int windowX, int windowY) {
  // Deny any action when both modifiers are active
  if ((glutGetModifiers() & GLUT_ACTIVE_SHIFT) &&
      (glutGetModifiers() & GLUT_ACTIVE_CTRL)) {
    glutPostRedisplay();
    return;
  }

  // Ignore modifiers that are not handled
  if (!(glutGetModifiers() & GLUT_ACTIVE_SHIFT) &&
      !(glutGetModifiers() & GLUT_ACTIVE_CTRL)) {
    glutPostRedisplay();
    return;
  }

  // Handle SHIFT modifier: Translations
  if (glutGetModifiers() & GLUT_ACTIVE_SHIFT) {
    if (zButtonHeldDown) {
      switch (key) {
      case GLUT_KEY_UP:
        moveCamera(0.0f, 0.0f, -Z_AXIS_MOVEMENT_INCREMENT);
        break;
      case GLUT_KEY_DOWN:
        moveCamera(0.0f, 0.0f, Z_AXIS_MOVEMENT_INCREMENT);
        break;
      }
    } else {
      switch (key) {
      case GLUT_KEY_UP:
        moveCamera(0.0f, Y_AXIS_MOVEMENT_INCREMENT, 0.0f);
        break;
      case GLUT_KEY_DOWN:
        moveCamera(0.0f, -Y_AXIS_MOVEMENT_INCREMENT, 0.0f);
        break;
      case GLUT_KEY_LEFT:
        moveCamera(-X_AXIS_MOVEMENT_INCREMENT, 0.0f, 0.0f);
        break;
      case GLUT_KEY_RIGHT:
        moveCamera(X_AXIS_MOVEMENT_INCREMENT, 0.0f, 0.0f);
        break;
      }
    }
    glutPostRedisplay();
    return;
  }

  // Handle CTRL modier: Rotations
  if (glutGetModifiers() & GLUT_ACTIVE_CTRL) {
    if (zButtonHeldDown) {
      switch (key) {
      // Allow both keys to perform the same action
      case GLUT_KEY_UP:
      case GLUT_KEY_LEFT:
        rotateCamera(Z_AXIS_ROTATION_INCREMENT, 0.0f, 0.0f, 1.0f);
        break;
      // Allow both keys to perform the same action
      case GLUT_KEY_DOWN:
      case GLUT_KEY_RIGHT:
        rotateCamera(-Z_AXIS_ROTATION_INCREMENT, 0.0f, 0.0f, 1.0f);
        break;
      }
    } else {
      switch (key) {
      case GLUT_KEY_UP:
        rotateCamera(-X_AXIS_ROTATION_INCREMENT, 1.0f, 0.0f, 0.0f);
        break;
      case GLUT_KEY_DOWN:
        rotateCamera(X_AXIS_ROTATION_INCREMENT, 1.0f, 0.0f, 0.0f);
        break;
      case GLUT_KEY_LEFT:
        rotateCamera(-Y_AXIS_ROTATION_INCREMENT, 0.0f, 1.0f, 0.0f);
        break;
      case GLUT_KEY_RIGHT:
        rotateCamera(Y_AXIS_ROTATION_INCREMENT, 0.0f, 1.0f, 0.0f);
        break;
      }
    }
    glutPostRedisplay();
    return;
  }
}
