cmake_minimum_required(VERSION 3.5)
project (CoreModules CXX)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)

add_executable(CoreModules CoreModules.cpp)
target_link_libraries(CoreModules PRIVATE ${OpenCV_LIBS})
