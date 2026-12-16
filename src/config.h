#pragma once
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <optional>
#include <random>
#include <vector>

enum QuestionID : int {
  BEZIER_SPLINES_QUESTION_ID = 0,
  CLOSED_BEZIER_CURVE_QUESTION_ID,
  B_SPLINES_QUESTION_ID,
  BEZIER_SURFACE_QUESTION_ID,
  QUESTION_ID_COUNT
};
inline constexpr QuestionID INITIAL_PROJECT_QUESTION_ID = B_SPLINES_QUESTION_ID;
static_assert(INITIAL_PROJECT_QUESTION_ID >= 0 &&
                  INITIAL_PROJECT_QUESTION_ID < QUESTION_ID_COUNT,
    "Initial project question ID must be a valid QuestionID.");

enum MenuOption : int {
  BEZIER_SPLINES_MENU_OPTION = BEZIER_SPLINES_QUESTION_ID,
  CLOSED_BEZIER_CURVE_MENU_OPTION = CLOSED_BEZIER_CURVE_QUESTION_ID,
  B_SPLINES_MENU_OPTION = B_SPLINES_QUESTION_ID,
  BEZIER_SURFACE_MENU_OPTION = BEZIER_SURFACE_QUESTION_ID,
  CLEAR_POINTS_MENU_OPTION = QUESTION_ID_COUNT,
  RELOAD_DEFAULT_POINTS_MENU_OPTION,
  RANDOM_POINTS_MENU_OPTION,
  RANDOM_2D_POINTS_MENU_OPTION,
  RESET_CAMERA_MENU_OPTION,
  TOGGLE_CURVE_VISUALIZATION_MENU_OPTION,
  TOGGLE_SURFACE_VISUALIZATION_MENU_OPTION,
  PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION
};

inline constexpr int INITIAL_WINDOW_WIDTH = 800;
inline constexpr int INITIAL_WINDOW_HEIGHT = 800;
static_assert(INITIAL_WINDOW_WIDTH > 0 && INITIAL_WINDOW_HEIGHT > 0,
    "Initial window dimensions must be > 0.");
inline constexpr int MSAA_SAMPLE_COUNT = 8;
static_assert(MSAA_SAMPLE_COUNT >= 0, "MSAA sample count cannot be negative.");

inline constexpr double MAXIMUM_POINT_SELECTION_DISTANCE = 20.0;
static_assert(MAXIMUM_POINT_SELECTION_DISTANCE >= 0.0,
    "Maximum point selection distance cannot be negative.");

inline constexpr bool DEFAULT_DISPLAY_CURVES_AS_LINES = false;
inline constexpr bool DEFAULT_DISPLAY_SURFACE_AS_SURFACE = false;

inline constexpr GLfloat CURVE_LINE_WIDTH = 2.0f;
inline constexpr GLfloat CURVE_POINT_SIZE = 2.0f;
inline constexpr GLfloat CURVE_CONTROL_POINT_SIZE = 5.0f;
inline constexpr GLfloat CURVE_SELECTED_CONTROL_POINT_SIZE = 10.0f;
inline constexpr GLfloat SURFACE_CORNER_CONTROL_POINT_SIZE = 10.0f;
inline constexpr GLfloat SURFACE_INTERIOR_CONTROL_POINT_SIZE = 4.0f;
inline constexpr GLfloat SURFACE_SAMPLE_POINT_SIZE = 2.0f;
static_assert(CURVE_LINE_WIDTH > 0.0f && CURVE_POINT_SIZE > 0.0f &&
                  CURVE_CONTROL_POINT_SIZE > 0.0f &&
                  CURVE_SELECTED_CONTROL_POINT_SIZE > 0.0f &&
                  SURFACE_CORNER_CONTROL_POINT_SIZE > 0.0f &&
                  SURFACE_INTERIOR_CONTROL_POINT_SIZE > 0.0f &&
                  SURFACE_SAMPLE_POINT_SIZE > 0.0f,
    "All OpenGL line width and point size constants must be > 0.");

inline constexpr std::array<GLfloat, 4> BACKGROUND_CLEAR_COLOR = {
    1.0f, 1.0f, 1.0f, 1.0f};
inline constexpr std::array<GLfloat, 3> CURVE_COLOR = {0.0f, 1.0f, 0.0f};
inline constexpr std::array<GLfloat, 3> CURVE_CONTROL_POINT_COLOR = {
    0.0f, 0.0f, 1.0f};
inline constexpr std::array<GLfloat, 3> CURVE_SELECTED_CONTROL_POINT_COLOR = {
    1.0f, 0.0f, 1.0f};
inline constexpr std::array<GLfloat, 3> SURFACE_CORNER_CONTROL_POINT_COLOR = {
    1.0f, 0.0f, 1.0f};
inline constexpr std::array<GLfloat, 3> SURFACE_INTERIOR_CONTROL_POINT_COLOR = {
    1.0f, 0.0f, 0.0f};
inline constexpr double SURFACE_DEPTH_HUE_MULTIPLIER = 2.0;
template <std::size_t ChannelCount>
constexpr bool areColorChannelsInUnitRange(
    const std::array<GLfloat, ChannelCount> &color) {
  for (GLfloat channel : color) {
    if (channel < 0.0f || channel > 1.0f) {
      return false;
    }
  }
  return true;
}
static_assert(
    areColorChannelsInUnitRange(BACKGROUND_CLEAR_COLOR) &&
        areColorChannelsInUnitRange(CURVE_COLOR) &&
        areColorChannelsInUnitRange(CURVE_CONTROL_POINT_COLOR) &&
        areColorChannelsInUnitRange(CURVE_SELECTED_CONTROL_POINT_COLOR) &&
        areColorChannelsInUnitRange(SURFACE_CORNER_CONTROL_POINT_COLOR) &&
        areColorChannelsInUnitRange(SURFACE_INTERIOR_CONTROL_POINT_COLOR),
    "All color channels must be in [0.0, 1.0].");

inline constexpr double RANDOM_POINT_VIEWPORT_SPAN = 0.5;
static_assert(
    RANDOM_POINT_VIEWPORT_SPAN > 0.0 && RANDOM_POINT_VIEWPORT_SPAN <= 1.0,
    "Random point viewport span must be in (0.0, 1.0].");
inline constexpr double RANDOM_POINT_VIEWPORT_MARGIN =
    (1.0 - RANDOM_POINT_VIEWPORT_SPAN) / 2.0;

inline constexpr double X_AXIS_MOVEMENT_INCREMENT = 10.0;
inline constexpr double Y_AXIS_MOVEMENT_INCREMENT = 10.0;
inline constexpr double Z_AXIS_MOVEMENT_INCREMENT = 10.0;

inline constexpr double X_AXIS_ROTATION_INCREMENT_DEGREES = 10.0;
inline constexpr double Y_AXIS_ROTATION_INCREMENT_DEGREES = 10.0;
inline constexpr double Z_AXIS_ROTATION_INCREMENT_DEGREES = 10.0;
static_assert(X_AXIS_MOVEMENT_INCREMENT > 0.0 &&
                  Y_AXIS_MOVEMENT_INCREMENT > 0.0 &&
                  Z_AXIS_MOVEMENT_INCREMENT > 0.0 &&
                  X_AXIS_ROTATION_INCREMENT_DEGREES > 0.0 &&
                  Y_AXIS_ROTATION_INCREMENT_DEGREES > 0.0 &&
                  Z_AXIS_ROTATION_INCREMENT_DEGREES > 0.0,
    "All axis movement and rotation increments must be > 0.");

inline constexpr double MOUSE_DRAG_SENSITIVITY = 5.0;
static_assert(
    MOUSE_DRAG_SENSITIVITY > 0.0, "Mouse drag sensitivity must be > 0.");
inline constexpr double MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED = 1.0;
static_assert(MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED > 0.0,
    "Circular rotation minimum radius squared must be > 0.");

// clang-format off
inline constexpr std::array<GLdouble, 16> IDENTITY_MATRIX_GLDOUBLE = {
  1.0, 0.0, 0.0, 0.0,
  0.0, 1.0, 0.0, 0.0,
  0.0, 0.0, 1.0, 0.0,
  0.0, 0.0, 0.0, 1.0
};
// clang-format on

inline constexpr std::size_t BEZIER_SPLINES_CURVE_DEGREE{3};
inline constexpr std::size_t BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS{2};
inline constexpr std::size_t BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT{
    100};
static_assert(BEZIER_SPLINES_CURVE_DEGREE >= 3,
    "Bezier splines require degree >= 3 for "
    "independent C1 continuity handles.");
static_assert(BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS >= 1,
    "Bezier splines require at least 1 segment.");
static_assert(BEZIER_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT >= 2,
    "Bezier splines require at least 2 points per segment.");
inline constexpr std::size_t BEZIER_SPLINES_TOTAL_CONTROL_POINTS =
    BEZIER_SPLINES_NUMBER_OF_SPLINE_SEGMENTS * BEZIER_SPLINES_CURVE_DEGREE + 1;

inline constexpr std::size_t CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE{6};
inline constexpr std::size_t CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE{
    700};
static_assert(CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE >= 3,
    "Closed Bezier curve requires degree >= 3.");
static_assert(CLOSED_BEZIER_CURVE_NUMBER_OF_POINTS_FOR_CURVE >= 2,
    "Closed Bezier curve requires at least 2 points.");
inline constexpr std::size_t CLOSED_BEZIER_CURVE_TOTAL_CONTROL_POINTS =
    CLOSED_BEZIER_CURVE_DEGREE_OF_BEZIER_CURVE + 1;

inline constexpr std::size_t B_SPLINES_NUMBER_OF_SPLINE_SEGMENTS{2};
inline constexpr std::size_t B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT{100};
static_assert(B_SPLINES_NUMBER_OF_SPLINE_SEGMENTS >= 1,
    "B-Splines require at least 1 segment.");
static_assert(B_SPLINES_NUMBER_OF_POINTS_PER_SPLINE_SEGMENT >= 2,
    "B-Splines require at least 2 points per segment.");
inline constexpr std::size_t B_SPLINES_TOTAL_CONTROL_POINTS =
    B_SPLINES_NUMBER_OF_SPLINE_SEGMENTS + 3;

inline constexpr std::size_t BEZIER_SURFACE_COLUMN_DEGREE{3};
inline constexpr std::size_t BEZIER_SURFACE_ROW_DEGREE{3};
static_assert(
    BEZIER_SURFACE_COLUMN_DEGREE >= 1 && BEZIER_SURFACE_ROW_DEGREE >= 1,
    "Bezier surface degrees must be >= 1.");
inline constexpr std::size_t BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS{50};
inline constexpr std::size_t BEZIER_SURFACE_NUMBER_OF_ROW_POINTS{50};
static_assert(BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS >= 2 &&
                  BEZIER_SURFACE_NUMBER_OF_ROW_POINTS >= 2,
    "Bezier surface requires at least 2 points per axis.");
inline constexpr std::size_t BEZIER_SURFACE_CONTROL_POINT_COLUMNS =
    BEZIER_SURFACE_COLUMN_DEGREE + 1;
inline constexpr std::size_t BEZIER_SURFACE_CONTROL_POINT_ROWS =
    BEZIER_SURFACE_ROW_DEGREE + 1;
inline constexpr std::size_t BEZIER_SURFACE_TOTAL_CONTROL_POINTS =
    BEZIER_SURFACE_CONTROL_POINT_ROWS * BEZIER_SURFACE_CONTROL_POINT_COLUMNS;
inline constexpr std::array<std::size_t, 4> BEZIER_SURFACE_CORNER_INDICES = {0,
    BEZIER_SURFACE_COLUMN_DEGREE,
    (BEZIER_SURFACE_ROW_DEGREE * BEZIER_SURFACE_CONTROL_POINT_COLUMNS),
    (BEZIER_SURFACE_ROW_DEGREE * BEZIER_SURFACE_CONTROL_POINT_COLUMNS) +
        BEZIER_SURFACE_COLUMN_DEGREE};
inline constexpr double BEZIER_SURFACE_DEFAULT_UNIT_SCALE = 400.0 / 3.0;
inline constexpr auto BEZIER_SURFACE_DEFAULT_CONTROL_POINTS =
    std::to_array<std::array<double, 3>>({
        // Row 0 (low X)
        {-1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {-1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE, 0.0},
        {-1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {-1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},

        // Row 1
        {-0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {-0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE, 0.0,
            -0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE, 0.0},
        {-1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},

        // Row 2
        {0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE, 0.0,
            0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {-1.0 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE, 0.0, 0.0},

        // Row 3 (high X)
        {1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE, 0.0},
        {0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -0.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
        {1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE,
            -1.5 * BEZIER_SURFACE_DEFAULT_UNIT_SCALE},
    });
static_assert(BEZIER_SURFACE_DEFAULT_CONTROL_POINTS.size() ==
                  BEZIER_SURFACE_TOTAL_CONTROL_POINTS,
    "Update BEZIER_SURFACE_DEFAULT_CONTROL_POINTS when "
    "changing Bezier surface degrees.");

extern std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
    modelviewMatrices;
extern std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
    previousModelviewMatrices;

extern std::mt19937 globalRNG;
extern std::uniform_real_distribution<double>
    globalNormalizedDoubleDistribution;

extern std::array<int, QUESTION_ID_COUNT> rightClickMenuIDs;

extern QuestionID currentQuestionID;

extern bool leftMouseButtonHeldDown;
extern bool zKeyHeldDown;
extern bool leftShiftKeyHeldDown;
extern bool rightShiftKeyHeldDown;
extern bool leftCtrlKeyHeldDown;
extern bool rightCtrlKeyHeldDown;
extern int keyboardModifiers;

extern int previousMouseWindowX;
extern int previousMouseWindowY;

extern bool displayCurvesAsLines;
extern bool displaySurfaceAsSurface;

extern std::optional<std::size_t> bezierSplinesSelectedPointIndex;
extern bool bezierSplinesCreatingNewPoint;
extern std::vector<std::array<double, 3>> bezierSplinesControlPoints;
extern std::vector<std::array<double, 3>> bezierSplinesCurvePoints;

extern std::optional<std::size_t> closedBezierCurveSelectedPointIndex;
extern bool closedBezierCurveCreatingNewPoint;
extern std::vector<std::array<double, 3>> closedBezierCurveControlPoints;
extern std::vector<std::array<double, 3>> closedBezierCurveCurvePoints;

extern std::optional<std::size_t> bSplinesSelectedPointIndex;
extern bool bSplinesCreatingNewPoint;
extern std::vector<std::array<double, 3>> bSplinesControlPoints;
extern std::vector<std::array<double, 3>> bSplinesCurvePoints;

extern std::vector<std::array<double, 3>> bezierSurfaceControlPoints;
extern std::vector<std::array<double, 3>> bezierSurfaceSurfacePoints;
extern std::vector<std::array<GLfloat, 3>> bezierSurfaceSurfaceColors;
