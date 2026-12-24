# Autorun English, from Autorun English.dsp.
add_executable(g_autorun WIN32)
set_target_properties(g_autorun PROPERTIES
    OUTPUT_NAME Autorun
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_autorun PRIVATE
    ARGS.CPP
    ARGS.H
    autorun.cpp
    autorun.h
    CallbackHook.h
    CDCNTRL.CPP
    CDCNTRL.H
    DrawButton.cpp
    DrawButton.h
    EZGIMEX.cpp
    GameText.cpp
    GameText.h
    GETCD.CPP
    GetCD.h
    gimex.h
    IGR.cpp
    IGR.h
    Jsupport.cpp
    JSUPPORT.H
    leanAndMeanAutorun.h
    locale.cpp
    locale.h
    Locale_API.cpp
    Locale_API.h
    POINT.h
    RECT.h
    resource.h
    TTFont.cpp
    TTFont.h
    Utils.cpp
    Utils.h
    ViewHTML.cpp
    ViewHTML.h
    WinFix.CPP
    WinFix.H
    Wnd_file.cpp
    Wnd_File.h
    WSYS_File.cpp
    WSYS_file.h
    WSYS_FileSystem.cpp
    WSYS_FileSystem.h
    WSYS_RAMFile.cpp
    WSYS_RAMFile.h
    WSYS_StdFile.cpp
    WSYS_StdFile.h
    WSYS_StdFileSystem.cpp
    WSYS_StdFileSystem.h
    AUTORUN.RC
)
target_compile_definitions(g_autorun PRIVATE _WINDOWS)
target_include_directories(g_autorun PRIVATE
    ../../Libraries/Include
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_autorun PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
# The project used the single-threaded C runtime (/ML).
set_target_properties(g_autorun PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(g_autorun PRIVATE rts_config
    kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 winmm dxguid dinput8 d3dx8 min-dx8-sdk::d3d8lib wsock32 imm32 wininet vfw32 rts_tool_resources)
