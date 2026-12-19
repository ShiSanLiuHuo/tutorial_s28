cmake_minimum_required(VERSION 3.5)
project(GreyBinary CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(OpenCV REQUIRED)

add_executable(GreyBinary GreyBinary.cpp)
target_link_libraries(GreyBinary PRIVATE ${OpenCV_LIBS})
