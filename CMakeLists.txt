cmake_minimum_required(VERSION 3.29)
project(PCC_semestral_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(PCC_semestral_project src/main.cpp
        src/model/Ball.cpp
        src/model/Ball.hpp
        src/model/Board.cpp
        src/model/Board.hpp
        src/model/Platform.cpp
        src/model/Platform.hpp
        src/Game.cpp
        src/Game.hpp
        src/model/Direction.cpp)

target_link_libraries(PCC_semestral_project ncurses)
