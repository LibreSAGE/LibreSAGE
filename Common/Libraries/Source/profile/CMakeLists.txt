# Profiling library of Zero Hour, from profile.dsp.
add_library(c_profile STATIC)

target_sources(c_profile PRIVATE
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

target_compile_definitions(c_profile PRIVATE
    _MBCS
    _LIB
)

target_link_libraries(c_profile
    PUBLIC
        c_debug
    PRIVATE
        rts_config
)

# As the other libraries: its headers are <profile/profile.h>.
rts_add_library_headers(c_profile)

target_precompile_headers(c_profile PRIVATE _pch.h)

# Code generation as in the original project: profile.dsp builds without exception handling.
set_target_properties(c_profile PROPERTIES RTS_NO_EXCEPTIONS ON)

# profile.h links the library by name (#pragma comment(lib, ...)).
set_target_properties(c_profile PROPERTIES
    OUTPUT_NAME profile
    OUTPUT_NAME_DEBUG profiledebug
    OUTPUT_NAME_INTERNAL profileinternal
)
target_link_directories(c_profile INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
