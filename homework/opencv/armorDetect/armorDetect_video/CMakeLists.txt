add_executable(armorDetect_video main.cpp)
target_compile_options(armorDetect_video PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(armorDetect_video PRIVATE armor_lib)
