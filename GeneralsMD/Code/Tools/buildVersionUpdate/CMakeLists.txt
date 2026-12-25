# buildVersionUpdate, from buildVersionUpdate.dsp.
add_executable(z_buildversionupdate WIN32)
set_target_properties(z_buildversionupdate PROPERTIES
    OUTPUT_NAME buildVersionUpdate
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_buildversionupdate PRIVATE
    buildVersionUpdate.cpp
)
target_compile_definitions(z_buildversionupdate PRIVATE _MBCS)
# The project used the single-threaded C runtime (/ML).
set_target_properties(z_buildversionupdate PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(z_buildversionupdate PRIVATE rts_config)
if(WIN32)
    target_link_libraries(z_buildversionupdate PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)
endif()
