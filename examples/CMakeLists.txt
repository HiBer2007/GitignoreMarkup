cmake_minimum_required(VERSION 3.20)
project(GitIgnoreMarkupExamples LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_executable(gim_demo main.cpp)
target_link_libraries(gim_demo PRIVATE GitIgnoreMarkup)