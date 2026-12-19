cmake_minimum_required(VERSION 3.15)
project(ContrastBrightness CXX)

if(NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE Debug)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)

add_executable(ContrastBrightness ContrastBrightness.cpp)
target_link_libraries(ContrastBrightness PRIVATE ${OpenCV_LIBS})
