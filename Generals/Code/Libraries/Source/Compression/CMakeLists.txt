# Compression codecs (Generals), from Compression.dsp.
add_library(g_compression STATIC)

target_sources(g_compression PRIVATE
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

target_include_directories(g_compression PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(g_compression PRIVATE
    _MBCS
    _LIB
)

target_link_libraries(g_compression
    PUBLIC
        ZLIB::ZLIB
        lzhl::lzhl
    PRIVATE
        rts_config
        g_libraries
)

# The library names of the original project.
set_target_properties(g_compression PROPERTIES
    OUTPUT_NAME Compression
    OUTPUT_NAME_DEBUG CompressionDebug
    OUTPUT_NAME_INTERNAL CompressionInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(g_compression)

# Code generation as in the original project: Compression.dsp builds without /G6 and with the single-threaded C runtime.
set_target_properties(g_compression PROPERTIES RTS_VC6_BLENDED ON)
