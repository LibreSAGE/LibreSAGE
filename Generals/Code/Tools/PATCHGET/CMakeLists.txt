# patchgrabber, from patchgrabber.dsp.
add_executable(g_patchgrabber WIN32)
set_target_properties(g_patchgrabber PROPERTIES
    OUTPUT_NAME patchgrabber
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_patchgrabber PRIVATE
    CHATAPI.CPP
    COMINIT.CPP
    debug.cpp
    DownloadManager.cpp
    PROCESS.CPP
    WINBLOWS.CPP
    CHATAPI.H
    COMINIT.H
    debug.h
    DownloadManager.h
    PROCESS.H
    RESOURCE.H
    WINBLOWS.H
    WSTYPES.H
    SCRIPT1.RC
)
target_compile_definitions(g_patchgrabber PRIVATE _MBCS $<$<CONFIG:Debug>:DEBUG;DEBUG_CRASHING>)
target_include_directories(g_patchgrabber PRIVATE
    ../../Libraries
    ../../Libraries/Source/WWVegas
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_patchgrabber PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
target_link_libraries(g_patchgrabber PRIVATE rts_config
    kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 winmm comctl32 gamespy-sdk::gamespy wsock32 rts_tool_resources c_wwdownload)
