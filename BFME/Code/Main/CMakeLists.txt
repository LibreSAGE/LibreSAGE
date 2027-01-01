# The program (The Battle for Middle-earth) with the window, the input and the files of SDL3
# (RTS_SDL3). The shipped programs have no source path of the entry point; the folder is named as in
# Zero Hour.
add_executable(b_rts_sdl3 WIN32)

set_target_properties(b_rts_sdl3 PROPERTIES
    OUTPUT_NAME RTS_SDL3
    OUTPUT_NAME_DEBUG RTS_SDL3D
    OUTPUT_NAME_INTERNAL RTS_SDL3I
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)

target_sources(b_rts_sdl3 PRIVATE
    "${PROJECT_SOURCE_DIR}/Common/Main/SDL3Main.cpp"
)

rts_add_version_headers(b_rts_sdl3)
rts_copy_dxvk(b_rts_sdl3)

target_compile_definitions(b_rts_sdl3 PRIVATE _MBCS)

# The SDL3 device comes before the engine's libraries, whose Win32 device defines some of the same
# functions (OSDisplayWarningBox, CreateCDManager).
set(rts_sdl3_libraries b_sdl3device b_gameenginedevice b_gameengine c_wwutil c_wwdownload z_wwshade)
if(UNIX)
    # These call each other in both directions, and GNU ld searches a library only once.
    string(REPLACE ";" "," rts_sdl3_libraries
        "$<LINK_GROUP:RESCAN;${rts_sdl3_libraries};c_ww3d2;c_wwlib;c_wwdebug;c_wwmath;c_wwsaveload;c_file;c_subsystem;c_string;c_memorypool;c_ini;c_xfer>")
endif()
target_link_libraries(b_rts_sdl3 PRIVATE rts_config ${rts_sdl3_libraries})
if(WIN32)
    target_link_libraries(b_rts_sdl3 PRIVATE dxguid dinput8 winmm vfw32 wsock32 imm32 wininet)
endif()
if(RTS_WIN32_X86)
    # The headers of the engine ask for profile.lib and debug.lib by name, as for Zero Hour.
    add_dependencies(b_rts_sdl3 c_profile c_debug)
    target_link_directories(b_rts_sdl3 PRIVATE
        $<TARGET_LINKER_FILE_DIR:c_profile>
        $<TARGET_LINKER_FILE_DIR:c_debug>
    )
endif()
if(MSVC)
    target_link_options(b_rts_sdl3 PRIVATE
        "/MAP:$<TARGET_FILE_DIR:b_rts_sdl3>/$<TARGET_FILE_BASE_NAME:b_rts_sdl3>.map"
        $<$<CONFIG:Release>:/NODEFAULTLIB:debug.lib>
    )
endif()
