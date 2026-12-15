#include "mouse.h"
#include "camera.h"
#include "config.h"
#include "curveCalculations.h"
#include "keyboard.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <numbers>
#include <optional>
#include <vector>

static bool unprojectWindowClickToWorldPoint(
    int windowX, int windowY, std::array<GLfloat, 3> &worldPoint) {
  GLdouble worldX, worldY, worldZ;
  if (gluUnProject(windowX, windowY, 0.5,
          modelviewMatrices[currentQuestionID].data(),
          getProjectionMatrix().data(), getViewport().data(), &worldX, &worldY,
          &worldZ) == GL_FALSE) {
    std::cerr
        << "Failed to unproject mouse click while creating control point.\n";
    return false;
  }

  worldPoint = {static_cast<GLfloat>(worldX), static_cast<GLfloat>(worldY),
      static_cast<GLfloat>(worldZ)};
  return true;
}

static bool unprojectDraggedControlPoint(
    const std::array<GLfloat, 3> &currentPoint, int windowX, int windowY,
    std::array<GLfloat, 3> &newWorldPoint) {
  const std::array<GLdouble, 16> projectionMatrix = getProjectionMatrix();
  const std::array<GLint, 4> viewport = getViewport();

  GLdouble unusedProjectedWindowX, unusedProjectedWindowY, targetWindowZ;
  if (gluProject(currentPoint[0], currentPoint[1], currentPoint[2],
          modelviewMatrices[currentQuestionID].data(), projectionMatrix.data(),
          viewport.data(), &unusedProjectedWindowX, &unusedProjectedWindowY,
          &targetWindowZ) == GL_FALSE) {
    std::cerr << "Failed to project control point while dragging.\n";
    return false;
  }

  GLdouble worldPointX, worldPointY, worldPointZ;
  if (gluUnProject(windowX, windowY, targetWindowZ,
          modelviewMatrices[currentQuestionID].data(), projectionMatrix.data(),
          viewport.data(), &worldPointX, &worldPointY,
          &worldPointZ) == GL_FALSE) {
    std::cerr << "Failed to unproject mouse position while dragging.\n";
    return false;
  }

  newWorldPoint = {static_cast<GLfloat>(worldPointX),
      static_cast<GLfloat>(worldPointY), static_cast<GLfloat>(worldPointZ)};
  return true;
}

void mouse(int button, int state, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Don't handle other mouse events besides left click
  if (button != GLUT_LEFT_BUTTON) {
    return;
  }

  // Common things in all cases
  updateCameraDragAnchor(windowX, windowY);
  windowY = previousMouseWindowY;
  leftMouseButtonHeldDown = (state == GLUT_DOWN);

  // Modifiers are handled by motion func
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) != 0) {
    return;
  }

  // Handle left click for each question type separately
  switch (currentQuestionID) {
  case BEZIER_SPLINES_QUESTION_ID: {
    // Handle point creation
    if (bezierSplinesControlPoints.size() <
        BEZIER_SPLINES_TOTAL_CONTROL_POINTS) {
      if (state == GLUT_DOWN) {
        bezierSplinesCreatingNewPoint = true;
      } else if (bezierSplinesCreatingNewPoint) {
        bezierSplinesCreatingNewPoint = false;
        std::array<GLfloat, 3> worldPoint;
        if (!unprojectWindowClickToWorldPoint(windowX, windowY, worldPoint)) {
          break;
        }
        bezierSplinesControlPoints.emplace_back(worldPoint);

        if (bezierSplinesControlPoints.size() > 1 &&
            bezierSplinesControlPoints.size() % BEZIER_SPLINES_CURVE_DEGREE ==
                1 &&
            bezierSplinesControlPoints.size() <
                BEZIER_SPLINES_TOTAL_CONTROL_POINTS - 1) {
          const std::array<GLfloat, 3> &connectionPoint =
              bezierSplinesControlPoints.back();
          const std::array<GLfloat, 3> &connectionPointMinusOne =
              bezierSplinesControlPoints[bezierSplinesControlPoints.size() - 2];

          bezierSplinesControlPoints.emplace_back(std::array<GLfloat, 3>{
              2.0f * connectionPoint[0] - connectionPointMinusOne[0],
              2.0f * connectionPoint[1] - connectionPointMinusOne[1],
              2.0f * connectionPoint[2] - connectionPointMinusOne[2]});
        }

        calculateBezierSplinesCurvePoints();
      }
    }

    // Handle closest point selection that meets maximum distance
    else if (state == GLUT_UP) {
      bezierSplinesSelectedPointIndex.reset();
    } else {
      bezierSplinesSelectedPointIndex =
          getProjectedPointClosestToMouse(MAXIMUM_POINT_SELECTION_DISTANCE,
              bezierSplinesControlPoints, windowX, windowY);
    }

    glutPostRedisplay();
    break;
  }
  case CLOSED_BEZIER_CURVE_QUESTION_ID: {
    // Handle point creation
    if (closedBezierCurveControlPoints.size() <
        CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) {
      if (state == GLUT_DOWN) {
        closedBezierCurveCreatingNewPoint = true;
      } else if (closedBezierCurveCreatingNewPoint) {
        closedBezierCurveCreatingNewPoint = false;
        std::array<GLfloat, 3> worldPoint;
        if (!unprojectWindowClickToWorldPoint(windowX, windowY, worldPoint)) {
          break;
        }
        closedBezierCurveControlPoints.emplace_back(worldPoint);

        // Make the last point be the same as the first one
        if (closedBezierCurveControlPoints.size() ==
            CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) {
          std::array<GLfloat, 3> firstControlPoint =
              closedBezierCurveControlPoints[0];
          closedBezierCurveControlPoints.emplace_back(firstControlPoint);
        }
        calculateClosedBezierCurveCurvePoints();
      }
    }

    // Handle closest point selection that meets maximum distance
    else if (state == GLUT_UP) {
      closedBezierCurveSelectedPointIndex.reset();
    } else {
      closedBezierCurveSelectedPointIndex =
          getProjectedPointClosestToMouse(MAXIMUM_POINT_SELECTION_DISTANCE,
              closedBezierCurveControlPoints, windowX, windowY);
    }

    glutPostRedisplay();
    break;
  }
  case B_SPLINES_QUESTION_ID: {
    if (bSplinesControlPoints.size() < B_SPLINES_TOTAL_CONTROL_POINTS) {
      if (state == GLUT_DOWN) {
        bSplinesCreatingNewPoint = true;
      } else if (bSplinesCreatingNewPoint) {
        bSplinesCreatingNewPoint = false;
        std::array<GLfloat, 3> worldPoint;
        if (!unprojectWindowClickToWorldPoint(windowX, windowY, worldPoint)) {
          break;
        }
        bSplinesControlPoints.emplace_back(worldPoint);
        calculateBSplinesCurvePoints();
      }
    } else if (state == GLUT_UP) {
      bSplinesSelectedPointIndex.reset();
    } else {
      bSplinesSelectedPointIndex =
          getProjectedPointClosestToMouse(MAXIMUM_POINT_SELECTION_DISTANCE,
              bSplinesControlPoints, windowX, windowY);
    }

    glutPostRedisplay();
    break;
  }
  case BEZIER_SURFACE_QUESTION_ID: {
    // No regular user input is handled in this question
    break;
  }
  default:
    break;
  }
}

// Triggered on every mouse movement
void motion(int windowX, int windowY) {
  // Ignore mouse movement with no left click pressed
  if (!leftMouseButtonHeldDown) {
    return;
  }

  const std::array<GLint, 4> viewport = getViewport();
  windowY = viewport[3] - windowY;

  // Handle Translations with mouse
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_SHIFT) {
    modelviewMatrices[currentQuestionID] =
        previousModelviewMatrices[currentQuestionID];

    if (zKeyHeldDown) {
      GLfloat zTranslation =
          static_cast<GLfloat>(windowY - previousMouseWindowY);
      moveCamera(0.0f, 0.0f, zTranslation);
    } else {
      GLfloat xTranslation =
          static_cast<GLfloat>(windowX - previousMouseWindowX);
      GLfloat yTranslation =
          static_cast<GLfloat>(windowY - previousMouseWindowY);
      moveCamera(xTranslation, yTranslation, 0.0f);
    }
    return;
  }

  // Handle Rotations with mouse
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_CTRL) {
    if (zKeyHeldDown) {
      double screenCenterX = viewport[2] * 0.5;
      double screenCenterY = viewport[3] * 0.5;

      double previousOffsetFromCenterX = previousMouseWindowX - screenCenterX;
      double previousOffsetFromCenterY = previousMouseWindowY - screenCenterY;

      double currentOffsetFromCenterX = windowX - screenCenterX;
      double currentOffsetFromCenterY = windowY - screenCenterY;

      if ((currentOffsetFromCenterX * currentOffsetFromCenterX +
              currentOffsetFromCenterY * currentOffsetFromCenterY) <
          MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED) {
        return;
      }

      if ((previousOffsetFromCenterX * previousOffsetFromCenterX +
              previousOffsetFromCenterY * previousOffsetFromCenterY) <
          MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED) {
        previousMouseWindowX = windowX;
        previousMouseWindowY = windowY;
        return;
      }

      modelviewMatrices[currentQuestionID] =
          previousModelviewMatrices[currentQuestionID];

      double startingAngleRadians =
          std::atan2(previousOffsetFromCenterY, previousOffsetFromCenterX);
      double finalAngleRadians =
          std::atan2(currentOffsetFromCenterY, currentOffsetFromCenterX);

      double angleDifferenceRadians = finalAngleRadians - startingAngleRadians;

      // Normalize angle to [-pi, pi]
      if (angleDifferenceRadians > std::numbers::pi) {
        angleDifferenceRadians -= 2.0 * std::numbers::pi;
      }
      if (angleDifferenceRadians < -std::numbers::pi) {
        angleDifferenceRadians += 2.0 * std::numbers::pi;
      }

      GLfloat angleDifferenceDegrees = static_cast<GLfloat>(
          angleDifferenceRadians * (180.0 / std::numbers::pi));

      rotateCamera(angleDifferenceDegrees, 0.0f, 0.0f, 1.0f);
    } else {
      modelviewMatrices[currentQuestionID] =
          previousModelviewMatrices[currentQuestionID];

      double dragDeltaX = windowX - previousMouseWindowX;
      double dragDeltaY = windowY - previousMouseWindowY;

      double dragDistance =
          std::sqrt(dragDeltaX * dragDeltaX + dragDeltaY * dragDeltaY);

      if (dragDistance > 0.0) {
        GLfloat rotationAxisX =
            static_cast<GLfloat>(-dragDeltaY / dragDistance);
        GLfloat rotationAxisY = static_cast<GLfloat>(dragDeltaX / dragDistance);

        GLfloat rotationAngleDegrees =
            static_cast<GLfloat>(dragDistance / MOUSE_DRAG_SENSITIVITY);

        rotateCamera(rotationAngleDegrees, rotationAxisX, rotationAxisY, 0.0f);
      } else {
        glutPostRedisplay();
      }
    }
    return;
  }

  // Handle point movement
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) == 0) {
    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID: {
      if (bezierSplinesSelectedPointIndex.has_value()) {
        const std::size_t selectedIndex =
            bezierSplinesSelectedPointIndex.value();
        std::array<GLfloat, 3> draggedWorldPoint;
        if (!unprojectDraggedControlPoint(
                bezierSplinesControlPoints[selectedIndex], windowX, windowY,
                draggedWorldPoint)) {
          break;
        }
        bezierSplinesControlPoints[selectedIndex] = draggedWorldPoint;

        std::optional<std::size_t> connectionPointIndex = std::nullopt;
        std::optional<std::size_t> mirroredHandleIndex = std::nullopt;
        std::optional<std::size_t> referenceHandleIndex = std::nullopt;

        // Checking if the selected point is a connection point, the one before
        // or after it
        if (selectedIndex % BEZIER_SPLINES_CURVE_DEGREE == 0) {
          if (selectedIndex > 0 &&
              selectedIndex < BEZIER_SPLINES_TOTAL_CONTROL_POINTS - 1) {
            connectionPointIndex = selectedIndex;
            mirroredHandleIndex = selectedIndex + 1;
            referenceHandleIndex = selectedIndex - 1;
          }
        } else if ((selectedIndex + 1) % BEZIER_SPLINES_CURVE_DEGREE == 0) {
          const std::size_t candidateConnectionIndex = selectedIndex + 1;
          if (candidateConnectionIndex <
              BEZIER_SPLINES_TOTAL_CONTROL_POINTS - 1) {
            connectionPointIndex = candidateConnectionIndex;
            mirroredHandleIndex = candidateConnectionIndex + 1;
            referenceHandleIndex = candidateConnectionIndex - 1;
          }
        } else if (selectedIndex > 0 &&
                   (selectedIndex - 1) % BEZIER_SPLINES_CURVE_DEGREE == 0) {
          const std::size_t candidateConnectionIndex = selectedIndex - 1;
          if (candidateConnectionIndex > 0) {
            connectionPointIndex = candidateConnectionIndex;
            mirroredHandleIndex = candidateConnectionIndex - 1;
            referenceHandleIndex = candidateConnectionIndex + 1;
          }
        }

        if (connectionPointIndex.has_value() &&
            mirroredHandleIndex.has_value() &&
            referenceHandleIndex.has_value()) {
          std::array<GLfloat, 3> &mirroredHandle =
              bezierSplinesControlPoints[mirroredHandleIndex.value()];
          const std::array<GLfloat, 3> &connectionPoint =
              bezierSplinesControlPoints[connectionPointIndex.value()];
          const std::array<GLfloat, 3> &referenceHandle =
              bezierSplinesControlPoints[referenceHandleIndex.value()];

          mirroredHandle[0] = 2.0f * connectionPoint[0] - referenceHandle[0];
          mirroredHandle[1] = 2.0f * connectionPoint[1] - referenceHandle[1];
          mirroredHandle[2] = 2.0f * connectionPoint[2] - referenceHandle[2];
        }

        calculateBezierSplinesCurvePoints();
        glutPostRedisplay();
      }
      break;
    }
    case CLOSED_BEZIER_CURVE_QUESTION_ID:
      if (closedBezierCurveSelectedPointIndex.has_value()) {
        const std::size_t selectedIndex =
            closedBezierCurveSelectedPointIndex.value();
        std::array<GLfloat, 3> draggedWorldPoint;
        if (!unprojectDraggedControlPoint(
                closedBezierCurveControlPoints[selectedIndex], windowX, windowY,
                draggedWorldPoint)) {
          break;
        }

        if (selectedIndex == 0 ||
            selectedIndex == CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) {
          closedBezierCurveControlPoints[0] = draggedWorldPoint;
          closedBezierCurveControlPoints
              [CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE] = draggedWorldPoint;
        } else {
          closedBezierCurveControlPoints[selectedIndex] = draggedWorldPoint;
        }

        calculateClosedBezierCurveCurvePoints();
        glutPostRedisplay();
      }
      break;
    case B_SPLINES_QUESTION_ID:
      if (bSplinesSelectedPointIndex.has_value()) {
        const std::size_t selectedIndex = bSplinesSelectedPointIndex.value();
        std::array<GLfloat, 3> draggedWorldPoint;
        if (!unprojectDraggedControlPoint(bSplinesControlPoints[selectedIndex],
                windowX, windowY, draggedWorldPoint)) {
          break;
        }

        bSplinesControlPoints[selectedIndex] = draggedWorldPoint;

        calculateBSplinesCurvePoints();
        glutPostRedisplay();
      }
      break;
    case BEZIER_SURFACE_QUESTION_ID:
      // No user edits for this question
      break;
    default:
      break;
    }
  }
}

void mouseWheel(int, int direction, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Handle Z axis Translations with mouse wheel
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_SHIFT) {
    if (direction > 0) {
      moveCamera(0.0f, 0.0f, -Z_AXIS_MOVEMENT_INCREMENT);
    } else {
      moveCamera(0.0f, 0.0f, Z_AXIS_MOVEMENT_INCREMENT);
    }
    updateCameraDragAnchor(windowX, windowY);
    return;
  }

  // Handle Z axis Rotations with mouse wheel
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_CTRL) {
    if (direction > 0) {
      rotateCamera(Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0f, 0.0f, 1.0f);
    } else {
      rotateCamera(-Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0f, 0.0f, 1.0f);
    }
    updateCameraDragAnchor(windowX, windowY);
    return;
  }
}
