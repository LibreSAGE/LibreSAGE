if(WIN32)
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
        "${PROJECT_SOURCE_DIR}/Common/Main/WinMain.h"
        resource.h
        RTS.RC
    )

    target_include_directories(z_rts PRIVATE "${PROJECT_SOURCE_DIR}/Common/Main")

    rts_add_version_headers(z_rts)
    rts_copy_dxvk(z_rts)

    # VC6 code generation as in the original project (automatic precompiled headers).
    rts_target_vc6_auto_pch(z_rts)

    target_compile_definitions(z_rts PRIVATE
        _MBCS
        $<$<CONFIG:Debug>:BROWSER_DEBUG>
    )

    # The libraries in the order of the original link command, which decides what the linker
    # takes from where and the layout of the executable. msdev passed the libraries named in
    # RTS.dsp by file name, then the outputs of the projects RTS depends on by path. The
    # linker searches a library once per spelling, and the game relies on the second search:
    # WWLib's _purecall must come before the C runtime's. Hence the names first, as with msdev.
    set(rts_named_libraries
        nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath z_gameengine z_gameenginedevice
    )
    foreach(library IN LISTS rts_named_libraries)
        target_link_libraries(z_rts PRIVATE $<TARGET_LINKER_FILE_NAME:${library}>)
        target_link_directories(z_rts PRIVATE $<TARGET_LINKER_FILE_DIR:${library}>)
    endforeach()
    target_link_libraries(z_rts PRIVATE
        rts_config
        $<TARGET_NAME_IF_EXISTS:bink-sdk-stub::binkw32> dxguid dinput8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32
        oleaut32 uuid odbc32 odbccp32 $<$<BOOL:${RTS_WIN32_X86}>:d3dx8>
        $<TARGET_NAME_IF_EXISTS:miles-sdk-stub::mss32> $<$<BOOL:${RTS_WIN32_X86}>:d3d8> winmm vfw32 dsound wsock32 imm32 wininet
        z_gameengine z_gameenginedevice c_wwmath c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwsaveload
        gamespy-sdk::gamespy c_wwdownload
        nbench::benchmark z_wwshade
        $<TARGET_NAME_IF_EXISTS:min-dx8-sdk::dx8> safedisc-stub::safedisc
    )

    # msdev also named profile.lib and debug.lib, which add nothing to the executable; the
    # headers request them with #pragma comment(lib, ...) (debug.lib is ignored, see below).
    if(RTS_WIN32_X86)
        add_dependencies(z_rts c_profile c_debug)
        target_link_directories(z_rts PRIVATE
            $<TARGET_LINKER_FILE_DIR:c_profile>
            $<TARGET_LINKER_FILE_DIR:c_debug>
        )
    endif()

    if(MSVC)
        target_link_options(z_rts PRIVATE
            "/MAP:$<TARGET_FILE_DIR:z_rts>/$<TARGET_FILE_BASE_NAME:z_rts>.map"
            /NODEFAULTLIB:$<IF:$<CONFIG:Debug>,libcd.lib,libc.lib>
            $<$<CONFIG:Release>:/NODEFAULTLIB:debug.lib>
            $<$<CONFIG:Internal>:/FIXED>
        )
    endif()
endif()

# The same game with the window, the input and the files of SDL3 (RTS_SDL3), next to RTS.exe.
if(RTS_SDL3)
    add_executable(z_rts_sdl3 WIN32)

    set_target_properties(z_rts_sdl3 PROPERTIES
        OUTPUT_NAME RTS_SDL3
        OUTPUT_NAME_DEBUG RTS_SDL3D
        OUTPUT_NAME_INTERNAL RTS_SDL3I
        RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
    )

    target_sources(z_rts_sdl3 PRIVATE
        "${PROJECT_SOURCE_DIR}/Common/Main/SDL3Main.cpp"
        $<$<BOOL:${WIN32}>:resource.h>
        $<$<BOOL:${WIN32}>:RTS.RC>
    )
    target_include_directories(z_rts_sdl3 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

    rts_add_version_headers(z_rts_sdl3)
    rts_copy_dxvk(z_rts_sdl3)

    target_compile_definitions(z_rts_sdl3 PRIVATE _MBCS)

    # The SDL3 device comes before the engine's libraries, whose Win32 device defines some of
    # the same functions (OSDisplayWarningBox, CreateCDManager).
    set(rts_sdl3_libraries z_sdl3device z_gameenginedevice z_gameengine c_wwutil c_wwdownload z_wwshade)
    if(UNIX)
        # These call each other in both directions, and GNU ld searches a library only once.
        string(REPLACE ";" "," rts_sdl3_libraries
            "$<LINK_GROUP:RESCAN;${rts_sdl3_libraries};c_ww3d2;c_wwlib;c_wwdebug;c_wwmath;c_wwsaveload;c_file;c_subsystem;c_string;c_memorypool;c_ini;c_xfer>")
    endif()
    target_link_libraries(z_rts_sdl3 PRIVATE rts_config ${rts_sdl3_libraries})
    if(WIN32)
        target_link_libraries(z_rts_sdl3 PRIVATE dxguid dinput8 winmm vfw32 wsock32 imm32 wininet)
    endif()
    if(RTS_WIN32_X86)
        # The headers of the engine ask for profile.lib and debug.lib by name, as for z_rts.
        add_dependencies(z_rts_sdl3 c_profile c_debug)
        target_link_directories(z_rts_sdl3 PRIVATE
            $<TARGET_LINKER_FILE_DIR:c_profile>
            $<TARGET_LINKER_FILE_DIR:c_debug>
        )
    endif()
    if(MSVC)
        target_link_options(z_rts_sdl3 PRIVATE
            "/MAP:$<TARGET_FILE_DIR:z_rts_sdl3>/$<TARGET_FILE_BASE_NAME:z_rts_sdl3>.map"
            $<$<CONFIG:Release>:/NODEFAULTLIB:debug.lib>
        )
    endif()
endif()
