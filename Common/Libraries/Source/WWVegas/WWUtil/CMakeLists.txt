# Westwood utilities of both games (Zero Hour's revision), from wwutil.dsp.
add_library(c_wwutil STATIC)

target_sources(c_wwutil PRIVATE
    mathutil.cpp
    mathutil.h
    miscutil.cpp
    miscutil.h
)

target_include_directories(c_wwutil PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(c_wwutil PRIVATE
    _MBCS
    _LIB
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(c_wwutil
    PUBLIC
        c_wwlib
        c_wwdebug
        c_wwmath
    PRIVATE
        rts_config
        # Win32 for DXVK on Unix (the file functions).
        $<TARGET_NAME_IF_EXISTS:rts_dxvk_win32>
)

# The library names of the original project.
set_target_properties(c_wwutil PROPERTIES
    OUTPUT_NAME WWUtil
    OUTPUT_NAME_DEBUG WWUtilDebug
    OUTPUT_NAME_INTERNAL WWUtilInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_wwutil)
