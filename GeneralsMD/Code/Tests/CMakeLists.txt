# Unit tests (GoogleTest) that need the engine, built with that of Zero Hour; see
# cmake/tests.cmake.

# The sources are the same for both games.
set(tests "${PROJECT_SOURCE_DIR}/Common/Tests")

# The SDL3 device (RTS_SDL3): the file systems, the animated cursors and the keys. And bit masks,
# packets and the string, file, ini and xfer libraries of the engine, which it links.
if(TARGET z_sdl3device)
    set(libraries z_sdl3device c_wwdownload z_wwshade)
    if(UNIX)
        # These call each other in both directions (see Main/CMakeLists.txt).
        string(REPLACE ";" "," libraries
            "$<LINK_GROUP:RESCAN;${libraries};z_gameenginedevice;z_gameengine;c_wwutil;c_ww3d2;c_wwlib;c_wwdebug;c_wwmath;c_wwsaveload;c_file;c_string;c_ini;c_xfer>")
    endif()
    rts_add_test(z_sdl3device_tests
        SOURCES
            "${tests}/sdl3device_test.cpp"
            "${tests}/asset_test.cpp"
            "${tests}/flags_test.cpp"
            "${tests}/packet_test.cpp"
            "${tests}/gamemath_test.cpp"
            "${tests}/file_test.cpp"
            "${tests}/ini_test.cpp"
            "${tests}/string_test.cpp"
            "${tests}/xfer_test.cpp"
            "${tests}/main_stubs.cpp"
        # what RTS.exe links besides the engine (see Main/CMakeLists.txt)
        LIBRARIES ${libraries} $<$<BOOL:${WIN32}>:vfw32>
        # They use the same folder.
        RESOURCE_LOCK z_sdl3device_test
        UNLOCKED "MapTest.*:ModelTest.*"
    )
    # asset_test.cpp loads models of the repository.
    target_compile_definitions(z_sdl3device_tests PRIVATE "RTS_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"")
    if(WIN32)
        # The headers of the engine ask for profile.lib and debug.lib by name (as for RTS.exe, see
        # Main/CMakeLists.txt).
        add_dependencies(z_sdl3device_tests z_profile z_debug)
        target_link_directories(z_sdl3device_tests PRIVATE
            $<TARGET_LINKER_FILE_DIR:z_profile>
            $<TARGET_LINKER_FILE_DIR:z_debug>
        )
    endif()
    if(MSVC)
        target_link_options(z_sdl3device_tests PRIVATE $<$<CONFIG:Release>:/NODEFAULTLIB:debug.lib>)
    endif()
endif()
