add_executable(armorDetect_picture main.cpp)
target_compile_options(armorDetect_picture PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(armorDetect_picture PRIVATE armor_lib)
