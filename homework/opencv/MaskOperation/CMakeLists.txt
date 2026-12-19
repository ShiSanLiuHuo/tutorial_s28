cmake_minimum_required(VERSION 3.15)
project(MaskOperation CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(OpenCV REQUIRED)

add_executable(MaskOperation MaskOperation.cpp)
target_link_libraries(MaskOperation PRIVATE ${OpenCV_LIBS})
