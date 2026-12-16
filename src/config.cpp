#include "config.h"

static constexpr std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
createInitialModelviewMatrices() {
  std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT> matrices{};
  matrices.fill(IDENTITY_MATRIX_GLDOUBLE);
  return matrices;
}

std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT> modelviewMatrices =
    createInitialModelviewMatrices();
std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
    previousModelviewMatrices = createInitialModelviewMatrices();

std::mt19937 globalRNG(std::random_device{}());
std::uniform_real_distribution<double> globalNormalizedDoubleDistribution(
    0.0, 1.0);

std::array<int, QUESTION_ID_COUNT> rightClickMenuIDs;

QuestionID currentQuestionID = INITIAL_PROJECT_QUESTION_ID;

bool leftMouseButtonHeldDown = false;
bool zKeyHeldDown = false;
bool leftShiftKeyHeldDown = false;
bool rightShiftKeyHeldDown = false;
bool leftCtrlKeyHeldDown = false;
bool rightCtrlKeyHeldDown = false;
int keyboardModifiers = 0;

int previousMouseWindowX = -1;
int previousMouseWindowY = -1;

bool displayCurvesAsLines = DEFAULT_DISPLAY_CURVES_AS_LINES;
bool displaySurfaceAsSurface = DEFAULT_DISPLAY_SURFACE_AS_SURFACE;

std::optional<std::size_t> bezierSplinesSelectedPointIndex = std::nullopt;
bool bezierSplinesCreatingNewPoint = false;
std::vector<std::array<double, 3>> bezierSplinesControlPoints;
std::vector<std::array<double, 3>> bezierSplinesCurvePoints;

std::optional<std::size_t> closedBezierCurveSelectedPointIndex = std::nullopt;
bool closedBezierCurveCreatingNewPoint = false;
std::vector<std::array<double, 3>> closedBezierCurveControlPoints;
std::vector<std::array<double, 3>> closedBezierCurveCurvePoints;

std::optional<std::size_t> bSplinesSelectedPointIndex = std::nullopt;
bool bSplinesCreatingNewPoint = false;
std::vector<std::array<double, 3>> bSplinesControlPoints;
std::vector<std::array<double, 3>> bSplinesCurvePoints;

std::vector<std::array<double, 3>> bezierSurfaceControlPoints;
std::vector<std::array<double, 3>> bezierSurfaceSurfacePoints;
std::vector<std::array<GLfloat, 3>> bezierSurfaceSurfaceColors;
