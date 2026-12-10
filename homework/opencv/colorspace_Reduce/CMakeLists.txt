cmake_minimum_required (VERSION 3.5)
project(colorspace_Reduce CXX)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)

add_executable(colorspace_Reduce colorspace_Reduce.cpp)
target_link_libraries(colorspace_Reduce PRIVATE ${OpenCV_LIBS})
