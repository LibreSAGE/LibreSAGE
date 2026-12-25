# timingTest, from timingTest.dsp.
add_executable(z_timingtest)
set_target_properties(z_timingtest PROPERTIES
    OUTPUT_NAME timingTest
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_timingtest PRIVATE
    StdAfx.cpp
    timingTest.cpp
    StdAfx.h
)
target_compile_definitions(z_timingtest PRIVATE _CONSOLE _MBCS)
# The project used the single-threaded C runtime (/ML).
set_target_properties(z_timingtest PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(z_timingtest PRIVATE rts_config)
if(WIN32)
    target_link_libraries(z_timingtest PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 winmm)
endif()
