# Westwood debug output and assertions (Generals), from wwdebug.dsp.
add_library(g_wwdebug STATIC)

target_sources(g_wwdebug PRIVATE
    wwdebug.cpp
    wwmemlog.cpp
    wwprofile.cpp
    wwdebug.h
    wwhack.h
    wwmemlog.h
    wwprofile.h
)

target_include_directories(g_wwdebug PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(g_wwdebug PRIVATE
    WINVER=0x400
    _WINDOWS
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(g_wwdebug
    PUBLIC
        g_wwlib
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(g_wwdebug PROPERTIES
    OUTPUT_NAME WWDebug
    OUTPUT_NAME_DEBUG WWDebugDebug
    OUTPUT_NAME_INTERNAL WWDebugInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(g_wwdebug)

# VC6 code generation as in the original project (browse information).
rts_target_vc6_browse_info(g_wwdebug)
