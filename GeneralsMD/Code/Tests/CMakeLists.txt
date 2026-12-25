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
