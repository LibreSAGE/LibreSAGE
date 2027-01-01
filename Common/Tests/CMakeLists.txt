# Unit tests (GoogleTest) of the code both games share; see cmake/tests.cmake. The
# tests that need the engine (sdl3device_test.cpp, flags_test.cpp, packet_test.cpp, ...) are built
# by each game, in Code/Tests.

# BaseType.h (Common/Libraries/Include) and the compatibility headers (Common/Compat).
rts_add_test(c_compat_tests
    SOURCES compat_test.cpp
)

# The compression codecs (Common/Libraries/Source/Compression).
rts_add_test(c_compression_tests
    SOURCES compression_test.cpp
    LIBRARIES c_compression_lib
)

# The user interface library of The Battle for Middle-earth (Common/Libraries/Source/Apt).
if(NOT IS_VS6_BUILD)
    rts_add_test(c_apt_tests
        SOURCES apt_test.cpp
        LIBRARIES c_apt
    )
    target_compile_definitions(c_apt_tests PRIVATE "RTS_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"")
    # The movies of the games are in .big files.
    if(RTS_SDL3)
        target_sources(c_apt_tests PRIVATE library_stubs.cpp)
        target_link_libraries(c_apt_tests PRIVATE
            c_file c_xfer c_subsystem c_string c_memorypool c_wwlib c_wwdebug
            $<$<BOOL:${UNIX}>:rts_d3d8>
            $<$<PLATFORM_ID:Windows>:winmm advapi32 wsock32>
        )
        target_compile_definitions(c_apt_tests PRIVATE RTS_SDL3 WIN32_LEAN_AND_MEAN)
    endif()
endif()

# The libraries of the engine that need nothing of a game (Common/Libraries/Source/memorypool, string,
# subsystem and xfer), with what the engine defines for them in library_stubs.cpp.
rts_add_test(c_engine_library_tests
    SOURCES
        memorypool_test.cpp
        string_test.cpp
        subsystem_test.cpp
        xfer_test.cpp
        library_stubs.cpp
    LIBRARIES c_subsystem c_ini c_file c_xfer c_string c_memorypool c_wwmath c_wwlib c_wwdebug
        $<$<BOOL:${UNIX}>:rts_d3d8>
        $<$<PLATFORM_ID:Windows>:winmm advapi32 wsock32>
)
# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_engine_library_tests PRIVATE WIN32_LEAN_AND_MEAN)

# WWLib and WWMath (Common/Libraries/Source/WWVegas): the hashes, ciphers and random numbers
# must give the same results on every platform and with every word size.
rts_add_test(c_wwlib_tests
    SOURCES wwlib_test.cpp
    LIBRARIES c_wwlib c_wwmath c_wwdebug c_wwstub
        $<$<PLATFORM_ID:Windows>:winmm advapi32>
)

# The text expansion and key/value parsing of CRCDiff (Common/Tools/CRCDiff).
rts_add_test(c_crcdiff_tests
    SOURCES
        crcdiff_test.cpp
        ../Tools/CRCDiff/expander.cpp
        ../Tools/CRCDiff/KVPair.cpp
    INCLUDES ../Tools/CRCDiff
)

# The string class of Westwood's wlib (Common/Tools/mangler/wlib), shared by mangler and matchbot.
rts_add_test(c_wlib_tests
    SOURCES
        wlib_test.cpp
        ../Tools/mangler/wlib/wstring.cpp
    INCLUDES ../Tools/mangler/wlib
)
