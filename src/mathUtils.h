#pragma once
#include <GL/freeglut.h>
#include <array>
#include <vector>

double xChooseY(int x, int y);

GLfloat bernstein(int polynomialIndex, int degreeOfCurve, GLfloat parameter);

std::array<GLfloat, 3> evaluateBezierCurve3D(GLfloat parameter,
    int degreeOfCurve,
    const std::vector<std::array<GLfloat, 3>> &controlPoints);

std::array<GLfloat, 3> evaluateBezierSurface3D(GLfloat parameterU,
    GLfloat parameterV, int degreeOfU, int degreeOfV,
    const std::vector<std::array<GLfloat, 3>> &controlPoints);

GLfloat cubicBSplineBasis(int basisIndex, GLfloat parameter);

std::array<GLfloat, 3> evaluateCubicBSplineCurve3D(GLfloat parameter,
    const std::vector<std::array<GLfloat, 3>> &controlPoints);
