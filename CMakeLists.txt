cmake_minimum_required(VERSION 3.29)
project(Frogger C)

set(CMAKE_C_STANDARD 11)

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})
include_directories(${CMAKE_SOURCE_DIR}/include/)
file(GLOB sources "${CMAKE_SOURCE_DIR}/src/*.c")

add_executable(Frogger ${sources})
target_link_libraries(Frogger PRIVATE ${CURSES_LIBRARIES})

