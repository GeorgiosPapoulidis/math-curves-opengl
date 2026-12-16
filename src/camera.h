#pragma once

void resetCurrentCamera();

void moveCurrentCamera(
    double translationX, double translationY, double translationZ);

void rotateCurrentCamera(double angleDegrees, double rotationAxisX,
    double rotationAxisY, double rotationAxisZ);

void updateCurrentCameraDragAnchor(int windowX, int windowY);
