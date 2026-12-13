#include "config.h"
#include <GL/freeglut.h>
#include <array>
#include <map>
#include <random>
#include <vector>

std::map<int, std::array<GLdouble, 16>> modelviewMatricesMap;
std::map<int, std::array<GLdouble, 16>> modelviewOldMatricesMap;

std::mt19937 globalRNG(std::random_device{}());
std::uniform_real_distribution<GLfloat> globalNormalizedGLfloatDistribution(
    0.0f, 1.0f);

std::map<int, int> rightClickMenuIDsMap;

int currentQuestionID = INITIAL_PROJECT_QUESTION;

bool leftButtonHeldDown = false;
bool zButtonHeldDown = false;
int keyboardModifiers = 0;

int previousMouseWindowX = -1;
int previousMouseWindowY = -1;

bool displayCurvesAsLines = DEFAULT_DISPLAY_CURVES_AS_LINES;
bool displaySurfaceAsSurface = DEFAULT_DISPLAY_SURFACE_AS_SURFACE;

int bezierSplinesSelectedPoint = -1;
bool bezierSplinesCreatingNewPoint = false;
std::vector<std::array<GLfloat, 3>> bezierSplinesControlPoints;
std::vector<std::array<GLfloat, 3>> bezierSplinesCurvePoints;

int closedBezierCurveSelectedPoint = -1;
bool closedBezierCurveCreatingNewPoint = false;
std::vector<std::array<GLfloat, 3>> closedBezierCurveControlPoints;
std::vector<std::array<GLfloat, 3>> closedBezierCurveCurvePoints;

int bSplinesSelectedPoint = -1;
bool bSplinesCreatingNewPoint = false;
std::vector<std::array<GLfloat, 3>> bSplinesControlPoints;
std::vector<std::array<GLfloat, 3>> bSplinesCurvePoints;

std::vector<std::array<GLfloat, 3>> bezierSurfaceControlPoints;
std::vector<std::array<GLfloat, 3>> bezierSurfaceCurvePoints;
