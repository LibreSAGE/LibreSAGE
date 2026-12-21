# Westwood utilities (Generals), from wwutil.dsp.
add_library(g_wwutil STATIC)

target_sources(g_wwutil PRIVATE
    mathutil.cpp
    mathutil.h
    miscutil.cpp
    miscutil.h
)

target_include_directories(g_wwutil PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(g_wwutil PRIVATE
    _MBCS
    _LIB
    _WINDOWS
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(g_wwutil
    PUBLIC
        g_wwlib
        g_wwdebug
        g_wwmath
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(g_wwutil PROPERTIES
    OUTPUT_NAME WWUtil
    OUTPUT_NAME_DEBUG WWUtilDebug
    OUTPUT_NAME_INTERNAL WWUtilInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(g_wwutil)

# VC6 code generation as in the original project (browse information).
rts_target_vc6_browse_info(g_wwutil)
