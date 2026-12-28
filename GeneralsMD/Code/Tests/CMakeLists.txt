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

# The SDL3 device (RTS_SDL3): the file systems, the animated cursors and the keys.
if(TARGET z_sdl3device)
    rts_add_test(z_sdl3device_tests
        SOURCES
            sdl3device_test.cpp
            main_stubs.cpp
        # what RTS.exe links besides the engine (see Main/CMakeLists.txt)
        LIBRARIES z_sdl3device c_wwdownload z_wwshade vfw32
    )
    # The headers of the engine ask for profile.lib and debug.lib by name (as for RTS.exe, see
    # Main/CMakeLists.txt).
    add_dependencies(z_sdl3device_tests z_profile z_debug)
    target_link_directories(z_sdl3device_tests PRIVATE
        $<TARGET_LINKER_FILE_DIR:z_profile>
        $<TARGET_LINKER_FILE_DIR:z_debug>
    )
    if(MSVC)
        target_link_options(z_sdl3device_tests PRIVATE $<$<CONFIG:Release>:/NODEFAULTLIB:debug.lib>)
    endif()
endif()
