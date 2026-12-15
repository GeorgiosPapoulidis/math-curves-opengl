#pragma once
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <span>

double binomialCoefficient(std::size_t totalItems, std::size_t chosenItems);

GLfloat bernstein(
    std::size_t polynomialIndex, std::size_t degreeOfCurve, GLfloat parameter);

std::array<GLfloat, 3> evaluateBezierCurve3D(GLfloat parameter,
    std::size_t degreeOfCurve,
    std::span<const std::array<GLfloat, 3>> controlPoints);

std::array<GLfloat, 3> evaluateBezierSurface3DFromBasisWeights(
    std::span<const GLfloat> columnBlendingWeights,
    std::span<const GLfloat> rowBlendingWeights,
    std::span<const std::array<GLfloat, 3>> controlPoints);

std::array<GLfloat, 3> evaluateBezierSurface3D(GLfloat columnParameter,
    GLfloat rowParameter, std::size_t columnDegree, std::size_t rowDegree,
    std::span<const std::array<GLfloat, 3>> controlPoints);

GLfloat cubicBSplineBasis(std::size_t basisIndex, GLfloat parameter);

std::array<GLfloat, 3> evaluateCubicBSplineCurve3D(
    GLfloat parameter, std::span<const std::array<GLfloat, 3>> controlPoints);
