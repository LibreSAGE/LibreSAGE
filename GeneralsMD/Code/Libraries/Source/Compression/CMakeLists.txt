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
)

target_link_libraries(z_compression
    PUBLIC
        ZLIB::ZLIB
        lzhl::lzhl
    PRIVATE
        rts_config
        z_libraries
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(z_compression)

# Code generation as in the original project: Compression.dsp builds without /G6 and with the single-threaded C runtime.
set_target_properties(z_compression PROPERTIES RTS_VC6_BLENDED ON)

# The same objects as a library, for the Compress tool, which linked Compression.lib: only the
# objects it uses go into the program.
add_library(z_compression_lib STATIC $<TARGET_OBJECTS:z_compression>)
target_include_directories(z_compression_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(z_compression_lib INTERFACE ZLIB::ZLIB lzhl::lzhl)
set_target_properties(z_compression_lib PROPERTIES OUTPUT_NAME Compression)
