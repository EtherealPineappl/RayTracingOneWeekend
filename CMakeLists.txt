cmake_minimum_required(VERSION 3.16)
project(raytracer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

target_include_directories(raytracer PRIVATE ${CMAKE_SOURCE_DIR})
add_executable(raytracer src/main.cpp src/stb_implement.cpp)