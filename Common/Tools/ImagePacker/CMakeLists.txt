# ImagePacker, from ImagePacker.dsp.
add_executable(${RTS_GAME_PREFIX}_imagepacker WIN32)
set_target_properties(${RTS_GAME_PREFIX}_imagepacker PROPERTIES
    OUTPUT_NAME ImagePacker
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(${RTS_GAME_PREFIX}_imagepacker PRIVATE
    "Source/Window Procedures/DirectorySelect.cpp"
    "Source/Window Procedures/ImageErrorProc.cpp"
    "Source/Window Procedures/ImagePackerProc.cpp"
    "Source/Window Procedures/PageErrorProc.cpp"
    "Source/Window Procedures/PreviewProc.cpp"
    Source/ImageInfo.cpp
    Source/ImagePacker.cpp
    Source/TexturePage.cpp
    Source/WinMain.cpp
    Include/ImageDirectory.h
    Include/ImageInfo.h
    Include/ImagePacker.h
    Include/TexturePage.h
    Include/WindowProc.h
    Include/WinMain.h
    Resource/ImagePacker.rc
    Resource/Resource.h
)
target_compile_definitions(${RTS_GAME_PREFIX}_imagepacker PRIVATE _MBCS)
target_include_directories(${RTS_GAME_PREFIX}_imagepacker PRIVATE
    Include
    Resource
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(${RTS_GAME_PREFIX}_imagepacker PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_link_by_name(${RTS_GAME_PREFIX}_imagepacker c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath ${RTS_GAME_PREFIX}_gameengine ${RTS_GAME_PREFIX}_gameenginedevice nbench::benchmark)
target_link_libraries(${RTS_GAME_PREFIX}_imagepacker PRIVATE rts_config
    c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath ${RTS_GAME_PREFIX}_gameengine ${RTS_GAME_PREFIX}_gameenginedevice nbench::benchmark wsock32 wininet dxguid dinput8 d3dx8 min-dx8-sdk::dx8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 vfw32 winmm dsound comctl32 imm32 c_wwsaveload gamespy-sdk::gamespy c_wwdownload ${RTS_GAME_LIBRARIES})
target_link_options(${RTS_GAME_PREFIX}_imagepacker PRIVATE /NODEFAULTLIB:libc.lib)
