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
# plugins. They are Windows programs, several of them MFC applications.
if(WIN32)
    option(RTS_BUILD_TOOLS "Build the tools of the games." ON)
else()
    set(RTS_BUILD_TOOLS OFF)
endif()

add_subdirectory(resources/placeholders)
add_subdirectory(Common/Compat)

if(RTS_BUILD_ZEROHOUR)
    add_subdirectory(GeneralsMD/Code)
endif()
if(RTS_BUILD_GENERALS)
    add_subdirectory(Generals/Code)
endif()
