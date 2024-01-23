cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 2.1 LANGUAGES CXX)

find_program(XXD_BIN NAMES xxd)

message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

FILE(GLOB CPP_SOURCES src/*.cpp)

FILE(GLOB CPP_SOURCES_NO_MAIN src/*.cpp)
LIST(REMOVE_ITEM CPP_SOURCES_NO_MAIN
  ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

FILE(GLOB CPP_TEST_SOURCES tests/*.cpp)

add_executable(${CMAKE_PROJECT_NAME} ${CPP_SOURCES} help.cpp)
target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC src)
target_link_libraries(${CMAKE_PROJECT_NAME} pcap ncurses pthread)
target_compile_definitions(${CMAKE_PROJECT_NAME} PUBLIC VERSION=\"${CMAKE_PROJECT_VERSION}\")

# Disable c++ 20 for Ubuntu
#set(CMAKE_CXX_STANDARD 20)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set( CMAKE_CXX_FLAGS "-Wall -std=c++20")

set( CMAKE_CXX_FLAGS "-Wall")

set( CMAKE_CXX_FLAGS_DEBUG "-g -O0 --coverage" )
set( CMAKE_CXX_FLAGS_RELEASE "-Werror -DNDEBUG" )

set( CMAKE_EXPORT_COMPILE_COMMANDS ON)

SET(CMAKE_COLOR_DIAGNOSTICS ON)


enable_testing()


########################################################################
# Download a local copy of GoogleTest in build/
#
# Alternatives to this are:
#   1. Downloading GoogleTest separately somewhere then referencing the
#      source and include directories here. That could make for a simpler
#      CMake config but is problematic for continuous integration setups
#      where the CI would then become dependent on the environment.
#   2. Maintaining a static copy of GoogleTest along with the source code.
#      Aside from committing unnecessary code to the repo, it will make it
#      difficult to maintain versions of GoogleTest

configure_file(CMakeLists.txt.googletest.in googletest-download/CMakeLists.txt)
execute_process(COMMAND ${CMAKE_COMMAND} -G "${CMAKE_GENERATOR}" .
    RESULT_VARIABLE result
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/googletest-download
)
if(result)
    message(FATAL_ERROR "CMake step for googletest failed: ${result}")
endif()
execute_process(COMMAND ${CMAKE_COMMAND} --build .
    RESULT_VARIABLE result
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/googletest-download
)
if(result)
    message(FATAL_ERROR "Build step for googletest failed: ${result}")
endif()

add_subdirectory(${CMAKE_CURRENT_BINARY_DIR}/googletest-src
    ${CMAKE_CURRENT_BINARY_DIR}/googletest-build
    EXCLUDE_FROM_ALL)
########################################################################

install(TARGETS ${CMAKE_PROJECT_NAME}
    COMPONENT linapp
    DESTINATION "/usr/sbin"
    CONFIGURATIONS Release
)

add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/help.cpp
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/help.txt
    COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/scripts/gen_help_cpp.sh ${CMAKE_CURRENT_SOURCE_DIR}/help.txt ${CMAKE_CURRENT_BINARY_DIR}/help.cpp)

SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap-dev (>=1.0), libncurses-dev (>=6.0), libc6-dev (>=2.0)")
SET(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_CURRENT_SOURCE_DIR}/scripts/postinst;")

INCLUDE(CPack)

add_executable(babyshark_tests
    ${CPP_SOURCES_NO_MAIN} help.cpp
    ${CPP_TEST_SOURCES}
)

target_include_directories(babyshark_tests PUBLIC src)
target_link_libraries(babyshark_tests pcap ncurses pthread)
target_compile_definitions(babyshark_tests PUBLIC VERSION=\"${CMAKE_PROJECT_VERSION}\")


target_link_libraries(babyshark_tests
    gtest_main
    pthread
)
