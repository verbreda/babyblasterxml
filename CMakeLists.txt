cmake_minimum_required(VERSION 3.16)
project(babyblasterxml VERSION 1.0 LANGUAGES CXX)

# message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

FILE(GLOB CPP_SOURCES src/*.cpp)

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

# Build main executable
add_executable(${CMAKE_PROJECT_NAME} ${CPP_SOURCES})
target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    -Wall -Wextra
    $<$<CONFIG:Release>:-Werror>)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE pcap_iface_mgr)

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

