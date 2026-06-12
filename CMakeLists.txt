cmake_minimum_required(VERSION 3.10)
project(CircleMap CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 COMPONENTS SDL2 QUIET)
if(NOT SDL2_FOUND)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 SDL2)
endif()

add_executable(circle_map circle_map.cpp)
target_link_libraries(circle_map SDL2::SDL2)

if(SDL2_FOUND)
    target_include_directories(circle_map PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(circle_map ${SDL2_LIBRARIES})
endif()