cmake_minimum_required(VERSION 3.20.0)
project(Tiny_Conatiner CXX)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
add_subdirectory(src include)

add_compile_options(-Wno-error)


