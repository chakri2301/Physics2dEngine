cmake_minimum_required(VERSION 4.0.0)
project(template VERSION 1.0.0)

add_executable(main src/main.cpp)
target_link_libraries(main glfw)
target_sources(main PUBLIC src/glad.c)
target_sources(main PUBLIC src/objects/sphere.cpp)
