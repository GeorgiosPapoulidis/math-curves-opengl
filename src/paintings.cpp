#include "paintings.h"
#include "config.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <span>

void bezierSplinesPaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> curvePoints,
    std::optional<std::size_t> selectedPointIndex, bool drawAsLines) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrix.data());

  // Change curve display mode
  if (drawAsLines) {
    glLineWidth(CURVE_LINE_WIDTH);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(CURVE_POINT_SIZE);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_POINTS);
  }

  // Paint the curve first
  for (const std::array<double, 3> &curvePoint : curvePoints) {
    glVertex3dv(curvePoint.data());
  }
  glEnd();

  // Paint the unselected control points
  glColor3fv(CURVE_CONTROL_POINT_COLOR.data());
  glPointSize(CURVE_CONTROL_POINT_SIZE);
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < controlPoints.size(); controlPointIndex++) {
    if (selectedPointIndex.has_value() &&
        controlPointIndex == selectedPointIndex.value()) {
      continue;
    }
    const std::array<double, 3> &controlPoint =
        controlPoints[controlPointIndex];
    glVertex3dv(controlPoint.data());
  }
  glEnd();

  // Paint the selected control point on top
  if (selectedPointIndex.has_value() &&
      selectedPointIndex.value() < controlPoints.size()) {
    const std::array<double, 3> &selectedPoint =
        controlPoints[selectedPointIndex.value()];
    glColor3fv(CURVE_SELECTED_CONTROL_POINT_COLOR.data());
    glPointSize(CURVE_SELECTED_CONTROL_POINT_SIZE);
    glBegin(GL_POINTS);
    glVertex3dv(selectedPoint.data());
    glEnd();
  }
}

void closedBezierCurvePaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> curvePoints,
    std::optional<std::size_t> selectedPointIndex, bool drawAsLines) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrix.data());

  // Change curve display mode
  if (drawAsLines) {
    glLineWidth(CURVE_LINE_WIDTH);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(CURVE_POINT_SIZE);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_POINTS);
  }

  // Paint the curve first
  for (const std::array<double, 3> &curvePoint : curvePoints) {
    glVertex3dv(curvePoint.data());
  }
  glEnd();

  const bool skipClosingDuplicateFirstPoint =
      controlPoints.size() == CLOSED_BEZIER_CURVE_TOTAL_CONTROL_POINTS;

  // Paint the unselected control points
  glColor3fv(CURVE_CONTROL_POINT_COLOR.data());
  glPointSize(CURVE_CONTROL_POINT_SIZE);
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < controlPoints.size(); controlPointIndex++) {
    if (controlPointIndex == 0 && skipClosingDuplicateFirstPoint) {
      continue;
    }
    if (selectedPointIndex.has_value() &&
        controlPointIndex == selectedPointIndex.value()) {
      continue;
    }
    const std::array<double, 3> &controlPoint =
        controlPoints[controlPointIndex];
    glVertex3dv(controlPoint.data());
  }
  glEnd();

  // Paint the selected control point on top
  if (selectedPointIndex.has_value() &&
      selectedPointIndex.value() < controlPoints.size()) {
    const std::array<double, 3> &selectedPoint =
        controlPoints[selectedPointIndex.value()];
    glColor3fv(CURVE_SELECTED_CONTROL_POINT_COLOR.data());
    glPointSize(CURVE_SELECTED_CONTROL_POINT_SIZE);
    glBegin(GL_POINTS);
    glVertex3dv(selectedPoint.data());
    glEnd();
  }
}

void bSplinesPaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> curvePoints,
    std::optional<std::size_t> selectedPointIndex, bool drawAsLines) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrix.data());

  // Change curve display mode
  if (drawAsLines) {
    glLineWidth(CURVE_LINE_WIDTH);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_LINE_STRIP);
  } else {
    glPointSize(CURVE_POINT_SIZE);
    glColor3fv(CURVE_COLOR.data());
    glBegin(GL_POINTS);
  }

  // Paint the curve
  for (const std::array<double, 3> &curvePoint : curvePoints) {
    glVertex3dv(curvePoint.data());
  }
  glEnd();

  // Paint the unselected control points
  glColor3fv(CURVE_CONTROL_POINT_COLOR.data());
  glPointSize(CURVE_CONTROL_POINT_SIZE);
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < controlPoints.size(); controlPointIndex++) {
    if (selectedPointIndex.has_value() &&
        controlPointIndex == selectedPointIndex.value()) {
      continue;
    }
    const std::array<double, 3> &controlPoint =
        controlPoints[controlPointIndex];
    glVertex3dv(controlPoint.data());
  }
  glEnd();

  // Paint the selected control point on top
  if (selectedPointIndex.has_value() &&
      selectedPointIndex.value() < controlPoints.size()) {
    const std::array<double, 3> &selectedPoint =
        controlPoints[selectedPointIndex.value()];
    glColor3fv(CURVE_SELECTED_CONTROL_POINT_COLOR.data());
    glPointSize(CURVE_SELECTED_CONTROL_POINT_SIZE);
    glBegin(GL_POINTS);
    glVertex3dv(selectedPoint.data());
    glEnd();
  }
}

void bezierSurfacePaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> surfacePoints,
    std::span<const std::array<GLfloat, 3>> surfaceColors, bool drawAsSurface) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrix.data());

  // Draw corner control points
  glPointSize(SURFACE_CORNER_CONTROL_POINT_SIZE);
  glColor3fv(SURFACE_CORNER_CONTROL_POINT_COLOR.data());
  glBegin(GL_POINTS);
  for (std::size_t cornerIndex : BEZIER_SURFACE_CORNER_INDICES) {
    if (cornerIndex < controlPoints.size()) {
      const std::array<double, 3> &cornerPoint = controlPoints[cornerIndex];
      glVertex3dv(cornerPoint.data());
    }
  }
  glEnd();

  // Draw the rest of the control points
  glPointSize(SURFACE_INTERIOR_CONTROL_POINT_SIZE);
  glColor3fv(SURFACE_INTERIOR_CONTROL_POINT_COLOR.data());
  glBegin(GL_POINTS);
  for (std::size_t controlPointIndex = 0;
      controlPointIndex < controlPoints.size(); controlPointIndex++) {
    if (std::find(BEZIER_SURFACE_CORNER_INDICES.begin(),
            BEZIER_SURFACE_CORNER_INDICES.end(),
            controlPointIndex) != BEZIER_SURFACE_CORNER_INDICES.end()) {
      continue;
    }
    const std::array<double, 3> &controlPoint =
        controlPoints[controlPointIndex];
    glVertex3dv(controlPoint.data());
  }
  glEnd();

  // Draw surface
  const std::size_t expectedSurfacePointCount =
      BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS *
      BEZIER_SURFACE_NUMBER_OF_ROW_POINTS;
  if (surfacePoints.size() == expectedSurfacePointCount &&
      surfaceColors.size() == expectedSurfacePointCount) {
    if (drawAsSurface) {
      for (std::size_t rowIndex = 0;
          rowIndex < BEZIER_SURFACE_NUMBER_OF_ROW_POINTS - 1; rowIndex++) {
        glBegin(GL_QUAD_STRIP);
        for (std::size_t columnIndex = 0;
            columnIndex < BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS;
            columnIndex++) {
          std::size_t nextRowPointIndex =
              (rowIndex + 1) * BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS +
              columnIndex;
          std::size_t currentRowPointIndex =
              rowIndex * BEZIER_SURFACE_NUMBER_OF_COLUMN_POINTS + columnIndex;

          glColor3fv(surfaceColors[nextRowPointIndex].data());
          glVertex3dv(surfacePoints[nextRowPointIndex].data());
          glColor3fv(surfaceColors[currentRowPointIndex].data());
          glVertex3dv(surfacePoints[currentRowPointIndex].data());
        }
        glEnd();
      }
    } else {
      glPointSize(SURFACE_SAMPLE_POINT_SIZE);
      glBegin(GL_POINTS);
      for (std::size_t surfacePointIndex = 0;
          surfacePointIndex < surfacePoints.size(); surfacePointIndex++) {
        const std::array<double, 3> &surfacePoint =
            surfacePoints[surfacePointIndex];
        glColor3fv(surfaceColors[surfacePointIndex].data());
        glVertex3dv(surfacePoint.data());
      }
      glEnd();
    }
  }
}
