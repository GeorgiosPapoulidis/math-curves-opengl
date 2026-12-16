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
#include <numbers>
#include <optional>
#include <utility>
#include <vector>

void mouse(int button, int state, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Don't handle other mouse events besides left click
  if (button != GLUT_LEFT_BUTTON) {
    return;
  }

  // Common things in all cases
  updateCurrentCameraDragAnchor(windowX, windowY);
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
        std::optional<std::array<double, 3>> worldPoint =
            unprojectWindowPointToWorld({static_cast<double>(windowX),
                                            static_cast<double>(windowY), 0.5},
                modelviewMatrices[currentQuestionID]);
        if (!worldPoint.has_value()) {
          break;
        }
        bezierSplinesControlPoints.emplace_back(worldPoint.value());

        if (bezierSplinesControlPoints.size() > 1 &&
            bezierSplinesControlPoints.size() % BEZIER_SPLINES_CURVE_DEGREE ==
                1 &&
            bezierSplinesControlPoints.size() <
                BEZIER_SPLINES_TOTAL_CONTROL_POINTS - 1) {
          const std::array<double, 3> &connectionPoint =
              bezierSplinesControlPoints.back();
          const std::array<double, 3> &connectionPointMinusOne =
              bezierSplinesControlPoints[bezierSplinesControlPoints.size() - 2];

          bezierSplinesControlPoints.emplace_back(std::array<double, 3>{
              2.0 * connectionPoint[0] - connectionPointMinusOne[0],
              2.0 * connectionPoint[1] - connectionPointMinusOne[1],
              2.0 * connectionPoint[2] - connectionPointMinusOne[2]});
        }

        if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
                calculateBezierSplinesCurvePoints(bezierSplinesControlPoints);
            newCurvePoints.has_value()) {
          bezierSplinesCurvePoints = std::move(newCurvePoints.value());
        }
        glutPostRedisplay();
      }
    }

    // Handle closest point selection that meets maximum distance
    else if (state == GLUT_UP) {
      bezierSplinesSelectedPointIndex.reset();
      glutPostRedisplay();
    } else {
      bezierSplinesSelectedPointIndex = getProjectedPointClosestToMouse(
          MAXIMUM_POINT_SELECTION_DISTANCE, bezierSplinesControlPoints, windowX,
          windowY, modelviewMatrices[currentQuestionID]);
      glutPostRedisplay();
    }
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
        std::optional<std::array<double, 3>> worldPoint =
            unprojectWindowPointToWorld({static_cast<double>(windowX),
                                            static_cast<double>(windowY), 0.5},
                modelviewMatrices[currentQuestionID]);
        if (!worldPoint.has_value()) {
          break;
        }
        closedBezierCurveControlPoints.emplace_back(worldPoint.value());

        // Make the last point be the same as the first one
        if (closedBezierCurveControlPoints.size() ==
            CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) {
          std::array<double, 3> firstControlPoint =
              closedBezierCurveControlPoints[0];
          closedBezierCurveControlPoints.emplace_back(firstControlPoint);
        }
        if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
                calculateClosedBezierCurveCurvePoints(
                    closedBezierCurveControlPoints);
            newCurvePoints.has_value()) {
          closedBezierCurveCurvePoints = std::move(newCurvePoints.value());
        }
        glutPostRedisplay();
      }
    }

    // Handle closest point selection that meets maximum distance
    else if (state == GLUT_UP) {
      closedBezierCurveSelectedPointIndex.reset();
      glutPostRedisplay();
    } else {
      closedBezierCurveSelectedPointIndex = getProjectedPointClosestToMouse(
          MAXIMUM_POINT_SELECTION_DISTANCE, closedBezierCurveControlPoints,
          windowX, windowY, modelviewMatrices[currentQuestionID]);
      glutPostRedisplay();
    }
    break;
  }
  case B_SPLINES_QUESTION_ID: {
    if (bSplinesControlPoints.size() < B_SPLINES_TOTAL_CONTROL_POINTS) {
      if (state == GLUT_DOWN) {
        bSplinesCreatingNewPoint = true;
      } else if (bSplinesCreatingNewPoint) {
        bSplinesCreatingNewPoint = false;
        std::optional<std::array<double, 3>> worldPoint =
            unprojectWindowPointToWorld({static_cast<double>(windowX),
                                            static_cast<double>(windowY), 0.5},
                modelviewMatrices[currentQuestionID]);
        if (!worldPoint.has_value()) {
          break;
        }
        bSplinesControlPoints.emplace_back(worldPoint.value());
        if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
                calculateBSplinesCurvePoints(bSplinesControlPoints);
            newCurvePoints.has_value()) {
          bSplinesCurvePoints = std::move(newCurvePoints.value());
        }
        glutPostRedisplay();
      }
    } else if (state == GLUT_UP) {
      bSplinesSelectedPointIndex.reset();
      glutPostRedisplay();
    } else {
      bSplinesSelectedPointIndex = getProjectedPointClosestToMouse(
          MAXIMUM_POINT_SELECTION_DISTANCE, bSplinesControlPoints, windowX,
          windowY, modelviewMatrices[currentQuestionID]);
      glutPostRedisplay();
    }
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
      double zTranslation = windowY - previousMouseWindowY;
      moveCurrentCamera(0.0, 0.0, zTranslation);
    } else {
      double xTranslation = windowX - previousMouseWindowX;
      double yTranslation = windowY - previousMouseWindowY;
      moveCurrentCamera(xTranslation, yTranslation, 0.0);
    }
    glutPostRedisplay();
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

      double angleDifferenceDegrees =
          angleDifferenceRadians * (180.0 / std::numbers::pi);

      rotateCurrentCamera(angleDifferenceDegrees, 0.0, 0.0, 1.0);
      glutPostRedisplay();
    } else {
      modelviewMatrices[currentQuestionID] =
          previousModelviewMatrices[currentQuestionID];

      double dragDeltaX = windowX - previousMouseWindowX;
      double dragDeltaY = windowY - previousMouseWindowY;

      double dragDistance =
          std::sqrt(dragDeltaX * dragDeltaX + dragDeltaY * dragDeltaY);

      if (dragDistance > 0.0) {
        double rotationAxisX = -dragDeltaY / dragDistance;
        double rotationAxisY = dragDeltaX / dragDistance;

        double rotationAngleDegrees = dragDistance / MOUSE_DRAG_SENSITIVITY;

        rotateCurrentCamera(
            rotationAngleDegrees, rotationAxisX, rotationAxisY, 0.0);
      }
      glutPostRedisplay();
    }
    return;
  }

  // Handle point movement
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) == 0) {
    const std::array<GLdouble, 16> projectionMatrix = getProjectionMatrix();

    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID: {
      if (bezierSplinesSelectedPointIndex.has_value()) {
        const std::size_t selectedIndex =
            bezierSplinesSelectedPointIndex.value();
        std::optional<std::array<double, 3>> projectedPoint =
            projectWorldPointToWindow(bezierSplinesControlPoints[selectedIndex],
                modelviewMatrices[currentQuestionID], projectionMatrix,
                viewport);
        if (!projectedPoint.has_value()) {
          break;
        }
        std::optional<std::array<double, 3>> draggedWorldPoint =
            unprojectWindowPointToWorld(
                {static_cast<double>(windowX), static_cast<double>(windowY),
                    projectedPoint.value()[2]},
                modelviewMatrices[currentQuestionID], projectionMatrix,
                viewport);
        if (!draggedWorldPoint.has_value()) {
          break;
        }
        bezierSplinesControlPoints[selectedIndex] = draggedWorldPoint.value();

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
          std::array<double, 3> &mirroredHandle =
              bezierSplinesControlPoints[mirroredHandleIndex.value()];
          const std::array<double, 3> &connectionPoint =
              bezierSplinesControlPoints[connectionPointIndex.value()];
          const std::array<double, 3> &referenceHandle =
              bezierSplinesControlPoints[referenceHandleIndex.value()];

          mirroredHandle[0] = 2.0 * connectionPoint[0] - referenceHandle[0];
          mirroredHandle[1] = 2.0 * connectionPoint[1] - referenceHandle[1];
          mirroredHandle[2] = 2.0 * connectionPoint[2] - referenceHandle[2];
        }

        if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
                calculateBezierSplinesCurvePoints(bezierSplinesControlPoints);
            newCurvePoints.has_value()) {
          bezierSplinesCurvePoints = std::move(newCurvePoints.value());
        }
        glutPostRedisplay();
      }
      break;
    }
    case CLOSED_BEZIER_CURVE_QUESTION_ID:
      if (closedBezierCurveSelectedPointIndex.has_value()) {
        const std::size_t selectedIndex =
            closedBezierCurveSelectedPointIndex.value();
        std::optional<std::array<double, 3>> projectedPoint =
            projectWorldPointToWindow(
                closedBezierCurveControlPoints[selectedIndex],
                modelviewMatrices[currentQuestionID], projectionMatrix,
                viewport);
        if (!projectedPoint.has_value()) {
          break;
        }
        std::optional<std::array<double, 3>> draggedWorldPoint =
            unprojectWindowPointToWorld(
                {static_cast<double>(windowX), static_cast<double>(windowY),
                    projectedPoint.value()[2]},
                modelviewMatrices[currentQuestionID], projectionMatrix,
                viewport);
        if (!draggedWorldPoint.has_value()) {
          break;
        }

        if (selectedIndex == 0 ||
            selectedIndex == CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) {
          closedBezierCurveControlPoints[0] = draggedWorldPoint.value();
          closedBezierCurveControlPoints
              [CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE] =
                  draggedWorldPoint.value();
        } else {
          closedBezierCurveControlPoints[selectedIndex] =
              draggedWorldPoint.value();
        }

        if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
                calculateClosedBezierCurveCurvePoints(
                    closedBezierCurveControlPoints);
            newCurvePoints.has_value()) {
          closedBezierCurveCurvePoints = std::move(newCurvePoints.value());
        }
        glutPostRedisplay();
      }
      break;
    case B_SPLINES_QUESTION_ID:
      if (bSplinesSelectedPointIndex.has_value()) {
        const std::size_t selectedIndex = bSplinesSelectedPointIndex.value();
        std::optional<std::array<double, 3>> projectedPoint =
            projectWorldPointToWindow(bSplinesControlPoints[selectedIndex],
                modelviewMatrices[currentQuestionID], projectionMatrix,
                viewport);
        if (!projectedPoint.has_value()) {
          break;
        }
        std::optional<std::array<double, 3>> draggedWorldPoint =
            unprojectWindowPointToWorld(
                {static_cast<double>(windowX), static_cast<double>(windowY),
                    projectedPoint.value()[2]},
                modelviewMatrices[currentQuestionID], projectionMatrix,
                viewport);
        if (!draggedWorldPoint.has_value()) {
          break;
        }

        bSplinesControlPoints[selectedIndex] = draggedWorldPoint.value();

        if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
                calculateBSplinesCurvePoints(bSplinesControlPoints);
            newCurvePoints.has_value()) {
          bSplinesCurvePoints = std::move(newCurvePoints.value());
        }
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
      moveCurrentCamera(0.0, 0.0, -Z_AXIS_MOVEMENT_INCREMENT);
    } else {
      moveCurrentCamera(0.0, 0.0, Z_AXIS_MOVEMENT_INCREMENT);
    }
    updateCurrentCameraDragAnchor(windowX, windowY);
    glutPostRedisplay();
    return;
  }

  // Handle Z axis Rotations with mouse wheel
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_CTRL) {
    if (direction > 0) {
      rotateCurrentCamera(Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
    } else {
      rotateCurrentCamera(-Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
    }
    updateCurrentCameraDragAnchor(windowX, windowY);
    glutPostRedisplay();
    return;
  }
}
