# Game logic and client engine (The Battle for Middle-earth).
add_library(b_gameengine STATIC)

# The sources and headers that the games share (Common/GameEngine). Nothing is copied into this
# folder: a file of the engine is either shared or new in BFME.
rts_add_shared_sources(b_gameengine c_gameengine)

# WW3D2/..., WWDownload/... (Common/Libraries/Source/WWVegas), also from public headers
# (GameNetwork/DownloadManager.h). The programs link the library themselves.
target_include_directories(b_gameengine PUBLIC $<TARGET_PROPERTY:c_wwdownload,INTERFACE_INCLUDE_DIRECTORIES>)

target_compile_definitions(b_gameengine PRIVATE
    _MBCS
    _LIB
    $<$<CONFIG:Debug>:BROWSER_DEBUG>
)

target_link_libraries(b_gameengine
    PUBLIC
        c_file
        c_subsystem
        c_string
        c_memorypool
        c_ini
        c_xfer
        c_wwlib
        gamespy-sdk::gamespy
        $<$<BOOL:${WIN32}>:min-dx8-sdk::dx8>
        # Elsewhere: Direct3D 8 and the Win32 functions from Common/Compat.
        $<$<BOOL:${UNIX}>:rts_d3d8>
        # The public header WebBrowser.h includes the generated BrowserDispatch.h. The
        # objects are only merged into this library.
        $<$<BOOL:${WIN32}>:c_eabrowserdispatch>
    PRIVATE
        rts_config
        c_compression
        nbench::benchmark
        $<$<BOOL:${WIN32}>:rts_dbghelp>
        safedisc-stub::safedisc
)

if(UNIX)
    # The tables of angles and colors have ints like 0xFFFFF001.
    target_compile_options(b_gameengine PRIVATE -Wno-narrowing)
endif()

# The library names of the original project.
set_target_properties(b_gameengine PROPERTIES
    OUTPUT_NAME GameEngine
    OUTPUT_NAME_DEBUG GameEngineDebug
    OUTPUT_NAME_INTERNAL GameEngineInternal
)

target_precompile_headers(b_gameengine PRIVATE ${PROJECT_SOURCE_DIR}/Common/GameEngine/Include/Precompiled/PreRTS.h)
