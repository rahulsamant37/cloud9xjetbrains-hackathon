cmake_minimum_required(VERSION 3.20)
project(val_tactical_scout
    VERSION 0.1.0
    DESCRIPTION "Cloud9 x JetBrains Hackathon 2026 - Category 1 (VAL/GC) Tactical Scouting Engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Helpful compile commands for CLion / clangd / tooling
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(val_tactical_scout
    src/main.cpp
)

target_include_directories(val_tactical_scout
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(val_tactical_scout PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

# Enable testing when we add unit tests
enable_testing()
