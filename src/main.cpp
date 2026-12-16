#include "camera.h"
#include "config.h"
#include "curveCalculations.h"
#include "keyboard.h"
#include "mathUtils.h"
#include "mouse.h"
#include "paintings.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <array>
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

static void menuStatus(int status, int, int) {
  if (status == GLUT_MENU_IN_USE) {
    clearInputState();
    glutPostRedisplay();
  }
}

static void display() {
  switch (currentQuestionID) {
  case BEZIER_SPLINES_QUESTION_ID:
    bezierSplinesPaint(modelviewMatrices[currentQuestionID],
        bezierSplinesControlPoints, bezierSplinesCurvePoints,
        bezierSplinesSelectedPointIndex, displayCurvesAsLines);
    break;
  case CLOSED_BEZIER_CURVE_QUESTION_ID:
    closedBezierCurvePaint(modelviewMatrices[currentQuestionID],
        closedBezierCurveControlPoints, closedBezierCurveCurvePoints,
        closedBezierCurveSelectedPointIndex, displayCurvesAsLines);
    break;
  case B_SPLINES_QUESTION_ID:
    bSplinesPaint(modelviewMatrices[currentQuestionID], bSplinesControlPoints,
        bSplinesCurvePoints, bSplinesSelectedPointIndex, displayCurvesAsLines);
    break;
  case BEZIER_SURFACE_QUESTION_ID:
    bezierSurfacePaint(modelviewMatrices[currentQuestionID],
        bezierSurfaceControlPoints, bezierSurfaceSurfacePoints,
        bezierSurfaceSurfaceColors, displaySurfaceAsSurface);
    break;
  default:
    std::cerr << "Invalid question ID for display.\n";
    break;
  }
  glutSwapBuffers();
}

static void menuHandler(int menuOption) {
  clearAllPointInteractions();

  switch (menuOption) {
  case BEZIER_SPLINES_MENU_OPTION:
    currentQuestionID = BEZIER_SPLINES_QUESTION_ID;
    glutSetMenu(rightClickMenuIDs[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    glutSetWindowTitle("Bezier Splines");
    glutPostRedisplay();
    break;
  case CLOSED_BEZIER_CURVE_MENU_OPTION:
    currentQuestionID = CLOSED_BEZIER_CURVE_QUESTION_ID;
    glutSetMenu(rightClickMenuIDs[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    glutSetWindowTitle("Closed Bezier Curve");
    glutPostRedisplay();
    break;
  case B_SPLINES_MENU_OPTION:
    currentQuestionID = B_SPLINES_QUESTION_ID;
    glutSetMenu(rightClickMenuIDs[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    glutSetWindowTitle("B-Splines");
    glutPostRedisplay();
    break;
  case BEZIER_SURFACE_MENU_OPTION:
    currentQuestionID = BEZIER_SURFACE_QUESTION_ID;
    glutSetMenu(rightClickMenuIDs[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    glutSetWindowTitle("Bezier Surface");
    glutPostRedisplay();
    break;
  case CLEAR_POINTS_MENU_OPTION:
    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID:
      bezierSplinesControlPoints.clear();
      bezierSplinesCurvePoints.clear();
      glutPostRedisplay();
      break;
    case CLOSED_BEZIER_CURVE_QUESTION_ID:
      closedBezierCurveControlPoints.clear();
      closedBezierCurveCurvePoints.clear();
      glutPostRedisplay();
      break;
    case B_SPLINES_QUESTION_ID:
      bSplinesControlPoints.clear();
      bSplinesCurvePoints.clear();
      glutPostRedisplay();
      break;
    case BEZIER_SURFACE_QUESTION_ID:
      bezierSurfaceControlPoints.clear();
      bezierSurfaceSurfacePoints.clear();
      bezierSurfaceSurfaceColors.clear();
      glutPostRedisplay();
      break;
    default:
      std::cerr << "Invalid question ID for clearing points.\n";
      break;
    }
    break;
  case RELOAD_DEFAULT_POINTS_MENU_OPTION:
    switch (currentQuestionID) {
    case BEZIER_SURFACE_QUESTION_ID: {
      bezierSurfaceControlPoints = getBezierSurfaceControlPointsDefaultPoints();
      if (std::optional<BezierSurfaceData> surfaceData =
              calculateBezierSurfaceSurfacePoints(bezierSurfaceControlPoints);
          surfaceData.has_value()) {
        bezierSurfaceSurfacePoints = std::move(surfaceData->points);
        bezierSurfaceSurfaceColors = std::move(surfaceData->colors);
      }
      glutPostRedisplay();
      break;
    }
    default:
      std::cerr
          << "Reload default points is not supported for this question.\n";
      break;
    }
    break;
  case RANDOM_POINTS_MENU_OPTION:
    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID: {
      std::optional<std::vector<std::array<double, 3>>> randomizedPoints =
          randomizeControlPoints(BEZIER_SPLINES_TOTAL_CONTROL_POINTS,
              RandomPointDimensions::THREE_D,
              modelviewMatrices[currentQuestionID]);
      if (!randomizedPoints.has_value()) {
        break;
      }
      bezierSplinesControlPoints = std::move(randomizedPoints.value());

      enforceBezierSplinesC1Continuity(bezierSplinesControlPoints,
          BEZIER_SPLINES_CURVE_DEGREE,
          BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS);

      if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
              calculateBezierSplinesCurvePoints(bezierSplinesControlPoints);
          newCurvePoints.has_value()) {
        bezierSplinesCurvePoints = std::move(newCurvePoints.value());
      }
      glutPostRedisplay();
      break;
    }
    case CLOSED_BEZIER_CURVE_QUESTION_ID: {
      std::optional<std::vector<std::array<double, 3>>> randomizedPoints =
          randomizeControlPoints(CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE,
              RandomPointDimensions::THREE_D,
              modelviewMatrices[currentQuestionID]);
      if (!randomizedPoints.has_value()) {
        break;
      }
      closedBezierCurveControlPoints = std::move(randomizedPoints.value());
      std::array<double, 3> firstControlPoint =
          closedBezierCurveControlPoints[0];
      closedBezierCurveControlPoints.emplace_back(firstControlPoint);
      if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
              calculateClosedBezierCurveCurvePoints(
                  closedBezierCurveControlPoints);
          newCurvePoints.has_value()) {
        closedBezierCurveCurvePoints = std::move(newCurvePoints.value());
      }
      glutPostRedisplay();
      break;
    }
    case B_SPLINES_QUESTION_ID: {
      std::optional<std::vector<std::array<double, 3>>> randomizedPoints =
          randomizeControlPoints(B_SPLINES_TOTAL_CONTROL_POINTS,
              RandomPointDimensions::THREE_D,
              modelviewMatrices[currentQuestionID]);
      if (!randomizedPoints.has_value()) {
        break;
      }
      bSplinesControlPoints = std::move(randomizedPoints.value());
      if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
              calculateBSplinesCurvePoints(bSplinesControlPoints);
          newCurvePoints.has_value()) {
        bSplinesCurvePoints = std::move(newCurvePoints.value());
      }
      glutPostRedisplay();
      break;
    }
    case BEZIER_SURFACE_QUESTION_ID: {
      std::optional<std::vector<std::array<double, 3>>> randomizedPoints =
          randomizeControlPoints(BEZIER_SURFACE_TOTAL_CONTROL_POINTS,
              RandomPointDimensions::THREE_D,
              modelviewMatrices[currentQuestionID]);
      if (!randomizedPoints.has_value()) {
        break;
      }
      bezierSurfaceControlPoints = std::move(randomizedPoints.value());
      applyDefaultBezierSurfaceCorners(bezierSurfaceControlPoints);
      if (std::optional<BezierSurfaceData> surfaceData =
              calculateBezierSurfaceSurfacePoints(bezierSurfaceControlPoints);
          surfaceData.has_value()) {
        bezierSurfaceSurfacePoints = std::move(surfaceData->points);
        bezierSurfaceSurfaceColors = std::move(surfaceData->colors);
      }
      glutPostRedisplay();
      break;
    }
    default:
      std::cerr << "Invalid question ID for random point selection.\n";
      break;
    }
    break;
  case RANDOM_2D_POINTS_MENU_OPTION:
    switch (currentQuestionID) {
    case BEZIER_SPLINES_QUESTION_ID: {
      std::optional<std::vector<std::array<double, 3>>> randomizedPoints =
          randomizeControlPoints(BEZIER_SPLINES_TOTAL_CONTROL_POINTS,
              RandomPointDimensions::TWO_D,
              modelviewMatrices[currentQuestionID]);
      if (!randomizedPoints.has_value()) {
        break;
      }
      bezierSplinesControlPoints = std::move(randomizedPoints.value());

      enforceBezierSplinesC1Continuity(bezierSplinesControlPoints,
          BEZIER_SPLINES_CURVE_DEGREE,
          BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS);

      if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
              calculateBezierSplinesCurvePoints(bezierSplinesControlPoints);
          newCurvePoints.has_value()) {
        bezierSplinesCurvePoints = std::move(newCurvePoints.value());
      }
      glutPostRedisplay();
      break;
    }
    case CLOSED_BEZIER_CURVE_QUESTION_ID: {
      std::optional<std::vector<std::array<double, 3>>> randomizedPoints =
          randomizeControlPoints(CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE,
              RandomPointDimensions::TWO_D,
              modelviewMatrices[currentQuestionID]);
      if (!randomizedPoints.has_value()) {
        break;
      }
      closedBezierCurveControlPoints = std::move(randomizedPoints.value());
      std::array<double, 3> firstControlPoint =
          closedBezierCurveControlPoints[0];
      closedBezierCurveControlPoints.emplace_back(firstControlPoint);
      if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
              calculateClosedBezierCurveCurvePoints(
                  closedBezierCurveControlPoints);
          newCurvePoints.has_value()) {
        closedBezierCurveCurvePoints = std::move(newCurvePoints.value());
      }
      glutPostRedisplay();
      break;
    }
    case B_SPLINES_QUESTION_ID: {
      std::optional<std::vector<std::array<double, 3>>> randomizedPoints =
          randomizeControlPoints(B_SPLINES_TOTAL_CONTROL_POINTS,
              RandomPointDimensions::TWO_D,
              modelviewMatrices[currentQuestionID]);
      if (!randomizedPoints.has_value()) {
        break;
      }
      bSplinesControlPoints = std::move(randomizedPoints.value());
      if (std::optional<std::vector<std::array<double, 3>>> newCurvePoints =
              calculateBSplinesCurvePoints(bSplinesControlPoints);
          newCurvePoints.has_value()) {
        bSplinesCurvePoints = std::move(newCurvePoints.value());
      }
      glutPostRedisplay();
      break;
    }
    default:
      std::cerr << "Random 2D points is not supported for this question.\n";
      break;
    }
    break;
  case RESET_CAMERA_MENU_OPTION:
    resetCurrentCamera();
    glutPostRedisplay();
    break;
  case TOGGLE_CURVE_VISUALIZATION_MENU_OPTION:
    displayCurvesAsLines = !displayCurvesAsLines;
    glutPostRedisplay();
    break;
  case TOGGLE_SURFACE_VISUALIZATION_MENU_OPTION:
    displaySurfaceAsSurface = !displaySurfaceAsSurface;
    glutPostRedisplay();
    break;
  case PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION:
    std::cout << "Click one of the first 4 menu options to change the question "
                 "solution shown. The data of the other questions will be "
                 "saved.\n";
    std::cout << "Click \"Clear All Points\" to remove all points that have "
                 "been created with user interaction.\n";
    std::cout << "Click \"Reload Default Points\" to see the solution that was "
                 "shown when the specific question was displayed initially.\n";
    std::cout << "Click \"Select Random Points\" to see a randomized solution "
                 "to the current question.\n";
    std::cout << "Click \"Select Random 2D Points\" to see a randomized "
                 "solution to the current question with all its points on the "
                 "same plane.\n";
    std::cout << "Click \"Reset Camera\" to undo all movements and rotations "
                 "made with the keyboard and mouse.\n";
    std::cout << "Click \"Toggle Curve Visualization\" to display the curves "
                 "either with points or with lines.\n";
    std::cout << "Click \"Toggle Surface Visualization\" to display the "
                 "surface either with points or as a solid surface.\n";
    std::cout << "Hold SHIFT and use the mouse or the arrow keys to move the "
                 "objects left/right/top/bottom.\n";
    std::cout << "Hold SHIFT+Z and use the up/down arrow keys or move the "
                 "mouse vertically, or hold SHIFT and use the mouse wheel to "
                 "move the objects on the Z-axis.\n";
    std::cout << "Hold CTRL and use the mouse or the arrow keys to rotate the "
                 "objects around the X and Y axes.\n";
    std::cout << "Hold CTRL+Z and use the arrow keys or move the mouse "
                 "circularly, or hold CTRL and use the mouse wheel to rotate "
                 "the objects around the Z-axis.\n";
    std::cout << "The title of the window changes to reflect the currently "
                 "viewed question.\n"
              << std::flush;
    break;
  default:
    std::cerr << "Invalid menu option selected.\n";
    break;
  }
}

// Create all right-click menus
static void createMenus() {
  // Curves menu
  int curveMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("2 Cubic Bezier Splines", BEZIER_SPLINES_MENU_OPTION);
  glutAddMenuEntry("6th Degree Bezier Curve", CLOSED_BEZIER_CURVE_MENU_OPTION);
  glutAddMenuEntry("2 Cubic B-Splines", B_SPLINES_MENU_OPTION);
  glutAddMenuEntry(
      "Bicubic Surface with 16 Control Points", BEZIER_SURFACE_MENU_OPTION);
  glutAddMenuEntry("Clear All Points", CLEAR_POINTS_MENU_OPTION);
  glutAddMenuEntry("Select Random Points", RANDOM_POINTS_MENU_OPTION);
  glutAddMenuEntry("Select Random 2D Points", RANDOM_2D_POINTS_MENU_OPTION);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION);
  glutAddMenuEntry(
      "Toggle Curve Visualization", TOGGLE_CURVE_VISUALIZATION_MENU_OPTION);
  glutAddMenuEntry(
      "Print Tooltip To Console", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION);

  constexpr std::array<QuestionID, 3> curveRightClickMenuQuestions = {
      BEZIER_SPLINES_QUESTION_ID, CLOSED_BEZIER_CURVE_QUESTION_ID,
      B_SPLINES_QUESTION_ID};
  for (QuestionID questionID : curveRightClickMenuQuestions) {
    rightClickMenuIDs[questionID] = curveMenuID;
  }

  // Bezier surface menu
  int surfaceMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("2 Cubic Bezier Splines", BEZIER_SPLINES_MENU_OPTION);
  glutAddMenuEntry("6th Degree Bezier Curve", CLOSED_BEZIER_CURVE_MENU_OPTION);
  glutAddMenuEntry("2 Cubic B-Splines", B_SPLINES_MENU_OPTION);
  glutAddMenuEntry(
      "Bicubic Surface with 16 Control Points", BEZIER_SURFACE_MENU_OPTION);
  glutAddMenuEntry("Clear All Points", CLEAR_POINTS_MENU_OPTION);
  glutAddMenuEntry("Reload Default Points", RELOAD_DEFAULT_POINTS_MENU_OPTION);
  glutAddMenuEntry("Select Random Points", RANDOM_POINTS_MENU_OPTION);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION);
  glutAddMenuEntry(
      "Toggle Surface Visualization", TOGGLE_SURFACE_VISUALIZATION_MENU_OPTION);
  glutAddMenuEntry(
      "Print Tooltip To Console", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION);

  constexpr std::array<QuestionID, 1> surfaceRightClickMenuQuestions = {
      BEZIER_SURFACE_QUESTION_ID};
  for (QuestionID questionID : surfaceRightClickMenuQuestions) {
    rightClickMenuIDs[questionID] = surfaceMenuID;
  }
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);

  glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
  // GLUT_MULTISAMPLE: Make lines smoother and points rounded
  // Defaults: GLUT_RGBA

  glutSetOption(GLUT_MULTISAMPLE, MSAA_SAMPLE_COUNT); // Request MSAA

  glutInitWindowSize(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);
  glutCreateWindow("OpenGL Project 1 Remastered");

  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glClearColor(BACKGROUND_CLEAR_COLOR[0], BACKGROUND_CLEAR_COLOR[1],
      BACKGROUND_CLEAR_COLOR[2], BACKGROUND_CLEAR_COLOR[3]);
  glClearDepth(1.0); // Done by default already

  glutDisplayFunc(display);
  glutReshapeFunc(windowResized);
  glutMouseFunc(mouse);
  glutMotionFunc(motion);
  glutMouseWheelFunc(mouseWheel);
  glutKeyboardFunc(keyboard);
  glutKeyboardUpFunc(keyboardUp);
  glutSpecialFunc(special);
  glutSpecialUpFunc(specialUp);
  glutMenuStatusFunc(menuStatus);
  createMenus();

  windowResized(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);

  bezierSurfaceControlPoints = getBezierSurfaceControlPointsDefaultPoints();
  if (std::optional<BezierSurfaceData> surfaceData =
          calculateBezierSurfaceSurfacePoints(bezierSurfaceControlPoints);
      surfaceData.has_value()) {
    bezierSurfaceSurfacePoints = std::move(surfaceData->points);
    bezierSurfaceSurfaceColors = std::move(surfaceData->colors);
  }

  menuHandler(INITIAL_PROJECT_QUESTION_ID);

  glutMainLoop();
  return 0;
}
