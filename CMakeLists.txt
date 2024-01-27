cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 2.2 LANGUAGES CXX)

find_program(XXD_BIN NAMES xxd)

message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

FILE(GLOB CPP_SOURCES_NO_MAIN src/*.cpp)
LIST(REMOVE_ITEM CPP_SOURCES_NO_MAIN
  ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

FILE(GLOB CPP_TEST_SOURCES tests/*.cpp)

SET(CMAKE_CXX_STANDARD 11)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
SET(CMAKE_CXX_FLAGS "-Wall -std=c++11")
SET(CMAKE_CXX_FLAGS "-Wall")
SET(CMAKE_CXX_FLAGS_DEBUG "-g -O0 --coverage -DDEBUG -fprofile-arcs -ftest-coverage" )
SET(CMAKE_CXX_FLAGS_RELEASE "-Werror -DNDEBUG" )
SET(CMAKE_EXPORT_COMPILE_COMMANDS ON)
SET(CMAKE_COLOR_DIAGNOSTICS ON)

include_directories(PRIVATE src)
add_compile_definitions(VERSION=\"${CMAKE_PROJECT_VERSION}\")

add_library(mainlib STATIC ${CPP_SOURCES_NO_MAIN})

add_executable(${CMAKE_PROJECT_NAME} src/main.cpp help.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE mainlib pcap ncurses pthread)


add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/help.cpp
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/help.txt
    COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/scripts/gen_help_cpp.sh ${CMAKE_CURRENT_SOURCE_DIR}/help.txt ${CMAKE_CURRENT_BINARY_DIR}/help.cpp)

install(TARGETS ${CMAKE_PROJECT_NAME}
    COMPONENT linapp
    DESTINATION "/usr/sbin"
    CONFIGURATIONS Release Debug)

SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap-dev (>=1.0), libncurses-dev (>=6.0), libc6-dev (>=2.0)")
SET(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_CURRENT_SOURCE_DIR}/scripts/postinst;")

INCLUDE(CPack)


# ########################################################################
# # Download a local copy of GoogleTest in build/
# #
# # Alternatives to this are:
# #   1. Downloading GoogleTest separately somewhere then referencing the
# #      source and include directories here. That could make for a simpler
# #      CMake config but is problematic for continuous integration setups
# #      where the CI would then become dependent on the environment.
# #   2. Maintaining a static copy of GoogleTest along with the source code.
# #      Aside from committing unnecessary code to the repo, it will make it
# #      difficult to maintain versions of GoogleTest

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
# ########################################################################

    add_executable(babyshark_tests help.cpp ${CPP_TEST_SOURCES})
    target_link_libraries(babyshark_tests mainlib pcap ncurses pthread gtest_main)

    enable_testing()
    add_test(babyshark_tests babyshark_tests)


message("CMAKE_BUILD_TYPE = ${CMAKE_BUILD_TYPE}")

if (CMAKE_BUILD_TYPE MATCHES "Debug")

    set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR})
    include(CodeCoverage)
    setup_target_for_coverage(babyshark_tests_coverage babyshark_tests coverage/coverage.xml)
    setup_target_for_coverage_cobertura(babyshark_tests_cobertura babyshark_tests coverage_cobertura.xml)
endif()