
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
include(Format)
add_executable(tiny_container  main.cpp tiny_container.cpp)
Format(tiny_container .)

