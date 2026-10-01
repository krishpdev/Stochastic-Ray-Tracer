cmake_minimum_required(VERSION 3.16)
project(StochasticRayTracer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(-O3)
endif()

find_package(Threads REQUIRED)
find_package(glfw3 3.3 QUIET)

set(CORE_SOURCES
    src/geometry/bvh.cpp
    src/geometry/obj_loader.cpp
    src/render/path_tracer.cpp
    src/render/scene.cpp
    src/render/image_io.cpp
    src/gl/gl_api.cpp
    src/gl/shader.cpp
    src/gl/gl_viewer.cpp
)

add_executable(stochastic_raytracer
    src/main.cpp
    ${CORE_SOURCES}
)

target_include_directories(stochastic_raytracer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(stochastic_raytracer PRIVATE
    Threads::Threads
    ${CMAKE_DL_LIBS}
)

if(glfw3_FOUND)
    message(STATUS "GLFW3 found: enabling interactive OpenGL window support")
    target_compile_definitions(stochastic_raytracer PRIVATE SRT_HAS_GLFW=1)
    target_link_libraries(stochastic_raytracer PRIVATE glfw)
else()
    message(STATUS "GLFW3 not found: building with headless/EGL OpenGL fallback")
    target_compile_definitions(stochastic_raytracer PRIVATE SRT_HAS_GLFW=0)
endif()

enable_testing()
add_executable(test_core
    tests/test_core.cpp
    src/geometry/bvh.cpp
    src/geometry/obj_loader.cpp
)
target_include_directories(test_core PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
add_test(NAME test_core COMMAND test_core)
