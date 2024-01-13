cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 2.0 LANGUAGES CXX)

find_program(XXD_BIN NAMES xxd)

message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

FILE(GLOB CPP_SOURCES src/*.cpp)

add_executable(${CMAKE_PROJECT_NAME} ${CPP_SOURCES} help.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME} pcap ncurses pthread)
target_compile_definitions(${CMAKE_PROJECT_NAME} PUBLIC VERSION=\"${CMAKE_PROJECT_VERSION}\")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall -Werror -g -O0 -std=c++20" )
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Wall -Werror -std=c++20")

set( CMAKE_CXX_FLAGS_DEBUG "-Wall -g -O0 -std=c++20" )
set( CMAKE_CXX_FLAGS_RELEASE "-Wall -Werror -std=c++20" )

set( CMAKE_EXPORT_COMPILE_COMMANDS ON)

SET(CMAKE_COLOR_DIAGNOSTICS ON)

install(TARGETS ${CMAKE_PROJECT_NAME}
    COMPONENT linapp
    DESTINATION "/usr/sbin"
    CONFIGURATIONS Release
)

add_custom_command(
    OUTPUT help.cpp
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/help.txt
    COMMAND ${XXD_BIN} -n help -i ${CMAKE_CURRENT_SOURCE_DIR}/help.txt help.cpp)

SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap-dev (>=1.0), libncurses-dev (>=6.0), libc6-dev (>=2.0)")
SET(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_CURRENT_SOURCE_DIR}/scripts/postinst;")

INCLUDE(CPack)
