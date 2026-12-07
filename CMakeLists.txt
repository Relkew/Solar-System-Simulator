cmake_minimum_required(VERSION 3.28)
project(Project_3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics REQUIRED)

add_executable(Project_3 main.cpp
        Solar_System.cpp
        Solar_System.h
)

target_link_libraries(Project_3 PRIVATE SFML::Graphics)