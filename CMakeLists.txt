
cmake_minimum_required(VERSION 3.20)

project(SimulationEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SimulationEngine
    src/main.cpp
    src/Entities.cpp
)

target_include_directories(SimulationEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(SimulationEngine PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()
