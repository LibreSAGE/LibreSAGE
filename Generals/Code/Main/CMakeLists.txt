if(WIN32)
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
        "${PROJECT_SOURCE_DIR}/Common/Main/WinMain.h"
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

    target_include_directories(g_rts PRIVATE "${PROJECT_SOURCE_DIR}/Common/Main")

    rts_add_version_headers(g_rts)
    rts_copy_dxvk(g_rts)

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
        nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath g_gameengine g_gameenginedevice
    )
    foreach(library IN LISTS rts_named_libraries)
        target_link_libraries(g_rts PRIVATE $<TARGET_LINKER_FILE_NAME:${library}>)
        target_link_directories(g_rts PRIVATE $<TARGET_LINKER_FILE_DIR:${library}>)
    endforeach()
    target_link_libraries(g_rts PRIVATE
        rts_config
        $<TARGET_NAME_IF_EXISTS:bink-sdk-stub::binkw32> dxguid dinput8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32
        oleaut32 uuid odbc32 odbccp32 $<$<BOOL:${RTS_WIN32_X86}>:d3dx8>
        $<TARGET_NAME_IF_EXISTS:miles-sdk-stub::mss32> $<$<BOOL:${RTS_WIN32_X86}>:d3d8> winmm vfw32 dsound wsock32 imm32 wininet
        g_gameengine g_gameenginedevice c_wwmath c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwsaveload
        gamespy-sdk::gamespy c_wwdownload
        nbench::benchmark c_compression_lib
        $<TARGET_NAME_IF_EXISTS:min-dx8-sdk::dx8> safedisc-stub::safedisc
    )

    if(MSVC)
        target_link_options(g_rts PRIVATE
            "/MAP:$<TARGET_FILE_DIR:g_rts>/$<TARGET_FILE_BASE_NAME:g_rts>.map"
            /NODEFAULTLIB:$<IF:$<CONFIG:Debug>,libcd.lib,libc.lib>
            $<$<CONFIG:Internal>:/FIXED>
        )
    endif()
endif()

# The same game with the window, the input and the files of SDL3 (RTS_SDL3), next to RTS.exe.
if(RTS_SDL3)
    add_executable(g_rts_sdl3 WIN32)

    set_target_properties(g_rts_sdl3 PROPERTIES
        OUTPUT_NAME RTS_SDL3
        OUTPUT_NAME_DEBUG RTS_SDL3D
        OUTPUT_NAME_INTERNAL RTS_SDL3I
        RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
    )

    target_sources(g_rts_sdl3 PRIVATE
        "${PROJECT_SOURCE_DIR}/Common/Main/SDL3Main.cpp"
        $<$<BOOL:${WIN32}>:resource.h>
        $<$<BOOL:${WIN32}>:RTS.RC>
    )
    target_include_directories(g_rts_sdl3 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

    rts_add_version_headers(g_rts_sdl3)
    rts_copy_dxvk(g_rts_sdl3)

    target_compile_definitions(g_rts_sdl3 PRIVATE _MBCS)

    # The SDL3 device comes before the engine's libraries, whose Win32 device defines some of
    # the same functions (OSDisplayWarningBox, CreateCDManager).
    set(rts_sdl3_libraries g_sdl3device g_gameenginedevice g_gameengine c_wwutil c_wwdownload c_compression_lib)
    if(UNIX)
        # These call each other in both directions, and GNU ld searches a library only once.
        string(REPLACE ";" "," rts_sdl3_libraries
            "$<LINK_GROUP:RESCAN;${rts_sdl3_libraries};c_ww3d2;c_wwlib;c_wwdebug;c_wwmath;c_wwsaveload;c_file;c_subsystem;c_string;c_memorypool;c_ini;c_xfer>")
    endif()
    target_link_libraries(g_rts_sdl3 PRIVATE rts_config ${rts_sdl3_libraries})
    if(WIN32)
        target_link_libraries(g_rts_sdl3 PRIVATE dxguid dinput8 winmm vfw32 wsock32 imm32 wininet)
    endif()
    if(MSVC)
        target_link_options(g_rts_sdl3 PRIVATE
            "/MAP:$<TARGET_FILE_DIR:g_rts_sdl3>/$<TARGET_FILE_BASE_NAME:g_rts_sdl3>.map"
        )
    endif()
endif()
