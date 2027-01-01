# Third-party dependencies, installed by vcpkg (vcpkg.json; the presets use vcpkg's
# toolchain file). Most of them replace code that EA could not release.

# 32-bit Windows, the platform of the original game. The DirectX 8 SDK, Miles, Bink and nvasm
# exist only there. On 64-bit Windows the game has DXVK, MiniAudio and FFmpeg instead.
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(RTS_WIN32_X86 TRUE)
else()
    set(RTS_WIN32_X86 FALSE)
endif()
if(WIN32 AND NOT RTS_WIN32_X86 AND NOT RTS_DXVK)
    message(FATAL_ERROR "64-bit Windows needs RTS_DXVK: DirectX 8 exists only for 32-bit programs (see the preset windows-x64).")
endif()

find_package(ZLIB REQUIRED)
find_package(lzhl CONFIG REQUIRED)
find_package(gamespy-sdk CONFIG REQUIRED)
find_package(nbench CONFIG REQUIRED)
find_package(safedisc-stub CONFIG REQUIRED)
if(RTS_WIN32_X86)
    find_package(min-dx8-sdk CONFIG REQUIRED)
    find_package(miles-sdk-stub CONFIG REQUIRED)
    find_package(bink-sdk-stub CONFIG REQUIRED)
    find_package(nvasm-stub CONFIG REQUIRED)

    # The link commands name the DirectX 8 libraries also by file name (d3d8, d3dx8,
    # dinput8, dxguid), as msdev did: they are found in the package's folder, before those
    # of the compiler.
    get_filename_component(_rts_dx8_lib "${min-dx8-sdk_DIR}/../../lib" ABSOLUTE)
    target_link_directories(rts_config INTERFACE "${_rts_dx8_lib}")
    unset(_rts_dx8_lib)
endif()

# The platform layers (see RTS_DXVK and RTS_SDL3 in the top CMakeLists.txt).
if(RTS_DXVK)
    # The port is dxvk-native, but its CMake package and targets are DXVK.
    find_package(DXVK CONFIG REQUIRED)
endif()
# The text of the game (see RTS_ICU).
if(RTS_ICU)
    find_package(ICU REQUIRED COMPONENTS io i18n uc data)
endif()

# The fonts of WW3D2 without GDI (see RTS_FREETYPE and RTS_FONTCONFIG).
if(RTS_FREETYPE)
    find_package(Freetype REQUIRED)
endif()
if(RTS_FONTCONFIG)
    find_package(Fontconfig REQUIRED)
endif()
# The sound and the videos without Miles and Bink (see RTS_MINIAUDIO and RTS_FFMPEG).
if(RTS_MINIAUDIO)
    find_path(MINIAUDIO_INCLUDE_DIR miniaudio.h REQUIRED)
endif()
if(RTS_FFMPEG)
    find_package(FFMPEG REQUIRED)
endif()
# SDL3 is also DXVK's window system on Unix.
if(RTS_SDL3 OR (RTS_DXVK AND UNIX))
    find_package(SDL3 CONFIG REQUIRED)
endif()

# vcpkg builds Release and Debug libraries; Internal uses the Release ones.
set(CMAKE_MAP_IMPORTED_CONFIG_INTERNAL Release)

# VC6: EA's global include path started with the patched STLport 4.5.3 (instead of VC6's
# own C++ library) and the DirectX 8 SDK, whose headers (ddraw.h, dinput.h, ...) are newer
# than VC6's. Every project compiled against them.
if(IS_VS6_BUILD)
    find_package(stlport CONFIG REQUIRED)
    target_link_libraries(rts_config INTERFACE stlport::stlport)
    target_include_directories(rts_config INTERFACE
        $<TARGET_PROPERTY:min-dx8-sdk::dx8,INTERFACE_INCLUDE_DIRECTORIES>
    )
endif()

# DbgHelp, for the stack dumps. VC6 lacks it: vc6-dbghelp provides the header and the
# import library.
add_library(rts_dbghelp INTERFACE)
if(IS_VS6_BUILD)
    find_package(vc6-dbghelp CONFIG REQUIRED)
    target_link_libraries(rts_dbghelp INTERFACE vc6-dbghelp::dbghelp)
else()
    target_link_libraries(rts_dbghelp INTERFACE dbghelp)
endif()

# Puts DXVK's Direct3D 8, and the Direct3D 9 that it is built on, next to a program. The games
# load d3d8.dll by name, and 64-bit Windows has none.
function(rts_copy_dxvk target)
    if(WIN32 AND RTS_DXVK)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:DXVK::d3d8>" "$<TARGET_FILE:DXVK::d3d9>" "$<TARGET_FILE_DIR:${target}>"
            VERBATIM
        )
    endif()
endfunction()
