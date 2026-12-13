Active development of this project happens on GitLab on https://gitlab.com/geopapougr/math-curves-opengl

This is an interactive tool for creating and displaying different mathematical curves in 3D space, using openGL. The user has multiple extra choices like selecting random points for the curves, clearing the current selection and more.

How to run for the first time:
1. Open terminal in the current directory
2. Run:
rm -rf build && cmake -B build -S . && cmake --build build --target run

How to run for a second time, without unnecessary recompilation:
1. Open terminal in the current directory
2. Run:
cmake --build build --target run
