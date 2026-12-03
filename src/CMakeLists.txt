cmake_minimum_required(VERSION 3.10)
project(lab5 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
add_compile_options(-Wall -Wextra)
add_definitions(-D_POSIX_C_SOURCE=200809L)

add_library(implementation1 SHARED implementation1.c)
add_library(implementation2 SHARED implementation2.c)
target_link_libraries(implementation1 PRIVATE m)
target_link_libraries(implementation2 PRIVATE m)

add_executable(program1 program1.c cli.c)
target_link_libraries(program1 PRIVATE implementation1)
set_target_properties(program1 PROPERTIES BUILD_RPATH "$ORIGIN")

add_executable(program2 program2.c loader.c cli.c)
target_link_libraries(program2 PRIVATE ${CMAKE_DL_LIBS})
add_dependencies(program2 implementation1 implementation2)
