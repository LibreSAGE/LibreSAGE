# Westwood utilities (Zero Hour), from wwutil.dsp.
add_library(z_wwutil STATIC)

target_sources(z_wwutil PRIVATE
    mathutil.cpp
    mathutil.h
    miscutil.cpp
    miscutil.h
)

target_include_directories(z_wwutil PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(z_wwutil PRIVATE
    _MBCS
    _LIB
    _WINDOWS
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(z_wwutil
    PUBLIC
        z_wwlib
        z_wwdebug
        z_wwmath
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(z_wwutil PROPERTIES
    OUTPUT_NAME WWUtil
    OUTPUT_NAME_DEBUG WWUtilDebug
    OUTPUT_NAME_INTERNAL WWUtilInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(z_wwutil)
