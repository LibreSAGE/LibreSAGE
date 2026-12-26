# MapCacheBuilder, from MapCacheBuilder.dsp.
add_executable(z_mapcachebuilder WIN32)
set_target_properties(z_mapcachebuilder PROPERTIES
    OUTPUT_NAME MapCacheBuilder
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_mapcachebuilder PRIVATE
    Source/WinMain.cpp
    Resource/MapCacheBuilder.rc
    Resource/Resource.h
)
target_compile_definitions(z_mapcachebuilder PRIVATE _MBCS)
target_include_directories(z_mapcachebuilder PRIVATE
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
target_include_directories(z_mapcachebuilder PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_link_by_name(z_mapcachebuilder c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath z_gameengine z_gameenginedevice)
target_link_libraries(z_mapcachebuilder PRIVATE rts_config
    c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath z_gameengine z_gameenginedevice wsock32 wininet dxguid dinput8 d3dx8 min-dx8-sdk::dx8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 vfw32 winmm dsound comctl32 imm32 miles-sdk-stub::mss32 c_eabrowserdispatch gamespy-sdk::gamespy c_wwdownload c_wwsaveload z_wwshade nbench::benchmark z_profile)
target_link_options(z_mapcachebuilder PRIVATE /NODEFAULTLIB:libc.lib)
