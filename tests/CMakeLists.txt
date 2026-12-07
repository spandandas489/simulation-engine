
# Download GoogleTest
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

# Entity Tests
add_executable(EntityTests
    ECS/EntityTests.cpp
)

# Link GoogleTest and SimulationCore
target_link_libraries(EntityTests
    PRIVATE
        SimulationCore
        GTest::gtest_main
)

# Automatically discover TEST() cases
include(GoogleTest)

gtest_discover_tests(EntityTests)
