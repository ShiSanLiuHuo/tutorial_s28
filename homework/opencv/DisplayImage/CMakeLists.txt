cmake_minimum_required(VERSION 3.5)
project(DisplayImage CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package( OpenCV REQUIRED )

add_executable( DisplayImage DisplayImage.cpp )
target_include_directories(DisplayImage PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries( DisplayImage ${OpenCV_LIBS} )
