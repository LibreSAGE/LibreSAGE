# Profiling library (Zero Hour), from profile.dsp.
add_library(z_profile STATIC)

target_sources(z_profile PRIVATE
    _pch.cpp
    _pch.h
    internal_funclevel.h
    profile_funclevel.cpp
    profile_funclevel.h
    internal_highlevel.h
    profile_highlevel.cpp
    profile_highlevel.h
    internal_cmd.h
    profile_cmd.cpp
    internal_result.h
    profile_result.cpp
    profile_result.h
    internal.h
    profile.cpp
    profile.h
    profile_doc.h
)

target_compile_definitions(z_profile PRIVATE
    _MBCS
    _LIB
)

target_link_libraries(z_profile
    PUBLIC
        z_libraries
    PRIVATE
        rts_config
)

target_precompile_headers(z_profile PRIVATE _pch.h)

# Code generation as in the original project: profile.dsp builds without exception handling.
set_target_properties(z_profile PROPERTIES RTS_NO_EXCEPTIONS ON)

# profile.h links the library by name (#pragma comment(lib, ...)).
set_target_properties(z_profile PROPERTIES
    OUTPUT_NAME profile
    OUTPUT_NAME_DEBUG profiledebug
    OUTPUT_NAME_INTERNAL profileinternal
)
target_link_directories(z_profile INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
