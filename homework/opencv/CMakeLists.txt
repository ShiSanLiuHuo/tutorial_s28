cmake_minimum_required(VERSION 3.10)
project(hw_opencv)

find_package(OpenCV REQUIRED)

add_executable(hw_opencv image_detect.cpp armor_detector.cpp)

target_include_directories(hw_opencv PRIVATE ${OpenCV_INCLUDE_DIRS})

target_link_libraries(hw_opencv PRIVATE ${OpenCV_LIBS})

add_executable(video_detect video_detect.cpp armor_detector.cpp)
target_compile_features(video_detect PRIVATE cxx_std_17)
target_include_directories(video_detect PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(video_detect PRIVATE ${OpenCV_LIBS})

add_executable(fft_logo fft_logo.cpp)
target_compile_features(fft_logo PRIVATE cxx_std_17)
target_include_directories(fft_logo PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(fft_logo PRIVATE ${OpenCV_LIBS})
