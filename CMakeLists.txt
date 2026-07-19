cmake_minimum_required(VERSION 3.10)
project(arena-allocator C)

set(CMAKE_C_STANDARD 11)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_executable(arena-allocator
    src/arena.c
    src/main.c
)

target_include_directories(arena-allocator PRIVATE ${PROJECT_SOURCE_DIR}/include)
