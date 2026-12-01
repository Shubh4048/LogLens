cmake_minimum_required(VERSION 3.20)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled main.c)

configure_file(
        "${CMAKE_SOURCE_DIR}/sample_logs.txt.cpp"
        "${CMAKE_BINARY_DIR}/sample_logs.txt.cpp"
        COPYONLY
)