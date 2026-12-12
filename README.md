Active development of this project happens on GitLab on https://gitlab.com/geopapougr/math-curves-opengl

This is a project that allows you to move around 3D space, select points in that space, and draw different mathematical curves, contrained by the user selected points. The user has extra options like selecting random contraint points instead, clearing the selected points and more.

This is an interactive tool for creating and displaying different mathematical curves in 3D space. using opengl. The user has multiple extra choices like selecting random points for the curves, clearing the current selection and more.

How to run for the first time:
1. Open terminal in the current directory
2. Run:
rm -rf build && cmake -B build -S . && cmake --build build --target run

How to run for a second time, without recompilation:
1. Open terminal in the current directory
2. Run:
cmake --build build --target run
