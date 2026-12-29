# Unit tests (GoogleTest) of the parts of Generals that are portable already; see
# cmake/tests.cmake.

# The text expansion and key/value parsing of CRCDiff (Tools/CRCDiff).
rts_add_test(g_crcdiff_tests
    SOURCES
        crcdiff_test.cpp
        ../Tools/CRCDiff/expander.cpp
        ../Tools/CRCDiff/KVPair.cpp
    INCLUDES ../Tools/CRCDiff
)

# The string class of Westwood's wlib (Tools/mangler/wlib), shared by mangler and matchbot.
rts_add_test(g_wlib_tests
    SOURCES
        wlib_test.cpp
        ../Tools/mangler/wlib/wstring.cpp
    INCLUDES ../Tools/mangler/wlib
)

# The SDL3 device (RTS_SDL3): the file systems, the animated cursors and the keys. And bit masks
# of the engine, which it links.
if(TARGET g_sdl3device)
    set(libraries g_sdl3device c_wwdownload c_compression_lib)
    if(UNIX)
        # These call each other in both directions (see Main/CMakeLists.txt).
        string(REPLACE ";" "," libraries
            "$<LINK_GROUP:RESCAN;${libraries};g_gameenginedevice;g_gameengine;c_wwutil;c_ww3d2;c_wwlib;c_wwdebug;c_wwmath;c_wwsaveload>")
    endif()
    rts_add_test(g_sdl3device_tests
        SOURCES
            sdl3device_test.cpp
            flags_test.cpp
            packet_test.cpp
            main_stubs.cpp
        # what RTS.exe links besides the engine (see Main/CMakeLists.txt)
        LIBRARIES ${libraries} $<$<BOOL:${WIN32}>:vfw32>
        # They use the same folder.
        RESOURCE_LOCK g_sdl3device_test
    )
endif()
