cmake_minimum_required(VERSION 3.16)
set(BABYBLARTHOR_VERSION "0.1.0" CACHE STRING "babyblasterxml project version")
project(babyblasterxml VERSION ${BABYBLARTHOR_VERSION} LANGUAGES CXX)

# message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

include(CTest)

file(GLOB CORE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(REMOVE_ITEM CORE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

SET(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
# Use CMake's default per-configuration flags (including release optimization)
# and add project warning flags on the target below.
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
    add_test(NAME cli_example COMMAND ${CMAKE_PROJECT_NAME}
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/tx_udp.xml)
endif()

# Install the executable and its manual page.
install(TARGETS ${CMAKE_PROJECT_NAME}
COMPONENT linapp
DESTINATION "/usr/sbin"
CONFIGURATIONS Release Debug)

install(FILES man/${CMAKE_PROJECT_NAME}.1
COMPONENT linapp
DESTINATION "/usr/share/man/man1")

# Install the example packet definitions for reference.
install(DIRECTORY examples/
COMPONENT linapp
DESTINATION "/usr/share/${CMAKE_PROJECT_NAME}/examples")

install(CODE
    "execute_process(COMMAND ${CMAKE_SOURCE_DIR}/scripts/postinst)"
    COMPONENT linapp)

# Build debian package
SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap0.8 (>=1.0), libc6 (>=2.0)")
SET(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_SOURCE_DIR}/scripts/postinst;")
INCLUDE(CPack)
