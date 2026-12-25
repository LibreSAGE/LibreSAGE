# Compression codecs of both games, from Compression.dsp. Zero Hour merges the objects into its
# engine libraries, as msdev did; Generals and the tools link them as Compression.lib
# (c_compression_lib).
add_library(c_compression OBJECT)

target_sources(c_compression PRIVATE
    LZHCompress/NoxCompress.cpp
    EAC/btreeabout.cpp
    EAC/btreedecode.cpp
    EAC/btreeencode.cpp
    EAC/huffabout.cpp
    EAC/huffdecode.cpp
    EAC/huffencode.cpp
    EAC/refabout.cpp
    EAC/refdecode.cpp
    EAC/refencode.cpp
    CompressionManager.cpp
    LZHCompress/NoxCompress.h
    EAC/btreecodex.h
    EAC/codex.h
    EAC/gimex.h
    EAC/huffcodex.h
    EAC/refcodex.h
    Compression.h
)

target_include_directories(c_compression PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(c_compression PRIVATE
    _MBCS
    _LIB
)

target_link_libraries(c_compression
    PUBLIC
        ZLIB::ZLIB
        lzhl::lzhl
    PRIVATE
        rts_config
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_compression)

# Code generation as in the original project: Compression.dsp builds without /G6 and with the single-threaded C runtime.
set_target_properties(c_compression PROPERTIES RTS_VC6_BLENDED ON)

# The same objects as a library, with the library names of the original project. A program
# gets only the objects it uses.
add_library(c_compression_lib STATIC $<TARGET_OBJECTS:c_compression>)
target_include_directories(c_compression_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(c_compression_lib INTERFACE ZLIB::ZLIB lzhl::lzhl)
set_target_properties(c_compression_lib PROPERTIES
    OUTPUT_NAME Compression
    OUTPUT_NAME_DEBUG CompressionDebug
    OUTPUT_NAME_INTERNAL CompressionInternal
)
