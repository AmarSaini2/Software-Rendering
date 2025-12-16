cmake_minimum_required(VERSION 3.10.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(Raytracer VERSION 0.1.0)

find_package(SDL2 CONFIG REQUIRED)

add_executable(Raytracer 
    src/main.cpp
    src/canvas.cpp
)
target_link_libraries(Raytracer PRIVATE SDL2::SDL2 SDL2::SDL2main)

