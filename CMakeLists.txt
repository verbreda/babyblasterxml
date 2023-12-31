cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 1.2 LANGUAGES CXX)

message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

FILE(GLOB C_SOURCES src/*.c)
FILE(GLOB CPP_SOURCES src/*.cpp)

add_executable(${CMAKE_PROJECT_NAME} ${C_SOURCES} ${CPP_SOURCES})
target_link_libraries(${CMAKE_PROJECT_NAME} pcap ncurses pthread)
target_compile_definitions(${CMAKE_PROJECT_NAME} PUBLIC VERSION=\"${CMAKE_PROJECT_VERSION}\")

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall -Werror -g -O0" )
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Wall -Werror")

set( CMAKE_CXX_FLAGS_DEBUG "-Wall -g -O0" )
set( CMAKE_CXX_FLAGS_RELEASE "-Wall -Werror" )

set( CMAKE_EXPORT_COMPILE_COMMANDS ON)

SET(CMAKE_COLOR_DIAGNOSTICS ON)

install(TARGETS ${CMAKE_PROJECT_NAME}
    COMPONENT linapp
    DESTINATION "/usr/sbin"
    CONFIGURATIONS Release
)

SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap-dev (>=1.10.3-1), libncurses-dev (>=6.4-4), libc6-dev (>=2.36-9)")
SET(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_CURRENT_SOURCE_DIR}/scripts/postinst;")

INCLUDE(CPack)
