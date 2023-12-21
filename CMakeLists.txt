cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 1.0 LANGUAGES CXX)

FILE(GLOB C_SOURCES src/*.c)
FILE(GLOB CPP_SOURCES src/*.cpp)

add_executable(babyshark ${C_SOURCES} ${CPP_SOURCES})
target_link_libraries(babyshark pcap ncurses pthread)

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall -Werror -g -O0" )
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Wall -Werror")

set( CMAKE_CXX_FLAGS_DEBUG "-Wall -g -O0" )
set( CMAKE_CXX_FLAGS_RELEASE "-Wall -Werror" )

set( CMAKE_EXPORT_COMPILE_COMMANDS ON)

SET(CMAKE_COLOR_DIAGNOSTICS ON)

install(TARGETS babyshark
    COMPONENT linapp
    DESTINATION "/usr/sbin"
    CONFIGURATIONS Release
)

SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap-dev (>=1.10.3-1), libncurses-dev (>=6.4-4), libc6-dev (>=2.36-9)")
INCLUDE(CPack)

# Breaks CI/CD
#add_custom_command(TARGET babyshark POST_BUILD
#    COMMAND sudo setcap cap_net_raw,cap_net_admin=eip ${CMAKE_CURRENT_BINARY_DIR}/babyshark)
