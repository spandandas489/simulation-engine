cmake_minimum_required(VERSION 3.20)

project(SimulationEngine LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Optional SFML Visualizer
option(BUILD_SFML_VISUALIZER
    "Build the SFML visualizer"
    OFF
)

# Core Simulation Library
add_library(SimulationCore
    src/ECS/Entities.cpp
)

target_include_directories(SimulationCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ECS
)

# Engine Application
add_executable(SimulationEngine
    src/main.cpp
)

target_link_libraries(SimulationEngine
    PRIVATE SimulationCore
)

# Testing
include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

# Optional Visualizer
if(BUILD_SFML_VISUALIZER)
    add_subdirectory(Visualizer/SFML)
endif()

# Compiler Warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")

    target_compile_options(SimulationCore PRIVATE
        -Wall -Wextra -Wpedantic
    )

    target_compile_options(SimulationEngine PRIVATE
        -Wall -Wextra -Wpedantic
    )

endif()
