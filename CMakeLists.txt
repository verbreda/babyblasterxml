cmake_minimum_required(VERSION 3.13)
project(babysharkxml VERSION 1.0 LANGUAGES CXX)

find_program(XXD_BIN NAMES xxd)

# message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

FILE(GLOB CPP_SOURCES src/*.cpp)

SET(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
SET(CMAKE_CXX_FLAGS "-Wall -std=c++20")
SET(CMAKE_CXX_FLAGS_DEBUG "-Wextra -g -O0 -DDEBUG" )
SET(CMAKE_CXX_FLAGS_RELEASE "-Werror -DNDEBUG" )
# SET(CMAKE_EXPORT_COMPILE_COMMANDS ON)
SET(CMAKE_COLOR_DIAGNOSTICS ON)

add_compile_definitions(VERSION=\"${CMAKE_PROJECT_VERSION}\")

include_directories(PRIVATE src pages/src)
add_subdirectory(pages)

# Build main executable
add_executable(${CMAKE_PROJECT_NAME} ${CPP_SOURCES} ${CMAKE_CURRENT_BINARY_DIR}/help.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE pageslib pcap ncurses pthread)

add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/help.cpp
    DEPENDS ${CMAKE_SOURCE_DIR}/help.txt
    COMMAND ${CMAKE_SOURCE_DIR}/scripts/gen_help_cpp.sh ${CMAKE_SOURCE_DIR}/help.txt ${CMAKE_CURRENT_BINARY_DIR}/help.cpp)

#Install instructions for main executable
install(TARGETS ${CMAKE_PROJECT_NAME}
COMPONENT linapp
DESTINATION "/usr/sbin"
CONFIGURATIONS Release Debug)

install(CODE
COMPONENT linapp
"execute_process(COMMAND ${CMAKE_SOURCE_DIR}/scripts/postinst)")

# Build debian package
SET(CPACK_GENERATOR "DEB")
SET(CPACK_DEBIAN_PACKAGE_MAINTAINER "David Verbree") #required
SET(CPACK_DEBIAN_PACKAGE_DEPENDS "libpcap-dev (>=1.0), libncurses-dev (>=6.0), libc6-dev (>=2.0)")
SET(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${CMAKE_SOURCE_DIR}/scripts/postinst;")
INCLUDE(CPack)

