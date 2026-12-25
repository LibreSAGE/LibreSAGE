# Unit tests (GoogleTest) of the code both games share; see cmake/tests.cmake.

# BaseType.h (Common/Libraries/Include) and the compatibility headers (Common/Compat).
rts_add_test(c_compat_tests
    SOURCES compat_test.cpp
)

# The compression codecs (Common/Libraries/Source/Compression).
rts_add_test(c_compression_tests
    SOURCES compression_test.cpp
    LIBRARIES c_compression_lib
)
