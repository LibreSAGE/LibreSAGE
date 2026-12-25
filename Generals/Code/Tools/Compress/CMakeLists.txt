# Compress, from Compress.dsp.
add_executable(g_compress)
set_target_properties(g_compress PROPERTIES
    OUTPUT_NAME Compress
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_compress PRIVATE
    Compress.cpp
    ../CRCDiff/debug.cpp
    ../CRCDiff/debug.h
)
target_compile_definitions(g_compress PRIVATE _CONSOLE _MBCS)
target_include_directories(g_compress PRIVATE
    ../../Libraries/Include
)
# The project used the single-threaded C runtime (/ML); the zlib and lzhl packages are
# built against the DLL runtime, so the tool uses it as well.
target_link_libraries(g_compress PRIVATE rts_config c_compression_lib)
if(WIN32)
    target_link_libraries(g_compress PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)
endif()
