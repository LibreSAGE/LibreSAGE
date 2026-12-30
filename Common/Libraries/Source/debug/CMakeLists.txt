# Debug library of Zero Hour, from debug.dsp.
add_library(c_debug STATIC)

target_sources(c_debug PRIVATE
    _pch.cpp
    _pch.h
    debug_io.h
    debug_io_con.cpp
    debug_io_flat.cpp
    debug_io_net.cpp
    debug_io_ods.cpp
    internal_io.h
    debug_except.cpp
    internal_except.h
    rc_exception.inl
    debug_stack.cpp
    debug_stack.h
    debug_stack.inl
    debug_cmd.cpp
    debug_cmd.h
    debug_getdefaultcommands.cpp
    debug.cpp
    debug.h
    debug_debug.cpp
    debug_debug.h
    debug_doc.h
    debug_internal.cpp
    debug_macro.h
    debug_purecall.cpp
    internal.h
)

target_compile_definitions(c_debug PRIVATE
    _MBCS
    _LIB
)

target_link_libraries(c_debug
    PRIVATE
        rts_config
        rts_dbghelp
)

target_precompile_headers(c_debug PRIVATE _pch.h)

# Code generation as in the original project: debug.dsp builds without exception handling.
set_target_properties(c_debug PROPERTIES RTS_NO_EXCEPTIONS ON)

# debug.h links the library by name (#pragma comment(lib, ...)).
set_target_properties(c_debug PROPERTIES
    OUTPUT_NAME debug
    OUTPUT_NAME_DEBUG debugdebug
    OUTPUT_NAME_INTERNAL debuginternal
)
target_link_directories(c_debug INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
