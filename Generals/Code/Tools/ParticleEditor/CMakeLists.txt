# ParticleEditor, from ParticleEditor.dsp.
add_library(g_particleeditor SHARED)
set_target_properties(g_particleeditor PROPERTIES
    OUTPUT_NAME ParticleEditor
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_particleeditor PRIVATE
    CButtonShowColor.cpp
    CColorAlphaDialog.cpp
    CSwitchesDialog.cpp
    EmissionTypePanels.cpp
    MoreParmsDialog.cpp
    ParticleEditor.cpp
    ParticleEditor.def
    ParticleEditor.rc
    ParticleEditorDialog.cpp
    ParticleTypePanels.cpp
    ShaderTypePanels.cpp
    StdAfx.cpp
    VelocityTypePanels.cpp
    CButtonShowColor.h
    CColorAlphaDialog.h
    CSwitchesDialog.h
    EmissionTypePanels.h
    ISwapablePanel.h
    MoreParmsDialog.h
    ParticleEditor.h
    ParticleEditorDialog.h
    ParticleEditorExport.h
    ParticleTypePanels.h
    Resource.h
    ShaderTypePanels.h
    StdAfx.h
    VelocityTypePanels.h
)
target_compile_definitions(g_particleeditor PRIVATE _WINDLL _MBCS _USRDLL)
target_include_directories(g_particleeditor PRIVATE
    res
    ../../Libraries/Include
    ../../GameEngine/Include
    ../../GameEngineDevice/Include
    ../../Libraries/Source/WWVegas
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WW3D2
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWDebug
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWLib
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWMath
    ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WWSaveLoad
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_particleeditor PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(g_particleeditor STATIC)
target_link_libraries(g_particleeditor PRIVATE rts_config)
