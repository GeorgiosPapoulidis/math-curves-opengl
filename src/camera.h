#pragma once

void initModelviewMatrices();

void resetCurrentCamera();

void moveCamera(double translationX, double translationY, double translationZ);

void rotateCamera(double angleDegrees, double rotationAxisX,
    double rotationAxisY, double rotationAxisZ);

void updateCameraDragAnchor(int windowX, int windowY);
