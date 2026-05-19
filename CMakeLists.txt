cmake_minimum_required(VERSION 3.20)

project(map_file)

add_library(map_file INTERFACE
    map_file.hpp
)

#target_link_libraries(map_file INTERFACE
#    win32_helper
#)

target_include_directories(map_file INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_features(map_file INTERFACE cxx_std_20)

