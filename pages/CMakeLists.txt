cmake_minimum_required(VERSION 3.13)

FILE(GLOB CPP_SOURCES src/*.cpp)

add_library(pageslib STATIC ${CPP_SOURCES})