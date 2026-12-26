# GUIEdit, from GUIEdit.dsp.
add_executable(z_guiedit WIN32)
set_target_properties(z_guiedit PROPERTIES
    OUTPUT_NAME GUIEdit
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_guiedit PRIVATE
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
target_compile_definitions(z_guiedit PRIVATE _MBCS)
target_include_directories(z_guiedit PRIVATE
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
target_include_directories(z_guiedit PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_link_by_name(z_guiedit nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath z_gameengine z_gameenginedevice)
target_link_libraries(z_guiedit PRIVATE rts_config
    nbench::benchmark c_ww3d2 c_wwdebug c_wwlib c_wwutil c_wwmath z_gameengine z_gameenginedevice dxguid dinput8 d3dx8 min-dx8-sdk::dx8 kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 vfw32 winmm dsound comctl32 wsock32 imm32 wininet c_wwsaveload gamespy-sdk::gamespy c_wwdownload c_eabrowserdispatch z_wwshade z_profile)
target_link_options(z_guiedit PRIVATE /NODEFAULTLIB:libc.lib)
