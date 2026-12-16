#include "keyboard.h"
#include "camera.h"
#include "config.h"
#include <GL/freeglut.h>
#include <iostream>
#include <optional>

static bool isZKey(unsigned char key) {
  unsigned char maskedKey = key & 0x7F;
  return maskedKey == 'z' || maskedKey == 'Z' || maskedKey == 26;
}

static void clearCurrentQuestionPointInteraction() {
  switch (currentQuestionID) {
  case BEZIER_SPLINES_QUESTION_ID:
    bezierSplinesSelectedPointIndex.reset();
    bezierSplinesCreatingNewPoint = false;
    break;
  case CLOSED_BEZIER_CURVE_QUESTION_ID:
    closedBezierCurveSelectedPointIndex.reset();
    closedBezierCurveCreatingNewPoint = false;
    break;
  case B_SPLINES_QUESTION_ID:
    bSplinesSelectedPointIndex.reset();
    bSplinesCreatingNewPoint = false;
    break;
  case BEZIER_SURFACE_QUESTION_ID:
    break;
  default:
    std::cerr << "Invalid question ID for clearing selection on modifier key "
                 "press.\n";
    break;
  }
}

void clearAllPointInteractions() {
  bezierSplinesSelectedPointIndex.reset();
  bezierSplinesCreatingNewPoint = false;
  closedBezierCurveSelectedPointIndex.reset();
  closedBezierCurveCreatingNewPoint = false;
  bSplinesSelectedPointIndex.reset();
  bSplinesCreatingNewPoint = false;
}

void resetInputState() {
  leftMouseButtonHeldDown = false;
  zKeyHeldDown = false;
  leftShiftKeyHeldDown = false;
  rightShiftKeyHeldDown = false;
  leftCtrlKeyHeldDown = false;
  rightCtrlKeyHeldDown = false;
  keyboardModifiers = 0;

  clearAllPointInteractions();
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

    updateCameraDragAnchor(windowX, windowY);
  }
}

void keyboardUp(unsigned char key, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Handle all modified Z key presses. Different languages are not handled
  if (zKeyHeldDown && isZKey(key)) {
    zKeyHeldDown = false;

    updateCameraDragAnchor(windowX, windowY);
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
        updateCameraDragAnchor(windowX, windowY);
      } else {
        moveCurrentCamera(0.0, Y_AXIS_MOVEMENT_INCREMENT, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCameraDragAnchor(windowX, windowY);
      } else {
        rotateCurrentCamera(-X_AXIS_ROTATION_INCREMENT_DEGREES, 1.0, 0.0, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    }
    break;
  case GLUT_KEY_DOWN:
    if (activeModifiers == GLUT_ACTIVE_SHIFT) {
      if (zKeyHeldDown) {
        moveCurrentCamera(0.0, 0.0, Z_AXIS_MOVEMENT_INCREMENT);
        updateCameraDragAnchor(windowX, windowY);
      } else {
        moveCurrentCamera(0.0, -Y_AXIS_MOVEMENT_INCREMENT, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(-Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCameraDragAnchor(windowX, windowY);
      } else {
        rotateCurrentCamera(X_AXIS_ROTATION_INCREMENT_DEGREES, 1.0, 0.0, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    }
    break;
  case GLUT_KEY_LEFT:
    if (activeModifiers == GLUT_ACTIVE_SHIFT) {
      if (!zKeyHeldDown) {
        moveCurrentCamera(-X_AXIS_MOVEMENT_INCREMENT, 0.0, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCameraDragAnchor(windowX, windowY);
      } else {
        rotateCurrentCamera(-Y_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 1.0, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    }
    break;
  case GLUT_KEY_RIGHT:
    if (activeModifiers == GLUT_ACTIVE_SHIFT) {
      if (!zKeyHeldDown) {
        moveCurrentCamera(X_AXIS_MOVEMENT_INCREMENT, 0.0, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    } else if (activeModifiers == GLUT_ACTIVE_CTRL) {
      if (zKeyHeldDown) {
        rotateCurrentCamera(-Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
        updateCameraDragAnchor(windowX, windowY);
      } else {
        rotateCurrentCamera(Y_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 1.0, 0.0);
        updateCameraDragAnchor(windowX, windowY);
      }
    }
    break;
  case GLUT_KEY_SHIFT_L:
    if (leftShiftKeyHeldDown) {
      break;
    }
    leftShiftKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_SHIFT;
    updateCameraDragAnchor(windowX, windowY);
    clearCurrentQuestionPointInteraction();
    glutPostRedisplay();
    break;
  case GLUT_KEY_SHIFT_R:
    if (rightShiftKeyHeldDown) {
      break;
    }
    rightShiftKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_SHIFT;
    updateCameraDragAnchor(windowX, windowY);
    clearCurrentQuestionPointInteraction();
    glutPostRedisplay();
    break;
  case GLUT_KEY_CTRL_L:
    if (leftCtrlKeyHeldDown) {
      break;
    }
    leftCtrlKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_CTRL;
    updateCameraDragAnchor(windowX, windowY);
    clearCurrentQuestionPointInteraction();
    glutPostRedisplay();
    break;
  case GLUT_KEY_CTRL_R:
    if (rightCtrlKeyHeldDown) {
      break;
    }
    rightCtrlKeyHeldDown = true;
    keyboardModifiers |= GLUT_ACTIVE_CTRL;
    updateCameraDragAnchor(windowX, windowY);
    clearCurrentQuestionPointInteraction();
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
    updateCameraDragAnchor(windowX, windowY);
    if (!rightShiftKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_SHIFT;
    }
    break;
  case GLUT_KEY_SHIFT_R:
    rightShiftKeyHeldDown = false;
    updateCameraDragAnchor(windowX, windowY);
    if (!leftShiftKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_SHIFT;
    }
    break;
  case GLUT_KEY_CTRL_L:
    leftCtrlKeyHeldDown = false;
    updateCameraDragAnchor(windowX, windowY);
    if (!rightCtrlKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_CTRL;
    }
    break;
  case GLUT_KEY_CTRL_R:
    rightCtrlKeyHeldDown = false;
    updateCameraDragAnchor(windowX, windowY);
    if (!leftCtrlKeyHeldDown) {
      keyboardModifiers &= ~GLUT_ACTIVE_CTRL;
    }
    break;
  default:
    break;
  }
}
