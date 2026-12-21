# Westwood save/load system (Zero Hour), from wwsaveload.dsp.
add_library(z_wwsaveload STATIC)

target_sources(z_wwsaveload PRIVATE
    definition.cpp
    definitionfactory.cpp
    definitionfactorymgr.cpp
    definitionmgr.cpp
    parameter.cpp
    persistfactory.cpp
    pointerremap.cpp
    saveload.cpp
    saveloadstatus.cpp
    saveloadsubsystem.cpp
    twiddler.cpp
    wwsaveload.cpp
    definition.h
    definitionclassids.h
    definitionfactory.h
    definitionfactorymgr.h
    definitionmgr.h
    editable.h
    parameter.h
    parameterlist.h
    parametertypes.h
    persist.h
    persistfactory.h
    pointerremap.h
    postloadable.h
    saveload.h
    saveloadids.h
    saveloadstatus.h
    saveloadstatus.h
    saveloadsubsystem.h
    simpledefinitionfactory.h
    simpleparameter.h
    twiddler.h
    wwsaveload.h
)

target_include_directories(z_wwsaveload PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(z_wwsaveload PRIVATE
    WINVER=0x400
    _WINDOWS
    $<$<CONFIG:Debug>:WWDEBUG>
    $<$<CONFIG:Internal>:WWDEBUG>
)

target_link_libraries(z_wwsaveload
    PUBLIC
        z_wwlib
        z_wwdebug
        z_wwmath
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(z_wwsaveload PROPERTIES
    OUTPUT_NAME WWSaveLoad
    OUTPUT_NAME_DEBUG WWSaveLoadDebug
    OUTPUT_NAME_INTERNAL WWSaveLoadInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(z_wwsaveload)
