cmake_minimum_required(VERSION 3.8)

project(RayTracing)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE TRACEY_SOURCE "Src/*.cpp" "Src/*.h")
add_executable(tracey ${TRACEY_SOURCE})

target_precompile_headers(tracey PRIVATE Src/rtpch.h)

target_include_directories(tracey PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Src"
    "${CMAKE_CURRENT_SOURCE_DIR}/Ext/glm"
)

add_subdirectory("Ext/glm")