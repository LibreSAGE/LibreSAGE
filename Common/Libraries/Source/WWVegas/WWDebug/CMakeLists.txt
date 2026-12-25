# Westwood debug output and assertions of both games (Zero Hour's revision), from wwdebug.dsp.
add_library(c_wwdebug STATIC)

target_sources(c_wwdebug PRIVATE
    wwdebug.cpp
    wwmemlog.cpp
    wwprofile.cpp
    wwdebug.h
    wwhack.h
    wwmemlog.h
    wwprofile.h
)

target_include_directories(c_wwdebug PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(c_wwdebug PRIVATE
    WINVER=0x400
    WIN32_LEAN_AND_MEAN
    $<$<CONFIG:Debug>:WWDEBUG>
    $<$<CONFIG:Internal>:WWDEBUG>
)

target_link_libraries(c_wwdebug
    PUBLIC
        c_wwlib
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(c_wwdebug PROPERTIES
    OUTPUT_NAME WWDebug
    OUTPUT_NAME_DEBUG WWDebugDebug
    OUTPUT_NAME_INTERNAL WWDebugInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_wwdebug)
