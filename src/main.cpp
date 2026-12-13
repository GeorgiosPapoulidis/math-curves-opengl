#include "camera.h"
#include "config.h"
#include "curveCalculations.h"
#include "keyboard.h"
#include "mouse.h"
#include "paintings.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <iostream>
#include <string>

void display() {
  switch (currentQuestionID) {
  case BEZIER_SPLINES_QUESTION_ID:
    bezierSplinesPaint();
    break;
  case CLOSED_BEZIER_CURVE_QUESTION_ID:
    closedBezierCurvePaint();
    break;
  case B_SPLINES_QUESTION_ID:
    bSplinesPaint();
    break;
  case BEZIER_SURFACE_QUESTION_ID:
    bezierSurfacePaint();
    break;
  default:
    std::cout << "Option selected is invalid" << std::endl;
    // optional: handle unexpected values
    break;
  }
  glutSwapBuffers();
}

void menuHandler(int menuOption) {
  bezierSplinesCreatingNewPoint = false;
  bezierSplinesSelectedPoint = -1;
  closedBezierCurveCreatingNewPoint = false;
  closedBezierCurveSelectedPoint = -1;
  bSplinesCreatingNewPoint = false;
  bSplinesSelectedPoint = -1;

  switch (menuOption) {
  case BEZIER_SPLINES_MENU_OPTION: {
    currentQuestionID = BEZIER_SPLINES_QUESTION_ID;
    glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    std::string title = "Τμήματα Καμπύλης Bezier";
    glutSetWindowTitle(title.c_str());
    break;
  }
  case CLOSED_BEZIER_CURVE_MENU_OPTION: {
    currentQuestionID = CLOSED_BEZIER_CURVE_QUESTION_ID;
    glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    std::string title = "Κλειστή Καμπύλη Bezier";
    glutSetWindowTitle(title.c_str());
    break;
  }
  case B_SPLINES_MENU_OPTION: {
    currentQuestionID = B_SPLINES_QUESTION_ID;
    glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    std::string title = "B Καμπύλες";
    glutSetWindowTitle(title.c_str());
    break;
  }
  case BEZIER_SURFACE_MENU_OPTION: {
    currentQuestionID = BEZIER_SURFACE_QUESTION_ID;
    glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    std::string title = "Επιφάνεια Bezier";
    glutSetWindowTitle(title.c_str());
    break;
  }
  case CLEAR_POINTS_MENU_OPTION:
    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID:
      bezierSplinesControlPoints.clear();
      bezierSplinesCurvePoints.clear();
      break;
    case CLOSED_BEZIER_CURVE_QUESTION_ID:
      closedBezierCurveControlPoints.clear();
      closedBezierCurveCurvePoints.clear();
      break;
    case B_SPLINES_QUESTION_ID:
      bSplinesControlPoints.clear();
      bSplinesCurvePoints.clear();
      break;
    case BEZIER_SURFACE_QUESTION_ID:
      break;
    default:
      // PRINT TEXT IF POSSIBLE
      std::cout << "Requested clear points on an invalid question ID"
                << std::endl;
      break;
    }
    break;
  case RANDOM_POINTS_MENU_OPTION:
    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID:
      randomizeVectorValues(bezierSplinesControlPoints,
          BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS *
                  BEZIER_SPLINES_CURVE_DEGREE +
              1,
          3);

      for (int segmentIndex = 1;
          segmentIndex < BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS;
          segmentIndex++) {
        int jointIndex = segmentIndex * BEZIER_SPLINES_CURVE_DEGREE;

        bezierSplinesControlPoints[jointIndex + 1][0] =
            2.0f * bezierSplinesControlPoints[jointIndex][0] -
            bezierSplinesControlPoints[jointIndex - 1][0];
        bezierSplinesControlPoints[jointIndex + 1][1] =
            2.0f * bezierSplinesControlPoints[jointIndex][1] -
            bezierSplinesControlPoints[jointIndex - 1][1];
        bezierSplinesControlPoints[jointIndex + 1][2] =
            2.0f * bezierSplinesControlPoints[jointIndex][2] -
            bezierSplinesControlPoints[jointIndex - 1][2];
      }

      calculateBezierSplinesCurvePoints();
      break;
    case CLOSED_BEZIER_CURVE_QUESTION_ID:
      randomizeVectorValues(closedBezierCurveControlPoints,
          CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE, 3);
      closedBezierCurveControlPoints.emplace_back(
          closedBezierCurveControlPoints.at(0));
      calculateClosedBezierCurveCurvePoints();
      break;
    case B_SPLINES_QUESTION_ID:
      randomizeVectorValues(
          bSplinesControlPoints, B_SPLINES_NUMBER_OF_SPLINE_SEGMENTS + 3, 3);
      calculateBSplinesCurvePoints();
      break;
    case BEZIER_SURFACE_QUESTION_ID:
      randomizeVectorValues(bezierSurfaceControlPoints,
          (BEZIER_SURFACE_DEGREE_OF_U_PARAMETER + 1) *
              (BEZIER_SURFACE_DEGREE_OF_V_PARAMETER + 1),
          3);
      GLint viewport[4];
      glGetIntegerv(GL_VIEWPORT, viewport);
      float width = static_cast<float>(viewport[2]);
      float height = static_cast<float>(viewport[3]);
      float minDim = std::min(width, height);
      bezierSurfaceControlPoints[0] = {
          -1.5f / 5 * width, -1.5f / 5 * height, 1.5f / 5 * minDim};
      bezierSurfaceControlPoints[BEZIER_SURFACE_DEGREE_OF_U_PARAMETER] = {
          -1.5f / 5 * width, -1.5f / 5 * height, -1.5f / 5 * minDim};
      bezierSurfaceControlPoints[BEZIER_SURFACE_DEGREE_OF_V_PARAMETER *
                                 (BEZIER_SURFACE_DEGREE_OF_U_PARAMETER + 1)] = {
          1.5f / 5 * width, -1.5f / 5 * height, 1.5f / 5 * minDim};
      bezierSurfaceControlPoints[BEZIER_SURFACE_DEGREE_OF_V_PARAMETER *
                                     (BEZIER_SURFACE_DEGREE_OF_U_PARAMETER +
                                         1) +
                                 BEZIER_SURFACE_DEGREE_OF_U_PARAMETER] = {
          1.5f / 5 * width, -1.5f / 5 * height, -1.5f / 5 * minDim};
      calculateBezierSurfaceCurvePoints();
      break;
    }
    break;
  case RANDOM_2D_POINTS_MENU_OPTION:
    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID:
      randomizeVectorValues(bezierSplinesControlPoints,
          BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS *
                  BEZIER_SPLINES_CURVE_DEGREE +
              1,
          2);

      for (int segmentIndex = 1;
          segmentIndex < BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS;
          segmentIndex++) {
        int jointIndex = segmentIndex * BEZIER_SPLINES_CURVE_DEGREE;

        bezierSplinesControlPoints[jointIndex + 1][0] =
            2.0f * bezierSplinesControlPoints[jointIndex][0] -
            bezierSplinesControlPoints[jointIndex - 1][0];
        bezierSplinesControlPoints[jointIndex + 1][1] =
            2.0f * bezierSplinesControlPoints[jointIndex][1] -
            bezierSplinesControlPoints[jointIndex - 1][1];
        bezierSplinesControlPoints[jointIndex + 1][2] =
            2.0f * bezierSplinesControlPoints[jointIndex][2] -
            bezierSplinesControlPoints[jointIndex - 1][2];
      }

      calculateBezierSplinesCurvePoints();
      break;
    case CLOSED_BEZIER_CURVE_QUESTION_ID:
      randomizeVectorValues(closedBezierCurveControlPoints,
          CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE, 2);
      closedBezierCurveControlPoints.emplace_back(
          closedBezierCurveControlPoints.at(0));
      calculateClosedBezierCurveCurvePoints();
      break;
    case B_SPLINES_QUESTION_ID:
      randomizeVectorValues(
          bSplinesControlPoints, B_SPLINES_NUMBER_OF_SPLINE_SEGMENTS + 3, 2);
      calculateBSplinesCurvePoints();
      break;
    case BEZIER_SURFACE_QUESTION_ID:
      break;
    }
    break;
  case RESET_CAMERA_MENU_OPTION:
    modelviewMatricesMap[currentQuestionID] = identityMatrixGLdouble;
    modelviewOldMatricesMap[currentQuestionID] = identityMatrixGLdouble;
    break;
  case TOGGLE_LINE_POINTS_VISUALIZATION_MENU_OPTION:
    displayCurvesAsLines = !displayCurvesAsLines;
    break;
  case TOGGLE_SURFACE_POINTS_VISUALIZATION_MENU_OPTION:
    displaySurfaceAsSurface = !displaySurfaceAsSurface;
    break;
  case PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION:
    std::cout << "Click one of the first 4 menu options to change the question "
                 "solution shown. The data of the other questions will be saved"
              << std::endl;
    std::cout << "Click \"Clear All Points\" to remove all points that have "
                 "been created with user interaction"
              << std::endl;
    std::cout << "Click \"Reload Default Points\" to see the solution that was "
                 "shown when the specific question was displayed initially"
              << std::endl;
    std::cout << "Click \"Select Random Points\" to see a randomized solution "
                 "to the current question"
              << std::endl;
    std::cout
        << "Click \"Select Random 2D Points\" to see a randomized solution "
           "to the current question with all its points on the same plane"
        << std::endl;
    std::cout << "Click \"Reset Camera\" to undo all movements and rotations "
                 "made with the keyboard and mouse"
              << std::endl;
    std::cout << "Click \"Toggle Curve Visualization\" to display the curves "
                 "either with points or with lines"
              << std::endl;
    std::cout
        << "Click \"Toggle Surface Visualization\" to display the surface "
           "either with points or with surface"
        << std::endl;
    std::cout << "Hold SHIFT and use the mouse or the arrow keys, to move the "
                 "objects left/right/top/bottom"
              << std::endl;
    std::cout
        << "Hold SHIFT+Z and use the up/down arrow keys, or hold SHIFT and use "
           "the mouse wheel"
           "or move the mouse vertically to move the objects on the z-axis"
        << std::endl;
    std::cout << "Hold CTRL and use the mouse or the arrow keys, to rotate the "
                 "objects around the x and y axis"
              << std::endl;
    std::cout << "Hold CTRL+Z and use the arrow keys or hold CTRL and use the "
                 "mouse wheel or the "
                 "mouse circularly to rotate the objects around the z axis"
              << std::endl;
    std::cout << "The title of the window changes to reflect the currently "
                 "viewed question, after a question is manually selected"
              << std::endl;
    break;
  case RELOAD_DEFAULT_POINTS_MENU_OPTION:
    bezierSurfaceControlPoints = getBezierSurfaceControlPointsDefaultPoints();
    calculateBezierSurfaceCurvePoints();
    break;
  }
  glutPostRedisplay();
}

// Create all right-click menus and attach the default one
void createMenus() {
  // Default menu
  int defaultMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("2 Cubic B Splines", B_SPLINES_MENU_OPTION);
  glutAddMenuEntry("6th Degree Bezier Curve", CLOSED_BEZIER_CURVE_MENU_OPTION);
  glutAddMenuEntry("2 Cubic Bezier Splines", BEZIER_SPLINES_MENU_OPTION);
  glutAddMenuEntry(
      "Bicubic Surface with 16 Control Points", BEZIER_SURFACE_MENU_OPTION);
  glutAddMenuEntry("Clear All Points", CLEAR_POINTS_MENU_OPTION);
  glutAddMenuEntry("Select Random Points", RANDOM_POINTS_MENU_OPTION);
  glutAddMenuEntry("Select Random 2D Points", RANDOM_2D_POINTS_MENU_OPTION);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION);
  glutAddMenuEntry("Toggle Curve Visualization",
      TOGGLE_LINE_POINTS_VISUALIZATION_MENU_OPTION);
  glutAddMenuEntry(
      "Print Tooltip To Console", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION);

  std::vector<int> group1RightClickMenuQuestions = {BEZIER_SPLINES_QUESTION_ID,
      CLOSED_BEZIER_CURVE_QUESTION_ID, B_SPLINES_QUESTION_ID};
  for (int questionID : group1RightClickMenuQuestions) {
    rightClickMenuIDsMap[questionID] = defaultMenuID;
  }

  // 16 point bezier surface menu
  int bicubicSurfaceMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("2 Cubic B Splines", B_SPLINES_MENU_OPTION);
  glutAddMenuEntry("6th Degree Bezier Curve", CLOSED_BEZIER_CURVE_MENU_OPTION);
  glutAddMenuEntry("2 Cubic Bezier Splines", BEZIER_SPLINES_MENU_OPTION);
  glutAddMenuEntry(
      "Bicubic Surface with 16 Control Points", BEZIER_SURFACE_MENU_OPTION);
  glutAddMenuEntry("Reload Default Points", RELOAD_DEFAULT_POINTS_MENU_OPTION);
  glutAddMenuEntry("Select Random Points", RANDOM_POINTS_MENU_OPTION);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION);
  glutAddMenuEntry("Toggle Surface Visualization",
      TOGGLE_SURFACE_POINTS_VISUALIZATION_MENU_OPTION);
  glutAddMenuEntry(
      "Print Tooltip To Console", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION);

  std::vector<int> group2RightClickMenuQuestions = {BEZIER_SURFACE_QUESTION_ID};
  for (int questionID : group2RightClickMenuQuestions) {
    rightClickMenuIDsMap[questionID] = bicubicSurfaceMenuID;
  }

  glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
  glutAttachMenu(GLUT_RIGHT_BUTTON);
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);

  glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
  // GLUT_MULTISAMPLE: Make lines smoother and points rounded
  // Defaults: GLUT_RGBA

  glutSetOption(GLUT_MULTISAMPLE, 8); // Request 8x MSAA

  glutInitWindowSize(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);
  glutCreateWindow("OpenGL Project 1 Remastered");
  menuHandler(INITIAL_PROJECT_QUESTION);

  glutReshapeFunc(windowResized);

  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);

  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glClearDepth(1.0f); // Done by default already

  glutDisplayFunc(display);
  glutMouseFunc(mouse);
  glutMouseWheelFunc(mouseWheel);
  glutMotionFunc(motion);
  glutKeyboardFunc(keyboard);
  glutKeyboardUpFunc(keyboardUp);
  glutSpecialFunc(special);
  glutSpecialUpFunc(specialUp);
  createMenus();

  windowResized(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);

  initModelviewMatrices();
  bezierSurfaceControlPoints = getBezierSurfaceControlPointsDefaultPoints();
  calculateBezierSurfaceCurvePoints();

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glutMainLoop();
  return 0;
}
