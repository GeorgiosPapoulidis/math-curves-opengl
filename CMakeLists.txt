cmake_minimum_required(VERSION 3.10)
project(math-curves-opengl)

set(BINARY_NAME math-curves)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

set(OpenGL_GL_PREFERENCE GLVND)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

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

target_include_directories(${BINARY_NAME}
    PRIVATE
    src
)

target_compile_options(${BINARY_NAME} PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>
)

target_link_libraries(${BINARY_NAME}
    OpenGL::GL
    OpenGL::GLU
    GLUT::GLUT
)

add_custom_target(run
    COMMAND $<TARGET_FILE:${BINARY_NAME}>
    DEPENDS ${BINARY_NAME}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
