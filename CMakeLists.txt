cmake_minimum_required(VERSION 3.20)
project(c6_decomp LANGUAGES CXX)

option(C6_CHECKS "Enable the native XP2 test target" OFF)

include(cmake/EASTL.cmake)
include(cmake/XP2.cmake)
