cmake_minimum_required(VERSION 3.14)
project(SudokuSolver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include backend directory for headers
include_directories(backend)

# Find required packages
find_package(Threads REQUIRED)
find_package(OpenSSL QUIET)

# Source files
set(SOURCES
    backend/main.cpp
    backend/solver.cpp
)

add_executable(sudoku-server ${SOURCES})

# Link threads (required by httplib)
target_link_libraries(sudoku-server Threads::Threads)

# Link OpenSSL if available
if(OpenSSL_FOUND)
    target_link_libraries(sudoku-server OpenSSL::SSL OpenSSL::Crypto)
endif()

# Optimization flags for release
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(sudoku-server PRIVATE -O2)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
