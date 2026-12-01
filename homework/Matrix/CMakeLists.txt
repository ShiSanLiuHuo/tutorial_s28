CMAKE_MINIMUM_REQUIRED(VERSION 3.15)

project(Matrix)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(
 ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(Matrix main.cpp src/Matrix.cpp)