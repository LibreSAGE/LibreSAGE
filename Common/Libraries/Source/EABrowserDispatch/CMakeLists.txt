# Browser dispatch COM interface; of both games, merged into their engine libraries like msdev did, from EABrowserDispatch.dsp.
add_library(c_eabrowserdispatch OBJECT)

target_sources(c_eabrowserdispatch PRIVATE
    BrowserDispatch.idl
)

target_compile_definitions(c_eabrowserdispatch PRIVATE
    _LIB
    _MBCS
)

target_link_libraries(c_eabrowserdispatch
    PRIVATE
        rts_config
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_eabrowserdispatch)

# MIDL generates the interface header and the GUIDs. It comes with the compiler.
get_filename_component(compiler_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
find_program(MIDL_EXECUTABLE midl HINTS "${compiler_dir}" REQUIRED)
# The output goes where the original project had it, Libraries/Include/EABrowserDispatch,
# but in the build tree: Generals' RTS.RC embeds the type library by that relative path.
get_filename_component(midl_include "${CMAKE_CURRENT_BINARY_DIR}/../../Include" ABSOLUTE)
set(midl_out ${midl_include}/EABrowserDispatch)
add_custom_command(
    OUTPUT ${midl_out}/BrowserDispatch.h ${midl_out}/BrowserDispatch_i.c ${midl_out}/BrowserDispatch.tlb
    COMMAND ${CMAKE_COMMAND} -E make_directory ${midl_out}
    COMMAND ${MIDL_EXECUTABLE} /out ${midl_out} /tlb BrowserDispatch.tlb /h BrowserDispatch.h /iid BrowserDispatch_i.c
            /mktyplib203 /win32 ${CMAKE_CURRENT_SOURCE_DIR}/BrowserDispatch.idl
    MAIN_DEPENDENCY BrowserDispatch.idl
    VERBATIM
)
target_sources(c_eabrowserdispatch PRIVATE ${midl_out}/BrowserDispatch_i.c ${midl_out}/BrowserDispatch.h)
target_include_directories(c_eabrowserdispatch PUBLIC ${midl_include})
