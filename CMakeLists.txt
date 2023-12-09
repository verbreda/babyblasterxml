cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 1.0 LANGUAGES CXX)

FILE(GLOB C_SOURCES src/*.c)
FILE(GLOB CPP_SOURCES src/*.cpp)

add_executable(babyshark ${C_SOURCES} ${CPP_SOURCES})
target_link_libraries(babyshark pcap ncurses pthread)

set(CMAKE_BUILD_TYPE "Debug")

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall -Werror -g -O0" )
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Wall -Werror")

set( CMAKE_CXX_FLAGS_DEBUG "-Wall -g -O0" )
set( CMAKE_CXX_FLAGS_RELEASE "-Wall -Werror" )

set( CMAKE_EXPORT_COMPILE_COMMANDS ON)

SET(CMAKE_COLOR_DIAGNOSTICS ON)
