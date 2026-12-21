# Compression codecs; merged into the engine libraries like msdev did (Zero Hour), from Compression.dsp.
add_library(z_compression OBJECT)

target_sources(z_compression PRIVATE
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

target_include_directories(z_compression PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(z_compression PRIVATE
    _MBCS
    _LIB
    Z_PREFIX
)

target_link_libraries(z_compression
    PUBLIC
        zlib_1_1_4_headers
        lzhl_1_0_headers
    PRIVATE
        rts_config
        z_libraries
        zlib_1_1_4
        lzhl_1_0
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(z_compression)

# Code generation as in the original project: Compression.dsp builds without /G6 and with the single-threaded C runtime.
set_target_properties(z_compression PROPERTIES RTS_VC6_BLENDED ON)
