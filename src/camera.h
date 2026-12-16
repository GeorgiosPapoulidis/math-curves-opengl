#pragma once

void resetCurrentCamera();

void moveCurrentCamera(
    double translationX, double translationY, double translationZ);

void rotateCurrentCamera(double angleDegrees, double rotationAxisX,
    double rotationAxisY, double rotationAxisZ);

void updateCameraDragAnchor(int windowX, int windowY);
