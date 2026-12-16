#include "keyboard.h"
#include "camera.h"
#include "config.h"
#include "utils.h"
#include <GL/freeglut.h>

static bool isZKey(unsigned char key) {
  unsigned char maskedKey = key & 0x7F;
  return maskedKey == 'z' || maskedKey == 'Z' || maskedKey == 26;
}

void syncKeyboardModifiers() {
  int realModifiers = glutGetModifiers();
  if ((realModifiers & GLUT_ACTIVE_SHIFT) == 0) {
    leftShiftKeyHeldDown = false;
    rightShiftKeyHeldDown = false;
    keyboardModifiers &= ~GLUT_ACTIVE_SHIFT;
  } else {
    keyboardModifiers |= GLUT_ACTIVE_SHIFT;
  }
  if ((realModifiers & GLUT_ACTIVE_CTRL) == 0) {
    leftCtrlKeyHeldDown = false;
    rightCtrlKeyHeldDown = false;
    keyboardModifiers &= ~GLUT_ACTIVE_CTRL;
  } else {
    keyboardModifiers |= GLUT_ACTIVE_CTRL;
  }
}

void keyboard(unsigned char key, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Handle all modified Z key presses. Different languages are not handled
  if (!zKeyHeldDown && isZKey(key)) {
    zKeyHeldDown = true;

    updateCurrentCameraDragAnchor(windowX, windowY);
  }
}

void keyboardUp(unsigned char key, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Handle all modified Z key presses. Different languages are not handled
  if (zKeyHeldDown && isZKey(key)) {
    zKeyHeldDown = false;

    updateCurrentCameraDragAnchor(windowX, windowY);
  }
}

void special(int key, int windowX, int windowY) {
  syncKeyboardModifiers();

  const int activeModifiers =
      keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL);

  switch (key) {
  case GLUT_KEY_UP:
    if (activeModifiers == GLUT_ACTIVE_SHIFT) {
      if (zKeyHeldDown) {
        moveCurrentCamera(0.0, 0.0, -Z_AXIS_MOVEMENT_INCREMENT);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      } else {
        moveCurrentCamera(0.0, Y_AXIS_MOVEMENT_INCREMENT, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      } else {
        rotateCurrentCamera(-X_AXIS_ROTATION_INCREMENT_DEGREES, 1.0, 0.0, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    }
    break;
  case GLUT_KEY_DOWN:
    if (activeModifiers == GLUT_ACTIVE_SHIFT) {
      if (zKeyHeldDown) {
        moveCurrentCamera(0.0, 0.0, Z_AXIS_MOVEMENT_INCREMENT);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      } else {
        moveCurrentCamera(0.0, -Y_AXIS_MOVEMENT_INCREMENT, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(-Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      } else {
        rotateCurrentCamera(X_AXIS_ROTATION_INCREMENT_DEGREES, 1.0, 0.0, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    }
    break;
  case GLUT_KEY_LEFT:
    if (activeModifiers == GLUT_ACTIVE_SHIFT) {
      if (!zKeyHeldDown) {
        moveCurrentCamera(-X_AXIS_MOVEMENT_INCREMENT, 0.0, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      } else {
        rotateCurrentCamera(-Y_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 1.0, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    }
    break;
  case GLUT_KEY_RIGHT:
    if (activeModifiers == GLUT_ACTIVE_SHIFT) {
      if (!zKeyHeldDown) {
        moveCurrentCamera(X_AXIS_MOVEMENT_INCREMENT, 0.0, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(-Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      } else {
        rotateCurrentCamera(Y_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 1.0, 0.0);
        updateCurrentCameraDragAnchor(windowX, windowY);
        glutPostRedisplay();
      }
    }
    break;
  case GLUT_KEY_SHIFT_L:
    if (leftShiftKeyHeldDown) {
      break;
    }
    leftShiftKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_SHIFT;
    updateCurrentCameraDragAnchor(windowX, windowY);
    clearQuestionPointInteraction(currentQuestionID);
    glutPostRedisplay();
    break;
  case GLUT_KEY_SHIFT_R:
    if (rightShiftKeyHeldDown) {
      break;
    }
    rightShiftKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_SHIFT;
    updateCurrentCameraDragAnchor(windowX, windowY);
    clearQuestionPointInteraction(currentQuestionID);
    glutPostRedisplay();
    break;
  case GLUT_KEY_CTRL_L:
    if (leftCtrlKeyHeldDown) {
      break;
    }
    leftCtrlKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_CTRL;
    updateCurrentCameraDragAnchor(windowX, windowY);
    clearQuestionPointInteraction(currentQuestionID);
    glutPostRedisplay();
    break;
  case GLUT_KEY_CTRL_R:
    if (rightCtrlKeyHeldDown) {
      break;
    }
    rightCtrlKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_CTRL;
    updateCurrentCameraDragAnchor(windowX, windowY);
    clearQuestionPointInteraction(currentQuestionID);
    glutPostRedisplay();
    break;
  default:
    break;
  }
}

void specialUp(int key, int windowX, int windowY) {
  syncKeyboardModifiers();

  switch (key) {
  case GLUT_KEY_SHIFT_L:
    leftShiftKeyHeldDown = false;
    updateCurrentCameraDragAnchor(windowX, windowY);
    if (!rightShiftKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_SHIFT;
    }
    break;
  case GLUT_KEY_SHIFT_R:
    rightShiftKeyHeldDown = false;
    updateCurrentCameraDragAnchor(windowX, windowY);
    if (!leftShiftKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_SHIFT;
    }
    break;
  case GLUT_KEY_CTRL_L:
    leftCtrlKeyHeldDown = false;
    updateCurrentCameraDragAnchor(windowX, windowY);
    if (!rightCtrlKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_CTRL;
    }
    break;
  case GLUT_KEY_CTRL_R:
    rightCtrlKeyHeldDown = false;
    updateCurrentCameraDragAnchor(windowX, windowY);
    if (!leftCtrlKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_CTRL;
    }
    break;
  default:
    break;
  }
}
