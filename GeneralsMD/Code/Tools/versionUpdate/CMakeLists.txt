# versionUpdate, from versionUpdate.dsp.
add_executable(z_versionupdate WIN32)
set_target_properties(z_versionupdate PROPERTIES
    OUTPUT_NAME versionUpdate
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_versionupdate PRIVATE
    versionUpdate.cpp
)
target_compile_definitions(z_versionupdate PRIVATE _MBCS)
# The project used the single-threaded C runtime (/ML).
set_target_properties(z_versionupdate PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(z_versionupdate PRIVATE rts_config)
if(WIN32)
    target_link_libraries(z_versionupdate PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)
endif()
