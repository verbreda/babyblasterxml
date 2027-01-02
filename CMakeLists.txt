cmake_minimum_required(VERSION 3.16)
set(BABYBLARTHOR_VERSION "0.1.0" CACHE STRING "babyblasterxml project version")
project(babyblasterxml VERSION ${BABYBLARTHOR_VERSION} LANGUAGES CXX)

include(CTest)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

file(GLOB CORE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(REMOVE_ITEM CORE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

SET(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
# SET(CMAKE_EXPORT_COMPILE_COMMANDS ON)
SET(CMAKE_COLOR_DIAGNOSTICS ON)

add_compile_definitions(VERSION=\"${CMAKE_PROJECT_VERSION}\")

# Shared pcap/interface library, vendored as the third_party/pcap_iface_mgr
# submodule. Build its tests only when building it standalone.
set(PCAP_IFACE_MGR_BUILD_TESTS OFF CACHE BOOL
    "Build pcap_iface_mgr tests" FORCE)
add_subdirectory(third_party/pcap_iface_mgr
                 ${CMAKE_CURRENT_BINARY_DIR}/pcap_iface_mgr)

# Core packet-building code. Keeping it in a library lets unit tests exercise
# the same objects that are linked into the CLI.
add_library(babyblasterxml_core STATIC ${CORE_SOURCES})
target_include_directories(babyblasterxml_core PUBLIC src)
target_compile_options(babyblasterxml_core PRIVATE
    -Wall -Wextra
    $<$<CONFIG:Release>:-Werror>)

# Build main executable
add_executable(${CMAKE_PROJECT_NAME} src/main.cpp)
target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    -Wall -Wextra
    $<$<CONFIG:Release>:-Werror>)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
    babyblasterxml_core pcap_iface_mgr)

if(BUILD_TESTING)
    add_executable(babyblasterxml_tests tests/babyblasterxml_tests.cpp)
    target_compile_options(babyblasterxml_tests PRIVATE
        -Wall -Wextra
        $<$<CONFIG:Release>:-Werror>)
    target_compile_definitions(babyblasterxml_tests PRIVATE
        BABYBL_EXAMPLES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/examples")
    target_link_libraries(babyblasterxml_tests PRIVATE babyblasterxml_core)
    add_test(NAME packet_builder COMMAND babyblasterxml_tests)
    add_test(NAME cli_help COMMAND ${CMAKE_PROJECT_NAME} --help)
    add_test(NAME cli_error_checks COMMAND bash
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_error_checks.sh"
        "$<TARGET_FILE:${CMAKE_PROJECT_NAME}>"
        "${CMAKE_CURRENT_SOURCE_DIR}/examples/tx_udp.xml")
    add_test(NAME cli_transmit_overrides COMMAND bash
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_transmit_checks.sh"
        "$<TARGET_FILE:${CMAKE_PROJECT_NAME}>")
    set_tests_properties(cli_transmit_overrides PROPERTIES
        SKIP_RETURN_CODE 77
        TIMEOUT 120)
endif()

# Optional libFuzzer harness for XML packet configurations and packet byte
# output (tests/fuzz_packet_builder.cpp). libFuzzer requires Clang.
option(BABYBLARTHOR_BUILD_FUZZERS
    "Build the libFuzzer packet-builder fuzz target" OFF)
if(BABYBLARTHOR_BUILD_FUZZERS)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR
            "BABYBLARTHOR_BUILD_FUZZERS requires Clang for libFuzzer support")
    endif()

    set(BABYBL_FUZZ_FLAGS -fsanitize=fuzzer,address,undefined
        -fno-omit-frame-pointer -g)
    add_executable(fuzz_packet_builder tests/fuzz_packet_builder.cpp)
    target_link_libraries(fuzz_packet_builder PRIVATE babyblasterxml_core)
    target_compile_options(fuzz_packet_builder PRIVATE ${BABYBL_FUZZ_FLAGS})
    target_link_options(fuzz_packet_builder PRIVATE ${BABYBL_FUZZ_FLAGS})

    if(BUILD_TESTING)
        # libFuzzer writes coverage-increasing units into its corpus directory,
        # so smoke-test against a build-dir copy to keep the source tree clean.
        set(BABYBL_FUZZ_CORPUS "${CMAKE_CURRENT_BINARY_DIR}/fuzz_corpus")
        file(MAKE_DIRECTORY "${BABYBL_FUZZ_CORPUS}")
        file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/tests/fuzz_corpus/"
            DESTINATION "${BABYBL_FUZZ_CORPUS}")
        add_test(NAME fuzz_smoke
            COMMAND fuzz_packet_builder
                "${BABYBL_FUZZ_CORPUS}" -runs=200 -max_len=8192)
        set_tests_properties(fuzz_smoke PROPERTIES TIMEOUT 120)
    endif()
endif()

# Install the executable with CMake package export metadata.
set(BABYBLASTERXML_CMAKE_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/${CMAKE_PROJECT_NAME}")
install(TARGETS ${CMAKE_PROJECT_NAME}
    EXPORT ${CMAKE_PROJECT_NAME}Targets
    COMPONENT linapp
    RUNTIME DESTINATION "${CMAKE_INSTALL_SBINDIR}")

install(EXPORT ${CMAKE_PROJECT_NAME}Targets
    FILE ${CMAKE_PROJECT_NAME}Targets.cmake
    NAMESPACE ${CMAKE_PROJECT_NAME}::
    DESTINATION "${BABYBLASTERXML_CMAKE_DIR}"
    COMPONENT linapp)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/${CMAKE_PROJECT_NAME}Config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}Config.cmake"
    INSTALL_DESTINATION "${BABYBLASTERXML_CMAKE_DIR}")

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}ConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}Config.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}ConfigVersion.cmake"
    DESTINATION "${BABYBLASTERXML_CMAKE_DIR}"
    COMPONENT linapp)

install(FILES man/${CMAKE_PROJECT_NAME}.1
    COMPONENT linapp
    DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")

install(DIRECTORY examples/
    COMPONENT linapp
    DESTINATION "${CMAKE_INSTALL_DATADIR}/${CMAKE_PROJECT_NAME}/examples")

# Raw-socket capabilities are owned by the .deb post-install script via
# CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA. Manual installs can opt in explicitly:
#   sudo cmake --build build --target setcap
add_custom_target(setcap
    COMMAND "${CMAKE_SOURCE_DIR}/scripts/postinst"
            "${CMAKE_INSTALL_FULL_SBINDIR}/${CMAKE_PROJECT_NAME}"
    COMMENT "Apply raw-socket capabilities to the installed binary")

# Build debian package
set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_NAME "${CMAKE_PROJECT_NAME}")
set(CPACK_PACKAGE_VENDOR "David Verbree")
set(CPACK_PACKAGE_CONTACT "David Verbree <david@verbree.org>")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY
    "Build and transmit raw Ethernet test packets from XML definitions")
set(CPACK_PACKAGE_DESCRIPTION
    "babyblasterxml builds raw Ethernet test frames from XML definitions and can inject them on a network interface using pcap_iface_mgr.")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/verbreda/babyblasterxml")
set(CPACK_PACKAGE_LICENSE "MIT")
set(CPACK_PACKAGE_FILE_NAME "${CMAKE_PROJECT_NAME}-${PROJECT_VERSION}-Linux")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "${CPACK_PACKAGE_CONTACT}")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap0.8 (>=1.0), libc6 (>=2.0)")
set(CPACK_DEBIAN_PACKAGE_SECTION "net")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "${CPACK_PACKAGE_HOMEPAGE_URL}")
set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_SOURCE_DIR}/scripts/postinst")
INCLUDE(CPack)
