#pragma once
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <optional>
#include <span>

void bezierSplinesPaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> curvePoints,
    std::optional<std::size_t> selectedPointIndex, bool drawAsLines);

void closedBezierCurvePaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> curvePoints,
    std::optional<std::size_t> selectedPointIndex, bool drawAsLines);

void bSplinesPaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> curvePoints,
    std::optional<std::size_t> selectedPointIndex, bool drawAsLines);

void bezierSurfacePaint(const std::array<GLdouble, 16> &modelviewMatrix,
    std::span<const std::array<double, 3>> controlPoints,
    std::span<const std::array<double, 3>> surfacePoints,
    std::span<const std::array<GLfloat, 3>> surfaceColors, bool drawAsSurface);
