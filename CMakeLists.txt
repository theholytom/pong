cmake_minimum_required(VERSION 3.29)
project(PCC_semestral_project)

set(CMAKE_CXX_STANDARD 20)

# Find Catch2 package (make sure it's installed via brew install catch2)
find_package(Catch2 REQUIRED)

# Create the main executable
add_executable(PCC_semestral_project
        src/main.cpp
        src/model/Ball.cpp
        src/model/Ball.hpp
        src/model/Board.cpp
        src/model/Board.hpp
        src/model/Platform.cpp
        src/model/Platform.hpp
        src/Game.cpp
        src/Game.hpp
        src/model/Direction.cpp
        tests/main.cpp
)

# Create a library from your game components (this will be used by both main and tests)
add_library(game_lib
        src/model/Ball.cpp
        src/model/Board.cpp
        src/model/Platform.cpp
        src/Game.cpp
        src/model/Direction.cpp
)

# Link ncurses to the main executable
target_link_libraries(PCC_semestral_project PRIVATE ncurses game_lib)

# Create the test executable
add_executable(unit_tests
        tests/main.cpp  # You'll need to create this
        tests/BallTest.cpp
        tests/catch.cpp
        tests/catch.hpp
        tests/PlatformTest.cpp
        tests/BoardTest.cpp
)

# Link the test executable with Catch2 and your game library
target_link_libraries(unit_tests PRIVATE game_lib Catch2::Catch2)

# Optional: Enable CTest integration
enable_testing()
add_test(NAME unit_tests COMMAND unit_tests)