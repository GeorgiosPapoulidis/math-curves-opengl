#include "paintings.h"
#include "config.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <array>
#include <cstddef>

void bezierSplinesPaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrices[currentQuestionID].data());

  glDepthFunc(GL_LEQUAL);

  // Change curve display mode
  if (displayCurvesAsLines) {
    glLineWidth(CURVE_LINE_WIDTH);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(CURVE_POINT_SIZE);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_POINTS);
  }

  // Paint the curve first
  for (const std::array<GLfloat, 3> &curvePoint : bezierSplinesCurvePoints) {
    glVertex3fv(curvePoint.data());
  }
  glEnd();

  // Paint the unselected control points
  glColor3fv(CURVE_CONTROL_POINT_COLOR.data());
  glPointSize(CURVE_CONTROL_POINT_SIZE);
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < bezierSplinesControlPoints.size();
      controlPointIndex++) {
    if (bezierSplinesSelectedPointIndex.has_value() &&
        controlPointIndex == bezierSplinesSelectedPointIndex.value()) {
      continue;
    }
    const std::array<GLfloat, 3> &controlPoint =
        bezierSplinesControlPoints[controlPointIndex];
    glVertex3fv(controlPoint.data());
  }
  glEnd();

  // Paint the selected control point on top
  if (bezierSplinesSelectedPointIndex.has_value() &&
      bezierSplinesSelectedPointIndex.value() <
          bezierSplinesControlPoints.size()) {
    const std::array<GLfloat, 3> &selectedPoint =
        bezierSplinesControlPoints[bezierSplinesSelectedPointIndex.value()];
    glColor3fv(CURVE_SELECTED_CONTROL_POINT_COLOR.data());
    glPointSize(CURVE_SELECTED_CONTROL_POINT_SIZE);
    glBegin(GL_POINTS);
    glVertex3fv(selectedPoint.data());
    glEnd();
  }
}

void closedBezierCurvePaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrices[currentQuestionID].data());

  glDepthFunc(GL_LEQUAL);

  // Change curve display mode
  if (displayCurvesAsLines) {
    glLineWidth(CURVE_LINE_WIDTH);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(CURVE_POINT_SIZE);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_POINTS);
  }

  // Paint the curve first
  for (const std::array<GLfloat, 3> &curvePoint :
      closedBezierCurveCurvePoints) {
    glVertex3fv(curvePoint.data());
  }
  glEnd();

  const bool skipClosingDuplicateFirstPoint =
      closedBezierCurveControlPoints.size() ==
      CLOSED_BEZIER_CURVE_TOTAL_CONTROL_POINTS;

  // Paint the unselected control points
  glColor3fv(CURVE_CONTROL_POINT_COLOR.data());
  glPointSize(CURVE_CONTROL_POINT_SIZE);
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < closedBezierCurveControlPoints.size();
      controlPointIndex++) {
    if (controlPointIndex == 0 && skipClosingDuplicateFirstPoint) {
      continue;
    }
    if (closedBezierCurveSelectedPointIndex.has_value() &&
        controlPointIndex == closedBezierCurveSelectedPointIndex.value()) {
      continue;
    }
    const std::array<GLfloat, 3> &controlPoint =
        closedBezierCurveControlPoints[controlPointIndex];
    glVertex3fv(controlPoint.data());
  }
  glEnd();

  // Paint the selected control point on top
  if (closedBezierCurveSelectedPointIndex.has_value() &&
      closedBezierCurveSelectedPointIndex.value() <
          closedBezierCurveControlPoints.size()) {
    const std::array<GLfloat, 3> &selectedPoint =
        closedBezierCurveControlPoints[closedBezierCurveSelectedPointIndex
                .value()];
    glColor3fv(CURVE_SELECTED_CONTROL_POINT_COLOR.data());
    glPointSize(CURVE_SELECTED_CONTROL_POINT_SIZE);
    glBegin(GL_POINTS);
    glVertex3fv(selectedPoint.data());
    glEnd();
  }
}

void bSplinesPaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrices[currentQuestionID].data());

  glDepthFunc(GL_LEQUAL);

  // Change curve display mode
  if (displayCurvesAsLines) {
    glLineWidth(CURVE_LINE_WIDTH);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(CURVE_POINT_SIZE);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_POINTS);
  }

  // Paint the curve
  for (const std::array<GLfloat, 3> &curvePoint : bSplinesCurvePoints) {
    glVertex3fv(curvePoint.data());
  }
  glEnd();

  // Paint the unselected control points
  glColor3fv(CURVE_CONTROL_POINT_COLOR.data());
  glPointSize(CURVE_CONTROL_POINT_SIZE);
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < bSplinesControlPoints.size(); controlPointIndex++) {
    if (bSplinesSelectedPointIndex.has_value() &&
        controlPointIndex == bSplinesSelectedPointIndex.value()) {
      continue;
    }
    const std::array<GLfloat, 3> &controlPoint =
        bSplinesControlPoints[controlPointIndex];
    glVertex3fv(controlPoint.data());
  }
  glEnd();

  // Paint the selected control point on top
  if (bSplinesSelectedPointIndex.has_value() &&
      bSplinesSelectedPointIndex.value() < bSplinesControlPoints.size()) {
    const std::array<GLfloat, 3> &selectedPoint =
        bSplinesControlPoints[bSplinesSelectedPointIndex.value()];
    glColor3fv(CURVE_SELECTED_CONTROL_POINT_COLOR.data());
    glPointSize(CURVE_SELECTED_CONTROL_POINT_SIZE);
    glBegin(GL_POINTS);
    glVertex3fv(selectedPoint.data());
    glEnd();
  }
}

void bezierSurfacePaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrices[currentQuestionID].data());

  glDepthFunc(GL_LEQUAL);

  // Draw corner control points
  glPointSize(SURFACE_CORNER_CONTROL_POINT_SIZE);
  glColor3fv(SURFACE_CORNER_CONTROL_POINT_COLOR.data());
  glBegin(GL_POINTS);
  for (std::size_t cornerIndex : BEZIER_SURFACE_CORNER_INDICES) {
    const std::array<GLfloat, 3> &cornerPoint =
        bezierSurfaceControlPoints[cornerIndex];
    glVertex3fv(cornerPoint.data());
  }
  glEnd();

  // Draw the rest of the control points
  glPointSize(SURFACE_INTERIOR_CONTROL_POINT_SIZE);
  glColor3fv(SURFACE_INTERIOR_CONTROL_POINT_COLOR.data());
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < bezierSurfaceControlPoints.size();
      controlPointIndex++) {
    if (std::find(BEZIER_SURFACE_CORNER_INDICES.begin(),
            BEZIER_SURFACE_CORNER_INDICES.end(),
            controlPointIndex) != BEZIER_SURFACE_CORNER_INDICES.end()) {
      continue;
    }
    const std::array<GLfloat, 3> &controlPoint =
        bezierSurfaceControlPoints[controlPointIndex];
    glVertex3fv(controlPoint.data());
  }
  glEnd();

  // Draw surface
  if (displaySurfaceAsSurface) {
    glBegin(GL_QUADS);
    for (std::size_t rowIndex = 0;
        rowIndex < BEZIER_SURFACE_NUMBER_OF_ROW_POINTS - 1; rowIndex++) {
      for (std::size_t columnIndex = 0;
          columnIndex < BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS - 1;
          columnIndex++) {
        // Calculate indices for the 4 neighbouring Quad points
        std::size_t quadPointIndex1 =
            rowIndex * BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS + columnIndex;
        std::size_t quadPointIndex2 =
            rowIndex * BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS +
            (columnIndex + 1);
        std::size_t quadPointIndex3 =
            (rowIndex + 1) * BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS +
            (columnIndex + 1);
        std::size_t quadPointIndex4 =
            (rowIndex + 1) * BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS +
            columnIndex;

        const std::array<GLfloat, 3> &quadPoint1 =
            bezierSurfaceSurfacePoints[quadPointIndex1];
        const std::array<GLfloat, 3> &quadPoint2 =
            bezierSurfaceSurfacePoints[quadPointIndex2];
        const std::array<GLfloat, 3> &quadPoint3 =
            bezierSurfaceSurfacePoints[quadPointIndex3];
        const std::array<GLfloat, 3> &quadPoint4 =
            bezierSurfaceSurfacePoints[quadPointIndex4];

        glColor3fv(bezierSurfaceSurfaceColors[quadPointIndex1].data());
        glVertex3fv(quadPoint1.data());
        glColor3fv(bezierSurfaceSurfaceColors[quadPointIndex2].data());
        glVertex3fv(quadPoint2.data());
        glColor3fv(bezierSurfaceSurfaceColors[quadPointIndex3].data());
        glVertex3fv(quadPoint3.data());
        glColor3fv(bezierSurfaceSurfaceColors[quadPointIndex4].data());
        glVertex3fv(quadPoint4.data());
      }
    }
    glEnd();
  } else {
    glPointSize(SURFACE_SAMPLE_POINT_SIZE);
    glBegin(GL_POINTS);
    for (std::size_t surfacePointIndex = 0;
        surfacePointIndex < bezierSurfaceSurfacePoints.size();
        surfacePointIndex++) {
      const std::array<GLfloat, 3> &surfacePoint =
          bezierSurfaceSurfacePoints[surfacePointIndex];
      glColor3fv(bezierSurfaceSurfaceColors[surfacePointIndex].data());
      glVertex3fv(surfacePoint.data());
    }
    glEnd();
  }
}
