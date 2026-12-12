#pragma once
#include "config.h"
#include <GL/freeglut.h>
#include <string>

void bezierSplinesPaint();

void closedBezierCurvePaint();

void bSplinesPaint();

void bezierPlanePaint();

void printTextBox(const std::string &text, double leftSide, double rightSide,
    double bottomSide, double topSide, double depth, double marginX,
    double marginY, double fontSize, GLfloat redChannel, GLfloat greenChannel,
    GLfloat blueChannel);
