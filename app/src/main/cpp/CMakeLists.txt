cmake_minimum_required(VERSION 3.22.1)
project(voxel_engine LANGUAGES CXX)

add_library(voxel_engine SHARED
    native_bridge.cpp
    engine/world.cpp
    engine/mesher.cpp
    engine/renderer.cpp
)

target_compile_features(voxel_engine PRIVATE cxx_std_20)
target_compile_options(voxel_engine PRIVATE -O3 -Wall -Wextra -Wpedantic)
target_link_libraries(voxel_engine PRIVATE GLESv3 log android)
