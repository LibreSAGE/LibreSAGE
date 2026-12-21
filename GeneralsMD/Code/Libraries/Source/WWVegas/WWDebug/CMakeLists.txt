# Westwood debug output and assertions (Zero Hour), from wwdebug.dsp.
add_library(z_wwdebug STATIC)

target_sources(z_wwdebug PRIVATE
    wwdebug.cpp
    wwmemlog.cpp
    wwprofile.cpp
    wwdebug.h
    wwhack.h
    wwmemlog.h
    wwprofile.h
)

target_include_directories(z_wwdebug PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(z_wwdebug PRIVATE
    WINVER=0x400
    _WINDOWS
    WIN32_LEAN_AND_MEAN
    $<$<CONFIG:Debug>:WWDEBUG>
    $<$<CONFIG:Internal>:WWDEBUG>
)

target_link_libraries(z_wwdebug
    PUBLIC
        z_wwlib
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(z_wwdebug PROPERTIES
    OUTPUT_NAME WWDebug
    OUTPUT_NAME_DEBUG WWDebugDebug
    OUTPUT_NAME_INTERNAL WWDebugInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(z_wwdebug)
