add_library(armor_lib STATIC
    src/armorDetect.cpp
)

target_compile_options(armor_lib PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(armor_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(armor_lib PUBLIC cxx_std_17)

target_link_libraries(armor_lib PUBLIC ${OpenCV_LIBS})
