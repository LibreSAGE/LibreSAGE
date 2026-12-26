# ImagePacker, from ImagePacker.dsp.
add_executable(g_imagepacker WIN32)
set_target_properties(g_imagepacker PROPERTIES
    OUTPUT_NAME ImagePacker
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_imagepacker PRIVATE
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
target_compile_definitions(g_imagepacker PRIVATE _MBCS)
target_include_directories(g_imagepacker PRIVATE
    Include
    Resource
    ../../Libraries/Include
    ../../GameEngine/Include
    ../../GameEngineDevice/Include
    ../../Libraries/Source/WWVegas
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWLib
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWMath
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWDebug
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWSaveLoad
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WW3D2
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_imagepacker PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_link_by_name(g_imagepacker c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath g_gameengine g_gameenginedevice nbench::benchmark)
target_link_libraries(g_imagepacker PRIVATE rts_config
    c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath g_gameengine g_gameenginedevice nbench::benchmark wsock32 wininet dxguid dinput8 d3dx8 min-dx8-sdk::dx8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 vfw32 winmm dsound comctl32 imm32 c_compression_lib gamespy-sdk::gamespy c_wwdownload c_wwsaveload)
target_link_options(g_imagepacker PRIVATE /NODEFAULTLIB:libc.lib)
