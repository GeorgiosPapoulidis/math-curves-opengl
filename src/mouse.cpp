#include "mouse.h"
#include "camera.h"
#include "config.h"
#include "curveCalculations.h"
#include "utils.h"
#include <GL/freeglut.h>

void mouseWheel(int wheel, int direction, int windowX, int windowY) {
  // Ignore user input when multiple useful modifiers are active
  if ((glutGetModifiers() & GLUT_ACTIVE_SHIFT) &&
      (glutGetModifiers() & GLUT_ACTIVE_CTRL)) {
    glutPostRedisplay();
    return;
  }

  // Handle Z axis Translations with mouse wheel
  if (glutGetModifiers() & GLUT_ACTIVE_SHIFT) {
    if (direction > 0) {
      moveCamera(0.0f, 0.0f, -Z_AXIS_MOVEMENT_INCREMENT);
    } else {
      moveCamera(0.0f, 0.0f, Z_AXIS_MOVEMENT_INCREMENT);
    }
    glutPostRedisplay();
    return;
  }

  // Handle Z axis Rotations with mouse wheel
  if (glutGetModifiers() & GLUT_ACTIVE_CTRL) {
    if (direction > 0) {
      rotateCamera(Z_AXIS_ROTATION_INCREMENT, 0.0f, 0.0f, 1.0f);
    } else {
      rotateCamera(-Z_AXIS_ROTATION_INCREMENT, 0.0f, 0.0f, 1.0f);
    }
    glutPostRedisplay();
    return;
  }

  // Fallback case
  glutPostRedisplay();
}

void mouse(int button, int state, int windowX, int windowY) {
  windowY = getViewport()[3] - windowY;
  keyboardModifiers = glutGetModifiers();
  // Dont handle other mouse events besides left click
  if (button != GLUT_LEFT_BUTTON) {
    glutPostRedisplay();
    return;
  }

  // Ignore user input when multiple useful modifiers are active
  if ((glutGetModifiers() & GLUT_ACTIVE_SHIFT) &&
      (glutGetModifiers() & GLUT_ACTIVE_CTRL)) {
    glutPostRedisplay();
    return;
  }

  // Common things in all cases
  previousMouseWindowX = windowX;
  previousMouseWindowY = windowY;
  modelviewOldMatricesMap[currentQuestionID] =
      modelviewMatricesMap[currentQuestionID];
  leftButtonHeldDown = (state == GLUT_DOWN);

  // Modifiers are handled by motion func
  if ((glutGetModifiers() & GLUT_ACTIVE_SHIFT) ||
      (glutGetModifiers() & GLUT_ACTIVE_CTRL)) {
    glutPostRedisplay();
    return;
  }

  // Handle left click for each question type seperately
  switch (currentQuestionID) {
  case BEZIER_SPLINES_QUESTION_ID: {
    // Handle point creation
    if (bezierSplinesControlPoints.size() <
        BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS * 3 + 1) {
      if (state == GLUT_DOWN) {
        bezierSplinesCreatingNewPoint = true;
      } else if (bezierSplinesCreatingNewPoint) {
        GLdouble worldX, worldY, worldZ;

        gluUnProject(windowX, windowY, 0.5d,
            modelviewMatricesMap[currentQuestionID].data(),
            getProjectionMatrix().data(), getViewport().data(), &worldX,
            &worldY, &worldZ);
        bezierSplinesControlPoints.emplace_back(std::array<GLfloat, 3>{
            (GLfloat)worldX, (GLfloat)worldY, (GLfloat)worldZ});
        bezierSplinesCreatingNewPoint = false;

        if (bezierSplinesControlPoints.size() > 1 &&
            bezierSplinesControlPoints.size() % BEZIER_SPLINES_CURVE_DEGREE ==
                1 &&
            bezierSplinesControlPoints.size() <
                (BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS *
                    BEZIER_SPLINES_CURVE_DEGREE)) {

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
      bezierSplinesSelectedPoint = -1;
    } else {
      bezierSplinesSelectedPoint = getProjectedPointClosestToMouse(
          MAXIMUM_POINT_DISTANCE, bezierSplinesControlPoints, windowX, windowY);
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
        GLdouble worldX, worldY, worldZ;

        gluUnProject(windowX, windowY, 0.5d,
            modelviewMatricesMap[currentQuestionID].data(),
            getProjectionMatrix().data(), getViewport().data(), &worldX,
            &worldY, &worldZ);
        closedBezierCurveControlPoints.emplace_back(std::array<GLfloat, 3>{
            (GLfloat)worldX, (GLfloat)worldY, (GLfloat)worldZ});
        closedBezierCurveCreatingNewPoint = false;

        // Make the last point be the same as the first one
        if (closedBezierCurveControlPoints.size() ==
            CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) {
          closedBezierCurveControlPoints.emplace_back(
              closedBezierCurveControlPoints.at(0));
        }
        calculateClosedBezierCurveCurvePoints();
      }
    }

    // Handle closest point selection that meets maximum distance
    else if (state == GLUT_UP) {
      closedBezierCurveSelectedPoint = -1;
    } else {
      closedBezierCurveSelectedPoint =
          getProjectedPointClosestToMouse(MAXIMUM_POINT_DISTANCE,
              closedBezierCurveControlPoints, windowX, windowY);
    }
    break;
  }
  case B_SPLINES_QUESTION_ID: {
    if (bSplinesControlPoints.size() <
        B_SPLINES_NUMBER_OF_SPLINE_SEGMENTS + 3) {
      if (state == GLUT_DOWN) {
        bSplinesCreatingNewPoint = true;
      } else if (bSplinesCreatingNewPoint) {
        GLdouble worldX, worldY, worldZ;

        gluUnProject(windowX, windowY, 0.5d,
            modelviewMatricesMap[currentQuestionID].data(),
            getProjectionMatrix().data(), getViewport().data(), &worldX,
            &worldY, &worldZ);
        bSplinesControlPoints.emplace_back(std::array<GLfloat, 3>{
            (GLfloat)worldX, (GLfloat)worldY, (GLfloat)worldZ});
        bSplinesCreatingNewPoint = false;
        calculateBSplinesCurvePoints();
      }
    } else if (state == GLUT_UP) {
      bSplinesSelectedPoint = -1;
    } else {
      bSplinesSelectedPoint = getProjectedPointClosestToMouse(
          MAXIMUM_POINT_DISTANCE, bSplinesControlPoints, windowX, windowY);
    }
    break;
  }
  case BEZIER_PLANE_QUESTION_ID: {
    // No regular user input is handled in this question
    break;
  }
  default:
    break;
  }

  glutPostRedisplay();
}

// Triggered on every mouse movement
void motion(int windowX, int windowY) {
  windowY = getViewport()[3] - windowY;

  // Ignore mouse movement with no left click pressed
  if (!leftButtonHeldDown) {
    glutPostRedisplay();
    return;
  }

  // Handle Translations with mouse
  if ((keyboardModifiers & GLUT_ACTIVE_SHIFT) &&
      !(keyboardModifiers & GLUT_ACTIVE_CTRL)) {
    glMatrixMode(GL_MODELVIEW);
    modelviewMatricesMap[currentQuestionID] =
        modelviewOldMatricesMap[currentQuestionID];

    if (zButtonHeldDown) {
      double zTranslation = windowY - previousMouseWindowY;
      moveCamera(0.0f, 0.0f, zTranslation);
    } else {
      double xTranslation = windowX - previousMouseWindowX;
      double yTranslation = windowY - previousMouseWindowY;
      moveCamera(xTranslation, yTranslation, 0.0f);
    }

    glutPostRedisplay();
    return;
  }

  // Handle Rotations with mouse
  if ((keyboardModifiers & GLUT_ACTIVE_CTRL) &&
      !(keyboardModifiers & GLUT_ACTIVE_SHIFT)) {
    glMatrixMode(GL_MODELVIEW);
    modelviewMatricesMap[currentQuestionID] =
        modelviewOldMatricesMap[currentQuestionID];

    if (zButtonHeldDown) {
      double screenCenterX = getViewport()[2] * 0.5;
      double screenCenterY = getViewport()[3] * 0.5;

      double v1x = previousMouseWindowX - screenCenterX;
      double v1y = previousMouseWindowY - screenCenterY;

      double v2x = windowX - screenCenterX;
      double v2y = windowY - screenCenterY;

      double startingAngleRadians = std::atan2(v1y, v1x);
      double finalAngleRadians = std::atan2(v2y, v2x);

      double angleDifferenceRadians = finalAngleRadians - startingAngleRadians;

      // Normalize angle to [-pi, pi]
      if (angleDifferenceRadians > M_PI)
        angleDifferenceRadians -= 2.0 * M_PI;
      if (angleDifferenceRadians < -M_PI)
        angleDifferenceRadians += 2.0 * M_PI;

      double angleDifferenceDegrees = angleDifferenceRadians * (180.0 / M_PI);

      rotateCamera(angleDifferenceDegrees, 0.0f, 0.0f, 1.0f);
    } else {
      double dx = windowX - previousMouseWindowX;
      double dy = windowY - previousMouseWindowY;

      double length = std::sqrt(dx * dx + dy * dy);

      if (length > 0.0) {
        double axisX = -dy / length;
        double axisY = dx / length;

        double angle = length / MOUSE_DRAG_SENSITIVITY;

        rotateCamera(angle, axisX, axisY, 0.0f);
      }
    }

    glutPostRedisplay();
    return;
  }

  // Handle point movement
  switch (currentQuestionID) {
  case BEZIER_SPLINES_QUESTION_ID: {
    if (bezierSplinesSelectedPoint > -1) {
      GLdouble worldPointX, worldPointY, worldPointZ;
      GLdouble dummyX, dummyY, targetWindowZ;

      gluProject(bezierSplinesControlPoints[bezierSplinesSelectedPoint][0],
          bezierSplinesControlPoints[bezierSplinesSelectedPoint][1],
          bezierSplinesControlPoints[bezierSplinesSelectedPoint][2],
          modelviewMatricesMap[currentQuestionID].data(),
          getProjectionMatrix().data(), getViewport().data(), &dummyX, &dummyY,
          &targetWindowZ);

      gluUnProject(windowX, windowY, targetWindowZ,
          modelviewMatricesMap[currentQuestionID].data(),
          getProjectionMatrix().data(), getViewport().data(), &worldPointX,
          &worldPointY, &worldPointZ);

      bezierSplinesControlPoints[bezierSplinesSelectedPoint] =
          std::array<GLfloat, 3>{
              (GLfloat)worldPointX, (GLfloat)worldPointY, (GLfloat)worldPointZ};

      int connectionPointIndex = -1;
      int totalControlPoints = BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS *
                                   BEZIER_SPLINES_CURVE_DEGREE +
                               1;
      int pointToEditIndex = -1;
      int pointUsedForEditIndex = -1;

      // Checking if the selected point is a connection point, the one before or
      // after it
      if (bezierSplinesSelectedPoint % BEZIER_SPLINES_CURVE_DEGREE == 0) {
        connectionPointIndex = bezierSplinesSelectedPoint;
        pointToEditIndex = connectionPointIndex + 1;
        pointUsedForEditIndex = connectionPointIndex - 1;
      } else if ((bezierSplinesSelectedPoint + 1) %
                     BEZIER_SPLINES_CURVE_DEGREE ==
                 0) {
        connectionPointIndex = bezierSplinesSelectedPoint + 1;
        pointToEditIndex = connectionPointIndex + 1;
        pointUsedForEditIndex = connectionPointIndex - 1;
      } else if ((bezierSplinesSelectedPoint - 1) %
                     BEZIER_SPLINES_CURVE_DEGREE ==
                 0) {
        connectionPointIndex = bezierSplinesSelectedPoint - 1;
        pointToEditIndex = connectionPointIndex - 1;
        pointUsedForEditIndex = connectionPointIndex + 1;
      }

      if (connectionPointIndex == 0 ||
          connectionPointIndex == totalControlPoints - 1) {
        connectionPointIndex = -1;
      }

      if (connectionPointIndex != -1) {
        std::array<GLfloat, 3> &pointToEdit =
            bezierSplinesControlPoints[pointToEditIndex];
        const std::array<GLfloat, 3> &connectionPoint =
            bezierSplinesControlPoints[connectionPointIndex];
        const std::array<GLfloat, 3> &pointUsedForEdit =
            bezierSplinesControlPoints[pointUsedForEditIndex];

        pointToEdit[0] = 2.0f * connectionPoint[0] - pointUsedForEdit[0];
        pointToEdit[1] = 2.0f * connectionPoint[1] - pointUsedForEdit[1];
        pointToEdit[2] = 2.0f * connectionPoint[2] - pointUsedForEdit[2];
      }

      calculateBezierSplinesCurvePoints();
    }
    break;
  }
  case CLOSED_BEZIER_CURVE_QUESTION_ID:
    if (closedBezierCurveSelectedPoint > -1) {
      GLdouble worldPointX, worldPointY, worldPointZ;
      GLdouble dummyX, dummyY, targetWindowZ;

      gluProject(
          closedBezierCurveControlPoints[closedBezierCurveSelectedPoint][0],
          closedBezierCurveControlPoints[closedBezierCurveSelectedPoint][1],
          closedBezierCurveControlPoints[closedBezierCurveSelectedPoint][2],
          modelviewMatricesMap[currentQuestionID].data(),
          getProjectionMatrix().data(), getViewport().data(), &dummyX, &dummyY,
          &targetWindowZ);

      gluUnProject(windowX, windowY, targetWindowZ,
          modelviewMatricesMap[currentQuestionID].data(),
          getProjectionMatrix().data(), getViewport().data(), &worldPointX,
          &worldPointY, &worldPointZ);

      if (closedBezierCurveSelectedPoint == 0 ||
          closedBezierCurveSelectedPoint ==
              CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) {
        closedBezierCurveControlPoints.at(0) = std::array<GLfloat, 3>{
            (GLfloat)worldPointX, (GLfloat)worldPointY, (GLfloat)worldPointZ};
        closedBezierCurveControlPoints.at(
            CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE) =
            std::array<GLfloat, 3>{(GLfloat)worldPointX, (GLfloat)worldPointY,
                (GLfloat)worldPointZ};
      } else {
        closedBezierCurveControlPoints.at(closedBezierCurveSelectedPoint) =
            std::array<GLfloat, 3>{(GLfloat)worldPointX, (GLfloat)worldPointY,
                (GLfloat)worldPointZ};
      }
      calculateClosedBezierCurveCurvePoints();
    }
    break;
  case B_SPLINES_QUESTION_ID:
    if (bSplinesSelectedPoint > -1) {
      GLdouble worldPointX, worldPointY, worldPointZ;
      GLdouble dummyX, dummyY, targetWindowZ;

      gluProject(bSplinesControlPoints[bSplinesSelectedPoint][0],
          bSplinesControlPoints[bSplinesSelectedPoint][1],
          bSplinesControlPoints[bSplinesSelectedPoint][2],
          modelviewMatricesMap[currentQuestionID].data(),
          getProjectionMatrix().data(), getViewport().data(), &dummyX, &dummyY,
          &targetWindowZ);

      gluUnProject(windowX, windowY, targetWindowZ,
          modelviewMatricesMap[currentQuestionID].data(),
          getProjectionMatrix().data(), getViewport().data(), &worldPointX,
          &worldPointY, &worldPointZ);

      bSplinesControlPoints[bSplinesSelectedPoint] = std::array<GLfloat, 3>{
          (GLfloat)worldPointX, (GLfloat)worldPointY, (GLfloat)worldPointZ};
      calculateBSplinesCurvePoints();
    }
    break;
  case BEZIER_PLANE_QUESTION_ID:
    // No user edits for this question
    break;
  default:
    break;
  }
  glutPostRedisplay();
}
