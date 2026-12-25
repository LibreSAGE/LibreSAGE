cmake_minimum_required(VERSION 3.25...3.31)

# Our own default flags instead of CMake's, see cmake/flags-init.cmake.
set(CMAKE_USER_MAKE_RULES_OVERRIDE "${CMAKE_CURRENT_LIST_DIR}/cmake/flags-init.cmake")

project(cnc_generals LANGUAGES C CXX)

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not supported, use a build directory (see CMakePresets.json).")
endif()

if(WIN32)
    enable_language(RC)
endif()

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(config)
include(compilers)
include(deps)
include(version)

option(RTS_BUILD_ZEROHOUR "Build Command & Conquer Generals Zero Hour (GeneralsMD)." ON)
option(RTS_BUILD_GENERALS "Build Command & Conquer Generals." ON)
# The development tools of the games (WorldBuilder, GUIEdit, ...), except the 3ds Max
# plugins. Most are Windows programs, several of them MFC applications; the console
# tools are built on every platform.
option(RTS_BUILD_TOOLS "Build the tools of the games." ON)
# Unit tests with GoogleTest (the vcpkg manifest feature "tests"). GoogleTest needs C++17,
# so there are none with VC6.
option(RTS_BUILD_TESTS "Build the unit tests." OFF)
if(RTS_BUILD_TESTS)
    include(tests)
endif()

add_subdirectory(resources/placeholders)
add_subdirectory(Common/Compat)
add_subdirectory(Common/Libraries)

if(RTS_BUILD_ZEROHOUR)
    add_subdirectory(GeneralsMD/Code)
endif()
if(RTS_BUILD_GENERALS)
    add_subdirectory(Generals/Code)
endif()
if(RTS_BUILD_TESTS)
    add_subdirectory(Common/Tests)
endif()
