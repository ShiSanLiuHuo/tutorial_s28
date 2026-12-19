cmake_minimum_required(VERSION 3.15)
project(armorDetect_opt CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenCV REQUIRED)

add_subdirectory(armor_lib)
add_subdirectory(armorDetect_picture)
add_subdirectory(armorDetect_video)
