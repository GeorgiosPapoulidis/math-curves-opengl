#pragma once
#include <GL/freeglut.h>
#include <array>
#include <map>
#include <random>
#include <vector>

inline constexpr int BEZIER_SPLINES_QUESTION_ID = 0;
inline constexpr int CLOSED_BEZIER_CURVE_QUESTION_ID = 1;
inline constexpr int B_SPLINES_QUESTION_ID = 2;
inline constexpr int BEZIER_PLANE_QUESTION_ID = 3;
inline constexpr int INITIAL_PROJECT_QUESTION = B_SPLINES_QUESTION_ID;
// IMPORTANT! KEEP THE VECTOR BELOW UPDATED
inline const std::vector<int> allQuestionIDs = {
    BEZIER_SPLINES_QUESTION_ID,
    CLOSED_BEZIER_CURVE_QUESTION_ID,
    B_SPLINES_QUESTION_ID,
    BEZIER_PLANE_QUESTION_ID,
};

inline constexpr int INITIAL_WINDOW_WIDTH = 800;
inline constexpr int INITIAL_WINDOW_HEIGHT = 800;

inline constexpr int MAXIMUM_POINT_DISTANCE = 20;

inline constexpr bool DEFAULT_DISPLAY_CURVES_AS_LINES = false;
inline constexpr bool DEFAULT_DISPLAY_PLANE_AS_SURFACE = false;

inline constexpr int BEZIER_SPLINES_MENU_OPTION = 0;
inline constexpr int CLOSED_BEZIER_CURVE_MENU_OPTION = 1;
inline constexpr int B_SPLINES_MENU_OPTION = 2;
inline constexpr int BEZIER_PLANE_MENU_OPTION = 3;
inline constexpr int CLEAR_POINTS_MENU_OPTION = 4;
inline constexpr int RANDOM_POINTS_MENU_OPTION = 5;
inline constexpr int RESET_CAMERA_MENU_OPTION = 6;
inline constexpr int TOGGLE_LINE_POINTS_VISUALIZATION_MENU_OPTION = 7;
inline constexpr int PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION = 8;
inline constexpr int RELOAD_DEFAULT_POINTS_MENU_OPTION = 9;
inline constexpr int RANDOM_2D_POINTS_MENU_OPTION = 10;
inline constexpr int TOGGLE_PLANE_POINTS_VISUALIZATION_MENU_OPTION = 11;

inline constexpr int X_AXIS_MOVEMENT_INCREMENT = 10;
inline constexpr int Y_AXIS_MOVEMENT_INCREMENT = 10;
inline constexpr int Z_AXIS_MOVEMENT_INCREMENT = 10;

inline constexpr int X_AXIS_ROTATION_INCREMENT = 10;
inline constexpr int Y_AXIS_ROTATION_INCREMENT = 10;
inline constexpr int Z_AXIS_ROTATION_INCREMENT = 10;

inline constexpr int MOUSE_DRAG_SENSITIVITY = 5;

inline constexpr double HORIZONTAL_TEXT_BOX_MARGIN = 40.0;
inline constexpr double VERTICAL_TEXT_BOX_MARGIN = 25.0;
inline constexpr double DEFAULT_FONT_SIZE = 18.0;
inline constexpr double DEFAULT_TEXT_RED_CHANNEL_VALUE = 0.0;
inline constexpr double DEFAULT_TEXT_GREEN_CHANNEL_VALUE = 0.0;
inline constexpr double DEFAULT_TEXT_BLUE_CHANNEL_VALUE = 0.0;
inline constexpr double DEFAULT_TEXT_ALPHA_CHANNEL_VALUE = 0.0;

inline constexpr int BEZIER_SPLINES_CURVE_DEGREE = 3;
inline constexpr int BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS = 2;
inline constexpr int BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT = 100;

inline constexpr int CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE = 6;
inline constexpr int CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE = 700;

inline constexpr int B_SPLINES_NUMBER_OF_SPLINE_SEGMENTS = 2;
inline constexpr int B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT = 100;

inline constexpr int BEZIER_PLANE_DEGREE_OF_U_PARAMETER = 3;
inline constexpr int BEZIER_PLANE_DEGREE_OF_V_PARAMETER = 3;
inline constexpr int BEZIER_PLANE_WIDTH_POINTS = 50;
inline constexpr int BEZIER_PLANE_HEIGHT_POINTS = 50;

extern const std::array<GLfloat, 16> identityMatrixGLfloat;
extern const std::array<GLdouble, 16> identityMatrixGLdouble;

extern std::map<int, std::array<GLdouble, 16>> modelviewMatricesMap;
extern std::map<int, std::array<GLdouble, 16>> modelviewOldMatricesMap;

extern std::mt19937 globalRNG;
extern std::uniform_real_distribution<float>
    globalNormalizedGLfloatDistribution;

extern std::map<int, int> rightClickMenuIDsMap;

extern int currentQuestionID;

extern bool leftButtonHeldDown;
extern bool zButtonHeldDown;
extern int keyboardModifiers;

extern int previousMouseWindowX, previousMouseWindowY;

extern bool displayCurvesAsLines;
extern bool displayPlaneAsSurface;

extern int bezierSplinesSelectedPoint;
extern bool bezierSplinesCreatingNewPoint;
extern std::vector<std::array<GLfloat, 3>> bezierSplinesControlPoints;
extern std::vector<std::array<GLfloat, 3>> bezierSplinesCurvePoints;

extern int closedBezierCurveSelectedPoint;
extern bool closedBezierCurveCreatingNewPoint;
extern std::vector<std::array<GLfloat, 3>> closedBezierCurveControlPoints;
extern std::vector<std::array<GLfloat, 3>> closedBezierCurveCurvePoints;

extern int bSplinesSelectedPoint;
extern bool bSplinesCreatingNewPoint;
extern std::vector<std::array<GLfloat, 3>> bSplinesControlPoints;
extern std::vector<std::array<GLfloat, 3>> bSplinesCurvePoints;

extern std::vector<std::array<GLfloat, 3>> bezierPlaneControlPoints;
extern std::vector<std::array<GLfloat, 3>> bezierPlaneCurvePoints;

// clang-format off
inline constexpr std::array<GLfloat, 16> identityMatrixGLfloat = {
	1.0, 0.0, 0.0, 0.0,
	0.0, 1.0, 0.0, 0.0,
	0.0, 0.0, 1.0, 0.0,
	0.0, 0.0, 0.0, 1.0
};

inline constexpr std::array<GLdouble, 16> identityMatrixGLdouble = {
	1.0, 0.0, 0.0, 0.0,
	0.0, 1.0, 0.0, 0.0,
	0.0, 0.0, 1.0, 0.0,
	0.0, 0.0, 0.0, 1.0
};
// clang-format on
