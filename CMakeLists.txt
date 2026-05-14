cmake_minimum_required(VERSION 3.10)
project(GameOfLife CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system QUIET)
if(NOT SFML_FOUND)
    find_package(PkgConfig)
    if(PkgConfig_FOUND)
        pkg_check_modules(SFML REQUIRED sfml-graphics sfml-window sfml-system)
    endif()
endif()

add_executable(gol game_of_life.cpp)
target_link_libraries(gol sfml-graphics sfml-window sfml-system)