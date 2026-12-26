# GUIEdit, from GUIEdit.dsp.
add_executable(g_guiedit WIN32)
set_target_properties(g_guiedit PROPERTIES
    OUTPUT_NAME GUIEdit
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_guiedit PRIVATE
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
target_compile_definitions(g_guiedit PRIVATE _MBCS)
target_include_directories(g_guiedit PRIVATE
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
target_include_directories(g_guiedit PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_link_by_name(g_guiedit nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath g_gameengine g_gameenginedevice)
target_link_libraries(g_guiedit PRIVATE rts_config
    nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath g_gameengine g_gameenginedevice wsock32 dxguid dinput8 d3dx8 min-dx8-sdk::dx8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 vfw32 winmm dsound comctl32 imm32 c_wwsaveload c_compression_lib gamespy-sdk::gamespy c_wwdownload)
target_link_options(g_guiedit PRIVATE /NODEFAULTLIB:libc.lib)
