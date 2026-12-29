# Unit tests (GoogleTest) of the code both games share; see cmake/tests.cmake. The
# tests that need the engine (sdl3device_test.cpp, flags_test.cpp, packet_test.cpp) are built by
# each game, in Code/Tests.

# BaseType.h (Common/Libraries/Include) and the compatibility headers (Common/Compat).
rts_add_test(c_compat_tests
    SOURCES compat_test.cpp
)

# The compression codecs (Common/Libraries/Source/Compression).
rts_add_test(c_compression_tests
    SOURCES compression_test.cpp
    LIBRARIES c_compression_lib
)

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
