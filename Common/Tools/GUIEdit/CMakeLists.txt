# GUIEdit, from GUIEdit.dsp.
add_executable(${RTS_GAME_PREFIX}_guiedit WIN32)
set_target_properties(${RTS_GAME_PREFIX}_guiedit PROPERTIES
    OUTPUT_NAME GUIEdit
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(${RTS_GAME_PREFIX}_guiedit PRIVATE
    "Source/Dialog Procedures/CallbackEditor.cpp"
    "Source/Dialog Procedures/CheckBoxProperties.cpp"
    "Source/Dialog Procedures/ColorDialog.cpp"
    "Source/Dialog Procedures/ComboBoxProperties.cpp"
    "Source/Dialog Procedures/GenericProperties.cpp"
    "Source/Dialog Procedures/GridSettings.cpp"
    "Source/Dialog Procedures/ListboxProperties.cpp"
    "Source/Dialog Procedures/NewLayoutDialog.cpp"
    "Source/Dialog Procedures/ProgressBarProperties.cpp"
    "Source/Dialog Procedures/PushButtonProperties.cpp"
    "Source/Dialog Procedures/RadioButtonProperties.cpp"
    "Source/Dialog Procedures/SliderProperties.cpp"
    "Source/Dialog Procedures/StaticTextProperties.cpp"
    "Source/Dialog Procedures/TabControlProperties.cpp"
    "Source/Dialog Procedures/TextEntryProperties.cpp"
    Source/EditWindow.cpp
    Source/GUIEdit.cpp
    Source/GUIEditDisplay.cpp
    Source/GUIEditWindowManager.cpp
    Source/HierarchyView.cpp
    Source/LayoutScheme.cpp
    Source/Properties.cpp
    Source/Save.cpp
    Source/WinMain.cpp
    Include/DialogProc.h
    Include/EditWindow.h
    Include/GUIEdit.h
    Include/GUIEditColor.h
    Include/GUIEditDisplay.h
    Include/GUIEditWindowManager.h
    Include/HierarchyView.h
    Include/LayoutScheme.h
    Include/Properties.h
    Include/WinMain.h
    Resource/GUIEdit.rc
    Resource/resource.h
)
target_compile_definitions(${RTS_GAME_PREFIX}_guiedit PRIVATE _MBCS)
target_include_directories(${RTS_GAME_PREFIX}_guiedit PRIVATE
    Include
    Resource
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(${RTS_GAME_PREFIX}_guiedit PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_link_by_name(${RTS_GAME_PREFIX}_guiedit nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath ${RTS_GAME_PREFIX}_gameengine ${RTS_GAME_PREFIX}_gameenginedevice)
target_link_libraries(${RTS_GAME_PREFIX}_guiedit PRIVATE rts_config
    nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath ${RTS_GAME_PREFIX}_gameengine ${RTS_GAME_PREFIX}_gameenginedevice dxguid dinput8 d3dx8 min-dx8-sdk::dx8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 vfw32 winmm dsound comctl32 wsock32 imm32 wininet c_wwsaveload gamespy-sdk::gamespy c_wwdownload ${RTS_GAME_LIBRARIES})
target_link_options(${RTS_GAME_PREFIX}_guiedit PRIVATE /NODEFAULTLIB:libc.lib)
