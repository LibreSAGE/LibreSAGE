# Unit tests (GoogleTest) of the parts of Generals that are portable already; see
# cmake/tests.cmake.

# BaseType.h and the compatibility headers (Common/Compat).
rts_add_test(g_compat_tests
    SOURCES compat_test.cpp
    LIBRARIES g_libraries
)

# The compression codecs (Libraries/Source/Compression).
rts_add_test(g_compression_tests
    SOURCES compression_test.cpp
    LIBRARIES g_compression g_libraries
)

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
