cmake_minimum_required(VERSION 3.13)

FILE(GLOB CPP_SOURCES src/*.cpp)

add_library(parserslib STATIC ${CPP_SOURCES})

FILE(GLOB CPP_TEST_SOURCES tests/*.cpp)

# Build unit tests
add_executable(parser_tests ${CPP_TEST_SOURCES})
target_link_libraries(parser_tests commonlib parserslib pcap ncurses pthread gtest_main)

enable_testing()
add_test(parser_tests parser_tests)

if (CMAKE_BUILD_TYPE MATCHES "Debug")
    set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR})
    include(CodeCoverage)
    append_coverage_compiler_flags_to_target(parser_tests)

    set(COVERAGE_EXCLUDES "/usr/*"
        "${PROJECT_SOURCE_DIR}/googletest-src/*" 
        "${PROJECT_SOURCE_DIR}/src/*"
        "${PROJECT_SOURCE_DIR}/pages/*"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*")

    setup_target_for_coverage_gcovr_html(
        NAME parser_tests_coverage_html
        EXECUTABLE parser_tests
        BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src"
        DEPENDENCIES commonlib parserslib
        EXCLUDE ${COVERAGE_EXCLUDES}
    )
    setup_target_for_coverage_lcov(
        NAME parser_tests_coverage_lcov
        EXECUTABLE parser_tests
        BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src"
        DEPENDENCIES commonlib parserslib
        EXCLUDE ${COVERAGE_EXCLUDES}
    )
    setup_target_for_coverage_gcovr_xml(
        NAME parser_tests_coverage_xml
        EXECUTABLE parser_tests
        BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src"
        DEPENDENCIES commonlib parserslib
        EXCLUDE ${COVERAGE_EXCLUDES}
    )

    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/tests/pcaps DESTINATION ${CMAKE_BINARY_DIR}/)

endif()