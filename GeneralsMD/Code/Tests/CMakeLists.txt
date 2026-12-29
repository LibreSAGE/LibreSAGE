# Unit tests (GoogleTest) of the parts of Zero Hour that are portable already; see
# cmake/tests.cmake.

# The text expansion and key/value parsing of CRCDiff (Tools/CRCDiff).
rts_add_test(z_crcdiff_tests
    SOURCES
        crcdiff_test.cpp
        ../Tools/CRCDiff/expander.cpp
        ../Tools/CRCDiff/KVPair.cpp
    INCLUDES ../Tools/CRCDiff
)

# The string class of Westwood's wlib (Tools/mangler/wlib), shared by mangler and matchbot.
rts_add_test(z_wlib_tests
    SOURCES
        wlib_test.cpp
        ../Tools/mangler/wlib/wstring.cpp
    INCLUDES ../Tools/mangler/wlib
)

# The SDL3 device (RTS_SDL3): the file systems, the animated cursors and the keys. And bit masks
# of the engine, which it links.
if(TARGET z_sdl3device)
    set(libraries z_sdl3device c_wwdownload z_wwshade)
    if(UNIX)
        # These call each other in both directions (see Main/CMakeLists.txt).
        string(REPLACE ";" "," libraries
            "$<LINK_GROUP:RESCAN;${libraries};z_gameenginedevice;z_gameengine;c_wwutil;c_ww3d2;c_wwlib;c_wwdebug;c_wwmath;c_wwsaveload>")
    endif()
    rts_add_test(z_sdl3device_tests
        SOURCES
            sdl3device_test.cpp
            flags_test.cpp
            packet_test.cpp
            main_stubs.cpp
        # what RTS.exe links besides the engine (see Main/CMakeLists.txt)
        LIBRARIES ${libraries} $<$<BOOL:${WIN32}>:vfw32>
        # They use the same folder.
        RESOURCE_LOCK z_sdl3device_test
    )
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
