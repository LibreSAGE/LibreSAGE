# The game executable (Generals), from RTS.dsp.
add_executable(g_rts WIN32)

set_target_properties(g_rts PROPERTIES
    OUTPUT_NAME RTS
    OUTPUT_NAME_DEBUG RTSD
    OUTPUT_NAME_INTERNAL RTSI
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)

target_sources(g_rts PRIVATE
    WinMain.cpp
    WinMain.h
    resource.h
    RTS.RC
)

# RTS.RC embeds the splash screen bitmap, which EA did not release: use the placeholder
# unless a real one is next to RTS.RC.
set_property(SOURCE RTS.RC APPEND PROPERTY INCLUDE_DIRECTORIES "${PROJECT_SOURCE_DIR}/resources/placeholders")
# It also embeds the type library that MIDL generates, by the relative path
# ../Libraries/Include/EABrowserDispatch: search from the build folder of Common/Libraries,
# where the path resolves to the MIDL output (see EABrowserDispatch).
set_property(SOURCE RTS.RC APPEND PROPERTY INCLUDE_DIRECTORIES "${PROJECT_BINARY_DIR}/Common/Libraries")
get_filename_component(rts_browser_tlb "${PROJECT_BINARY_DIR}/Common/Libraries/Include/EABrowserDispatch/BrowserDispatch.tlb" ABSOLUTE)
set_property(SOURCE RTS.RC APPEND PROPERTY OBJECT_DEPENDS "${rts_browser_tlb}")

rts_add_version_headers(g_rts)

# VC6 code generation as in the original project (automatic precompiled headers and
# browse information).
rts_target_vc6_auto_pch(g_rts)
rts_target_vc6_browse_info(g_rts)

target_compile_definitions(g_rts PRIVATE
    _MBCS
    $<$<CONFIG:Debug>:BROWSER_DEBUG>
)

# The libraries in the order of the original link command, as for Zero Hour (see
# GeneralsMD/Code/Main/CMakeLists.txt): the names from RTS.dsp first, then the outputs of
# the projects RTS depends on by path. Unlike in Zero Hour, RTS itself links Compression.
set(rts_named_libraries
    nbench::benchmark g_ww3d2 g_wwdebug g_wwlib g_wwutil g_wwmath g_gameengine g_gameenginedevice
)
foreach(library IN LISTS rts_named_libraries)
    target_link_libraries(g_rts PRIVATE $<TARGET_LINKER_FILE_NAME:${library}>)
    target_link_directories(g_rts PRIVATE $<TARGET_LINKER_FILE_DIR:${library}>)
endforeach()
target_link_libraries(g_rts PRIVATE
    rts_config
    bink-sdk-stub::binkw32 dxguid dinput8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32
    oleaut32 uuid odbc32 odbccp32 d3dx8 miles-sdk-stub::mss32 d3d8 winmm vfw32 dsound wsock32 imm32 wininet
    g_gameengine g_gameenginedevice g_wwmath g_ww3d2 g_wwdebug g_wwlib g_wwutil g_wwsaveload
    gamespy-sdk::gamespy c_wwdownload
    nbench::benchmark c_compression_lib
    min-dx8-sdk::dx8 safedisc-stub::safedisc
)

if(MSVC)
    target_link_options(g_rts PRIVATE
        "/MAP:$<TARGET_FILE_DIR:g_rts>/$<TARGET_FILE_BASE_NAME:g_rts>.map"
        /NODEFAULTLIB:$<IF:$<CONFIG:Debug>,libcd.lib,libc.lib>
        $<$<CONFIG:Internal>:/FIXED>
    )
endif()
