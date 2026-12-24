# DatGen, from DatGen.dsp.
add_executable(z_datgen WIN32)
set_target_properties(z_datgen PROPERTIES
    OUTPUT_NAME DatGen
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_datgen PRIVATE
    ../BFISH.CPP
    DatGen.cpp
    ../Toolkit/Debug/DebugPrint.cpp
    ../BFISH.H
    ../Toolkit/Debug/DebugPrint.h
)
target_compile_definitions(z_datgen PRIVATE _WINDOWS _MBCS)
target_include_directories(z_datgen PRIVATE
    ..
    ../Toolkit
)
# The project used the single-threaded C runtime (/ML).
set_target_properties(z_datgen PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(z_datgen PRIVATE rts_config
    kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 safedisc-stub::safedisc)
