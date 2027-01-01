# The libraries both games share. Target names start with c_. They are built once, without
# a game's define (RTS_GAME_GENERALS, RTS_GAME_ZEROHOUR).

# Shared headers, which every target gets through rts_config: Libraries/Include (Lib/BaseType.h,
# Lib/Trig.h) and the GameEngine headers both games share (Common/GameEngine/Include:
# Common/Debug.h). The games' own GameEngine/Include comes first.
add_library(c_libraries INTERFACE)
target_include_directories(c_libraries INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
    "${PROJECT_SOURCE_DIR}/Common/GameEngine/Include"
)
target_link_libraries(rts_config INTERFACE c_libraries)

# The headers of a library in Source, for itself and for what links it: <xfer/Xfer.h>.
# Elsewhere than on Windows the compiler looks there last: Source/debug/debug.h would replace
# <debug/debug.h> of GCC's standard library otherwise.
function(rts_add_library_headers target)
    if(WIN32)
        target_include_directories(${target} PUBLIC "${PROJECT_SOURCE_DIR}/Common/Libraries/Source")
    else()
        target_compile_options(${target} PUBLIC "SHELL:-idirafter \"${PROJECT_SOURCE_DIR}/Common/Libraries/Source\"")
    endif()
endfunction()

# Portable: built on every platform.
add_subdirectory(Source/Compression)
add_subdirectory(Source/WWVegas/WWDebug)
add_subdirectory(Source/WWVegas/WWLib)
add_subdirectory(Source/WWVegas/WWStub)
add_subdirectory(Source/WWVegas/WWMath)
add_subdirectory(Source/WWVegas/WWSaveLoad)
add_subdirectory(Source/ini)
add_subdirectory(Source/memorypool)
add_subdirectory(Source/string)
add_subdirectory(Source/subsystem)
add_subdirectory(Source/file)
add_subdirectory(Source/xfer)

# The user interface of The Battle for Middle-earth. It needs a current compiler, so not with Visual C++ 6.0.
if(NOT IS_VS6_BUILD)
    add_subdirectory(Source/Apt)
endif()

# The renderer: with the DirectX 8 SDK on Windows, or with DXVK (RTS_DXVK).
if(WIN32 OR RTS_DXVK)
    add_subdirectory(Source/WWVegas/WWUtil)
    add_subdirectory(Source/WWVegas/WW3D2)
    add_subdirectory(Source/WWVegas/WWDownload)
endif()

# The embedded browser: Windows only.
if(WIN32)
    add_subdirectory(Source/EABrowserDispatch)
endif()

# The libraries of Zero Hour for debugging and profiling: 32-bit Windows only (x86 assembly).
if(RTS_WIN32_X86)
    add_subdirectory(Source/debug)
    add_subdirectory(Source/profile)
endif()
