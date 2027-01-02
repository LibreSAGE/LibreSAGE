# Unit tests (GoogleTest) that need the engine, built with that of The Battle for Middle-earth; see
# cmake/tests.cmake.

# The sources are with those of the other tests.
set(tests "${PROJECT_SOURCE_DIR}/Common/Tests")

# The user interface: AptPlayer, W3DAptAux, W3DAptRenderer and AptQuitMenu.
if(TARGET b_sdl3device)
    set(libraries b_sdl3device b_gameenginedevice b_gameengine c_apt c_wwutil c_wwdownload z_wwshade)
    if(UNIX)
        # These call each other in both directions (see Main/CMakeLists.txt).
        string(REPLACE ";" "," libraries
            "$<LINK_GROUP:RESCAN;${libraries};c_ww3d2;c_wwlib;c_wwdebug;c_wwmath;c_wwsaveload;c_file;c_subsystem;c_string;c_memorypool;c_ini;c_xfer>")
    endif()
    rts_add_test(b_aptplayer_tests
        SOURCES
            "${tests}/aptplayer_test.cpp"
            "${tests}/main_stubs.cpp"
        LIBRARIES ${libraries} $<$<BOOL:${WIN32}>:vfw32>
        # They write the same files.
        RESOURCE_LOCK b_aptplayer_test
    )
    target_compile_definitions(b_aptplayer_tests PRIVATE "RTS_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"")
    rts_copy_dxvk(b_aptplayer_tests)
    if(RTS_WIN32_X86)
        # The headers of the engine ask for profile.lib and debug.lib by name (as for the program, see
        # Main/CMakeLists.txt).
        add_dependencies(b_aptplayer_tests c_profile c_debug)
        target_link_directories(b_aptplayer_tests PRIVATE
            $<TARGET_LINKER_FILE_DIR:c_profile>
            $<TARGET_LINKER_FILE_DIR:c_debug>
        )
    endif()
    if(MSVC)
        target_link_options(b_aptplayer_tests PRIVATE $<$<CONFIG:Release>:/NODEFAULTLIB:debug.lib>)
    endif()
endif()
