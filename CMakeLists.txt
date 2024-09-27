cmake_minimum_required(VERSION 3.13)
project(babyshark VERSION 2.5 LANGUAGES CXX)

find_program(XXD_BIN NAMES xxd)

message("${CMAKE_PROJECT_NAME} version ${CMAKE_PROJECT_VERSION}")

FILE(GLOB CPP_SOURCES_NO_MAIN src/*.cpp)
LIST(REMOVE_ITEM CPP_SOURCES_NO_MAIN
  ${CMAKE_SOURCE_DIR}/src/main.cpp)

SET(CMAKE_CXX_STANDARD 17)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
SET(CMAKE_CXX_FLAGS "-Wall -std=c++17")
SET(CMAKE_CXX_FLAGS "-Wall")
SET(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -DDEBUG" )
SET(CMAKE_CXX_FLAGS_RELEASE "-Werror -DNDEBUG" )
SET(CMAKE_EXPORT_COMPILE_COMMANDS ON)
SET(CMAKE_COLOR_DIAGNOSTICS ON)

add_compile_definitions(VERSION=\"${CMAKE_PROJECT_VERSION}\")

if (CMAKE_BUILD_TYPE MATCHES "tests")
	add_subdirectory(googletest-src EXCLUDE_FROM_ALL)
  SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
  SET(CMAKE_EXE_LINKER_FLAGS  "${CMAKE_EXE_LINKER_FLAGS} -lgcov --coverage")
endif()

include_directories(PRIVATE src pages/src parsers/src)
add_subdirectory(pages)
add_subdirectory(parsers)
add_library(commonlib STATIC ${CPP_SOURCES_NO_MAIN})

# Build main executable
add_executable(${CMAKE_PROJECT_NAME} src/main.cpp help.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE commonlib parserslib pageslib pcap ncurses pthread)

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

