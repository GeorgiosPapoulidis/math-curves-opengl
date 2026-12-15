#pragma once

void clearAllPointInteractions();

void resetInputState();

void syncKeyboardModifiers();

void keyboard(unsigned char key, int windowX, int windowY);

void keyboardUp(unsigned char key, int windowX, int windowY);

void special(int key, int windowX, int windowY);

void specialUp(int key, int windowX, int windowY);
