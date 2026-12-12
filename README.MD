How to run for the first time:
1. Open terminal in the current directory
2. Run:
rm -rf build && cmake -B build -S . && cmake --build build --target run

How to run for a second time, without recompilation:
1. Open terminal in the current directory
2. Run:
cmake --build build --target run
