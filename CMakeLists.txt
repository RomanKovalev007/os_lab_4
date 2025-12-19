cmake_minimum_required(VERSION 3.10)
project(laba4 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(include)

add_library(implement1 SHARED src/implement1.c)
add_library(implement2 SHARED src/implement2.c)

add_executable(static src/prog1.c)
target_link_libraries(static implement1)

add_executable(dynamic src/prog2.c)
target_link_libraries(dynamic dl)

add_custom_command(TARGET dynamic POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:implement1> ${CMAKE_CURRENT_BINARY_DIR}
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:implement2> ${CMAKE_CURRENT_BINARY_DIR}
)