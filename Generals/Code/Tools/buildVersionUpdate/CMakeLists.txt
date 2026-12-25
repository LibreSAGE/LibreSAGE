# buildVersionUpdate, from buildVersionUpdate.dsp.
add_executable(g_buildversionupdate WIN32)
set_target_properties(g_buildversionupdate PROPERTIES
    OUTPUT_NAME buildVersionUpdate
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_buildversionupdate PRIVATE
    buildVersionUpdate.cpp
)
target_compile_definitions(g_buildversionupdate PRIVATE _MBCS)
# The project used the single-threaded C runtime (/ML).
set_target_properties(g_buildversionupdate PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(g_buildversionupdate PRIVATE rts_config)
if(WIN32)
    target_link_libraries(g_buildversionupdate PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)
endif()
