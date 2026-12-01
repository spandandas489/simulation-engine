
cmake_minimum_required(VERSION 3.20)

project(SimulationEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0 # Or 2.6.2 if you prefer SFML 2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

add_executable(SimulationEngine
    src/ECS/main.cpp
    src/ECS/Entities.cpp
)


target_link_libraries(SimulationEngine
    PRIVATE
        SFML::Graphics
)

target_include_directories(SimulationEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(SimulationEngine PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()
