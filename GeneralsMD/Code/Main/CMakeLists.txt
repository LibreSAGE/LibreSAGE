# The game executable (Zero Hour), from RTS.dsp.
add_executable(z_rts WIN32)

set_target_properties(z_rts PROPERTIES
    OUTPUT_NAME RTS
    OUTPUT_NAME_DEBUG RTSD
    OUTPUT_NAME_INTERNAL RTSI
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)

target_sources(z_rts PRIVATE
    WinMain.cpp
    WinMain.h
    resource.h
    RTS.RC
)

rts_add_version_headers(z_rts)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(z_rts)

target_compile_definitions(z_rts PRIVATE
    _WINDOWS
    _MBCS
    $<$<CONFIG:Debug>:BROWSER_DEBUG>
)

# The libraries in the order of the original link command, which decides what the linker
# takes from where and the layout of the executable. msdev passed the libraries named in
# RTS.dsp by file name, then the outputs of the projects RTS depends on by path. The
# linker searches a library once per spelling, and the game relies on the second search:
# WWLib's _purecall must come before the C runtime's. Hence the names first, as with msdev.
set(rts_named_libraries
    bytemark-stub::benchmark z_ww3d2 z_wwdebug z_wwlib z_wwutil z_wwmath z_gameengine z_gameenginedevice
)
foreach(library IN LISTS rts_named_libraries)
    target_link_libraries(z_rts PRIVATE $<TARGET_LINKER_FILE_NAME:${library}>)
    target_link_directories(z_rts PRIVATE $<TARGET_LINKER_FILE_DIR:${library}>)
endforeach()
target_link_libraries(z_rts PRIVATE
    rts_config
    BinkStub::BinkStub dxguid dinput8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32
    oleaut32 uuid odbc32 odbccp32 d3dx8 MilesStub::MilesStub d3d8 winmm vfw32 dsound wsock32 imm32 wininet
    z_gameengine z_gameenginedevice z_wwmath z_ww3d2 z_wwdebug z_wwlib z_wwutil z_wwsaveload
    gamespy::gamespy z_wwdownload
    bytemark-stub::benchmark z_wwshade
    min-dx8-sdk::d3d8lib safedisc-stub::safedisc
)

# msdev also named profile.lib and debug.lib, which add nothing to the executable; the
# headers request them with #pragma comment(lib, ...) (debug.lib is ignored, see below).
add_dependencies(z_rts z_profile z_debug)
target_link_directories(z_rts PRIVATE
    $<TARGET_LINKER_FILE_DIR:z_profile>
    $<TARGET_LINKER_FILE_DIR:z_debug>
)

if(MSVC)
    target_link_options(z_rts PRIVATE
        "/MAP:$<TARGET_FILE_DIR:z_rts>/$<TARGET_FILE_BASE_NAME:z_rts>.map"
        /NODEFAULTLIB:$<IF:$<CONFIG:Debug>,libcd.lib,libc.lib>
        $<$<CONFIG:Release>:/NODEFAULTLIB:debug.lib>
        $<$<CONFIG:Internal>:/FIXED>
    )
endif()
