# wolSetup, from wolSetup.dsp.
add_executable(g_wolsetup WIN32)
set_target_properties(g_wolsetup PROPERTIES
    OUTPUT_NAME wolSetup
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_wolsetup PRIVATE
    verchk.cpp
    WOLAPI/wolapi_i.c
    wolInit.cpp
    wolSetup.cpp
    resource.h
    verchk.h
    wolSetup.h
    wolSetup.rc
)
target_compile_definitions(g_wolsetup PRIVATE _WINDOWS _MBCS)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_wolsetup PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
# wolapi.h declares the WOL interfaces with a 32-bit time_t, as VC6 had.
target_compile_definitions(g_wolsetup PRIVATE _USE_32BIT_TIME_T)
# The project used the single-threaded C runtime (/ML).
set_target_properties(g_wolsetup PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(g_wolsetup PRIVATE rts_config
    version kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32)
