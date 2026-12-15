Active development of this project happens on GitLab on https://gitlab.com/geopapougr/math-curves-opengl

This is an interactive tool for creating and displaying different mathematical curves in 3D space, using OpenGL. The user has multiple extra choices like selecting random points for the curves, clearing the current points and more.

Requirements:
1. CMake 3.13+
2. C++20 compiler
3. OpenGL, GLU, and FreeGLUT development libraries

How to run for the first time:
1. Open terminal in the current directory
2. Run:
rm -rf build && cmake -B build -S . && cmake --build build --target run

How to run for a second time, without unnecessary recompilation:
1. Open terminal in the current directory
2. Run:
cmake --build build --target run

Controls:
1. Right-click anywhere to open the menu (switch curves/surface, clear/randomize/reload points, toggle visualization, reset camera, or print full controls to console).
2. Left-click to place control points (or drag existing control points once all points are placed).
3. Hold SHIFT + mouse drag or arrow keys to move left/right/up/down; hold SHIFT+Z + vertical mouse drag or up/down arrows (or SHIFT + mouse wheel) to move along the Z-axis.
4. Hold CTRL + mouse drag or arrow keys to rotate around X/Y; hold CTRL+Z + circular mouse drag or arrow keys (or CTRL + mouse wheel) to rotate around the Z-axis.
