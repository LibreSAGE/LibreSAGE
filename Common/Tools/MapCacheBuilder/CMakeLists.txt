# MapCacheBuilder, from MapCacheBuilder.dsp.
add_executable(${RTS_GAME_PREFIX}_mapcachebuilder WIN32)
set_target_properties(${RTS_GAME_PREFIX}_mapcachebuilder PROPERTIES
    OUTPUT_NAME MapCacheBuilder
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(${RTS_GAME_PREFIX}_mapcachebuilder PRIVATE
    Source/WinMain.cpp
    Resource/MapCacheBuilder.rc
    Resource/Resource.h
)
target_compile_definitions(${RTS_GAME_PREFIX}_mapcachebuilder PRIVATE _MBCS)
target_include_directories(${RTS_GAME_PREFIX}_mapcachebuilder PRIVATE
    Include
    Resource
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(${RTS_GAME_PREFIX}_mapcachebuilder PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_link_by_name(${RTS_GAME_PREFIX}_mapcachebuilder c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath ${RTS_GAME_PREFIX}_gameengine ${RTS_GAME_PREFIX}_gameenginedevice)
target_link_libraries(${RTS_GAME_PREFIX}_mapcachebuilder PRIVATE rts_config
    c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath ${RTS_GAME_PREFIX}_gameengine ${RTS_GAME_PREFIX}_gameenginedevice wsock32 wininet dxguid dinput8 d3dx8 min-dx8-sdk::dx8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 vfw32 winmm dsound comctl32 imm32 miles-sdk-stub::mss32 gamespy-sdk::gamespy c_wwdownload c_wwsaveload nbench::benchmark ${RTS_GAME_LIBRARIES})
target_link_options(${RTS_GAME_PREFIX}_mapcachebuilder PRIVATE /NODEFAULTLIB:libc.lib)
