cmake_minimum_required(VERSION 3.10)
project(FreeGLUTCustomDemo)

set(BINARY_NAME custom-demo)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

set(OpenGL_GL_PREFERENCE GLVND)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

include_directories(src ${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})

add_executable(${BINARY_NAME}
    src/main.cpp
    src/camera.cpp
    src/config.cpp
    src/curveCalculations.cpp
    src/keyboard.cpp
    src/mathUtils.cpp
    src/mouse.cpp
    src/paintings.cpp
    src/utils.cpp
)

target_link_libraries(custom-demo ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES})

add_custom_target(run
    COMMAND ./${BINARY_NAME}
    DEPENDS custom-demo
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
