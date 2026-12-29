# assetcull, from assetcull.dsp.
add_executable(c_assetcull)
set_target_properties(c_assetcull PROPERTIES
    OUTPUT_NAME assetcull
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(c_assetcull PRIVATE
    assetcull.cpp
)
target_compile_definitions(c_assetcull PRIVATE _CONSOLE _MBCS)
# The project used the single-threaded C runtime (/ML).
set_target_properties(c_assetcull PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(c_assetcull PRIVATE rts_config)
if(WIN32)
    target_link_libraries(c_assetcull PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)
endif()
