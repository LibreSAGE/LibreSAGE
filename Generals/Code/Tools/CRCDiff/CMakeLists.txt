# CRCDiff, from CRCDiff.dsp.
add_executable(g_crcdiff)
set_target_properties(g_crcdiff PROPERTIES
    OUTPUT_NAME CRCDiff
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_crcdiff PRIVATE
    CRCDiff.cpp
    debug.cpp
    expander.cpp
    KVPair.cpp
    debug.h
    expander.h
    KVPair.h
    misc.h
)
target_compile_definitions(g_crcdiff PRIVATE _CONSOLE _MBCS)
# The project used the single-threaded C runtime (/ML).
set_target_properties(g_crcdiff PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(g_crcdiff PRIVATE rts_config)
if(WIN32)
    target_link_libraries(g_crcdiff PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)
endif()
