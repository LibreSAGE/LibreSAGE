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
)
# The DLL uses the headers of the game libraries without linking them.
target_include_directories(g_particleeditor PRIVATE
    $<TARGET_PROPERTY:g_gameenginedevice,INTERFACE_INCLUDE_DIRECTORIES>
    $<TARGET_PROPERTY:c_ww3d2,INTERFACE_INCLUDE_DIRECTORIES>
)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_particleeditor PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(g_particleeditor STATIC)
target_link_libraries(g_particleeditor PRIVATE rts_config)
