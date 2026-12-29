# launcher, from launcher.dsp.
add_executable(${RTS_GAME_PREFIX}_launcher WIN32)
set_target_properties(${RTS_GAME_PREFIX}_launcher PROPERTIES
    OUTPUT_NAME Generals
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(${RTS_GAME_PREFIX}_launcher PRIVATE
    configfile.cpp
    configfile.h
    dictionary.h
    filed.h
    monod.cpp
    monod.h
    odevice.h
    streamer.cpp
    streamer.h
    wdebug.cpp
    wdebug.h
    wstring.cpp
    wstring.h
    Toolkit/Support/RefCounted.h
    Toolkit/Support/RefPtr.h
    Toolkit/Support/StringConvert.cpp
    Toolkit/Support/StringConvert.h
    Toolkit/Support/UString.cpp
    Toolkit/Support/UString.h
    Toolkit/Support/UTypes.h
    Toolkit/Support/Visualc.h
    Toolkit/Debug/DebugPrint.cpp
    Toolkit/Debug/DebugPrint.h
    Toolkit/Storage/File.cpp
    Toolkit/Storage/File.h
    Toolkit/Storage/Rights.h
    Toolkit/Storage/Stream.h
    BFISH.CPP
    BFISH.H
    dialog.cpp
    dialog.h
    findpatch.cpp
    findpatch.h
    GameRegistryKey.h
    launcher1.rc
    loadbmp.cpp
    loadbmp.h
    main.cpp
    patch.cpp
    patch.h
    process.cpp
    process.h
    Protect.cpp
    Protect.h
    resource.h
    winblows.cpp
    winblows.h
    wstypes.h
)
target_compile_definitions(${RTS_GAME_PREFIX}_launcher PRIVATE USE_NOTEPAD)
target_include_directories(${RTS_GAME_PREFIX}_launcher PRIVATE
    Toolkit
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(${RTS_GAME_PREFIX}_launcher PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
# The project used the single-threaded C runtime (/ML).
set_target_properties(${RTS_GAME_PREFIX}_launcher PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(${RTS_GAME_PREFIX}_launcher PRIVATE rts_config
    kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 comctl32 safedisc-stub::safedisc)

add_subdirectory(DatGen)
rts_vc6_configure_targets("${CMAKE_CURRENT_BINARY_DIR}/DatGen")
