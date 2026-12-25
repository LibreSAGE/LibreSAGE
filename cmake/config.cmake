# Build configurations of the original projects:
#   Release   the shipped game
#   Debug     _DEBUG: debug logging, asserts and checks
#   Internal  _INTERNAL: optimized, with the debug features of the Debug build
#
# Settings that depend on the configuration live in the rts_config interface target, which
# every target links.

set(RTS_CONFIGURATIONS Release Debug Internal)

get_property(_rts_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(_rts_multi_config)
    set(CMAKE_CONFIGURATION_TYPES ${RTS_CONFIGURATIONS} CACHE STRING "" FORCE)
else()
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
    endif()
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS ${RTS_CONFIGURATIONS})
    if(NOT CMAKE_BUILD_TYPE IN_LIST RTS_CONFIGURATIONS)
        message(FATAL_ERROR "CMAKE_BUILD_TYPE must be one of: ${RTS_CONFIGURATIONS}")
    endif()
endif()

# Internal is optimized like Release (without the Release-only automatic inlining).
foreach(_lang C CXX)
    if(NOT DEFINED CMAKE_${_lang}_FLAGS_INTERNAL)
        set(CMAKE_${_lang}_FLAGS_INTERNAL "${CMAKE_${_lang}_FLAGS_RELEASE}" CACHE STRING
            "Flags used by the ${_lang} compiler during Internal builds.")
    endif()
endforeach()
foreach(_kind EXE SHARED MODULE STATIC)
    if(NOT DEFINED CMAKE_${_kind}_LINKER_FLAGS_INTERNAL)
        set(CMAKE_${_kind}_LINKER_FLAGS_INTERNAL "" CACHE STRING
            "Flags used by the linker during Internal builds.")
    endif()
endforeach()
mark_as_advanced(CMAKE_C_FLAGS_INTERNAL CMAKE_CXX_FLAGS_INTERNAL CMAKE_EXE_LINKER_FLAGS_INTERNAL
    CMAKE_SHARED_LINKER_FLAGS_INTERNAL CMAKE_MODULE_LINKER_FLAGS_INTERNAL CMAKE_STATIC_LINKER_FLAGS_INTERNAL)

# The platform: the code tests _WINDOWS (Windows) and _UNIX (every Unix system: Linux,
# macOS, ...), like Westwood's own Unix builds did, instead of compiler-specific macros.
add_library(rts_config INTERFACE)
target_compile_definitions(rts_config INTERFACE
    $<$<PLATFORM_ID:Windows>:WIN32;_WINDOWS>
    $<$<BOOL:${UNIX}>:_UNIX>
    $<$<CONFIG:Release>:NDEBUG;_RELEASE;IG_DEBUG_STACKTRACE>
    $<$<CONFIG:Internal>:NDEBUG;_INTERNAL>
    $<$<CONFIG:Debug>:_DEBUG>
)
