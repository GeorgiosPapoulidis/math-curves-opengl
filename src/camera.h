#pragma once

void initModelviewMatrices();

void moveCamera(float translationX, float translationY, float translationZ);

void rotateCamera(float angleDegrees, float rotationAxisX, float rotationAxisY,
    float rotationAxisZ);

void updateCameraDragAnchor(int windowX, int windowY);
