#include "paintings.h"
#include "config.h"
#include "curveCalculations.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <string>

void bezierSplinesPaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatricesMap[currentQuestionID].data());

  glDepthFunc(GL_LEQUAL);

  // Change curve display mode
  if (displayCurvesAsLines) {
    glLineWidth(2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_POINTS);
  }

  // Paint the curve first
  for (const std::array<GLfloat, 3> &curvePoint : bezierSplinesCurvePoints) {
    glVertex3f(curvePoint[0], curvePoint[1], curvePoint[2]);
  }
  glEnd();

  // Paint the control points
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < bezierSplinesControlPoints.size();
      controlPointIndex++) {
    if (bezierSplinesSelectedPoint >= 0 &&
        controlPointIndex ==
            static_cast<std::size_t>(bezierSplinesSelectedPoint)) {
      glColor3f(1.0f, 0.0f, 1.0f);
      glPointSize(10.0f);
      glBegin(GL_POINTS);
      glVertex3f(bezierSplinesControlPoints.at(controlPointIndex)[0],
          bezierSplinesControlPoints.at(controlPointIndex)[1],
          bezierSplinesControlPoints.at(controlPointIndex)[2]);
      glEnd();
    } else {
      glColor3f(0.0f, 0.0f, 1.0f);
      glPointSize(5.0f);
      glBegin(GL_POINTS);
      glVertex3f(bezierSplinesControlPoints.at(controlPointIndex)[0],
          bezierSplinesControlPoints.at(controlPointIndex)[1],
          bezierSplinesControlPoints.at(controlPointIndex)[2]);
      glEnd();
    }
  }
}

void closedBezierCurvePaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatricesMap[currentQuestionID].data());

  glDepthFunc(GL_LEQUAL);

  // Change curve display mode
  if (displayCurvesAsLines) {
    glLineWidth(2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_POINTS);
  }

  // Paint the curve first
  for (const std::array<GLfloat, 3> &curvePoint :
      closedBezierCurveCurvePoints) {
    glVertex3f(curvePoint[0], curvePoint[1], curvePoint[2]);
  }
  glEnd();

  // Paint the control points
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < closedBezierCurveControlPoints.size();
      controlPointIndex++) {
    if (closedBezierCurveSelectedPoint >= 0 &&
        controlPointIndex ==
            static_cast<std::size_t>(closedBezierCurveSelectedPoint)) {
      glColor3f(1.0f, 0.0f, 1.0f);
      glPointSize(10.0f);
      glBegin(GL_POINTS);
      glVertex3f(closedBezierCurveControlPoints.at(controlPointIndex)[0],
          closedBezierCurveControlPoints.at(controlPointIndex)[1],
          closedBezierCurveControlPoints.at(controlPointIndex)[2]);
      glEnd();
    } else {
      glColor3f(0.0f, 0.0f, 1.0f);
      glPointSize(5.0f);
      glBegin(GL_POINTS);
      glVertex3f(closedBezierCurveControlPoints.at(controlPointIndex)[0],
          closedBezierCurveControlPoints.at(controlPointIndex)[1],
          closedBezierCurveControlPoints.at(controlPointIndex)[2]);
      glEnd();
    }
  }
}

void bSplinesPaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatricesMap[currentQuestionID].data());

  glDepthFunc(GL_LEQUAL);

  // Change curve display mode
  if (displayCurvesAsLines) {
    glLineWidth(2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(2.0f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_POINTS);
  }

  // Paint the curve
  for (const std::array<GLfloat, 3> &curvePoint : bSplinesCurvePoints) {
    glVertex3f(curvePoint[0], curvePoint[1], curvePoint[2]);
  }
  glEnd();

  // Paint the control points
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < bSplinesControlPoints.size(); controlPointIndex++) {
    if (bSplinesSelectedPoint >= 0 &&
        controlPointIndex == static_cast<std::size_t>(bSplinesSelectedPoint)) {
      glColor3f(1.0f, 0.0f, 1.0f);
      glPointSize(10.0f);
      glBegin(GL_POINTS);
      glVertex3f(bSplinesControlPoints.at(controlPointIndex)[0],
          bSplinesControlPoints.at(controlPointIndex)[1],
          bSplinesControlPoints.at(controlPointIndex)[2]);
      glEnd();
    } else {
      glColor3f(0.0f, 0.0f, 1.0f);
      glPointSize(5.0f);
      glBegin(GL_POINTS);
      glVertex3f(bSplinesControlPoints.at(controlPointIndex)[0],
          bSplinesControlPoints.at(controlPointIndex)[1],
          bSplinesControlPoints.at(controlPointIndex)[2]);
      glEnd();
    }
  }
}

void bezierPlanePaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatricesMap[currentQuestionID].data());

  // Print corner control points
  glPointSize(10.0f);
  glColor3f(1.0f, 0.0f, 1.0f);

  int cornerTopLeft = 0;
  int cornerTopRight = BEZIER_PLANE_DEGREE_OF_U_PARAMETER;
  int cornerBottomLeft = BEZIER_PLANE_DEGREE_OF_V_PARAMETER *
                         (BEZIER_PLANE_DEGREE_OF_U_PARAMETER + 1);
  int cornerBottomRight = BEZIER_PLANE_DEGREE_OF_V_PARAMETER *
                              (BEZIER_PLANE_DEGREE_OF_U_PARAMETER + 1) +
                          BEZIER_PLANE_DEGREE_OF_U_PARAMETER;

  int corners[4] = {
      cornerTopLeft, cornerTopRight, cornerBottomLeft, cornerBottomRight};

  glBegin(GL_POINTS);
  for (int index : corners) {
    glVertex3f(bezierPlaneControlPoints.at(index)[0],
        bezierPlaneControlPoints.at(index)[1],
        bezierPlaneControlPoints.at(index)[2]);
  }
  glEnd();

  // Print the rest of the control points
  glPointSize(4.0f);
  glColor3f(1.0f, 0.0f, 0.0f);
  glBegin(GL_POINTS);

  for (std::size_t i = 0; i < bezierPlaneControlPoints.size(); ++i) {
    if (std::find(std::begin(corners), std::end(corners), i) !=
        std::end(corners)) {
      continue;
    }
    glVertex3f(bezierPlaneControlPoints.at(i)[0],
        bezierPlaneControlPoints.at(i)[1], bezierPlaneControlPoints.at(i)[2]);
  }
  glEnd();

  // Print plane
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);

  if (displayPlaneAsSurface) {
    glBegin(GL_QUADS);
    for (int j = 0; j < BEZIER_PLANE_HEIGHT_POINTS - 1; j++) {
      for (int i = 0; i < BEZIER_PLANE_WIDTH_POINTS - 1; i++) {
        // Calculate indices for the 4 neighbouring Quad points
        int quadPointIndex1 = j * BEZIER_PLANE_WIDTH_POINTS + i;
        int quadPointIndex2 = j * BEZIER_PLANE_WIDTH_POINTS + (i + 1);
        int quadPointIndex3 = (j + 1) * BEZIER_PLANE_WIDTH_POINTS + (i + 1);
        int quadPointIndex4 = (j + 1) * BEZIER_PLANE_WIDTH_POINTS + i;

        const std::array<GLfloat, 3> &p0 =
            bezierPlaneCurvePoints[quadPointIndex1];
        const std::array<GLfloat, 3> &p1 =
            bezierPlaneCurvePoints[quadPointIndex2];
        const std::array<GLfloat, 3> &p2 =
            bezierPlaneCurvePoints[quadPointIndex3];
        const std::array<GLfloat, 3> &p3 =
            bezierPlaneCurvePoints[quadPointIndex4];

        applyBrightColor(p0);
        glVertex3f(p0[0], p0[1], p0[2]);
        applyBrightColor(p1);
        glVertex3f(p1[0], p1[1], p1[2]);
        applyBrightColor(p2);
        glVertex3f(p2[0], p2[1], p2[2]);
        applyBrightColor(p3);
        glVertex3f(p3[0], p3[1], p3[2]);
      }
    }
    glEnd();
  } else {
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (const std::array<GLfloat, 3> &p : bezierPlaneCurvePoints) {
      applyBrightColor(p);
      glVertex3f(p[0], p[1], p[2]);
    }
    glEnd();
  }
}

void printTextBox(const std::string &text, double leftSide, double rightSide,
    double bottomSide, double topSide, double depth, double marginX,
    double marginY, double fontSize, GLfloat redChannel, GLfloat greenChannel,
    GLfloat blueChannel);
