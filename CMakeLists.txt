cmake_minimum_required(VERSION 3.25)
project(GameTests LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Google Test
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Raylib
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
)

FetchContent_MakeAvailable(raylib)

enable_testing()

# Collect all game source files
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Project/*.cpp"
)

# Exclude the game's main function
list(FILTER GAME_SOURCES EXCLUDE REGEX "/[Mm]ain\\.cpp$")

# Game library
add_library(game_logic STATIC ${GAME_SOURCES})

# Include directories
target_include_directories(game_logic PUBLIC
    Project
    ProjectRequirements/raygui-5.0/src
    ProjectRequirements/nlohmann/include
)

# Link raylib and Windows networking
target_link_libraries(game_logic PUBLIC
    raylib
    ws2_32
)

# Prevent older Winsock header conflicts
target_compile_definitions(game_logic PUBLIC
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

# Test executable
add_executable(project_tests 
    tests/node_tests.cpp
    tests/basic_edge_tests.cpp
    tests/compact_edge_tests.cpp
    tests/smart_edge_tests.cpp
    tests/prime_path_tests.cpp
    )

target_link_libraries(project_tests PRIVATE
    game_logic
    GTest::gtest_main
)

# Discover tests
include(GoogleTest)
gtest_discover_tests(project_tests)