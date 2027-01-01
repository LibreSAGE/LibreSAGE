cmake_minimum_required(VERSION 3.25...3.31)

# Our own default flags instead of CMake's, see cmake/flags-init.cmake.
set(CMAKE_USER_MAKE_RULES_OVERRIDE "${CMAKE_CURRENT_LIST_DIR}/cmake/flags-init.cmake")

# The platform layers. They select vcpkg manifest features, so they come before project(),
# where the vcpkg toolchain installs the dependencies; the presets set them.
# Direct3D 8 from DXVK (Vulkan) instead of the DirectX 8 SDK: Windows has d3d8.dll only for
# 32-bit programs, and other systems have none.
option(RTS_DXVK "Use Direct3D 8 from DXVK instead of the DirectX 8 SDK." OFF)
# SDL3 instead of Win32 for the window, the input and the main loop (SDL3Main, SDL3Device).
option(RTS_SDL3 "Use SDL3 instead of Win32 for the window, input and main loop." OFF)
# FreeType instead of GDI for the fonts, and fontconfig to find the font files.
option(RTS_FREETYPE "Use FreeType instead of GDI for the fonts." OFF)
option(RTS_FONTCONFIG "Use fontconfig to find the font files (with RTS_FREETYPE)." OFF)
# MiniAudio instead of Miles for the sound, and FFmpeg instead of Bink for the videos, in the
# game with SDL3: Miles and Bink exist only for 32-bit Windows.
option(RTS_MINIAUDIO "Use MiniAudio instead of Miles for the sound (with RTS_SDL3)." OFF)
option(RTS_FFMPEG "Use FFmpeg instead of Bink for the videos (with RTS_SDL3)." OFF)
# ICU's UChar (UTF-16) as the wide character of the game. Needed where wchar_t is not UTF-16.
option(RTS_ICU "Use ICU's UChar instead of wchar_t for the text of the game." OFF)
if(RTS_DXVK)
    list(APPEND VCPKG_MANIFEST_FEATURES dxvk)
endif()
if(RTS_SDL3)
    list(APPEND VCPKG_MANIFEST_FEATURES sdl3)
endif()
if(RTS_FREETYPE)
    list(APPEND VCPKG_MANIFEST_FEATURES freetype)
endif()
if(RTS_FONTCONFIG)
    list(APPEND VCPKG_MANIFEST_FEATURES fontconfig)
endif()
if(RTS_MINIAUDIO)
    list(APPEND VCPKG_MANIFEST_FEATURES miniaudio)
endif()
if(RTS_FFMPEG)
    list(APPEND VCPKG_MANIFEST_FEATURES ffmpeg)
endif()
if(RTS_ICU)
    list(APPEND VCPKG_MANIFEST_FEATURES icu)
endif()

project(cnc_generals LANGUAGES C CXX)

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not supported, use a build directory (see CMakePresets.json).")
endif()

if(WIN32)
    enable_language(RC)
endif()

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(config)
# Finding bugs at run time, with GCC and Clang. Both can be on at the same time.
option(RTS_ASAN "Build with AddressSanitizer; the memory pools of the game then use its heap." OFF)
option(RTS_UBSAN "Build with UndefinedBehaviorSanitizer." OFF)
# Which code the tests run, with GCC and Clang (see doc/BUILDING.md).
option(RTS_COVERAGE "Build with code coverage." OFF)

include(compilers)
include(deps)
include(version)

option(RTS_BUILD_ZEROHOUR "Build Command & Conquer Generals Zero Hour (GeneralsMD)." ON)
option(RTS_BUILD_GENERALS "Build Command & Conquer Generals." ON)
# Not a game yet: only the libraries of the shared engine, compiled for BFME.
option(RTS_BUILD_BFME "Build the engine of The Battle for Middle-earth." OFF)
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
add_subdirectory(Common/GameEngine)
add_subdirectory(Common/GameEngineDevice)
if(RTS_BUILD_TOOLS)
    add_subdirectory(Common/Tools)
endif()

if(RTS_BUILD_ZEROHOUR)
    add_subdirectory(GeneralsMD/Code)
endif()
if(RTS_BUILD_GENERALS)
    add_subdirectory(Generals/Code)
endif()
if(RTS_BUILD_BFME)
    add_subdirectory(BFME/Code)
endif()
if(RTS_BUILD_TESTS)
    add_subdirectory(Common/Tests)
endif()
